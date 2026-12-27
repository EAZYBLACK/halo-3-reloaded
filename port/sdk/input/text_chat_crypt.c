// port/sdk/input (all hosts): the text chat's encryption (text_chat_crypt.h).
#include "text_chat_crypt.h"

#include "../runtime/port_runtime.h"

typedef unsigned char byte;
typedef unsigned int word;
typedef unsigned long long wide;
typedef long long limb;

static word load32(const byte *p) { return p[0] | (word)p[1] << 8 | (word)p[2] << 16 | (word)p[3] << 24; }

static void store32(byte *p, word v)
{
    for (int i = 0; i < 4; i++)
        p[i] = (byte)(v >> 8 * i);
}

// ---- X25519: numbers modulo 2^255 - 19 in 16 limbs of 16 bits, no branch or index by a secret ----

typedef limb field[16];

static void field_carry(field a)
{
    for (int i = 0; i < 16; i++) {
        const limb carry = a[i] >> 16;
        a[i] -= carry * 65536;
        if (i < 15)
            a[i + 1] += carry;
        else
            a[0] += 38 * carry;
    }
}

static void field_add(field out, const field a, const field b)
{
    for (int i = 0; i < 16; i++)
        out[i] = a[i] + b[i];
}

static void field_subtract(field out, const field a, const field b)
{
    for (int i = 0; i < 16; i++)
        out[i] = a[i] - b[i];
}

static void field_multiply(field out, const field a, const field b)
{
    limb product[31];
    for (int i = 0; i < 31; i++)
        product[i] = 0;
    for (int i = 0; i < 16; i++)
        for (int j = 0; j < 16; j++)
            product[i + j] += a[i] * b[j];
    for (int i = 0; i < 15; i++)
        product[i] += 38 * product[i + 16];
    for (int i = 0; i < 16; i++)
        out[i] = product[i];
    field_carry(out);
    field_carry(out);
}

// Swaps the two when bit is 1.
static void field_swap(field a, field b, limb bit)
{
    for (int i = 0; i < 16; i++) {
        const limb difference = -bit & (a[i] ^ b[i]);
        a[i] ^= difference;
        b[i] ^= difference;
    }
}

// a^(2^255 - 21): 1 / a
static void field_invert(field out, const field a)
{
    field result;
    for (int i = 0; i < 16; i++)
        result[i] = a[i];
    for (int bit = 253; bit >= 0; bit--) {
        field_multiply(result, result, result);
        if (bit != 2 && bit != 4)
            field_multiply(result, result, a);
    }
    for (int i = 0; i < 16; i++)
        out[i] = result[i];
}

static void field_store(byte *out, const field a)
{
    field value, reduced;
    for (int i = 0; i < 16; i++)
        value[i] = a[i];
    for (int i = 0; i < 3; i++)
        field_carry(value);
    // less 2^255 - 19 where it is not under it
    for (int pass = 0; pass < 2; pass++) {
        reduced[0] = value[0] - 0xffed;
        for (int i = 1; i < 16; i++) {
            reduced[i] = value[i] - (i < 15 ? 0xffff : 0x7fff) - ((reduced[i - 1] >> 16) & 1);
            reduced[i - 1] &= 0xffff;
        }
        const limb under = (reduced[15] >> 16) & 1;
        reduced[15] &= 0xffff;
        field_swap(value, reduced, 1 - under);
    }
    for (int i = 0; i < 16; i++) {
        out[2 * i] = (byte)value[i];
        out[2 * i + 1] = (byte)(value[i] >> 8);
    }
}

