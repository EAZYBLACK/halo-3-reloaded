// One account on several devices. Use the same approval protocol as Halo Reloaded. Never put a sign-in,
// code, approval number or the contents of a reply in the Guide's logs, signin.json or diagnostics.
#if defined(_WIN32)
#define LIVE_LINK_PLATFORM "windows"
#elif defined(__APPLE__)
#define LIVE_LINK_PLATFORM "mac"
#else
#define LIVE_LINK_PLATFORM "linux"
#endif

static int link_digits(const char *value, int number)
{
    if (str_len(value) != 6)
        return 0;
    for (unsigned i = 0; i < 6; i++) {
        char c = lower_ascii(value[i]);
        if (number ? (c < '0' || c > '9') : !((c >= '2' && c <= '9') ||
            (c >= 'a' && c <= 'z' && c != 'i' && c != 'o')))
            return 0;
    }
    return 1;
}

static const char *link_failure(int status)
{
    if (status < 0) return "Could not reach Halo 3 Online. Try again.";
    if (status == 401) return "Sign in again on the device that has the account.";
    if (status == 429) return "Too many attempts. Try again in an hour.";
    if (status == 426) return "Update Halo 3 before linking devices.";
    if (status == 404) return "Check the code or get a new one on the first device.";
    return "Could not link devices. Try again later.";
}

static int link_identity(const char *json, u64 *id, char name[16])
{
    char xuid[17];
    return account_json_string(json, "xuid", xuid, sizeof(xuid)) && str_len(xuid) == 16 &&
        parse_hex_u64(xuid, id) && *id && account_json_string(json, "name", name, 16) &&
        port_profile_gamertag_valid(name);
}

// A pending key survives a restart but is neither a normal account nor a candidate for account discovery.
// Keep it private like the final account file. Only the hash goes into the join request.
static int link_path(const char *path, char *out)
{
    sbuf s;
    sb_init(&s, out, LIVE_ACCOUNT_PATH_MAX);
    sb_str(&s, path);
    sb_str(&s, ".pending");
    return path[0] && s.len < s.cap - 1;
}

static int link_file_compatible(const char *path, u64 xuid)
{
    live_account old;
    int kind = port_host_entry_kind(path);
    return kind == PORT_HOST_MISSING || (kind == PORT_HOST_FILE && read_account(path, &old) && old.xuid == xuid);
}

static int link_compatible(const char *path, const live_account *account)
{
    char shared[LIVE_ACCOUNT_PATH_MAX];
    return link_file_compatible(path, account->xuid) &&
        (!shared_account_path(account->gamertag, shared, 0) || link_file_compatible(shared, account->xuid));
}

static const char link_conflict[] = "A different or unreadable sign-in is saved here. Check your profile.";

// The Guide supplies the XUID returned with the approval number. After a restart a normal sign-in can
// also finish a link for the requested online name or the exact account already tied to the profile.
static const char *finish_pending_link(const char *path, const char *name, u64 expected)
{
    char pending[LIVE_ACCOUNT_PATH_MAX];
    live_account account, old;
    if (!link_path(path, pending) || !read_account(pending, &account) || !account.xuid ||
        !valid_account_token(account.token) || (expected && account.xuid != expected) ||
        (!same_text_ci(account.gamertag, name) && (expected || !read_account(path, &old) || old.xuid != account.xuid)))
        return "Get a new code on the first device and try again.";
    char reply[2048], confirmed[16];
    int status = live_http_request_auth("GET", "/account/v1/devices", 0, account.token, reply, sizeof(reply));
    if (status == 401)
        return "Waiting for approval. If the code expired, go back and get a new one.";
    if (status != 200)
        return link_failure(status);
    u64 id;
    if (!link_identity(reply, &id, confirmed) || id != account.xuid || !same_text_ci(confirmed, account.gamertag) ||
        !link_compatible(path, &account))
        return link_conflict;
    if (save_account_file(path, &account) < 0)
        return "Could not save this sign-in. Check the data folder and retry.";
    live_host_remove_file(pending);
    return 0;
}

