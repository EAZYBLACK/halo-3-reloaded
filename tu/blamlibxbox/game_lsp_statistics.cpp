// @address 0x3e80c ??_7c_overlapped_task@@6B@
// blamlibxbox/game_lsp_statistics.obj: from the records 0x24a6b0 0x24a860 0x24ab60 0x24ae80 0x24aef8 0x24b0b8 0x24b220 0x24b308 0x24b3e8 0x24b560 0x24b5d8 0x24b748 0x24b8b0
// @flags /TP /O2 /Oc
#include "game/game_lsp.h"
#include "game/game_lsp_statistics_externs.h"
#include "game/game_globals_storage.h"
#include "math/real_math_types.h"
#include "networking/logic/logic_matchmaking_seeker.h"
#include "cseries/cseries.h"
#include "game/player_types.h"
#include "game/game_results_storage_types.h"
// @address 0x25c330 game_lsp_submit_campaign_result
// @address 0x25c820 store_game
// @address 0x25c658 game_lsp_submit_matchmaking_quality
// @address 0x21efb0 ?overlapped_task_block_until_finished@@YAXPAVc_overlapped_task@@@Z
// @address 0x3bdc60 ?network_webstats_submit_buffer@@YA_NW4e_online_lsp_service_type@@PBXJPBDJ@Z
// @address 0x45dca8 ?rasterizer_get_is_widescreen@@YAPAUXVIDEO_MODE@@XZ
// @address 0x25c740 ??0s_blffile_webstats_matchmaking_quality@@QAA@XZ
// @address 0x3c3798 ??0s_blf_chunk_author@@QAA@XZ
// @address 0x25ca10 store_local_players
#include <string.h>
#include <stdlib.h>
#include "cseries/async_xoverlapped.h"
#include "cseries/async_xoverlapped_types.h"
#include "rasterizer/rasterizer_main.h"
#include "game/game_variant.h"
#include "interface/controller_types.h"
#include "cseries/pointer_utilities.h"
#include "interface/player_profile_types.h"
// @address 0x119cb88 g_controller_globals
#include "networking/session/network_session_interface_types.h"
// @address 0xf84c08 g_network_session_interface_local_users
#include "rasterizer/rasterizer_video_mode_types.h"
#include "networking/logic/storage/network_http_request_queue.h"
#include "networking/tools/blf_header_types.h"
#include "networking/tools/blf_chunk_author_types.h"
#include "networking/tools/network_webstats.h"
#include "networking/online/online_lsp_service_type.h"
// @address 0x25bc98 ?game_lsp_submit_multiplayer_result@@YA_NPBUs_game_results@@@Z
#include "game/campaign_metagame_globals.h"
#include "game/campaign_metagame_player_types.h"
#include "game/player_configuration.h"

#include "saved_games/saved_film_recording_types.h"
#include "networking/logic/life_cycle/life_cycle_matchmaking_quality.h"
#include <new>
#include "networking/tools/blf_end_of_file_types.h"
#include "rasterizer/rasterizer.h"
#include "game/game_results_network_statistics.h"
#include "saved_games/saved_game_variant_file_types.h"

struct s_blf_chunk_matchmaking_quality_data
{
    // The twelve-byte BLF header overlaps the quality record: its version
    // words land in the quality object's unused first four bytes, and the
    // quality payload (+8) begins four bytes after the header.
    union
    {
        s_blf_header header;
        struct
        {
            long chunk_type;
            long chunk_size;
            c_matchmaking_quality quality;
        };
    };
    unsigned char source_trailer[4];

    __forceinline s_blf_chunk_matchmaking_quality_data()
    {
        header.setup('mqdt', sizeof(*this), 1, 5);
    }
};
typedef char webstats_quality_payload_offset[(offsetof(s_blf_chunk_matchmaking_quality_data, quality)
    + offsetof(c_matchmaking_quality, m_aborted) == 0x10) ? 1 : -1];
typedef char webstats_quality_searches_offset[
    (sizeof(void *) != 4 || ((offsetof(s_blf_chunk_matchmaking_quality_data, quality)
    + offsetof(c_matchmaking_quality, m_session_searches) == 0x64d0))) ? 1 : -1];
typedef char webstats_quality_chunk_size[(sizeof(void *) != 4 || ((sizeof(s_blf_chunk_matchmaking_quality_data) == 0x9880))) ? 1 : -1];

