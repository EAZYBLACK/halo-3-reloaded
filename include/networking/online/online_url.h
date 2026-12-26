#ifndef NETWORKING_ONLINE_ONLINE_URL_H
#define NETWORKING_ONLINE_ONLINE_URL_H

// The web addresses the game fetches and posts to. The cache key and the title folder are made in
// tu/networkinglibxbox/online_url.cpp.

#include "cseries/language.h"
#include "memory/static_arrays.h"
#include "networking/logic/storage/network_http_buffer_downloader.h"
#include "networking/online/online_url_name_globals.h"
#include "networking/online/online_url_version.h"
#include "networking/logic/storage/network_http_request_queue.h"
#include "networking/online/online_lsp_service_type.h"
// match: 0x9fc50: URL qualification separates WPL inline decisions from other string capacities.
typedef c_static_string<256> c_online_url_path;
template<> bool c_online_url_path::substring(long start_index, long substring_length, c_static_string<256> *output_string) const;

extern "C" char k_online_url_base_path_format[];
extern "C" char k_online_default_hopper_name[];

extern "C" void online_url_make_cache_key(const c_url_string *url, s_network_storage_cache_key *out_cache_key);
// "/storage/title/<hopper directory>/"
extern "C" void create_title_url_base(c_url_string *url);

// True once after the hopper directory changes; each caller keeps the key it last saw.
static __forceinline bool online_url_has_changed(long *key)
{
    bool changed = false;
    if (*key != g_online_url_hopper_directory_key)
    {
        changed = true;
        *key = g_online_url_hopper_directory_key;
    }
    return changed;
}

static __forceinline void online_url_make_network_manifest(c_url_string *url)
{
    create_title_url_base(url);
    url->get_url_string()->append_print("manifest_%03u.bin", 1);
    url->set_cachable(c_url_string::_cachable_type_no);
    url->set_request_type(_network_http_request_queue_type_required);
}

static __forceinline void online_url_make_network_map_signatures(c_url_string *url)
{
    create_title_url_base(url);
    url->get_url_string()->append_print("rsa_manifest.bin");
    url->set_request_type(_network_http_request_queue_type_required);
}

static __forceinline void online_url_make_network_configuration(c_url_string *url)
{
    create_title_url_base(url);
    url->get_url_string()->append_print("network_configuration_%03u.bin", 135);
    url->set_request_type(_network_http_request_queue_type_required);
    url->set_cachable(c_url_string::_cachable_type_on_success);
}

// TU2 (12070): the blue disc has its own message: "blue_motd.bin", "blue_motd_image.jpg".
static __forceinline void online_url_make_message_of_the_day(c_url_string *url)
{
    create_title_url_base(url);
    const char *prefix = get_blue_disk_prefix();
    e_language language = get_current_language();
    url->get_url_string()->append_print("%s/%smotd.bin", get_language_suffix(language, false), prefix);
    url->set_cachable(c_url_string::_cachable_type_on_success_and_failure);
    url->set_request_type(_network_http_request_queue_type_optional);
}

static __forceinline void online_url_make_message_of_the_day_image(c_url_string *url)
{
    create_title_url_base(url);
    const char *prefix = get_blue_disk_prefix();
    e_language language = get_current_language();
    url->get_url_string()->append_print("%s/%smotd_image.jpg", get_language_suffix(language, false), prefix);
    url->set_cachable(c_url_string::_cachable_type_on_success_and_failure);
    url->set_request_type(_network_http_request_queue_type_optional);
}

static __forceinline void online_url_make_matchmaking_hopper(c_url_string *url)
{
    create_title_url_base(url);
    url->get_url_string()->append_print("matchmaking_hopper_%03u.bin", 11);
    url->set_request_type(_network_http_request_queue_type_required);
    url->set_cachable(c_url_string::_cachable_type_on_success);
}

