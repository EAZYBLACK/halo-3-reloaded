#ifndef UNITS_UNIT_CONTROL_H
#define UNITS_UNIT_CONTROL_H

#include "math/real_math_types.h"

struct s_unit_weapon_set {
    short set_identifier;
    union {
        signed char weapon_indices[2];
        unsigned char indices[2];
    };
};

// bits of s_aim_assist_targeting_result::flags
enum e_aim_assist_targeting_result_flags
{
    _aim_assist_targeting_result_only_lead_vector_valid_bit = 0,
    _aim_assist_targeting_result_cached_bit,
    _aim_assist_targeting_result_lead_vector_valid_bit
};

struct s_aim_assist_targeting_result {
    long player_index;
    long object_index;
    long model_target_index;
    float primary_autoaim_level;
    float secondary_autoaim_level;
    real_vector3d target_lead_vector;
    unsigned long flags;
};

// values of unit_control_data::aiming_speed, _unit_datum::aiming_speed, actor_datum::output_aiming_speed
enum
{
    _unit_aiming_speed_alert = 0,
    _unit_aiming_speed_casual,
    k_unit_aiming_speeds_count
};

struct unit_control_data {
    long animation_seat;
    short aiming_speed;
    union {
        s_unit_weapon_set weapon_set;
        struct {
            short set_identifier;
            unsigned char weapon_set_indices[2];
        };
    };
    short grenade_index;
    short zoom_level;
    unsigned long control_flags;
    real_vector3d throttle;
    float primary_trigger;
    float secondary_trigger;
    real_vector3d facing_vector;
    real_vector3d aiming_vector;
    real_vector3d looking_vector;
    real_point3d gaze_position;
    union {
        s_aim_assist_targeting_result aim_assist_data;
        s_aim_assist_targeting_result aim_assist;
        unsigned char aim_assist_data_bytes[36];
    };
};

typedef char unit_ctrl_size_weapon_set[(sizeof(s_unit_weapon_set) == 4) ? 1 : -1];
typedef char unit_ctrl_size_aim_assist[(sizeof(s_aim_assist_targeting_result) == 0x24) ? 1 : -1];
typedef char unit_ctrl_size_control_data[(sizeof(unit_control_data) == 0x7c) ? 1 : -1];

#endif // UNITS_UNIT_CONTROL_H