#pragma pack(push, 1)
struct s_blffile_webstats_matchmaking_quality
{
    s_blffile_webstats_matchmaking_quality();

    s_blf_chunk_start_of_file start_of_file;
    s_blf_chunk_author author;
    s_blf_chunk_matchmaking_quality_data matchmaking_quality;
    s_blf_chunk_end_of_file end_of_file;
};

class c_overlapped_task;

struct display_statistics {
    s_blf_header header;
    long display_mode;
    long screen_width;
    long screen_height;
};
// 'clif': the display statistics of the submitting machine.
struct s_blf_chunk_local_info : display_statistics
{
    __forceinline s_blf_chunk_local_info()
    {
        header.setup('clif', sizeof(*this), 1, 1);
        display_mode = 0;
        screen_width = 0;
        screen_height = 0;
    }
};

#pragma pack(push, 8)
struct s_game_lsp_controller_statistics {
    unsigned char combined;
    unsigned char flag_bit2;
    unsigned char flag_bit1;
    unsigned char machine;
    unsigned char live;
    unsigned char silver_gold;
    unsigned char guest;
    // The player identifier must stay four-byte aligned after the flag bytes.
    __declspec(align(4)) s_player_identifier identifier;
    c_player_profile_interface profile;
};
typedef char lsp_controller_identifier_offset[(offsetof(s_game_lsp_controller_statistics, identifier) == 8) ? 1 : -1];
typedef char lsp_controller_statistics_offset[(offsetof(s_game_lsp_controller_statistics, profile) == 0x10) ? 1 : -1];
typedef char lsp_controller_statistics_size[(sizeof(void *) != 4 || ((sizeof(s_game_lsp_controller_statistics) == 0xa98))) ? 1 : -1];

// 'glcp': one statistics record, with a copy of the signed-in profile, per controller.
struct s_blf_chunk_game_local_players
{
    s_blf_header header;
    s_game_lsp_controller_statistics controllers[4];

    s_blf_chunk_game_local_players();
    ~s_blf_chunk_game_local_players();
};
#pragma pack(pop)
typedef char lsp_local_game_chunk_controllers_offset[(offsetof(s_blf_chunk_game_local_players, controllers) == 0x10) ? 1 : -1];
typedef char lsp_local_game_chunk_size[(sizeof(void *) != 4 || ((sizeof(s_blf_chunk_game_local_players) == 0x2a70))) ? 1 : -1];

#pragma pack(push, 8)
struct s_blf_chunk_game_options
{
    s_blf_header header;
    game_options game_options;

    __forceinline s_blf_chunk_game_options()
    {
        header.version_major = 1;
        header.version_minor = 1;
        header.chunk_type = 'gmop';
        header.chunk_size = sizeof(*this);
    }
};
#pragma pack(pop)
typedef char lsp_campaign_chunk_size[(sizeof(s_blf_chunk_game_options) == 0xf820) ? 1 : -1];
typedef char lsp_campaign_chunk_game_options_offset[(offsetof(s_blf_chunk_game_options, game_options) == 0x10) ? 1 : -1];

// BLF payloads are four-byte aligned; the containing chunk supplies alignment.
#pragma pack(push, 4)
// 'cmrp': the campaign metagame results, when the metagame was running.
struct s_blf_chunk_campaign_metagame_results
{
    s_blf_header header;
    unsigned char valid;
    s_campaign_metagame_runtime_globals results;

    __forceinline s_blf_chunk_campaign_metagame_results()
    {
        s_campaign_metagame_damage_event *event = &results.damage_stack[0];
        long events_remaining = 255;
        do {
            event->flags = 0;
            event++;
        } while (--events_remaining >= 0);
        header.version_major = 1;
        header.version_minor = 1;
        header.chunk_type = 'cmrp';
        header.chunk_size = sizeof(*this);
    }
};
// 'cmrs': the campaign metagame player scores.
struct s_blf_chunk_campaign_metagame_results_secondary
{
    s_blf_header header;
    unsigned char valid;
    s_campaign_metagame_runtime_globals_secondary results;

    __forceinline s_blf_chunk_campaign_metagame_results_secondary()
    {
        header.setup('cmrs', sizeof(*this), 1, 1);
    }
};
struct s_blffile_campaign_results
{
    s_blffile_campaign_results();

