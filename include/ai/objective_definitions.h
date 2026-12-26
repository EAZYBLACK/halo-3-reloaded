#ifndef AI_OBJECTIVE_DEFINITIONS_H
#define AI_OBJECTIVE_DEFINITIONS_H

#include "tag_files/tag_types.h"
#include <stddef.h>

struct s_area_reference {
    short type;
    short flags;
    short character_flags;
    short zone_index;
    short area_index;
};

typedef char task_area_entry_size[(sizeof(s_area_reference) == 0xa) ? 1 : -1];
typedef char task_area_zone_offset[(offsetof(s_area_reference, zone_index) == 0x6) ? 1 : -1];
typedef char task_area_index_offset[(offsetof(s_area_reference, area_index) == 0x8) ? 1 : -1];

// bits of s_task::inhibitions
enum e_behavior_inhibit_flags
{
    _inhibit_cover_bit = 0,
    _inhibit_retreat_bit,
    _inhibit_vehicles_bit,
    _inhibit_grenades_bit,
    _inhibit_berserk_bit,
    _inhibit_equipment_bit,
    _inhibit_pureform_ranged_bit,
    _inhibit_pureform_tank_bit,
    _inhibit_pureform_stalker_bit
};

// bits of s_task::flags
enum e_task_flags
{
    _task_latch_on_bit = 0,
    _task_latch_off_bit,
    _task_gate_bit,
    _task_single_use_bit,
    _task_suppress_combat_bit,
    _task_active_camo_bit,
    _task_blind_bit,
    _task_deaf_bit,
    _task_braindead_bit,
    _task_magic_player_sight_bit,
    _task_disable_bit
};

// values of s_task::follow_type
enum e_task_follow
{
    _task_follow_none = 0,
    _task_follow_player,
    _task_follow_squad,
    _task_follow_lead_player,
    k_task_follow_count
};

// bits of s_task::filter_flags
enum e_objective_filter_flag
{
    _objective_filter_exclusive_bit = 0,
    k_objective_filter_flag_count
};

// Scenario objective/tag task layouts shared by objectives.cpp and actors.cpp.
struct s_task
{
    short flags;
    short inhibitions;
    short difficulty_inhibitions;
    short movement_type;
    union { short follow_mode; short follow_type; };
    short follow_squad_index;
    float follow_radius;
    char entry_script_name[32];
    char command_script_name[32];
    char exhaustion_script_name[32];
    short entry_script_index;
    short command_script_index;
    short exhaustion_script_index;
    short filter_squad_group_index;
    short dialogue_type;
    unsigned short runtime_flags;
    s_tag_block pureform_distribution;
    long name;
    short priority;
    short first_child_task_index;
    short next_task_index;
    short parent_task_index;
    s_tag_block activation_script_fragment;
    short activation_script_index;
    short lifetime_count;
    short filter_flags;
    short filter_type;
    short minimum_count;
    short maximum_count;
    short max_body_count;
    short style_index;
    float min_strength;
    s_tag_block areas;
    s_tag_block direction;
};

struct s_objective
{
    long name;
    short zone_index;
    short first_task_index;
    s_tag_block tasks;
};

typedef char task_follow_squad_index_offset[(offsetof(s_task, follow_squad_index) == 0xa) ? 1 : -1];
typedef char objective_definition_size[(sizeof(s_objective) == 20) ? 1 : -1];
typedef char task_definition_size[(sizeof(s_task) == 204) ? 1 : -1];
typedef char task_definition_command_script_offset[(offsetof(s_task, command_script_index) == 0x72) ? 1 : -1];
typedef char task_entry_script_name_offset[(offsetof(s_task, entry_script_name) == 0x10) ? 1 : -1];
typedef char task_command_script_name_offset[(offsetof(s_task, command_script_name) == 0x30) ? 1 : -1];
typedef char task_exhaustion_script_name_offset[(offsetof(s_task, exhaustion_script_name) == 0x50) ? 1 : -1];
typedef char task_runtime_flags_offset[(offsetof(s_task, runtime_flags) == 0x7a) ? 1 : -1];
typedef char task_distribution_definition_offset[(offsetof(s_task, pureform_distribution) == 0x7c) ? 1 : -1];
typedef char task_activation_script_fragment_offset[(offsetof(s_task, activation_script_fragment) == 0x94) ? 1 : -1];
typedef char objective_zone_index_offset[(offsetof(s_objective, zone_index) == 4) ? 1 : -1];

#endif // AI_OBJECTIVE_DEFINITIONS_H
