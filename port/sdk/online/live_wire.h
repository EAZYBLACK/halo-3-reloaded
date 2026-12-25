// What the server sends, taken apart: JSON values, and an HTTP response as its bytes come in. Included once, by live.c,
// and by its test (port/tools/tests/live_wire.c). Nothing here trusts the bytes: whatever they are, every reader stops
// at the end of the text and none writes past the space it was given.
#ifndef PORT_LIVE_WIRE_H
#define PORT_LIVE_WIRE_H

typedef unsigned int wire_u32;

static int hex_nibble(char c)
{
    if (c >= '0' && c <= '9')
        return c - '0';
    if (c >= 'a' && c <= 'f')
        return c - 'a' + 10;
    if (c >= 'A' && c <= 'F')
        return c - 'A' + 10;
    return -1;
}

// ---- JSON ----
//
// A value is read where it stands in the text: `json_find_key` gives the place of a member's value, `json_read_*` read
// it there, and an array is walked with json_skip_value and skip_ws.

static const char *skip_ws(const char *p)
{
    while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n')
        p++;
    return p;
}

static const char *json_skip_string(const char *p) // at its opening quote
{
    p++;
    while (*p && *p != '"') {
        if (*p == '\\' && p[1])
            p++;
        p++;
    }
    return *p == '"' ? p + 1 : p;
}

// The place just after the value at p. Where there is none (text that is not JSON), the end of the text, so whoever
// walks a list always gets to its end.
static const char *json_skip_value(const char *p)
{
    p = skip_ws(p);
    if (*p == '"')
        return json_skip_string(p);
    if (*p == '{' || *p == '[') {
        int depth = 0;
        do {
            if (*p == '"') {
                p = json_skip_string(p);
                continue;
            }
            if (*p == '{' || *p == '[')
                depth++;
            else if (*p == '}' || *p == ']')
                depth--;
            p++;
        } while (*p && depth > 0);
        return p;
    }
    const char *start = p;
    while (*p && *p != ',' && *p != ':' && *p != '}' && *p != ']' && *p != ' ' && *p != '\t' && *p != '\r' && *p != '\n')
        p++;
    if (p == start)
        while (*p)
            p++;
    return p;
}

// The value of `key` in the object at obj, 0 when it has no such member or is no object.
static const char *json_find_key(const char *obj, const char *key)
{
    const char *p = skip_ws(obj);
    if (*p != '{')
        return 0;
    wire_u32 key_length = 0;
    while (key[key_length])
        key_length++;
    p = skip_ws(p + 1);
    while (*p == '"') {
        const char *name = p + 1;
        p = json_skip_string(p);
        const wire_u32 length = (wire_u32)(p - 1 - name);
        p = skip_ws(p);
        if (*p != ':')
            return 0;
        p = skip_ws(p + 1);
        if (length == key_length && __builtin_memcmp(name, key, key_length) == 0)
            return p;
        p = skip_ws(json_skip_value(p));
        if (*p != ',')
            return 0;
        p = skip_ws(p + 1);
    }
    return 0;
}

static int json_read_u16(const char *p, wire_u32 *out) // the four digits of a \u
{
    wire_u32 v = 0;
    for (int i = 0; i < 4; i++) {
        const int digit = hex_nibble(p[i]); // (the end of the text is no digit)
        if (digit < 0)
            return 0;
        v = v << 4 | (wire_u32)digit;
    }
    *out = v;
    return 1;
}

// The next character of a string, as UTF-8 in out: its size in bytes, 0 for one that says nothing (a \u0000, half of a
// pair). *p is past it, or at the closing quote or the end of the text.
static int json_next_char(const char **p, char out[4])
{
    const char *s = *p;
    if (*s != '\\' || s[1] == 0) {
        out[0] = *s++;
        *p = s;
        return 1;
    }
    const char c = s[1];
    s += 2;
    wire_u32 v = 0;
    if (c != 'u') {
        out[0] = c == 'n' ? '\n' : c == 't' ? '\t' : c == 'r' ? '\r' : c == 'b' ? '\b' : c == 'f' ? '\f' : c;
        *p = s;
        return 1;
    }
    if (!json_read_u16(s, &v)) {
        *p = s;
        return 0;
    }
    s += 4;
    if (v >= 0xd800u && v < 0xdc00u) {
        wire_u32 low = 0;
        if (s[0] == '\\' && s[1] == 'u' && json_read_u16(s + 2, &low) && low >= 0xdc00u && low < 0xe000u) {
            v = 0x10000u + ((v - 0xd800u) << 10) + (low - 0xdc00u);
            s += 6;
        } else {
            v = 0;
        }
    } else if (v >= 0xdc00u && v < 0xe000u) {
        v = 0;
    }
    *p = s;
    if (v == 0)
        return 0;
    if (v < 0x80u) {
        out[0] = (char)v;
        return 1;
    }
    if (v < 0x800u) {
        out[0] = (char)(0xc0u | v >> 6);
        out[1] = (char)(0x80u | (v & 63u));
        return 2;
    }
    if (v < 0x10000u) {
        out[0] = (char)(0xe0u | v >> 12);
        out[1] = (char)(0x80u | (v >> 6 & 63u));
        out[2] = (char)(0x80u | (v & 63u));
        return 3;
    }
    out[0] = (char)(0xf0u | v >> 18);
    out[1] = (char)(0x80u | (v >> 12 & 63u));
    out[2] = (char)(0x80u | (v >> 6 & 63u));
    out[3] = (char)(0x80u | (v & 63u));
    return 4;
}