    s_blf_chunk_start_of_file start_of_file;
    s_blf_chunk_author author;
    s_blf_chunk_game_options game_options;
    s_blf_chunk_game_local_players local_game_lsp;
    s_blf_chunk_campaign_metagame_results metagame_globals;
    s_blf_chunk_campaign_metagame_results_secondary metagame_player_globals;
    s_blf_chunk_local_info local_info;
    s_blf_chunk_end_of_file end_of_file;
};
#pragma pack(pop)
typedef char campaign_metagame_globals_chunk_size[(sizeof(s_blf_chunk_campaign_metagame_results) == 0x2448) ? 1 : -1];
typedef char campaign_metagame_player_globals_chunk_size[(sizeof(s_blf_chunk_campaign_metagame_results_secondary) == 120) ? 1 : -1];
typedef char campaign_extended_results_offset_check[
    (sizeof(void *) != 4 || ((offsetof(s_blffile_campaign_results, metagame_globals.results) == 0x12320))) ? 1 : -1];
typedef char campaign_lsp_offset_check[(offsetof(s_blffile_campaign_results, local_game_lsp) == 0xf8a0) ? 1 : -1];
typedef char campaign_file_size_check[(sizeof(void *) != 4 || ((sizeof(s_blffile_campaign_results) == 0x147fc))) ? 1 : -1];

#pragma pack(push,1)
struct s_lsp_machine_statistics
{
    s_entry machine;
    s_game_results_network_peer_statistics peer;
};
struct s_blf_chunk_multiplayer_game_description
{
#pragma pack(push, 8)
    union
    {
        unsigned __int64 alignment;
#pragma pack(push, 1)
        struct
        {
            s_blf_header header;
            unsigned char team_game;
            unsigned __int64 unique_id;
            long map_id;
            char scenario_path[260];
            unsigned short map_name[32];
            unsigned __int64 game_variant_unique_id;
            unsigned __int64 map_variant_unique_id;
            unsigned char started;
            long start_time;
            unsigned char finished;
            long finish_time;
            unsigned char final_flags[3];
        };
#pragma pack(pop)
    };
#pragma pack(pop)
    // The wire payload is rounded to eight bytes without aligning its packed owner.

    __forceinline s_blf_chunk_multiplayer_game_description()
    {
        header.setup('mpgd', sizeof(*this), 2, 1);
    }
};
struct __declspec(align(4)) s_blf_chunk_multiplayer_matchmaking_options
{
    s_blf_header header;
    unsigned short hopper_identifier;
    unsigned short hopper_name[32];
    unsigned char hopper_ranked, hopper_team_based, xlast_index;
    long draw_probability, beta, tau, experience_base_increment, experience_penalty_decrement;
    // The wire chunk is rounded to a four-byte boundary.

    __forceinline s_blf_chunk_multiplayer_matchmaking_options()
    {
        header.setup('mpmo', sizeof(*this), 2, 1);
    }
};
#pragma pack(push, 2)
struct s_multiplayer_player
{
    unsigned char player_exists;
    unsigned char machine_index;
    unsigned char identifier[8];
    s_player_configuration_from_client client_configuration;
    s_player_configuration_from_host host_configuration;
    unsigned char standing;
    short final_score;
};
#pragma pack(pop)
typedef char lsp_multiplayer_player_size[(sizeof(s_multiplayer_player) == 0x11e) ? 1 : -1];
typedef char lsp_multiplayer_player_score_offset[(offsetof(s_multiplayer_player, final_score) == 0x11c) ? 1 : -1];
// BLF result arrays begin on an eight-byte boundary after the chunk header.
// The 64-bit view supplies that alignment without serialized padding members.
#pragma pack(push, 8)
template<class t_element, long k_count> union s_blf_result_array
{
    unsigned __int64 alignment;
    t_element elements[k_count];
};
#pragma pack(pop)
#pragma pack(push, 8)
struct s_blf_chunk_multiplayer_players
{
    // The serialized player array follows an eight-byte-aligned BLF header.
    union
    {
        s_blf_header header;
        unsigned __int64 header_alignment;
    };
    s_multiplayer_player players[16];

