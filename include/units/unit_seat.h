#ifndef UNITS_UNIT_SEAT_H
#define UNITS_UNIT_SEAT_H

#include <stddef.h>

#include "tag_files/tag_types.h"
#include "units/unit_camera.h"
#include "cseries/cseries.h"
#include "units/unit_seat_flags.h"

struct unit_seat_acceleration {
    float forward_scale;
    float side_scale;
    float up_scale;
    float action_limit;
    float attachment_limit;
};

struct unit_seat {
    unsigned long flags;
    long label;
    long marker;
    long entry_marker;
    long boarding_grenade_marker;
    long boarding_grenade_string_id;
    long boarding_melee_string_id;
    long in_seat_string_id;
    float ping_scale;
    float turnover_time;
    unit_seat_acceleration acceleration;
    float scariness;                              // actor_get_inherent_scariness adds the occupied seat's value
    short ai_seat_type;
    short boarding_seat;
    float listener_interpolation_fraction; // sound refresh_listener: blends head position and view orientation.
    float yaw_rate_bounds[2];
    float pitch_rate_bounds[2];
    float pitch_interpolation_seconds;
    float speed_reference_bounds[2];
    float speed_exponent;
    union {
        s_unit_camera camera;
        struct {
            unsigned short camera_flags;
            long camera_marker_name;
            char camera_reserved[0x3c - 8];
        };
    };
    c_typed_tag_block<s_tag_reference> seat_huds;
    long enter_seat_string_id;
    float yaw_minimum;
    float yaw_maximum;
    s_tag_reference built_in_actor_reference_deprecated;
    float entry_radius;
    float entry_marker_cone_angle;
    float entry_marker_facing_angle;
    float entry_maximum_relative_velocity;
    string_id invisible_seat_region;
    __forceinline bool test_flag(long bit) const { return (flags & (1 << bit)) != 0; }
    __forceinline bool is_driver_seat() const { return (flags & FLAG(_unit_seat_is_driver_bit)) != 0; }

    long invisible_seat_runtime_region_index;                        // (NONE when the seat has no region)
};
typedef unit_seat s_unit_seat;

struct unit_predicted_weapon_state {
    short rounds_loaded;
    short rounds_inventory;
    float age;
};

struct unit_attacker {
    unsigned long game_time_stamp;
    float damage_inflicted;
    long damage_owner_object_index;
    long damage_owner_player_index;
};

typedef char unit_seat_listener_interpolation_fraction_offset[(offsetof(unit_seat, listener_interpolation_fraction) == 0x44) ? 1 : -1];

typedef char unit_seat_ai_seat_type_offset[(offsetof(unit_seat, ai_seat_type) == 0x40) ? 1 : -1];

typedef char unit_seat_yaw_rate_bounds_offset[(offsetof(unit_seat, yaw_rate_bounds) == 0x48) ? 1 : -1];
typedef char unit_seat_pitch_interpolation_seconds_offset[(offsetof(unit_seat, pitch_interpolation_seconds) == 0x58) ? 1 : -1];
typedef char unit_seat_camera_offset[(offsetof(unit_seat, camera) == 0x68) ? 1 : -1];

typedef char unit_seat_size_accel[(sizeof(unit_seat_acceleration) == 20) ? 1 : -1];
typedef char unit_seat_size_seat[(sizeof(unit_seat) == 0xe4) ? 1 : -1];
typedef char unit_seat_built_in_actor_reference_deprecated_offset[(offsetof(unit_seat, built_in_actor_reference_deprecated) == 0xbc) ? 1 : -1];
typedef char unit_seat_invisible_seat_region_offset[(offsetof(unit_seat, invisible_seat_region) == 0xdc) ? 1 : -1];
typedef char unit_seat_offset_scariness[(offsetof(unit_seat, scariness) == 0x3c) ? 1 : -1];
typedef char unit_seat_offset_seat_huds[(offsetof(unit_seat, seat_huds) == 0xa4) ? 1 : -1];
typedef char unit_seat_size_pred[(sizeof(unit_predicted_weapon_state) == 8) ? 1 : -1];
typedef char unit_seat_size_dmg[(sizeof(unit_attacker) == 16) ? 1 : -1];

typedef char unit_seat_turnover_time_offset[(offsetof(unit_seat, turnover_time) == 0x24) ? 1 : -1];

typedef char unit_seat_boarding_grenade_marker_offset[(offsetof(unit_seat, boarding_grenade_marker) == 0x10) ? 1 : -1];
typedef char unit_seat_enter_seat_string_id_offset[(offsetof(unit_seat, enter_seat_string_id) == 0xb0) ? 1 : -1];

#endif // UNITS_UNIT_SEAT_H
