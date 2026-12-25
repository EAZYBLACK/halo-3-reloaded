#ifndef GAME_CAMPAIGN_METAGAME_DEFINITIONS_H
#define GAME_CAMPAIGN_METAGAME_DEFINITIONS_H
#include <stddef.h>
#include "tag_files/tag_types.h"

// Four multiplier blocks followed by the kill penalties and scoring window.
struct s_campaign_metagame_globals
{
    c_typed_tag_block<float> style_block;
    c_typed_tag_block<float> difficulty_block;
    c_typed_tag_block<float> primary_skull_data;
    c_typed_tag_block<float> secondary_skull_data;
    long friendly_death_point_count;
    long player_death_point_count;
    long player_betrayal_point_count;
    long multi_kill_count;
    float multi_kill_window_period;
};
typedef char campaign_metagame_definition_size[(sizeof(s_campaign_metagame_globals) == 0x44) ? 1 : -1];
typedef char campaign_metagame_suicide_offset[(offsetof(s_campaign_metagame_globals, player_death_point_count) == 0x34) ? 1 : -1];
typedef char campaign_metagame_window_offset[(offsetof(s_campaign_metagame_globals, multi_kill_window_period) == 0x40) ? 1 : -1];
// Scenario time multipliers and the score needed for the map achievement.
struct s_campaign_metagame_scenario_completion_bonus
{
    float time;
    float point_count_multiplier;
};
struct s_campaign_metagame_scenario
{
    c_typed_tag_block<s_campaign_metagame_scenario_completion_bonus> completion_bonus_block;
    float achievement_threshold;
};
typedef char campaign_metagame_time_entry_size[(sizeof(s_campaign_metagame_scenario_completion_bonus) == 8) ? 1 : -1];
typedef char campaign_metagame_time_threshold_offset[(offsetof(s_campaign_metagame_scenario, achievement_threshold) == 0xc) ? 1 : -1];
typedef char campaign_metagame_time_curve_size[(sizeof(s_campaign_metagame_scenario) == 0x10) ? 1 : -1];
#endif