    __forceinline s_blf_chunk_multiplayer_players()
    {
        header.setup('mppl', sizeof(*this), 2, 1);
        memset(players, 0, sizeof(players));
    }
};
#pragma pack(pop)
typedef char lsp_multiplayer_players_offset[(offsetof(s_blf_chunk_multiplayer_players, players) == 0x10) ? 1 : -1];
typedef char lsp_multiplayer_players_chunk_size[(sizeof(s_blf_chunk_multiplayer_players) == 0x11f0) ? 1 : -1];

#pragma pack(push, 8)
struct s_blf_chunk_multiplayer_teams
{
    s_blf_header header;
    s_blf_result_array<s_game_results_team_data, 16> teams;

    __forceinline s_blf_chunk_multiplayer_teams()
    {
        header.setup('mptm', sizeof(*this), 1, 1);
        csmemset(teams.elements, 0, sizeof(teams));
    }
};
#pragma pack(pop)
struct s_blf_chunk_multiplayer_machines
{
    s_blf_header header;
    unsigned char in_squad_session, in_group_session;
    unsigned short reserved;
    s_lsp_machine_statistics machines[16];

    __forceinline s_blf_chunk_multiplayer_machines()
    {
        header.setup('mpma', sizeof(*this), 2, 1);
        memset(machines, 0, sizeof(machines));
    }
};
#pragma pack(push, 8)
struct s_blf_chunk_multiplayer_player_statistics
{
    s_blf_header header;
    s_blf_result_array<s_game_results_player_statistics, 16> statistics;

    __forceinline s_blf_chunk_multiplayer_player_statistics()
    {
        header.setup('mps1', sizeof(*this), 2, 1);
        csmemset(statistics.elements, 0, sizeof(statistics));
    }
};
#pragma pack(pop)
#pragma pack(push, 8)
struct s_blf_chunk_multiplayer_player_vs_player_statistics
{
    s_blf_header header;
    s_blf_result_array<s_integer_statistic, 16 * 16 * 2> statistics;

    __forceinline s_blf_chunk_multiplayer_player_vs_player_statistics()
    {
        header.setup('mps2', sizeof(*this), 2, 1);
        csmemset(statistics.elements, 0, sizeof(statistics));
    }
};
#pragma pack(pop)
#pragma pack(push, 8)
struct s_blf_chunk_multiplayer_team_statistics
{
    s_blf_header header;
    s_blf_result_array<s_game_results_team_statistics, 16> statistics;

    __forceinline s_blf_chunk_multiplayer_team_statistics()
    {
        header.setup('mps3', sizeof(*this), 2, 1);
        csmemset(statistics.elements, 0, sizeof(statistics));
    }
};
#pragma pack(pop)
struct s_blf_chunk_multiplayer_statistics
{
    s_blf_header header;
    long number_of_children;
    s_blf_chunk_multiplayer_player_statistics player;
    s_blf_chunk_multiplayer_player_vs_player_statistics player_vs_player;
    s_blf_chunk_multiplayer_team_statistics team;

    __forceinline s_blf_chunk_multiplayer_statistics()
    {
        header.setup('_par', sizeof(*this), 1, 1);
        number_of_children = 3;
    }
};
#pragma pack(push, 8)
struct s_blf_chunk_multiplayer_events
{
    s_blf_header header;
    s_blf_result_array<s_game_results_event, 1000> events;

