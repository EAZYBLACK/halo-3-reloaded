#ifndef AI_ACTOR_GLOBALS_H
#define AI_ACTOR_GLOBALS_H

#include "objects/object_reference_types.h"
#include "math/real_math_types.h"
#include "structures/cluster_bit_vectors.h"
#include <stddef.h>

struct s_ai_mission_critical_unit {
    long object_index;
    long character_definition_index;
    short flags;
    short teleport_ticks;
    float teleport_range;
};
typedef s_ai_mission_critical_unit s_mission_critical;

// Pending sound entry: ai_handle_spatial_effect reads 28-byte entries at globals + 0x40.
struct s_ai_sound_slot {
    short type;
    short volume;
    short count;
    short pad6;
    real_point3d position;
    long time;
    long expiration_time;
};
typedef char ai_sound_slot_size[(sizeof(s_ai_sound_slot) == 28) ? 1 : -1];

// AI update state stored in thread-local storage.
struct ai_globals_type {
    bool ai_active;
    bool ai_initialized_for_map;
    bool ai_has_control_data;
    bool selected_firing_position_this_tick;
    bool built_path_this_tick;
    bool fast_and_dumb_ai;
    short last_highest_pathfinding_service_timer;
    short current_highest_pathfinding_service_timer;
    bool pathfinding_time_given_this_frame;
    char pad_0b;
    short last_highest_perception_service_timer;
    short current_highest_perception_service_timer;
    bool perception_time_given_this_frame;
    char pad_11;
    short current_objective_index;
    long first_squadless_actor_index;
    long highest_clump_refresh_weight;
    float major_upgrade_error;
    bool dialogue_enabled;
    char pad_21;
    short dialogue_suppression_ticks;
    long last_chatter_time[2];
    long last_talk_time[2];
    long last_shout_time[2];
    unsigned short spatial_effects_first_index;
    unsigned short spatial_effects_last_index;
    s_ai_sound_slot spatial_effects[32];
    bool grenades_enabled;
    long infection_allowed_time;
    short mounted_weapon_unit_count;
    short pad3ca;
    long mounted_weapon_unit_indices[8];
    long last_squad_placed;
    short perception_refresh_last_index;
    short active_ai_count;
    long last_player_shooting_time;
    long last_prop_track_cleanup_time; // Prop cleanup throttle.
    s_ai_mission_critical_unit mission_critical_units[8];
    union { short current_mission_critical; s_cluster_reference cached_cluster_ref; };
    short pad47e;
    s_game_cluster_bit_vectors cached_pas;
};

typedef char actor_globals_size_mc[(sizeof(s_ai_mission_critical_unit) == 0x10) ? 1 : -1];
typedef char actor_globals_size_globals[(sizeof(ai_globals_type) == 0x680) ? 1 : -1];

typedef char actor_globals_cleanup_offset[((unsigned long)&((ai_globals_type *)0)->last_prop_track_cleanup_time == 0x3f8) ? 1 : -1];

typedef char actor_globals_cached_pas_offset[(offsetof(ai_globals_type, cached_pas) == 0x480) ? 1 : -1];
typedef char actor_globals_sound_time_offset[(offsetof(ai_globals_type, last_player_shooting_time) == 0x3f4) ? 1 : -1];

typedef char actor_globals_spatial_effects_offset[(offsetof(ai_globals_type, spatial_effects) == 0x40) ? 1 : -1];
typedef char actor_globals_deletion_count_offset[(offsetof(ai_globals_type, mounted_weapon_unit_count) == 0x3c8) ? 1 : -1];
typedef char actor_globals_deletion_indices_offset[(offsetof(ai_globals_type, mounted_weapon_unit_indices) == 0x3cc) ? 1 : -1];

extern __declspec(thread) ai_globals_type *ai_globals;

#endif // AI_ACTOR_GLOBALS_H
