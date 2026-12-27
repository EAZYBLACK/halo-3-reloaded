// The readers of what the server sends (port/sdk/online/live_wire.h): what they read, and that no bytes, however wrong,
// make them read or write past their space or go on for ever.
// clang -std=gnu11 -g -fsanitize=address,undefined port/tools/tests/live_wire.c -o live_wire && ./live_wire
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../../sdk/online/live_wire.h"

static void json(void)
{
    const char *o = " { \"a\" : 12, \"list\":[1,{\"a\":5,\"b\":\"]}\"},\"x,\\\"y\"], \"s\":\"one\", \"big\":4294967295, \"over\":4294967296,\"last\":true}";
    wire_u32 v = 0;
    char out[32];
    assert(json_read_uint(json_find_key(o, "a"), &v) && v == 12);
    assert(json_read_uint(json_find_key(o, "big"), &v) && v == 4294967295u);
    assert(!json_read_uint(json_find_key(o, "over"), &v));
    assert(json_find_key(o, "last")[0] == 't' && json_find_key(o, "b") == 0 && json_find_key(o, "las") == 0);
    assert(json_read_string(json_find_key(o, "s"), out, sizeof(out)) && !strcmp(out, "one"));
    assert(!json_read_string(json_find_key(o, "a"), out, sizeof(out)) && out[0] == 0);
    // a list, walked as live.c walks one
    const char *p = skip_ws(json_find_key(o, "list") + 1);
    int items = 0;
    while (*p && *p != ']') {
        items++;
        p = skip_ws(json_skip_value(p));
        if (*p == ',')
            p = skip_ws(p + 1);
    }
    assert(items == 3 && *p == ']');
    assert(json_find_key("[]", "a") == 0 && json_find_key("", "a") == 0 && json_find_key("{\"a\"", "a") == 0);
    assert(json_find_key("{\"b\":1 \"a\":2}", "a") == 0);

    // escapes, and characters outside plain letters
    assert(json_read_string("\"a\\n\\\"\\\\\\/\\t\"", out, sizeof(out)) && !strcmp(out, "a\n\"\\/\t"));
    assert(json_read_string("\"\\u0041\\u00e9\\u20ac\\ud83d\\ude00\"", out, sizeof(out)) &&
           !strcmp(out, "A\xc3\xa9\xe2\x82\xac\xf0\x9f\x98\x80"));
    assert(json_read_string("\"x\\u0000y\\ud83dz\\udc00\"", out, sizeof(out)) && !strcmp(out, "xyz"));
    assert(!json_read_string("\"never ends", out, sizeof(out)) && !json_read_string("\"\\", out, sizeof(out)));
    // cut where a character begins, never inside one
    char five[5];
    assert(json_read_string("\"abc\xc3\xa9\"", five, 5) && !strcmp(five, "abc"));
    assert(json_read_string("\"abc\\u00e9\"", five, 5) && !strcmp(five, "abc"));
    assert(json_read_string("\"ab\xc3\xa9z\"", five, 5) && !strcmp(five, "ab\xc3\xa9"));
    assert(json_read_string("\"abcd\"", five, 5) && !strcmp(five, "abcd"));
    assert(json_string_fits("\"abcd\"", 5) && !json_string_fits("\"abcde\"", 5) && json_string_fits("\"\\u00e9\"", 3));
    assert(!json_string_fits("\"\\u00e9\"", 2) && !json_string_fits("12", 5));

    // text that is not JSON: a walk still ends
    static const char *const wrong[] = { "}", "]", ",", ":", "[}", "{]", "[1 2", "{\"a\":}", "\\", "[,,]" };
    for (unsigned i = 0; i < sizeof(wrong) / sizeof(*wrong); i++) {
        const char *q = wrong[i];
        int steps = 0;
        while (*q && steps < 100) {
            q = skip_ws(json_skip_value(q));
            if (*q == ',')
                q++;
            steps++;
        }
        assert(steps < 100);
    }
}

// The response given in pieces of `step` bytes; how it ends.
static int feed(const char *method, const char *text, unsigned int size, unsigned int step, char *raw, live_http_response *r)
{
    http_response_begin(r);
    int state = _http_more;
    for (unsigned int at = 0; at < size && state == _http_more; at += step) {
        const unsigned int n = size - at < step ? size - at : step;
        memcpy(raw + r->received, text + at, n);
        state = http_response_feed(method, raw, n, r);
    }
    return state;
}

static void whole(const char *method, const char *text, int status, const char *body, int reusable)
{
    static char raw[4096], out[4096];
    live_http_response r;
    for (unsigned int step = 1; step <= strlen(text); step++) {
        assert(feed(method, text, (unsigned int)strlen(text), step, raw, &r) == _http_whole);
        http_response_body(raw, &r, out, sizeof(out));
        assert(r.status == status && !strcmp(out, body));
        assert(!reusable == !r.reusable || step < strlen(text)); // (what follows it may not have come yet)
    }
}