    __forceinline s_blf_chunk_multiplayer_events()
    {
        header.setup('mpev', sizeof(*this), 2, 1);
        csmemset(events.elements, 0, sizeof(events));
    }
};
#pragma pack(pop)
#pragma pack(push, 4)
struct s_blffile_webstats_multiplayer_game_result
{
    s_blffile_webstats_multiplayer_game_result();
    s_blf_chunk_start_of_file start_of_file;
    s_blf_chunk_author author;
    s_blf_chunk_multiplayer_game_description game_description;
    s_blf_chunk_multiplayer_matchmaking_options matchmaking_options;
    s_blf_chunk_game_variant variant;
    s_blf_chunk_multiplayer_players players;
    s_blf_chunk_multiplayer_teams teams;
    s_blf_chunk_multiplayer_machines machines;
    s_blf_chunk_multiplayer_statistics statistics;
    s_blf_chunk_multiplayer_events events;
    s_blf_chunk_game_local_players local_game_lsp;
    s_blf_chunk_local_info local_info;
    s_blf_chunk_end_of_file end_of_file;
};
#pragma pack(pop)
#pragma pack(pop)
#pragma pack(pop)
typedef char multiplayer_result_file_size_check[(sizeof(void *) != 4 || ((sizeof(s_blffile_webstats_multiplayer_game_result) == 73748))) ? 1 : -1];
typedef char multiplayer_lsp_offset_check[(offsetof(s_blffile_webstats_multiplayer_game_result, local_game_lsp) == 62840) ? 1 : -1];
typedef char s_blf_chunk_multiplayer_teams_teams_offset_check[(offsetof(s_blf_chunk_multiplayer_teams, teams) == 0x10) ? 1 : -1];
typedef char s_blf_chunk_multiplayer_teams_size_check[(sizeof(s_blf_chunk_multiplayer_teams) == 0x50) ? 1 : -1];
typedef char s_blf_chunk_multiplayer_statistics_values_statistics_offset_check[(offsetof(s_blf_chunk_multiplayer_player_statistics, statistics) == 0x10) ? 1 : -1];
typedef char s_blf_chunk_multiplayer_statistics_values_size_check[(sizeof(s_blf_chunk_multiplayer_player_statistics) == 0x4190) ? 1 : -1];
typedef char s_blf_chunk_multiplayer_team_statistics_statistics_offset_check[(offsetof(s_blf_chunk_multiplayer_player_vs_player_statistics, statistics) == 0x10) ? 1 : -1];
typedef char s_blf_chunk_multiplayer_team_statistics_size_check[(sizeof(s_blf_chunk_multiplayer_player_vs_player_statistics) == 0x410) ? 1 : -1];
typedef char s_blf_chunk_multiplayer_objective_statistics_statistics_offset_check[(offsetof(s_blf_chunk_multiplayer_team_statistics, statistics) == 0x10) ? 1 : -1];
typedef char s_blf_chunk_multiplayer_objective_statistics_size_check[(sizeof(s_blf_chunk_multiplayer_team_statistics) == 0x670) ? 1 : -1];
typedef char s_blf_chunk_multiplayer_events_events_offset_check[(offsetof(s_blf_chunk_multiplayer_events, events) == 0x10) ? 1 : -1];
typedef char s_blf_chunk_multiplayer_events_size_check[(sizeof(s_blf_chunk_multiplayer_events) == 0x8cb0) ? 1 : -1];
typedef char lsp_results_players_offset[(offsetof(c_game_results, players) == 0x430) ? 1 : -1];
typedef char lsp_results_summary_offset[(offsetof(c_game_results, started) == 0x41c) ? 1 : -1];
typedef char lsp_results_unique_id_offset[(offsetof(c_game_results, unique_id) == 0x68) ? 1 : -1];

// @address 0x25ccf0 ??4c_string_verify_task@@QAAAAV0@ABV0@@Z
// @address 0x25cb80 ??4c_player_profile_interface@@QAAAAV0@ABV0@@Z

static __forceinline void game_lsp_statistics_copy_wide(unsigned short *destination, const unsigned short *source)
{
    for (int i = 0; i <= 32; i++) {
        if ((destination[i] = *source) == 0) break;
        source++;
    }
}

#define TEST_BIT16(flags, bit) (_rotl((flags), 32 - (bit)) & 1)
static __forceinline unsigned __int64 game_lsp_statistics_get_local_user_xuid(long user_index)
{
    return g_network_session_interface_local_users[user_index].xuid;
}
static __forceinline bool game_lsp_statistics_xuid_is_guest_account(unsigned __int64 xuid)
{
    unsigned int account_flags = (unsigned int)(xuid >> 48);
    bool result = (account_flags & 15) == 9 && (account_flags & 192) != 0;
    return result;
}
static __forceinline bool game_lsp_statistics_controller_is_guest(const c_controller_interface *controller)
{
    bool result = false;
    short user_index = controller->m_user_index;
    if (user_index >= 0 && user_index < 4)
        result = game_lsp_statistics_xuid_is_guest_account(game_lsp_statistics_get_local_user_xuid(user_index));
    return result;
}

// @address 0x25bae8 ??0s_blf_chunk_game_local_players@@QAA@XZ
s_blf_chunk_game_local_players::s_blf_chunk_game_local_players()
{
    header.setup('glcp', sizeof(*this), 1, 1);
}