static void x25519(byte *out, const byte *secret, const byte *point)
{
    static const field k_a24 = { 0xdb41, 1 }; // 121665
    byte scalar[32];
    for (int i = 0; i < 32; i++)
        scalar[i] = secret[i];
    scalar[0] &= 248;
    scalar[31] = (byte)((scalar[31] & 127) | 64);

    field x, a = { 1 }, b, c = { 0 }, d = { 1 }, e, f;
    for (int i = 0; i < 16; i++)
        b[i] = x[i] = point[2 * i] | (limb)point[2 * i + 1] << 8;
    b[15] = x[15] &= 0x7fff;
    for (int i = 254; i >= 0; i--) { // the Montgomery ladder: a / c and b / d
        const limb bit = (scalar[i / 8] >> i % 8) & 1;
        field_swap(a, b, bit);
        field_swap(c, d, bit);
        field_add(e, a, c);
        field_subtract(a, a, c);
        field_add(c, b, d);
        field_subtract(b, b, d);
        field_multiply(d, e, e);
        field_multiply(f, a, a);
        field_multiply(a, c, a);
        field_multiply(c, b, e);
        field_add(e, a, c);
        field_subtract(a, a, c);
        field_multiply(b, a, a);
        field_subtract(c, d, f);
        field_multiply(a, c, k_a24);
        field_add(a, a, d);
        field_multiply(c, c, a);
        field_multiply(a, d, f);
        field_multiply(d, b, x);
        field_multiply(b, e, e);
        field_swap(a, b, bit);
        field_swap(c, d, bit);
    }
    field_invert(c, c);
    field_multiply(a, a, c);
    field_store(out, a);
}

// ---- ChaCha20 ----

static void quarter(word *s, int a, int b, int c, int d)
{
    s[a] += s[b]; s[d] ^= s[a]; s[d] = s[d] << 16 | s[d] >> 16;
    s[c] += s[d]; s[b] ^= s[c]; s[b] = s[b] << 12 | s[b] >> 20;
    s[a] += s[b]; s[d] ^= s[a]; s[d] = s[d] << 8 | s[d] >> 24;
    s[c] += s[d]; s[b] ^= s[c]; s[b] = s[b] << 7 | s[b] >> 25;
}

static void chacha_start(word s[16], const byte *key)
{
    s[0] = 0x61707865;
    s[1] = 0x3320646e;
    s[2] = 0x79622d32;
    s[3] = 0x6b206574;
    for (int i = 0; i < 8; i++)
        s[4 + i] = load32(key + 4 * i);
}

static void chacha_rounds(word s[16])
{
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 4; j++)
            quarter(s, j, 4 + j, 8 + j, 12 + j);
        for (int j = 0; j < 4; j++)
            quarter(s, j, 4 + (j + 1) % 4, 8 + (j + 2) % 4, 12 + (j + 3) % 4);
    }
}

static void chacha_block(byte out[64], const byte *key, word counter, word block)
{
    word start[16], s[16];
    chacha_start(start, key);
    start[12] = block;
    start[13] = 0;
    start[14] = counter;
    start[15] = 0;
    for (int i = 0; i < 16; i++)
        s[i] = start[i];
    chacha_rounds(s);
    for (int i = 0; i < 16; i++)
        store32(out + 4 * i, s[i] + start[i]);
}

static void chacha_apply(const byte *key, word counter, byte *data, word size)
{
    byte stream[64];
    for (word i = 0; i < size; i++) {
        if (i % 64 == 0)
            chacha_block(stream, key, counter, 1 + i / 64);
        data[i] ^= stream[i % 64];
    }
}

// HChaCha20: a key from a key and 16 bytes
static void chacha_derive(byte *out, const byte *key, const byte *input)
{
    word s[16];
    chacha_start(s, key);
    for (int i = 0; i < 4; i++)
        s[12 + i] = load32(input + 4 * i);
    chacha_rounds(s);
    for (int i = 0; i < 4; i++) {
        store32(out + 4 * i, s[i]);
        store32(out + 16 + 4 * i, s[12 + i]);
    }
}

// ---- Poly1305: numbers modulo 2^130 - 5 in 5 limbs of 26 bits ----

static void poly_block(word h[5], const word r[5], const byte block[16])
{
    h[0] += load32(block) & 0x3ffffff;
    h[1] += (load32(block + 3) >> 2) & 0x3ffffff;
    h[2] += (load32(block + 6) >> 4) & 0x3ffffff;
    h[3] += load32(block + 9) >> 6;
    h[4] += load32(block + 12) >> 8 | 1 << 24;
    wide product[5];
    for (int i = 0; i < 5; i++) {
        product[i] = 0;
        for (int j = 0; j < 5; j++)
            product[i] += (wide)h[j] * (j <= i ? r[i - j] : 5 * r[5 + i - j]);
    }
    wide carry = 0;
    for (int i = 0; i < 5; i++) {
        product[i] += carry;
        h[i] = (word)product[i] & 0x3ffffff;
        carry = product[i] >> 26;
    }
    carry = h[0] + carry * 5;
    h[0] = (word)carry & 0x3ffffff;
    h[1] += (word)(carry >> 26);
}

