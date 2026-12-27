// Included in signin_account.py's small Live client. Two machines, one server, no network or player files.
#define TEST_KEY "-___-___-___-___-___-___-___-___-___-___-___-___"
#define TEST_HASH "08a114f31587950551af53b12ff231b97a78065a568266f4d1fc6d19499e2db9"
#define TEST_ID 0x0009000000000001ull
static int approved, wrong_id, write_error, join_error;
static char owner_file[17], owner_path[LIVE_ACCOUNT_PATH_MAX];
static int have_profile = 1, profile_user = -1;
static port_live_auth_result go(const char *, live_account *);
static void note_signin(unsigned, const char *, const char *, const port_live_auth_result *);
static int port_live_enabled(void) { return 1; }
static int port_profile_stored_name_valid(const char *s) { return *s && strlen(s) <= 15; }
static void profile_account_path(const char *p, char *out) { strcpy(out, same_text_ci(p,"Skorge") ? "profile" : "other"); }
static long port_profile_find(const char *p) { return have_profile && same_text_ci(p, "Skorge") ? 0 : -1; }
static unsigned long port_profile_count(void) { return have_profile; }
static int port_profile_get(unsigned long index, char *name, u64 *id) {
    assert(index == 0 && have_profile && !id); strcpy(name, "Skorge"); return 1;
}
static long port_profile_signed_in_on(unsigned long index) { assert(!index); return profile_user; }
static unsigned long port_profile_create_error(const char *name) { return port_profile_find(name) >= 0 ? 183 : 0; }
static unsigned long port_host_create_file_atomic(const char *path, const char *data, unsigned long size) {
    assert(!locked && strstr(path, "data/live_profile.") && size <= 15);
    if (owner_file[0]) return 183;
    strcpy(owner_path, path); memcpy(owner_file, data, size); owner_file[size] = 0;
    return 0;
}
static int live_host_read_file(const char *path, char *out, unsigned cap) {
    assert(!locked && !strcmp(path, owner_path) && cap > strlen(owner_file));
    strcpy(out, owner_file); return (int)strlen(out);
}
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
    if (!strcmp(path, "profile") && unreadable) return PORT_HOST_FILE;
    if (strstr(path, "data/live_profile.")) return !strcmp(path, owner_path) && owner_file[0] ? PORT_HOST_FILE : PORT_HOST_MISSING;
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
        if (!strcmp(token, "revoked")) return 401;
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
    // A profile already known on this server has exactly one local owner, including after a rename.
    port_live_auth_result auth = {0};
    live_account renamed = {TEST_ID, "New Name", "owner"};
    assert(!strcmp(owner_file, "Skorge"));
    saved = renamed;
    char spelling[16] = "sKoRgE";
    port_live_profile_spelling(spelling);
    assert(!strcmp(spelling, "Skorge"));
    assert(!confirm_profile_owner("New Name", &renamed, &auth) && strstr(auth.detail, "Skorge"));
    assert(confirm_profile_owner("Skorge", &renamed, &auth));
    g_live.users[2].signed_in = 1;
    g_live.users[2].xuid = TEST_ID;
    assert(profile_in_use_locked(0, TEST_ID) && !profile_in_use_locked(2, TEST_ID));
    g_live.users[2].signed_in = 0;
    owner_file[0] = 0;
    saved = renamed;
    char location[16];
    assert(profile_owner(&renamed, "New Name", location, 0) && !strcmp(location, "Skorge"));
    assert(!owner_file[0]); // checking a code cannot claim a profile
    // Older clients could save two copies of the same account. Keep the first one that authenticates
    // on upgrade, even if the other catalog entry happens to match the online gamertag.
    saved = second_copy = (live_account){TEST_ID, "Skorge", "owner"};
    assert(confirm_profile_owner("Older Save", &saved, &auth) && !strcmp(owner_file, "Older Save"));
    assert(!confirm_profile_owner("Skorge", &saved, &auth) && strstr(auth.detail, "Older Save"));
    second_copy = (live_account){0};
    owner_file[0] = 0;
    saved = (live_account){0};
    port_live_link owner = {0}, next = {.user = 1};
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
    strcpy(next.name, "Skorge");
    assert(!port_live_link_device(PORT_LINK_JOIN, &next) && !strcmp(next.name, "Skorge"));
    assert(port_live_link_device(PORT_LINK_FINISH, &next) && !strcmp(saved.token, "revoked"));
    pending = (live_account){0};
    saved = (live_account){0};
    profile_user = 0;
    assert(port_live_link_device(PORT_LINK_JOIN, &next) && !pending.token[0]);
    profile_user = -1;
    have_profile = 0;
    // A blank device gets the server's profile, never the name of whoever was playing before.
    next.name[0] = 0;
    strcpy(next.profile, "Local Player");
    assert(!port_live_link_device(PORT_LINK_JOIN, &next) && !strcmp(next.number, "004056"));
    assert(!strcmp(next.profile, "Skorge") && !strcmp(next.name, "Skorge") && !owner_file[0]);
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
    assert(!strcmp(owner_file, "Skorge") && !port_live_link_device(PORT_LINK_FINISH, &next));
    // A missing picker entry can be restored with a working sign-in, without approving an extra device.
    wrong_id = 1;
    assert(port_live_link_device(PORT_LINK_JOIN, &next) && !pending.token[0]);
    wrong_id = 0;
    assert(!port_live_link_device(PORT_LINK_JOIN, &next) && !next.number[0] && next.xuid == TEST_ID);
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