// @address 0x25c2b8 ??1s_blf_chunk_game_local_players@@QAA@XZ
s_blf_chunk_game_local_players::~s_blf_chunk_game_local_players()
{
}

extern "C" void store_local_players(s_blf_chunk_game_local_players *local_players)
{
    for (long controller_index = 0; controller_index < k_number_of_controllers; controller_index++) {
        const c_controller_interface *controller = &g_controller_globals.controllers[controller_index];
        bool active = controller->is_signed_in_to_machine() || TEST_BIT16(controller->m_state_flags, 2);
        if (active) {
            local_players->controllers[controller_index].combined = controller->is_signed_in_to_machine()
                || TEST_BIT16(controller->m_state_flags, 2);
            local_players->controllers[controller_index].flag_bit2 = TEST_BIT16(controller->m_state_flags, 2);
            local_players->controllers[controller_index].flag_bit1 = TEST_BIT16(controller->m_state_flags, 1);
            local_players->controllers[controller_index].machine = controller->is_signed_in_to_machine();
            local_players->controllers[controller_index].live = controller->is_signed_in_to_live();
            local_players->controllers[controller_index].silver_gold = controller->is_silver_or_gold_live();
            // match: 0x25ca10: the profile copy reads its source from &user_index + 6 (r29 = controller + 2);
            // addressing it from controller keeps controller + 8 live in r29 instead.
            const short *user_index = &controller->m_user_index;
            local_players->controllers[controller_index].guest = game_lsp_statistics_controller_is_guest(controller);
            controller->get_player_identifier(&local_players->controllers[controller_index].identifier);
            local_players->controllers[controller_index].profile = *static_cast<const c_player_profile_interface *>(offset_pointer(
                const_cast<short *>(user_index), offsetof(c_controller_interface, m_player_profile) - offsetof(c_controller_interface, m_user_index)));
        } else {
            memset(&local_players->controllers[controller_index], 0, sizeof(local_players->controllers[controller_index]));
        }
    }
}

// The BLF writers copy wire fields at byte alignment, as the packed chunk layouts above.
#pragma pack(push, 1)

extern "C" bool game_lsp_submit_matchmaking_quality(const void *matchmaking_quality_data) {
 bool success=false;
 s_blffile_webstats_matchmaking_quality file;
 csstrnzcpy(file.start_of_file.file_type,"halo3 match qual",32);
 csstrnzcpy(file.author.program_name,"",16);
 file.author.program_build_number=0x100002e4fui64;
 csstrnzcpy(file.author.program_build_string,"12070.08.09.05.2031.halo3_ship", 28);
 csstrnzcpy(file.author.user,"",16);
 memcpy(&file.matchmaking_quality.quality.m_aborted,matchmaking_quality_data,c_matchmaking_quality::k_serialized_data_size);
 file.end_of_file.total_file_size=offsetof(s_blffile_webstats_matchmaking_quality, end_of_file);
 success=network_webstats_submit_buffer(_online_lsp_service_type_webstats,&file,sizeof(file),"application/x-halo3-qos",-1);
 return success;
}

s_blffile_webstats_matchmaking_quality::s_blffile_webstats_matchmaking_quality()
{
}

// @address 0x25c998 store_local_info
void store_local_info(display_statistics *local_info)
{
    rectangle2d bounds;
    c_rasterizer::get_display_pixel_bounds(&bounds);
    int wide = rasterizer_get_is_widescreen()->fIsWideScreen != 0;
    int height = bounds.y1 - bounds.y0;
    local_info->screen_width = bounds.x1 - bounds.x0;
    local_info->screen_height = height;
    local_info->display_mode = wide;
}

// @address 0x25c4f0 ??0s_blffile_campaign_results@@QAA@XZ
s_blffile_campaign_results::s_blffile_campaign_results()
{
}

// @address 0x25bf98 ??0s_blffile_webstats_multiplayer_game_result@@QAA@XZ
s_blffile_webstats_multiplayer_game_result::s_blffile_webstats_multiplayer_game_result()
{
}