static const char *join_device(port_live_link *link, const char *path)
{
    if (!link_digits(link->code, 0))
        return "Enter the six characters from the first device.";
    u8 random[36], hash[32];
    live_account account = { 0 };
    const char *failed = "Could not make a secure sign-in on this device.";
    if (!port_host_random(random, sizeof(random)))
        return failed;
    sbuf b;
    sb_init(&b, account.token, sizeof(account.token));
    sb_base64(&b, random, sizeof(random));
    for (unsigned i = 0; i < b.len; i++) {
        if (account.token[i] == '+') account.token[i] = '-';
        if (account.token[i] == '/') account.token[i] = '_';
    }
    if (!live_host_sha256(account.token, b.len, hash))
        return failed;
    char body[192], reply[512];
    sb_init(&b, body, sizeof(body));
    sb_str(&b, "{\"platform\":\"" LIVE_LINK_PLATFORM "\",\"code\":");
    sb_json_str(&b, link->code);
    sb_str(&b, ",\"tokenHash\":\"");
    unsigned start = b.len;
    sb_hex_bytes(&b, hash, sizeof(hash));
    for (unsigned i = start; i < b.len; i++)
        body[i] = lower_ascii(body[i]);
    sb_str(&b, "\"}");
    int status = live_http_request_auth("POST", "/account/v1/link/join", body, 0, reply, sizeof(reply));
    if (status == 409)
        return "Code already used. Get a new one on the first device.";
    if (status != 200)
        return link_failure(status);
    if (!link_identity(reply, &account.xuid, account.gamertag) ||
        !account_json_string(reply, "number", link->number, sizeof(link->number)) || !link_digits(link->number, 1))
        return "Invalid link reply. Get a new code and try again.";
    if (!same_text_ci(link->name, account.gamertag)) {
        // A revoked sign-in may still identify the account after a rename, or under a different local name.
        live_account old;
        if (!read_account(path, &old) || old.xuid != account.xuid)
            return "That code is for another gamertag. Check the name and get a new code.";
    }
    if (!link_compatible(path, &account))
        return link_conflict;
    char pending[LIVE_ACCOUNT_PATH_MAX];
    if (!link_path(path, pending) || save_account_file(pending, &account) < 0)
        return "Could not save this sign-in. Check the data folder and get a new code.";
    link->xuid = account.xuid;
    __builtin_memcpy(link->name, account.gamertag, sizeof(link->name));
    return 0;
}

const char *port_live_link_device(int action, port_live_link *link)
{
    if (!port_live_enabled() || !g_live.use_tls)
        return "Device linking needs a secure Halo 3 Online connection.";
    live_account owner;
    live_host_lock();
    const int current = link->user < 4 && g_live.users[link->user].generation == link->generation;
    const int signed_in = current && snapshot_account_locked(link->user, &owner);
    live_host_unlock();
    if (!current)
        return "The player changed. Open the Guide again.";
    if (action == PORT_LINK_JOIN || action == PORT_LINK_FINISH) {
        char path[LIVE_ACCOUNT_PATH_MAX];
        profile_account_path(link->profile, path);
        if (!path[0] || !port_profile_gamertag_valid(link->profile) || !port_profile_gamertag_valid(link->name))
            return "Check the local profile and gamertag.";
        if (action == PORT_LINK_JOIN)
            return join_device(link, path);
        if (!link->xuid)
            return "Enter a code from the first device.";
        return finish_pending_link(path, link->name, link->xuid);
    }
    if (!signed_in || !owner.token[0])
        return "Sign in on the device that has the account first.";
    char reply[512];
    if (action == PORT_LINK_START) {
        int status = live_http_request_auth("POST", "/account/v1/link/start",
            "{\"platform\":\"" LIVE_LINK_PLATFORM "\"}", owner.token, reply, sizeof(reply));
        if (status == 404)
            return "This server does not support device linking yet.";
        if (status != 200)
            return link_failure(status);
        if (!account_json_string(reply, "code", link->code, sizeof(link->code)) || !link_digits(link->code, 0))
            return "Could not get a code. Try again.";
        link->xuid = owner.xuid;
        return 0;
    }
    if (action != PORT_LINK_APPROVE || link->xuid != owner.xuid || !link_digits(link->number, 1))
        return "Enter the six digits shown on your new device.";
    char body[64];
    sbuf b;
    sb_init(&b, body, sizeof(body));
    sb_str(&b, "{\"approve\":true,\"number\":");
    sb_json_str(&b, link->number);
    sb_char(&b, '}');
    int status = live_http_request_auth("POST", "/account/v1/link/answer", body, owner.token, reply, sizeof(reply));
    if (status == 409)
        return "Device limit reached. Remove a linked device first.";
    if (status == 404)
        return "Check the number. If the code expired, go back and get a new one.";
    return status == 200 ? 0 : link_failure(status);
}

#undef LIVE_LINK_PLATFORM