// The tag of the encrypted data, with no additional data.
static void poly_tag(byte *tag, const byte *key, word counter, const byte *data, word size)
{
    byte first[64], block[16];
    chacha_block(first, key, counter, 0);
    const word r[5] = {
        load32(first) & 0x3ffffff,
        (load32(first + 3) >> 2) & 0x3ffff03,
        (load32(first + 6) >> 4) & 0x3ffc0ff,
        (load32(first + 9) >> 6) & 0x3f03fff,
        (load32(first + 12) >> 8) & 0x00fffff,
    };
    word h[5] = { 0 };
    for (word i = 0; i < size; i += 16) {
        for (word j = 0; j < 16; j++)
            block[j] = i + j < size ? data[i + j] : 0;
        poly_block(h, r, block);
    }
    for (int i = 0; i < 16; i++)
        block[i] = 0;
    store32(block + 8, size);
    poly_block(h, r, block);

    for (int pass = 0; pass < 2; pass++)
        for (int i = 0; i < 5; i++) {
            const word carry = h[i] >> 26;
            h[i] &= 0x3ffffff;
            h[(i + 1) % 5] += i < 4 ? carry : carry * 5;
        }
    // less 2^130 - 5 where it is not under it
    word g[5], carry = 5;
    for (int i = 0; i < 5; i++) {
        g[i] = h[i] + carry;
        carry = g[i] >> 26;
        g[i] &= 0x3ffffff;
    }
    for (int i = 0; i < 5; i++)
        h[i] ^= (0 - carry) & (h[i] ^ g[i]);
    const word out[4] = { h[0] | h[1] << 26, h[1] >> 6 | h[2] << 20, h[2] >> 12 | h[3] << 14, h[3] >> 18 | h[4] << 8 };
    wide sum = 0;
    for (int i = 0; i < 4; i++) {
        sum += (wide)out[i] + load32(first + 16 + 4 * i);
        store32(tag + 4 * i, (word)sum);
        sum >>= 32;
    }
}

// ---- the chat's ----

PORT_MS_ABI void port_text_chat_make_keys(unsigned char *secret, unsigned char *shown)
{
    static const byte k_base[32] = { 9 };
    port_host_random(secret, PORT_TEXT_CHAT_KEY_SIZE);
    x25519(shown, secret, k_base);
}

PORT_MS_ABI int port_text_chat_agree(const unsigned char *secret, const unsigned char *shown, const unsigned char *other,
    unsigned char *send_key, unsigned char *receive_key)
{
    byte shared[32], half[32], any = 0, differs = 0;
    x25519(shared, secret, other);
    for (int i = 0; i < 32; i++) {
        any |= shared[i];
        differs |= (byte)(shown[i] ^ other[i]);
    }
    if (!any || !differs)
        return 0;
    // each direction has the key of who sends
    chacha_derive(half, shared, shown);
    chacha_derive(send_key, half, shown + 16);
    chacha_derive(half, shared, other);
    chacha_derive(receive_key, half, other + 16);
    return 1;
}

PORT_MS_ABI void port_text_chat_encrypt(const unsigned char *key, unsigned int counter, void *data, unsigned int size,
    unsigned char *tag)
{
    chacha_apply(key, counter, (byte *)data, size);
    poly_tag(tag, key, counter, (const byte *)data, size);
}

PORT_MS_ABI int port_text_chat_decrypt(const unsigned char *key, unsigned int counter, void *data, unsigned int size,
    const unsigned char *tag)
{
    byte expected[16], differs = 0;
    poly_tag(expected, key, counter, (const byte *)data, size);
    for (int i = 0; i < 16; i++)
        differs |= (byte)(expected[i] ^ tag[i]);
    if (differs)
        return 0;
    chacha_apply(key, counter, (byte *)data, size);
    return 1;
}