bool game_lsp_submit_campaign_result(game_options *options, s_campaign_metagame_runtime_globals *metagame_primary,
    s_campaign_metagame_runtime_globals_secondary *metagame_secondary)
{
    bool submitted;
    s_blffile_campaign_results campaign_file;
    csstrnzcpy(campaign_file.start_of_file.file_type, "halo3 campaign", 32);
    csstrnzcpy(campaign_file.author.program_name, "", 16);
    campaign_file.author.program_build_number = 0x100002e4fui64;
    csstrnzcpy(campaign_file.author.program_build_string, "12070.08.09.05.2031.halo3_ship", 28);
    csstrnzcpy(campaign_file.author.user, "", 16);
    campaign_file.game_options.game_options = *options;
    store_local_players(&campaign_file.local_game_lsp);
    s_campaign_metagame_runtime_globals *metagame_destination = &campaign_file.metagame_globals.results;
    if (metagame_primary) {
        campaign_file.metagame_globals.valid = 1;
        *metagame_destination = *metagame_primary;
    } else {
        campaign_file.metagame_globals.valid = 0;
        memset(metagame_destination, 0, sizeof(*metagame_destination));
    }
    if (metagame_secondary) {
        campaign_file.metagame_player_globals.valid = 1;
        memcpy(&campaign_file.metagame_player_globals.results, metagame_secondary, sizeof(*metagame_secondary));
    } else {
        campaign_file.metagame_player_globals.valid = 0;
        memset(&campaign_file.metagame_player_globals.results, 0, sizeof(campaign_file.metagame_player_globals.results));
    }
    store_local_info(&campaign_file.local_info);
    campaign_file.end_of_file.total_file_size = offsetof(s_blffile_campaign_results, end_of_file);
    submitted = network_webstats_submit_buffer(_online_lsp_service_type_webstats, &campaign_file, sizeof(campaign_file),
        "application/x-halo3-campaign", -1);
    return submitted;
}

extern "C" void store_game(s_blffile_webstats_multiplayer_game_result *webstats,
    const c_game_results *game_results)
{
    game_globals_storage *globals = tls_game_globals();
    bool active;
    if (globals && (globals->initializing || globals->map_active))
        active = true;
    else
        active = false;
    game_options *options = &globals->options;
    if (!active)
        options = 0;
    char *text = webstats->game_description.scenario_path;
    webstats->game_description.team_game = game_results->teams_enabled;
    webstats->game_description.unique_id = game_results->unique_id;
    webstats->game_description.map_id = game_results->map_id;
    strncpy(text, game_results->map_path, sizeof(webstats->game_description.scenario_path));
    text[259] = 0;
    game_lsp_statistics_copy_wide(webstats->game_description.map_name, game_results->map_name);
    __int64 game_variant_unique_id;
    if (options)
        game_variant_unique_id = game_variant_get_unique_id(&options->multiplayer_variant);
    else
        game_variant_unique_id = 0;
    webstats->game_description.game_variant_unique_id = game_variant_unique_id;
    __int64 map_variant_unique_id;
    if (options)
        map_variant_unique_id = map_variant_get_unique_id(&options->map_variant);
    else
        map_variant_unique_id = 0;
    webstats->game_description.map_variant_unique_id = map_variant_unique_id;
    webstats->game_description.started = game_results->started;
    webstats->game_description.start_time = game_results->start_time;
    webstats->game_description.finished = game_results->finished;
    webstats->game_description.finish_time = game_results->finish_time;
    webstats->game_description.final_flags[0] = game_results->final_flags[0];
    webstats->game_description.final_flags[1] = game_results->final_flags[1];
    webstats->game_description.final_flags[2] = game_results->final_flags[2];
}

