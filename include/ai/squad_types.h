#ifndef AI_SQUAD_TYPES_H
#define AI_SQUAD_TYPES_H

#include <stddef.h>

#include <string.h>
#include "math/real_math_types.h"
#include "ai/Zone.h"

struct s_style_flags {
    unsigned long bits[7];

    void set_all() { memset(bits, 0xff, sizeof(bits)); }
    void clear() { memset(bits, 0, sizeof(bits)); }
    void set(long index, bool value) {
        if (value)
            bits[index >> 5] |= 1UL << (index & 31);
        else
            bits[index >> 5] &= ~(1UL << (index & 31));
    }
    void intersect(const s_style_flags *other) {
        for (unsigned long i = 0; i < 7; ++i)
            bits[i] &= other->bits[i];
    }
};

// bits of squad_datum::flags
enum
{
    _squad_runtime_blind_bit = 0,
    _squad_runtime_deaf_bit,
    _squad_runtime_placed_bit,
    _squad_runtime_sighted_player_bit,
    _squad_runtime_sighted_enemy_bit,
    _squad_runtime_enemy_visible_bit,
    _squad_runtime_enemy_traitor_bit,
    _squad_runtime_active_bit,
    _squad_runtime_status_dirty_bit,
    _squad_runtime_force_active_bit,
    _squad_runtime_magically_see_player_bit,
    _squad_runtime_vehicle_bit
};

struct squad_datum {
    short identifier;
    short flags;
    float major_upgrade_error;
    float original_vitality;
    float original_count;
    short current_count;
    short current_swarm_count;
    short current_non_swarm_count;
    float current_strength_fraction;
    short prebattle_living_count;
    short current_in_combat_count;
    real_point3d mean_position;
    short spawn_count;
    signed char highest_combat_status;
    short remain_active_timer;
    signed char num_dynamic_areas;                // (calculate_dynamic_areas)
    zone_area_ref current_areas[10];
    long last_dynamic_area_update_time;
    short objective_index;
    short task_index;
    short previous_objective_index;
    short previous_task_index;
    long objective_start_time;
    long first_actor_index;
    long parent_index;
    long first_vehicle_index;
    short next_sibling_index;
    signed char team_index;
    long last_active_time;                    // (squad_activate)
    short ticks_outside_of_pvs;                         // (squads_test_activation)
    long follow_target_unit_index;                     // (calculate_dynamic_areas)
    s_style_flags style_bitvector;
    long style_index;
    short objective_next_squad_index;
    bool temporary_task;
    short highest_rank;
};
typedef squad_datum s_squad_datum;

typedef char squad_types_size_style[(sizeof(s_style_flags) == 0x1c) ? 1 : -1];
typedef char squad_types_size_squad[(sizeof(squad_datum) == 0xb0) ? 1 : -1];
typedef char squad_types_off_current_strength_fraction[(offsetof(squad_datum, current_strength_fraction) == 0x18) ? 1 : -1];
typedef char squad_types_off_prebattle[(offsetof(squad_datum, prebattle_living_count) == 0x1c) ? 1 : -1];
typedef char squad_types_off_fighting[(offsetof(squad_datum, current_in_combat_count) == 0x1e) ? 1 : -1];
typedef char squad_types_off_remain_active_timer[(offsetof(squad_datum, remain_active_timer) == 0x30) ? 1 : -1];
typedef char squad_types_off_highest_rank[(offsetof(squad_datum, highest_rank) == 0xac) ? 1 : -1];
typedef char squad_types_off_original_vitality[(offsetof(squad_datum, original_vitality) == 8) ? 1 : -1];
typedef char squad_types_off_dynamic_count[(offsetof(squad_datum, num_dynamic_areas) == 0x32) ? 1 : -1];
typedef char squad_types_off_current_areas[(offsetof(squad_datum, current_areas) == 0x34) ? 1 : -1];
typedef char squad_types_off_first_vehicle[(offsetof(squad_datum, first_vehicle_index) == 0x74) ? 1 : -1];
typedef char squad_types_off_last_activation[(offsetof(squad_datum, last_active_time) == 0x7c) ? 1 : -1];
typedef char squad_types_off_ticks_outside_of_pvs[(offsetof(squad_datum, ticks_outside_of_pvs) == 0x80) ? 1 : -1];
typedef char squad_types_off_follow_object[(offsetof(squad_datum, follow_target_unit_index) == 0x84) ? 1 : -1];

#endif // AI_SQUAD_TYPES_H
