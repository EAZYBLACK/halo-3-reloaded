#ifndef EFFECTS_EFFECT_DATUM_H
#define EFFECTS_EFFECT_DATUM_H

#include "cseries/cseries_wrapped.h"
#include "tag_files/tag_index.h"
#include "math/real_math_types.h"
#include "objects/object_types.h"
#include "objects/object_reference_types.h"

enum e_effect_flags
{
    _effect_loop_bit = 0,
    _effect_stopped_bit = 1,
    _effect_delete_on_stop_bit = 3,
    _effect_invisible_bit = 2,
    _effect_deleted_bit = 5,
    _effect_potentially_first_person_bit = 7,
    _effect_pinged_bit = 11,
    _effect_has_location_constraint_plane_bit = 18,
    _effect_dynamic_loop_bit = 9,
    _effect_started_bit = 13,
    _effect_deterministic_bit = 14,
    _effect_attached_to_camera_bit = 15,
    _effect_weather_bit = 16,
    _effect_child_location_valid_bit = 21,
    _effect_nonviolent_bit = 4,
    _effect_object_deleted_bit = 6,
    _effect_does_not_spawn_objects_bit = 10,
    _effect_skip_decals_bit = 17,
    _effect_do_not_make_sounds_bit = 19,
    _effect_model_state_changed_bit = 20,
    _effect_one_shot_bit = 22,
    _effect_underwater_bit = 23
};
typedef s_cluster_reference s_effect_cluster_reference;


struct effect_datum {
    short identifier;
    union {
        c_flags_no_init<e_effect_flags, unsigned long, 20> flags;
        unsigned short flag_words[2]; // BSP initialization reads the high halfword at +4.
    };
    c_tag_index definition_index;
    long looping_sound_index;
    long input_marker_name;
    unsigned char explicit_marker_index;
    unsigned char conical_distribution_index;
    union { long scale_a_function_reference; struct { unsigned char particle_scale_a_state; char state_a_padding[3]; }; };
    union { long scale_b_function_reference; struct { unsigned char particle_scale_b_state; char state_b_padding[3]; }; };
    union { s_location location; struct { s_effect_cluster_reference cluster_reference; short leaf_index; }; };
    union { real_point3d position; real_vector3d velocity; };
    long object_index;
    s_damage_owner damage_owner;
    unsigned char damage_reporting_info;
    char first_person_player_user_mask;
    // PC fix: first_person_weapon_user_mask stores a 4-player bitmask (1 << user_index: 0x1, 0x2, 0x4, 0x8).
    // Declaring the union alias as `bool first_person` causes Clang to emit `load i8, !range !{0, 2}`
    // / `trunc i8 to i1`, truncating Player 2-4's bitmask (0x2, 0x4, 0x8) to 0 and hiding all
    // first-person weapon effects (e.g. Assault Rifle muzzle flash) in splitscreen for Players 2-4.
    signed char first_person_weapon_user_mask;
    signed char first_person_weapon_user_index;
    long parent_particle_index;
    int event_datum_head;
    float scale_a;
    float scale_b;
    real_point2d impact_size;
    long location_datum_indices[8];
    long lightprobe_index;
    float death_delay;
    unsigned long random_seed;
    long breakable_surface_event_index;
    real_plane3d location_constraint_plane;

    __forceinline bool is_looping() const
    {
        return flags.test(_effect_loop_bit) || flags.test(_effect_dynamic_loop_bit);
    }
};

typedef char effect_datum_size[(sizeof(effect_datum) == 0x9c) ? 1 : -1];

#endif // EFFECTS_EFFECT_DATUM_H