static __forceinline unsigned short *game_lsp_statistics_ustrncpy(unsigned short *dest, const unsigned short *source, long count)
{
    for (long i = 0; i <= count; i++)
    {
        if (!(dest[i] = *source))
            break;
        ++source;
    }
    return dest;
}
static __forceinline long game_lsp_statistics_float_bits(const float *f) {float value=*f;return *(long *)&value;}
static __forceinline void game_lsp_statistics_fill_description(s_blffile_webstats_multiplayer_game_result *out,const c_game_results *in) {
 out->matchmaking_options.hopper_identifier=in->hopper_identifier;game_lsp_statistics_ustrncpy(out->matchmaking_options.hopper_name,in->hopper_name,32);
 out->matchmaking_options.hopper_ranked=in->hopper_ranked;
     out->matchmaking_options.hopper_team_based=in->hopper_team_based;
     out->matchmaking_options.xlast_index=in->xlast_index;
     out->matchmaking_options.draw_probability=in->trueskill_draw_probability;
 out->matchmaking_options.beta=game_lsp_statistics_float_bits(&in->trueskill_beta_performance_variation);
     out->matchmaking_options.tau=game_lsp_statistics_float_bits(&in->trueskill_tau_dynamics_factor);
     out->matchmaking_options.experience_base_increment=in->experience_base_increment;
     out->matchmaking_options.experience_penalty_decrement=in->experience_penalty_decrement;
}
static __forceinline void game_lsp_statistics_fill_players(s_blffile_webstats_multiplayer_game_result *out, const c_game_results *in)
{
    for (long i = 0; i < 16; i++)
    {
        out->players.players[i].player_exists = in->players[i].exists;
        out->players.players[i].machine_index = in->players[i].machine_index;
        memcpy(out->players.players[i].identifier, in->players[i].identifier, sizeof(out->players.players[i].identifier));
        memcpy(&out->players.players[i].client_configuration, &in->players[i].configuration, sizeof(in->players[i].configuration));
        out->players.players[i].standing = in->players[i].standing;
        out->players.players[i].final_score = in->players[i].score;
    }
}
static __forceinline void game_lsp_statistics_fill_teams(s_blffile_webstats_multiplayer_game_result *out, const c_game_results *in)
{
    for (long i = 0; i < 16; i++)
    {
        out->teams.teams.elements[i].exists = in->teams.team[i].exists;
        out->teams.teams.elements[i].score = in->teams.team[i].score;
        out->teams.teams.elements[i].standing = in->teams.team[i].standing;
    }
}
static __forceinline void game_lsp_statistics_fill_machines(s_blffile_webstats_multiplayer_game_result *out, const c_game_results *in)
{
    out->machines.in_squad_session = g_game_results_network_statistics.squad;
    out->machines.in_group_session = g_game_results_network_statistics.group;
    for (long i = 0; i < 16; i++)
    {
        memcpy(&out->machines.machines[i].machine, &in->entries[i], sizeof(out->machines.machines[i].machine));
        memcpy(&out->machines.machines[i].peer, &g_game_results_network_statistics.peers[i], sizeof(out->machines.machines[i].peer));
    }
}
bool game_lsp_submit_multiplayer_result(const s_game_results *input) {
 const c_game_results *results = (const c_game_results *)input;
 s_blffile_webstats_multiplayer_game_result file;
 csstrnzcpy(file.start_of_file.file_type,"halo3 multiplayer",32);
 csstrnzcpy(file.author.program_name,"",16);
 file.author.program_build_number=0x100002e4fui64;
 csstrnzcpy(file.author.program_build_string,"12070.08.09.05.2031.halo3_ship", 28);
 csstrnzcpy(file.author.user,"",16);
 store_game(&file,results);
 game_lsp_statistics_fill_description(&file,results);
 memcpy(&file.variant.game_variant,&results->game_variant,sizeof(results->game_variant));
 game_lsp_statistics_fill_players(&file,results);
 game_lsp_statistics_fill_teams(&file,results);
 game_lsp_statistics_fill_machines(&file,results);
 memcpy(file.statistics.player.statistics.elements,results->statistics.player,sizeof(file.statistics.player.statistics.elements));
 memcpy(file.statistics.player_vs_player.statistics.elements,results->statistics.player_vs_player,sizeof(file.statistics.player_vs_player.statistics.elements));
 memcpy(file.statistics.team.statistics.elements,results->statistics.team,sizeof(file.statistics.team.statistics.elements));
 memcpy(file.events.events.elements,results->events,sizeof(file.events.events.elements));
 store_local_players(&file.local_game_lsp);
 store_local_info(&file.local_info);
 file.end_of_file.total_file_size=offsetof(s_blffile_webstats_multiplayer_game_result, end_of_file);
 bool success=network_webstats_submit_buffer(_online_lsp_service_type_webstats,&file,sizeof(file),"application/x-halo3-multi",-1);
 return success;
}
#pragma pack(pop)

// @address 0x80b968 g_game_results_network_statistics
s_game_results_network_statistics g_game_results_network_statistics;