static __forceinline void online_url_make_matchmaking_descriptions(c_url_string *url)
{
    create_title_url_base(url);
    e_language language = get_current_language();
    url->get_url_string()->append_print("%s/matchmaking_hopper_descriptions_%03u.bin", get_language_suffix(language, false), 3);
    url->set_request_type(_network_http_request_queue_type_required);
    url->set_cachable(c_url_string::_cachable_type_on_success_and_failure);
}

static __forceinline void online_url_make_matchmaking_tips(c_url_string *url)
{
    create_title_url_base(url);
    e_language language = get_current_language();
    url->get_url_string()->append_print("%s/matchmaking_tips.bin", get_language_suffix(language, false));
    url->set_cachable(c_url_string::_cachable_type_on_success_and_failure);
    url->set_request_type(_network_http_request_queue_type_optional);
}

static __forceinline void online_url_make_matchmaking_statistics(c_url_string *url)
{
    create_title_url_base(url);
    url->get_url_string()->append_print("dynamic_hopper_statistics.bin");
    url->set_cachable(c_url_string::_cachable_type_on_success_and_failure);
    url->set_request_type(_network_http_request_queue_type_optional);
}

static __forceinline void online_url_make_matchmaking_nightmap(c_url_string *url)
{
    create_title_url_base(url);
    url->get_url_string()->append_print("dynamic_matchmaking_nightmap.jpg");
    url->set_cachable(c_url_string::_cachable_type_on_success_and_failure);
    url->set_request_type(_network_http_request_queue_type_optional);
}

static __forceinline void online_url_make_matchmaking_histogram(c_url_string *url, unsigned short hopper_id, long user_hopper_skill)
{
    create_title_url_base(url);
    e_language language = get_current_language();
    url->get_url_string()->append_print("%05u/%s/dynamic_matchmaking_histogram_%02d.jpg", hopper_id,
        get_language_suffix(language, false), user_hopper_skill);
    url->set_cachable(c_url_string::_cachable_type_on_success_and_failure);
    url->set_request_type(_network_http_request_queue_type_optional);
}

// Defined in tu/blamlibxbox/multiplayer_game_hopper.cpp.
extern "C" void online_url_make_matchmaking_gameset(c_url_string *url, unsigned short hopper_id);

static __forceinline void online_url_make_matchmaking_game_variant(c_url_string *url, unsigned short hopper_id, const char *game_variant_name)
{
    create_title_url_base(url);
    url->get_url_string()->append_print("%05u/%s_%03u.bin", hopper_id, game_variant_name, 10);
    url->set_request_type(_network_http_request_queue_type_required);
    url->set_cachable(c_url_string::_cachable_type_on_success);
}

static __forceinline void online_url_make_matchmaking_map_variant(c_url_string *url, unsigned short hopper_id, const char *map_variant_name)
{
    create_title_url_base(url);
    url->get_url_string()->append_print("%05u/map_variants/%s_%03u.bin", hopper_id, map_variant_name, 12);
    url->set_cachable(c_url_string::_cachable_type_on_success);
    url->set_request_type(_network_http_request_queue_type_required);
}

static __forceinline void online_url_make_matchmaking_banhammer_message(c_url_string *url)
{
    create_title_url_base(url);
    e_language language = get_current_language();
    url->get_url_string()->append_print("%s/matchmaking_banhammer_messages.bin", get_language_suffix(language, false));
    url->set_cachable(c_url_string::_cachable_type_on_success);
    url->set_request_type(_network_http_request_queue_type_required);
}

// The folder of a console or a player: named by the last two bytes of the id, then the whole id.
static __forceinline void create_identifier_url_base(c_url_string *url, const char *format, unsigned __int64 identifier)
{
    union
    {
        unsigned __int64 value;
        unsigned char bytes[8];
    } parts;
    parts.value = identifier;
    unsigned char low = parts.bytes[7];
    url->get_url_string()->print(format, low >> 4, low & 15, parts.bytes[6], identifier);
}