// The string at val into out, cut to cap bytes with its NUL, never in the middle of a character. 0 when there is no
// whole string there.
static int json_read_string(const char *val, char *out, unsigned int cap)
{
    if (cap > 0)
        out[0] = 0;
    val = skip_ws(val);
    if (*val != '"')
        return 0;
    val++;
    unsigned int n = 0;
    int full = 0;
    while (*val && *val != '"') {
        char c[4];
        const int size = json_next_char(&val, c);
        if (full || n + (unsigned int)size + 1 > cap) {
            full = 1;
            continue;
        }
        for (int i = 0; i < size; i++)
            out[n++] = c[i];
    }
    // (a cut in the middle of a character that came as plain UTF-8, a byte at a time)
    if (full) {
        unsigned int lead = n;
        while (lead > 0 && ((unsigned char)out[lead - 1] & 0xc0u) == 0x80u)
            lead--;
        if (lead > 0 && (unsigned char)out[lead - 1] >= 0xc0u) {
            const unsigned char first = (unsigned char)out[lead - 1];
            const unsigned int whole = first >= 0xf0u ? 4 : first >= 0xe0u ? 3 : 2;
            if (n - (lead - 1) < whole)
                n = lead - 1;
        }
    }
    if (cap > 0)
        out[n] = 0;
    return *val == '"';
}

// Whether the string at val fits cap bytes, NUL included (json_read_string cuts one that does not).
static int json_string_fits(const char *val, unsigned int cap)
{
    val = skip_ws(val);
    if (*val != '"')
        return 0;
    val++;
    unsigned int n = 0;
    while (*val && *val != '"') {
        char c[4];
        n += (unsigned int)json_next_char(&val, c);
    }
    return n < cap;
}

// The whole number at val. 0 when there is none, or it does not fit.
static int json_read_uint(const char *val, wire_u32 *out)
{
    val = skip_ws(val);
    if (*val < '0' || *val > '9')
        return 0;
    wire_u32 v = 0;
    while (*val >= '0' && *val <= '9') {
        const wire_u32 digit = (wire_u32)(*val++ - '0');
        if (v > (0xffffffffu - digit) / 10u)
            return 0;
        v = v * 10u + digit;
    }
    *out = v;
    return 1;
}

// ---- HTTP ----
//
// A response is read into one buffer as it comes. After each piece, http_response_feed looks at what is new: the header
// once it is all there, then the body, whose chunks are put together in place. Every byte is looked at once.

enum { _http_malformed = -1, _http_more = 0, _http_whole = 1 };

typedef struct {
    int status;            // the status code, or -1 when no whole response came
    unsigned int received; // bytes that came back
    unsigned int header;   // the header's size, 0 until it is all there (the body follows)
    unsigned int body;     // bytes of the body so far, decoded, from `header` on
    int reusable;          // the connection can carry another request
    int to_close;          // the body runs to the server's close (no length given)
    int unanswered;        // the server closed or reset the connection before a byte of a response came
    int cut;               // the response was larger than the buffer: the body is what fitted
    // while it comes in
    unsigned int scanned;  // how much of the buffer has been looked at
    unsigned int length;   // Content-Length
    unsigned int chunk;    // what is left of the chunk being read
    int have_length, chunked, close, step;
} live_http_response;

enum { _chunk_size, _chunk_digits, _chunk_extension, _chunk_data, _chunk_data_end, _chunk_trailer, _chunk_trailer_line, _chunk_done };

static int http_is(const char *text, const char *lower, unsigned int n)
{
    for (unsigned int i = 0; i < n; i++) {
        char c = text[i];
        if (c >= 'A' && c <= 'Z')
            c = (char)(c + 32);
        if (c != lower[i])
            return 0;
    }
    return 1;
}

static int http_line_has(const char *line, unsigned int from, unsigned int n, const char *lower, unsigned int size)
{
    for (; from + size <= n; from++)
        if (http_is(line + from, lower, size))
            return 1;
    return 0;
}