static void http(void)
{
    static char raw[4096], out[8];
    live_http_response r;
    whole("GET", "HTTP/1.1 200 OK\r\nContent-Length: 5\r\n\r\nhello", 200, "hello", 1);
    whole("GET", "HTTP/1.1 200 OK\r\nCONTENT-length:5\r\nConnection: Close\r\n\r\nhello", 200, "hello", 0);
    whole("GET", "HTTP/1.0 404 No\r\nContent-Length: 0\r\n\r\n", 404, "", 0);
    whole("POST", "HTTP/1.1 204 No Content\r\n\r\n", 204, "", 1);
    whole("HEAD", "HTTP/1.1 200 OK\r\nContent-Length: 50\r\n\r\n", 200, "", 1);
    whole("GET", "HTTP/1.1 200 OK\r\nTransfer-Encoding: gzip, chunked\r\n\r\n5\r\nhello\r\nA;x=y\r\n, world!!!\r\n0\r\n\r\n",
          200, "hello, world!!!", 1);
    whole("GET", "HTTP/1.1 200 OK\r\nTransfer-Encoding: chunked\r\n\r\n1\r\na\r\n000\r\nSome: field\r\n\r\n", 200, "a", 1);
    const char *after = "HTTP/1.1 200 OK\r\nContent-Length: 2\r\n\r\nhi and more";
    assert(feed("GET", after, (unsigned int)strlen(after), 500, raw, &r) == _http_whole && !r.reusable && r.body == 2);
    // to the close: never whole by itself
    const char *open = "HTTP/1.1 200 OK\r\n\r\nhalf a page";
    assert(feed("GET", open, (unsigned int)strlen(open), 3, raw, &r) == _http_more && r.to_close && r.body == 11);
    http_response_body(raw, &r, out, sizeof(out));
    assert(!strcmp(out, "half a "));
    static const char *const wrong[] = {
        "HTTP/2 200\r\n\r\n", "HTTP/1.1 2x0 OK\r\n\r\n", "hello there\r\n\r\n", "HTTP/1.1 200 OK\r\nContent-Length: \r\n\r\n123",
        "HTTP/1.1 200 OK\r\nContent-Length: 99999999999999999999\r\n\r\n",
        "HTTP/1.1 200 OK\r\nTransfer-Encoding: chunked\r\n\r\nzz\r\n",
        "HTTP/1.1 200 OK\r\nTransfer-Encoding: chunked\r\n\r\nffffffff\r\nabc",
        "HTTP/1.1 200 OK\r\nTransfer-Encoding: chunked\r\n\r\n2\r\nabc\r\n0\r\n\r\n",
    };
    for (unsigned i = 0; i < sizeof(wrong) / sizeof(*wrong); i++)
        assert(feed("GET", wrong[i], (unsigned int)strlen(wrong[i]), 7, raw, &r) == _http_malformed);
}

static unsigned int g_seed = 1;
static unsigned int dice(unsigned int n) { g_seed = g_seed * 1664525u + 1013904223u; return (g_seed >> 8) % n; }

// Real answers with bytes changed, cut and repeated, each in its own allocation so that a byte too far is caught.
static void fuzz(unsigned int rounds)
{
    static const char *const seeds[] = {
        "HTTP/1.1 200 OK\r\nTransfer-Encoding: chunked\r\nConnection: keep-alive\r\n\r\n1f\r\n{\"a\":[1,{\"b\":\"\\u00e9\\n\"}],\"c\":7}\r\n0\r\n\r\n",
        "HTTP/1.1 200 OK\r\nContent-Length: 31\r\n\r\n{\"a\":[1,{\"b\":\"\\ud83d\\ude00\"}],\"c\":77}",
        "{\"name\":\"x\",\"list\":[{\"id\":1},{\"id\":2}],\"deep\":{\"a\":{\"a\":{}}}}",
    };
    for (unsigned int round = 0; round < rounds; round++) {
        const char *seed = seeds[dice(3)];
        unsigned int size = (unsigned int)strlen(seed);
        char *text = (char *)malloc(size + 1);
        memcpy(text, seed, size + 1);
        for (unsigned int k = dice(6); k-- > 0;)
            text[dice(size)] = dice(3) ? "{}[]\",:\\u0fF9\r\n \0"[dice(18)] : (char)dice(256);
        size -= dice(4) ? 0 : dice(size);
        char *raw = (char *)malloc(size + 1);
        live_http_response r;
        feed(dice(2) ? "GET" : "HEAD", text, size, 1 + dice(size + 1), raw, &r);
        assert(r.header + r.body <= r.received && r.received <= size);
        char out[24];
        if (r.header != 0)
            http_response_body(raw, &r, out, 1 + dice(sizeof(out)));
        char *body = (char *)malloc(size + 1);
        memcpy(body, text, size);
        body[size] = 0;
        const char *found = json_find_key(body, dice(2) ? "list" : "a");
        if (found != 0) {
            assert(found >= body && found <= body + strlen(body));
            wire_u32 v;
            json_read_uint(found, &v);
            json_read_string(found, out, dice(sizeof(out)));
            json_string_fits(found, 9);
        }
        unsigned int steps = 0;
        for (const char *p = body; *p; steps++) {
            assert(steps <= size + 1);
            p = json_skip_value(p);
            if (*p)
                p++;
        }
        free(body);
        free(raw);
        free(text);
    }
}

int main(void)
{
    json();
    http();
    fuzz(300000);
    puts("live_wire: ok");
    return 0;
}
