#ifndef GAME_PLAYER_CONFIGURATION_H
#define GAME_PLAYER_CONFIGURATION_H

#include <string.h>
#include <stddef.h>

#include "game/player_identifier_types.h"
#include "objects/emblem_info.h"

// bits of s_player_appearance::flags
enum e_player_appearance_flags
{
    _female_voice_bit = 0
};

struct s_player_appearance {
    unsigned char flags;
    signed char change_color_index[3];
    signed char player_model_choice;
    s_emblem_info emblem_info;
    unsigned char model_permutations[2][4];
    wchar_t service_tag[4];
};

typedef char player_appearance_size[(sizeof(s_player_appearance) == 30) ? 1 : -1];
typedef char player_appearance_emblem_info_offset[(offsetof(s_player_appearance, emblem_info) == 6) ? 1 : -1];

// match: 0x1c86b0: the typed helper preserves the out-of-line appearance clear.
static __forceinline void player_appearance_initialize(s_player_appearance *player_appearance)
{
    memset(player_appearance, 0, sizeof(*player_appearance));
}

typedef s_player_appearance s_player_appearance_header;
struct s_queried_player_global_statistics {
    bool valid;
    long experience_base;
    long experience_penalty;
    long highest_skill_attained;
};
struct s_queried_player_hopper_statistics {
    bool valid;
    unsigned short hopper_identifier;
    float mu;
    float sigma;
    long old_displayed_skill;
    long games_played;
    long games_completed;
    long games_won;
};
struct s_calculated_player_statistics {
    bool global_valid;
    long experience;
    long rank;
    long grade;
    bool hopper_valid;
    long skill;
    long skill_to_display;
    long skill_update_weight;
};

struct s_queried_player_displayed_statistics {
    bool valid;
    long matchmade_ranked_games_played;
    long matchmade_ranked_games_completed;
    long matchmade_ranked_games_won;
    long matchmade_unranked_games_played;
    long matchmade_unranked_games_completed;
    long hopper_experience_base;
    long custom_games_completed;
    long hopper_experience_penalty;
    long first_game_played_date;
    long last_game_played_date;
};
typedef char player_types_size_displayed_statistics[(sizeof(s_queried_player_displayed_statistics) == 0x2c) ? 1 : -1];
typedef char player_types_size_global_statistics[(sizeof(s_queried_player_global_statistics) == 0x10) ? 1 : -1];
typedef char player_types_size_hopper_statistics[(sizeof(s_queried_player_hopper_statistics) == 0x1c) ? 1 : -1];
typedef char player_types_size_calculated_statistics[(sizeof(s_calculated_player_statistics) == 0x20) ? 1 : -1];

// bits of s_player_configuration_from_client::ban_flags
enum e_network_banhammer_ban_flags
{
    _network_banhammer_banned_generic_bit = 0,
    _network_banhammer_banned_from_matchmaking_bit,
    _network_banhammer_banned_from_hosting_in_matchmaking_bit,
    _network_banhammer_banned_from_hosting_bit,
    _network_banhammer_reduced_hosting_chance_bit,
    _network_banhammer_bad_client_bit,
    _network_banhammer_quick_disconnect_bit,
    _network_banhammer_voice_banned_bit,
    _network_banhammer_banned_from_live_sessions_bit,
    _network_banhammer_disallow_experience_adjustment_bit
};

// values of s_player_configuration_from_client::campaign_difficulty_completed
enum e_campaign_progress
{
    _campaign_progress_complete_easy = 0,
    _campaign_progress_complete_normal,
    _campaign_progress_complete_hard,
    _campaign_progress_complete_impossible,
    _campaign_progress_none,
    _campaign_progress_partial_easy,
    _campaign_progress_partial_normal,
    _campaign_progress_partial_hard,
    _campaign_progress_partial_impossible,
    k_campaign_progress_complete_count
};

struct s_player_configuration_from_client {
    s_player_configuration_from_client() { memset(this, 0, sizeof(*this)); }

    union {
        unsigned char data[200];
        struct {
            union {
                wchar_t desired_name[16];
                wchar_t name[16];
            };
            s_player_appearance appearance;
            unsigned __int64 xuid;
            bool is_silver_or_gold_live;
            bool is_online_enabled;
            bool is_controller_attached;
            signed char user_selected_team_index;
            bool desires_veto;
            bool desires_rematch;
            unsigned char hopper_access_flags;
            bool is_free_live_gold_account;
            bool is_user_created_content_allowed;
            bool is_friend_created_content_allowed;
            bool is_griefer;
            signed char campaign_difficulty_completed;
            long bungienet_user;
            long gamer_region;
            long gamer_zone;
            unsigned long cheat_flags;
            unsigned long ban_flags;
            long repeated_play_coefficient;
            bool experience_growth_banned;
            s_queried_player_global_statistics global_statistics;
            s_queried_player_displayed_statistics displayed_statistics;
            s_queried_player_hopper_statistics hopper_statistics;
        };
    };
};

struct s_calculated_player_hopper_statistics {
    bool valid;
    long skill;
    long skill_to_display;
    long skill_update_weight;
};

struct s_player_configuration_from_host {
    s_player_configuration_from_host()
    {
        memset(this, 0, sizeof(*this));
        assigned_team_index = -1;
        team_index = -1;
    }

    union {
        unsigned char data[72];
        struct {
            union {
                wchar_t name[16];
                wchar_t player_name[16];
            };
            union {
                long team_index;
                long team;
                long results_team_index;
            };
            long assigned_team_index;
            union {
                struct {
            bool global_stats_valid;
            long global_experience;
            union {
                long global_rank;
                long rank;
            };
            union {
                long global_grade;
                long grade;
            };
            union {
                struct {
                    bool hopper_stats_valid;
                    long hopper_skill;
                    long hopper_skill_display;
                    long hopper_skill_update_weight;
                };
                s_calculated_player_hopper_statistics matchmaking;
            };
                };
                s_calculated_player_statistics calculated_statistics;
            };
        };
    };
};

struct s_player_configuration {
    s_player_configuration_from_client client;
    s_player_configuration_from_host host;
};

typedef char player_configuration_client_size[(sizeof(s_player_configuration_from_client) == 0xc8) ? 1 : -1];
typedef char player_configuration_host_size[(sizeof(s_player_configuration_from_host) == 0x48) ? 1 : -1];
typedef char player_configuration_size[(sizeof(s_player_configuration) == 0x110) ? 1 : -1];
typedef char player_configuration_global_statistics_offset[
    (offsetof(s_player_configuration_from_client, global_statistics) == 0x70) ? 1 : -1];
typedef char player_configuration_displayed_statistics_offset[
    (offsetof(s_player_configuration_from_client, displayed_statistics) == 0x80) ? 1 : -1];
typedef char player_configuration_hopper_statistics_offset[
    (offsetof(s_player_configuration_from_client, hopper_statistics) == 0xac) ? 1 : -1];

#endif
