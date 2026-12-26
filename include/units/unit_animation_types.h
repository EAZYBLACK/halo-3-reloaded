#ifndef UNITS_UNIT_ANIMATION_TYPES_H
#define UNITS_UNIT_ANIMATION_TYPES_H

#include <stddef.h>
#include "math/real_math_types.h"
#include "cseries/cseries_wrapped.h"

// Unit animation state holding aiming bounds, root index, and saved weapon info.
enum e_unit_animation_flags
{
    _unit_animation_postpone_weapon_ik_until_interpolation_ends_bit = 0,
    _unit_animation_showing_acceleration_bit,
    _unit_animation_ignore_translation_bit,
    _unit_animation_fallen_on_front_bit,
    _unit_animation_custom_bit,
    _unit_animation_aiming_with_euler_screen_bit,
    _unit_animation_has_euler_aiming_screen_bit,
    _unit_animation_looking_with_euler_screen_bit,
    _unit_animation_has_euler_looking_screen_bit,
    _unit_animation_playing_soft_ping,
    _unit_animation_reattach_after_custom_animation_bit,
    _unit_animation_ragdoll_after_custom_animation_bit,
    k_unit_animation_flags_count
};
struct unit_aiming_screen_bounds { real_bounds yaw; real_bounds pitch; };

struct s_unit_animation {
    c_flags_no_init<e_unit_animation_flags, unsigned short, 9> flags;
    short pad2;
    long blink_countdown;
    union { float aim_bounds[4]; unit_aiming_screen_bounds aiming_screen_bounds; };
    union { float look_bounds[4]; unit_aiming_screen_bounds looking_screen_bounds; };
    long external_animation_graph_index;
    long animation_relative_object_index;
    long forced_animation_mode_name;
    short left_eye_bone_index;
    short right_eye_bone_index;
    long cached_primary_weapon_class; // Weapon class saved while holstered.
    long cached_secondary_weapon_name; // Weapon type used by the holstered weapon channel.
};

typedef char unit_animation_cached_primary_weapon_class_offset[(offsetof(s_unit_animation, cached_primary_weapon_class) == 0x38) ? 1 : -1];
typedef char unit_animation_cached_secondary_weapon_name_offset[(offsetof(s_unit_animation, cached_secondary_weapon_name) == 0x3c) ? 1 : -1];

typedef char unit_animation_size[(sizeof(s_unit_animation) == 0x40) ? 1 : -1];
typedef char unit_animation_root_offset[(offsetof(s_unit_animation, animation_relative_object_index) == 0x2c) ? 1 : -1];
typedef char unit_animation_aim_bounds_offset[(offsetof(s_unit_animation, aim_bounds) == 8) ? 1 : -1];
typedef char unit_animation_look_bounds_offset[(offsetof(s_unit_animation, look_bounds) == 24) ? 1 : -1];

typedef char unit_animation_secondary_bounds_offset[(offsetof(s_unit_animation, looking_screen_bounds) == 0x18) ? 1 : -1];

#endif // UNITS_UNIT_ANIMATION_TYPES_H
