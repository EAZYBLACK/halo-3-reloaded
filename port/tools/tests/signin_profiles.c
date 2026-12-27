// Exercise the real profile catalog against in-memory saves, without opening the game or touching user data.
#include <assert.h>
#include <string.h>
#include "../../sdk/runtime/port_abi.h"
#include "../../sdk/xam/profiles.c"

static char catalog[PROFILE_CATALOG_BYTES];
static unsigned catalog_size;
static int legacy;
static char saved_directory[26];

int PORT_MS_ABI port_storage_data_file(const char *name, char path[PORT_STORAGE_PATH])
{
    assert(strlen(name) == 25 && !strncmp(name, "profiles/", 9));
    memcpy(path, name, sizeof(saved_directory));
    return 1;
}

int port_host_entry_kind(const char *path)
{
    return !strcmp(path, saved_directory) ? PORT_HOST_DIRECTORY : PORT_HOST_MISSING;
}

int port_live_saved_profile_matches(const char *profile, const char *name)
{
    return legacy && same_gamertag(profile, "Player 2") && same_gamertag(name, "Skorge");
}

void port_live_profile_spelling(char name[16])
{
    if (same_gamertag(name, "FormerCase"))
        memcpy(name, "formercase", sizeof("formercase"));
}
void port_live_sign_out(unsigned long user) { (void)user; }
PORT_MS_ABI int port_config_coop_4p(void) { return 0; }
void PORT_MS_ABI port_write_error(const char *line) { (void)line; }

unsigned int PORT_MS_ABI port_storage_data_read(const char *path, void *data, unsigned cap, unsigned *size)
{
    assert(!strcmp(path, PROFILE_CATALOG_FILE) && cap >= catalog_size);
    if (!catalog_size) return PROFILE_ERROR_FILE_NOT_FOUND;
    memcpy(data, catalog, catalog_size);
    *size = catalog_size;
    return 0;
}
unsigned int PORT_MS_ABI port_storage_data_write(const char *path, const void *data, unsigned size)
{
    assert(!strcmp(path, PROFILE_CATALOG_FILE) && size <= sizeof(catalog));
    memcpy(catalog, data, size);
    catalog_size = size;
    return 0;
}
unsigned int PORT_MS_ABI port_storage_data_set_aside(const char *path) { (void)path; assert(0); return 1; }

int main(void)
{
    unsigned long index, bits;
    unsigned long long original, player;
    legacy = 1;
    assert(port_profile_find("Player 2") == 1 && port_profile_get(1, 0, &original));
    assert(!port_profile_create("Another", &index) && index == 4);
    assert(!port_profile_sign_in(0, index, &bits));
    assert(port_profile_sign_in(1, index, &bits) == PROFILE_ERROR_ALREADY_ASSIGNED);
    assert(port_profile_create_error("ANOTHER") == PROFILE_ERROR_ALREADY_EXISTS);

    // Simulate a pre-upgrade catalog. The second controller now asks for the same player in lower case.
    catalog_size = sizeof(PROFILE_CATALOG_HEADER) - 1;
    profile_record saved = { .gamertag = "Skorge", .xuid = gamertag_xuid("Skorge") };
    catalog_size += put_line(catalog + catalog_size, &saved);
    legacy = 0;
    memset(&g_profiles, 0, sizeof(g_profiles));
    assert(port_profile_count() == 4 && port_profile_find("SKORGE") == 1);
    assert(port_profile_get(1, 0, &player) && player == saved.xuid && player != original);
    assert(port_profile_find("Player 3") == 2);
    assert(!port_profile_sign_in(1, 1, &bits) && port_profile_user_xuid(1) == player);
    assert(port_profile_sign_in(2, 1, &bits) == PROFILE_ERROR_ALREADY_ASSIGNED);

    // The older launcher could have active progress under a spelling that differs from the catalog.
    memcpy(saved_directory, "profiles/", sizeof("profiles/"));
    put_hex(saved_directory + 9, gamertag_xuid("skorge"));
    memset(&g_profiles, 0, sizeof(g_profiles));
    assert(port_profile_get(1, 0, &player) && player == gamertag_xuid("skorge"));
    assert(!port_profile_gamertag_valid("007  Guy") && port_profile_stored_name_valid("007  Guy"));
    assert(!port_profile_stored_name_valid("7/Guest") && !port_profile_stored_name_valid(" Name"));
    assert(!port_profile_create("007  Guy", &index));
    memset(&g_profiles, 0, sizeof(g_profiles));
    assert(port_profile_find("007  Guy") == (long)index);
    assert(!port_profile_create("FormerCase", &index));
    memset(&g_profiles, 0, sizeof(g_profiles));
    assert(port_profile_get(index, 0, &player) && player == gamertag_xuid("formercase"));
    assert(!strcmp(g_profiles.file[g_profiles.file_count - 1].gamertag, "FormerCase"));
    return 0;
}
