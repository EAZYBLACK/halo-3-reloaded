#ifndef INCLUDE_NETWORKING_LOGIC_NETWORK_BANHAMMER_CONTROLLER_TYPES_H
#define INCLUDE_NETWORKING_LOGIC_NETWORK_BANHAMMER_CONTROLLER_TYPES_H

#include "input/input.h"
#include "networking/logic/network_banhammer.h"
#include "networking/logic/storage/network_http_blf_simple_downloader.h"
#include "networking/logic/network_banhammer_remote_data_types.h"
#include "networking/logic/network_quality_statistics_types.h"
#include "interface/files_machine_banhammer_messages_types.h"
#include "interface/files_user_banhammer_messages_types.h"
#include "interface/files_user_recent_players_types.h"

enum e_network_banhammer_cheat_flags
{
    _network_banhammer_cheat_modified_content_bit = 0
};

struct s_network_banhammer_controller_downloaders    // 0x2fa4
{
    c_http_stored_buffer_downloader<2769> user_downloader;
    c_http_blf_simple_downloader<s_files_user_recent_players> recent_players_downloader;

    s_network_banhammer_controller_downloaders();
    __forceinline ~s_network_banhammer_controller_downloaders() {}
};

struct s_network_banhammer_repeated_play_list
{
    long entry_count;
    s_files_user_recent_players_entry list[384];
};

// bits of s_network_banhammer_controller_data::flags
enum e_network_banhammer_controller_flags
{
    _network_banhammer_controller_valid_bit = 0,
    _network_banhammer_controller_experience_growth_banned_bit,
    _network_banhammer_controller_user_file_ready_bit,
    _network_banhammer_controller_user_file_refreshing_bit,
    _network_banhammer_controller_repeated_play_ready_bit,
    _network_banhammer_controller_bans_have_been_presented_bit
};

struct s_network_banhammer_controller_data {   // 0xfd8
    unsigned char flags;
    unsigned __int64 xuid;
    wchar_t name[16];
    unsigned long ban_flags;
    unsigned long ban_message_flags;
    unsigned long cheat_flags;
    unsigned long reported_cheat_flags;
    long repeated_play_coefficient;
    s_network_banhammer_repeated_play_list repeated_play_list;

    unsigned long user_file_download_time;
    unsigned long user_file_refresh_time;
    gamepad_state last_changed_button_input;
    unsigned long button_input_changed_time;
    gamepad_state last_changed_stick_input;
    unsigned long stick_input_changed_time;
    long highest_skill;
    long session_count;

    __forceinline s_network_banhammer_controller_data() : flags(0) {}
};
typedef char banhammer_controller_highest_skill_offset[(offsetof(s_network_banhammer_controller_data, highest_skill) == 0xfd0) ? 1 : -1];

struct s_network_banhammer_map_signatures {    // 0x5178
    bool map_file_manifest_valid;
    bool map_file_manifest_failed;
    long map_file_manifest_attempt_index;
    long map_file_manifest_entry_count;
    unsigned char map_file_manifest_entries[128][256];
};
struct s_network_banhammer_globals_base
{
    __forceinline s_network_banhammer_globals_base(s_network_banhammer_globals *self)
    {
        // match: 0x3e8450: folds this to the global address so members use absolute addressing instead of r3-relative
        __assume(self == &g_network_banhammer_globals);
    }
};
// bits of s_network_banhammer_globals::flags
enum e_network_banhammer_flags
{
    _network_banhammer_had_load_error_bit = 0,
    _network_banhammer_had_repeated_play_load_error_bit,
    _network_banhammer_machine_file_ready_bit,
    _network_banhammer_machine_file_refreshing_bit,
    _network_banhammer_machine_file_upload_bit
};

struct s_network_banhammer_globals : s_network_banhammer_globals_base {
    unsigned char flags;
    unsigned long machine_cheat_flags;
    unsigned long machine_ban_flags;
    unsigned long machine_ban_message_flags;
    s_network_banhammer_controller_data controller_data[4];
    s_network_banhammer_remote_cheater_data remote_cheater_cache[64];
    long machine_file_download_time;
    long machine_file_refresh_time;
    s_network_banhammer_map_signatures current_map_file_manifest;
    c_http_blf_simple_downloader<s_map_file_manifest> map_file_manifest_downloader;
    c_http_stored_buffer_downloader<2161> machine_downloader;
    c_http_blf_simple_downloader<s_files_user_banhammer_messages> message_downloader;
    s_network_banhammer_controller_downloaders controller_downloaders[4];
    c_http_stored_buffer_downloader<1024> machine_uploader;
    s_network_quality_statistics network_statistics_upload_buffer;

    s_network_banhammer_globals();
    __forceinline ~s_network_banhammer_globals() {}
};

#endif