static __forceinline void online_url_make_matchmaking_machine(c_url_string *url, unsigned __int64 machine_xuid)
{
    create_identifier_url_base(url, "/storage/machine/%1X/%1X/%02X/%016I64X/", machine_xuid);
    url->get_url_string()->append("machine.bin");
    url->set_request_type(_network_http_request_queue_type_required);
}

// Defined in tu/networkinglibxbox/network_banhammer.cpp.
extern "C" void online_url_make_matchmaking_user(c_url_string *url, unsigned __int64 xuid);

static __forceinline void online_url_make_matchmaking_user_recent_players(c_url_string *url, unsigned __int64 xuid)
{
    create_identifier_url_base(url, "/storage/user/%1X/%1X/%02X/%016I64X/", xuid);
    url->get_url_string()->append_print("recent_players.bin");
    url->set_service_type(_online_lsp_service_type_user_files);
    url->set_request_type(_network_http_request_queue_type_required);
}

// TU2 (12070): the addresses under /gameapi/ also name the title.
static __forceinline void online_url_make_update_user_highest_skill(c_url_string *url, unsigned __int64 xuid, long highest_skill)
{
    url->get_url_string()->print("/gameapi/UserUpdatePlayerStats.ashx?title=%s&userId=%016I64X&highestSkill=%d",
        online_url_get_title_string(), xuid, highest_skill);
    url->set_cachable(c_url_string::_cachable_type_no);
    url->set_service_type(_online_lsp_service_type_mass_storage);
    url->set_request_type(_network_http_request_queue_type_optional);
}

static __forceinline void online_url_make_update_machine_network_stats(c_url_string *url)
{
    url->get_url_string()->print("/gameapi/MachineUpdateNetworkStats.ashx");
    url->set_cachable(c_url_string::_cachable_type_no);
    url->set_service_type(_online_lsp_service_type_mass_storage);
    url->set_request_type(_network_http_request_queue_type_optional);
}

static __forceinline void online_url_make_upload_saved_screenshot(c_url_string *url)
{
    url->get_url_string()->print("/gameapi/FilesUploadBlind.ashx");
    url->set_service_type(_online_lsp_service_type_mass_storage);
    url->set_cachable(c_url_string::_cachable_type_no);
    url->set_request_type(_network_http_request_queue_type_optional);
}

static __forceinline void online_url_make_bnet_subscription_get_details(c_url_string *url, unsigned __int64 xuid)
{
    e_language language = get_current_language();
    url->get_url_string()->print("/gameapi/UserGetBnetSubscription.ashx?title=%s&userId=%016I64X&locale=%s",
        online_url_get_title_string(), xuid, get_language_suffix(language, false));
    url->set_cachable(c_url_string::_cachable_type_no);
    url->set_request_type(_network_http_request_queue_type_optional);
    url->set_service_type(_online_lsp_service_type_mass_storage);
}

static __forceinline void online_url_make_bnet_consume_begin(c_url_string *url, unsigned __int64 xuid, unsigned long consumable_id)
{
    url->get_url_string()->print("/gameapi/UserBeginConsume.ashx?title=%s&userId=%016I64X&consumableId=%08X",
        online_url_get_title_string(), xuid, consumable_id);
    url->set_cachable(c_url_string::_cachable_type_no);
    url->set_service_type(_online_lsp_service_type_mass_storage);
    url->set_request_type(_network_http_request_queue_type_optional);
}

static __forceinline void online_url_make_bnet_consume_complete(c_url_string *url, unsigned __int64 xuid, unsigned long consumable_id)
{
    url->get_url_string()->print("/gameapi/UserCompleteConsume.ashx?title=%s&userId=%016I64X&consumableId=%08X",
        online_url_get_title_string(), xuid, consumable_id);
    url->set_cachable(c_url_string::_cachable_type_no);
    url->set_service_type(_online_lsp_service_type_mass_storage);
    url->set_request_type(_network_http_request_queue_type_optional);
}

#endif // NETWORKING_ONLINE_ONLINE_URL_H