// The header, all `size` bytes of it: the status line and the fields that say how the body comes.
static int http_read_header(const char *method, const char *raw, unsigned int size, live_http_response *r)
{
    // HTTP/1.x NNN
    if (size < 12 || !http_is(raw, "http/1.", 7) || raw[8] != ' ')
        return _http_malformed;
    int status = 0;
    for (int i = 9; i < 12; i++) {
        if (raw[i] < '0' || raw[i] > '9')
            return _http_malformed;
        status = status * 10 + (raw[i] - '0');
    }
    r->close = raw[7] != '1';
    // (field names in any case, RFC 9110 5.1)
    for (unsigned int i = 0; i < size;) {
        unsigned int eol = i;
        while (eol < size && raw[eol] != '\n')
            eol++;
        const char *line = raw + i;
        const unsigned int n = eol - i;
        if (n > 15 && http_is(line, "content-length:", 15)) {
            unsigned int at = 15, digits = 0;
            r->length = 0;
            while (at < n && (line[at] == ' ' || line[at] == '\t'))
                at++;
            for (; at < n && line[at] >= '0' && line[at] <= '9'; at++, digits++) {
                if (r->length > 0x0fffffffu)
                    return _http_malformed;
                r->length = r->length * 10u + (unsigned int)(line[at] - '0');
            }
            if (digits == 0)
                return _http_malformed;
            r->have_length = 1;
        } else if (n > 18 && http_is(line, "transfer-encoding:", 18)) {
            r->chunked |= http_line_has(line, 18, n, "chunked", 7);
        } else if (n > 11 && http_is(line, "connection:", 11)) {
            r->close |= http_line_has(line, 11, n, "close", 5);
        }
        i = eol + 1;
    }
    // No body for HEAD, 1xx, 204 and 304 (RFC 9112 6.3); then chunked, then Content-Length, else to the close.
    if (method[0] == 'H' || (status >= 100 && status < 200) || status == 204 || status == 304) {
        r->chunked = 0;
        r->have_length = 1;
        r->length = 0;
    }
    r->to_close = !r->chunked && !r->have_length;
    r->status = status;
    r->header = r->scanned = size;
    return _http_whole;
}

// The chunks in what is new: their data moved down onto the body.
static int http_read_chunks(char *raw, live_http_response *r)
{
    while (r->scanned < r->received && r->step != _chunk_done) {
        const char c = raw[r->scanned];
        switch (r->step) {
        case _chunk_size:
        case _chunk_digits: {
            const int digit = hex_nibble(c);
            if (digit >= 0) {
                if (r->chunk > 0x00ffffffu)
                    return _http_malformed;
                r->chunk = r->chunk << 4 | (unsigned int)digit;
                r->step = _chunk_digits;
                r->scanned++;
                break;
            }
            if (r->step == _chunk_size)
                return _http_malformed;
            r->step = _chunk_extension;
            break;
        }
        case _chunk_extension:
            r->scanned++;
            if (c == '\n')
                r->step = r->chunk ? _chunk_data : _chunk_trailer;
            break;
        case _chunk_data: {
            unsigned int n = r->received - r->scanned;
            if (n > r->chunk)
                n = r->chunk;
            __builtin_memmove(raw + r->header + r->body, raw + r->scanned, n);
            r->body += n;
            r->scanned += n;
            r->chunk -= n;
            if (r->chunk == 0)
                r->step = _chunk_data_end;
            break;
        }
        case _chunk_data_end:
            if (c != '\r' && c != '\n')
                return _http_malformed;
            r->scanned++;
            if (c == '\n')
                r->step = _chunk_size;
            break;
        case _chunk_trailer: // fields after the last chunk, then an empty line
            r->scanned++;
            if (c == '\n')
                r->step = _chunk_done;
            else if (c != '\r')
                r->step = _chunk_trailer_line;
            break;
        case _chunk_trailer_line:
            r->scanned++;
            if (c == '\n')
                r->step = _chunk_trailer;
            break;
        }
    }
    return r->step == _chunk_done ? _http_whole : _http_more;
}

static void http_response_begin(live_http_response *r)
{
    __builtin_memset(r, 0, sizeof(*r));
    r->status = -1;
}

// `size` more bytes have been put in raw, after the ones there. Whether the response is whole now.
static int http_response_feed(const char *method, char *raw, unsigned int size, live_http_response *r)
{
    r->received += size;
    if (r->header == 0) {
        // the empty line that ends it (three bytes back: it may have come in pieces)
        unsigned int i = r->scanned;
        while (i + 3 < r->received && !(raw[i] == '\r' && raw[i + 1] == '\n' && raw[i + 2] == '\r' && raw[i + 3] == '\n'))
            i++;
        r->scanned = i;
        if (i + 3 >= r->received)
            return _http_more;
        if (http_read_header(method, raw, i + 4, r) != _http_whole)
            return _http_malformed;
    }
    if (r->chunked) {
        const int done = http_read_chunks(raw, r);
        if (done != _http_whole)
            return done;
    } else {
        r->body = r->received - r->header;
        r->scanned = r->received;
        if (r->to_close || r->body < r->length)
            return _http_more; // (to the close: whole once the server has closed)
        if (r->body > r->length) {
            r->body = r->length;
            r->scanned = r->header + r->length;
        }
    }
    r->reusable = !r->close && r->scanned == r->received; // nothing past the response (one request at a time here)
    return _http_whole;
}

// The body into out, cut to cap bytes with its NUL.
static void http_response_body(const char *raw, const live_http_response *r, char *out, unsigned int cap)
{
    if (out == 0 || cap == 0)
        return;
    const unsigned int n = r->body < cap - 1 ? r->body : cap - 1;
    __builtin_memcpy(out, raw + r->header, n);
    out[n] = 0;
}

#endif
