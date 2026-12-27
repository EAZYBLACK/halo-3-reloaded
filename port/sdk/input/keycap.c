// The keycap pack (keycap.h): `count` u16, `strikes` u16, the strikes' line heights (one byte each), `count` 12-byte
// labels, padding to 4, then for each strike and key a u32 offset of its record. Records are native
// s_font_character followed by packed ARGB4444 pixels (port/tools/keycaps/pack_keycaps.py).
#include "keycap.h"

#include "keycaps_pack.h"

static unsigned read_short(const unsigned char *p)
{
    return p[0] | (unsigned)p[1] << 8;
}

PORT_MS_ABI unsigned port_keycap_character(const char *label, enum e_port_keycap_color color)
{
    if (!label || (unsigned)color >= k_keycap_color_count) return 0;
    const unsigned count = read_short(pack);
    const unsigned char *names = pack + 4 + read_short(pack + 2);
    for (unsigned i = 0; i < count; ++i)
        if (__builtin_strcmp(label, (const char *)names + i * 12) == 0)
            return k_keycap_first + color * k_keycap_stride + i;
    return 0;
}

// The key's index in the pack plus one, so 0 is no key.
static unsigned keycap_key(unsigned character)
{
    unsigned id = character - k_keycap_first, color = id / k_keycap_stride, key = id % k_keycap_stride;
    if (character < k_keycap_first || color >= k_keycap_color_count || key >= read_short(pack)) return 0;
    return key + 1;
}

PORT_MS_ABI const char *port_keycap_label(unsigned character)
{
    unsigned key = keycap_key(character);
    if (!key) return 0;
    return (const char *)pack + 4 + read_short(pack + 2) + (key - 1) * 12;
}

PORT_MS_ABI const void *port_keycap_record(unsigned character, int line_height)
{
    unsigned key = keycap_key(character);
    if (!key) return 0;
    const unsigned count = read_short(pack), strikes = read_short(pack + 2);
    unsigned strike = 0;
    while (strike + 1 < strikes && (int)pack[5 + strike] <= line_height)
        ++strike;
    unsigned table = (4 + strikes + 12 * count + 3) & ~3u;
    const unsigned char *entry = pack + table + 4 * (strike * count + key - 1);
    return pack + (read_short(entry) | read_short(entry + 2) << 16);
}
