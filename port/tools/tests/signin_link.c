// Included in signin_account.py's small Live client. Two machines, one server, no network or player files.
#define TEST_KEY "-___-___-___-___-___-___-___-___-___-___-___-___"
#define TEST_HASH "08a114f31587950551af53b12ff231b97a78065a568266f4d1fc6d19499e2db9"
#define TEST_ID 0x0009000000000001ull
static int approved, wrong_id, write_error, join_error;
static port_live_auth_result go(const char *, live_account *);
static void note_signin(unsigned, const char *, const char *, const port_live_auth_result *);
static int port_live_enabled(void) { return 1; }
static int port_profile_gamertag_valid(const char *s) { return *s && strlen(s) <= 15; }
static void profile_account_path(const char *p, char *out) { assert(!strcmp(p, "Skorge")); strcpy(out, "profile"); }
static int shared_account_path(const char *n, char *out, int create) {
    assert(*n && !create); strcpy(out, "shared"); return 1;
}
static int snapshot_account_locked(unsigned u, live_account *a) {
    assert(locked);
    if (u) return 0;
    *a = (live_account){TEST_ID, "Skorge", "owner"}; return 1;
}
enum { PORT_HOST_MISSING, PORT_HOST_FILE };
static int port_host_entry_kind(const char *path) {
    return (!strcmp(path, "shared") ? shared.token[0] : saved.token[0]) ? PORT_HOST_FILE : PORT_HOST_MISSING;
}
static int save_account_file(const char *path, const live_account *a) {
    assert(!locked && !strcmp(a->token, TEST_KEY));
    if (write_error) return -1;
    if (!strcmp(path, "profile.pending")) pending = *a;
    else { assert(!strcmp(path, "profile") && approved); saved = *a; }
    return 0;
}
static void live_host_remove_file(const char *path) {
    assert(!strcmp(path, "profile.pending") && saved.xuid == TEST_ID);
    pending = (live_account){0};
}
static int port_host_random(u8 *out, unsigned n) {
    assert(n == 36);
    for (unsigned i = 0; i < n; i++) out[i] = i % 3 ? 255 : 251;
    return 1;
}
static int live_host_sha256(const void *p, unsigned n, u8 hash[32]) {
    assert(n == 48 && !memcmp(p, TEST_KEY, n));
    return parse_hex_bytes(TEST_HASH, hash, 32);
}
static int link_request(const char *m, const char *path, const char *body, const char *token, char *out, unsigned cap) {
    assert(!body || (!strstr(body, "owner") && !strstr(body, TEST_KEY)));
    if (!strcmp(path, "/account/v1/devices")) {
        assert(!strcmp(m, "GET") && !body && !strcmp(token, TEST_KEY));
        if (!approved) return 401;
        snprintf(out, cap, "{\"name\":\"Skorge\",\"xuid\":\"000900000000000%d\",\"machines\":[]}", wrong_id ? 2 : 1);
        return 200;
    }
    assert(!strcmp(m, "POST"));
    if (!strcmp(path, "/account/v1/link/join")) {
        assert(!token && strstr(body, "\"code\":\"D5TAB6\"") && strstr(body, "\"tokenHash\":\"" TEST_HASH "\""));
        if (join_error) return join_error;
        snprintf(out, cap, "{\"number\":\"004056\",\"name\":\"Skorge\",\"xuid\":\"0009000000000001\"}");
    } else if (!strcmp(path, "/account/v1/link/start")) {
        assert(!strcmp(token, "owner") && strstr(body, "\"platform\":"));
        snprintf(out, cap, "{\"code\":\"D5TAB6\",\"seconds\":300}");
    } else {
        assert(!strcmp(path, "/account/v1/link/answer") && !strcmp(token, "owner") && strstr(body, "\"approve\":true"));
        if (!strstr(body, "\"number\":\"004056\"")) return 404;
        approved = 1;
        snprintf(out, cap, "{}");
    }
    return 200;
}

#include "live_link.inl"

static void test_device_link(void) {
    saved = shared = elsewhere = (live_account){0};
    port_live_link owner = {0}, next = {.user = 1, .profile = "Skorge", .name = "Skorge"};
    assert(port_live_link_device(PORT_LINK_START, &owner)); // no plaintext links
    g_live.use_tls = 1;
    assert(port_live_link_device(PORT_LINK_START, &next)); // no owner sign-in
    assert(!port_live_link_device(PORT_LINK_START, &owner));
    strcpy(next.code, owner.code);
    for (int i = 0; i < 3; i++) {
        join_error = (int[]){404, 409, 429}[i];
        assert(port_live_link_device(PORT_LINK_JOIN, &next) && !pending.token[0]);
    }
    join_error = 0;
    strcpy(next.name, "Someone Else");
    assert(port_live_link_device(PORT_LINK_JOIN, &next) && !pending.token[0]);
    strcpy(next.name, "Skorge");
    saved = (live_account){TEST_ID + 1, "Skorge", "different"};
    assert(port_live_link_device(PORT_LINK_JOIN, &next) && !pending.token[0]);
    // The profile's saved sign-in can have another online name. A matching XUID survives a rename.
    saved = (live_account){TEST_ID, "Previous", "revoked"};
    strcpy(next.name, "Previous");
    assert(!port_live_link_device(PORT_LINK_JOIN, &next) && !strcmp(next.name, "Skorge"));
    assert(port_live_link_device(PORT_LINK_FINISH, &next) && !strcmp(saved.token, "revoked"));
    pending = (live_account){0};
    saved = (live_account){0};
    assert(!port_live_link_device(PORT_LINK_JOIN, &next) && !strcmp(next.number, "004056"));
    assert(port_live_link_device(PORT_LINK_FINISH, &next) && !saved.token[0]);
    strcpy(owner.number, "555555");
    assert(port_live_link_device(PORT_LINK_APPROVE, &owner) && !approved);
    strcpy(owner.number, next.number);
    g_live.users[0].generation++;
    assert(port_live_link_device(PORT_LINK_APPROVE, &owner) && !approved);
    g_live.users[0].generation--;
    assert(!port_live_link_device(PORT_LINK_APPROVE, &owner) && approved);
    wrong_id = 1;
    assert(port_live_link_device(PORT_LINK_FINISH, &next) && !saved.token[0]);
    wrong_id = 0;
    shared = (live_account){TEST_ID + 1, "Skorge", "other"};
    assert(port_live_link_device(PORT_LINK_FINISH, &next) && !saved.token[0]);
    shared = (live_account){0};
    write_error = 1;
    assert(port_live_link_device(PORT_LINK_FINISH, &next) && !saved.token[0] && pending.token[0]);
    write_error = 0;
    assert(!port_live_link_device(PORT_LINK_FINISH, &next) && !pending.token[0] && !strcmp(saved.token, TEST_KEY));

    // A restart between approval and Finish sign-in uses the approved key, never anonymous registration.
    pending = saved;
    saved = (live_account){0};
    service_status = 200;
    live_account account;
    assert(go("Skorge", &account).status == PORT_LIVE_AUTH_OK && !pending.token[0]);
    assert(account.xuid == TEST_ID && !strcmp(sent_token, TEST_KEY));
    note_signin(0, "Skorge", account.gamertag, &(port_live_auth_result){.status = PORT_LIVE_AUTH_OK});
    assert(!strstr(last_log, TEST_KEY) && !strstr(last_json, TEST_KEY) && !strstr(last_json, "004056"));
}
