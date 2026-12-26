#ifndef OBJECTS_DAMAGE_EFFECT_DEFINITIONS_H
#define OBJECTS_DAMAGE_EFFECT_DEFINITIONS_H

#include <stddef.h>
#include "math/real_math_types.h"
#include "sound/game_sound_player_effects_definitions.h"
#include "tag_files/tag_types.h"

// bits of damage_definition::flags
enum
{
    _damage_does_not_hurt_owner_bit = 0,
    _damage_can_cause_headshots_bit,
    _damage_pings_resistant_units_bit,
    _damage_does_not_hurt_friends_bit,
    _damage_does_not_ping_units_bit,
    _damage_detonates_explosives_bit,
    _damage_only_hurts_shields_bit,
    _damage_causes_flaming_death_bit,
    _damage_draw_indicators_down_bit,
    _damage_skips_shields_bit,
    _damage_does_not_hurt_infection_forms_bit,
    _damage_transfer_apply_minimum_always_bit,
    _damage_infection_form_pop_bit,
    _damage_ignores_seat_scales_for_direct_damage_bit,
    _damage_forces_hard_ping_if_body_damaged_bit,
    _damage_does_not_hurt_players_bit,
    _damage_does_not_overcombine_bit,
    _damage_enables_special_death_bit,
    _damage_cannot_cause_betrayals_bit,
    _damage_uses_original_emp_behavior_bit,
    _damage_ignores_damage_resistance_bit,
    _damage_force_soft_kill_on_death_bit,
    _damage_cause_biped_magic_deceleration_bit
};

// values of damage_definition::side_effect
enum
{
    _damage_side_effect_none = 0,
    _damage_side_effect_harmless,
    _damage_side_effect_lethal_to_the_unsuspecting,
    _damage_side_effect_emp,
    NUMBER_OF_DAMAGE_SIDE_EFFECTS
};

struct damage_definition
{
    unsigned short side_effect;
    short category;
    unsigned long flags;
    float area_of_effect_core_radius;
    float damage_minimum;
    real_bounds damage_upper_bound;
    float area_of_effect_inner_cone_angle;
    float area_of_effect_outer_cone_angle;
    float active_camouflage_damage;
    float stun;
    float maximum_stun;
    float stun_time;
    float instantaneous_acceleration;
    float rider_direct_damage_scale;
    float rider_maximum_transfer_damage_scale;
    float rider_minimum_transfer_damage_scale;
    long general_damage;
    long specific_damage;
    long custom_response_label;
};

struct s_damage_effect_definition
{
    real_bounds radius;
    float cutoff_scale;
    unsigned long flags;
    damage_definition damage;
    float ai_stun_radius;
    real_bounds ai_stun_bounds;
    float shake_radius;
    float emp_radius;
    float aoe_spike_radius;
    float aoe_spike_damage_bump;
    c_typed_tag_block<s_damage_effect_player_response_definition> player_responses;
    s_tag_reference damage_response;
    // camera impulse:
    float temporary_duration;
    short temporary_transition;
    float temporary_rotation;
    float temporary_translation;
    real_bounds temporary_jitter;
    // camera shake:
    float shake_duration;
    short falloff_transition_function;
    float random_translation_magnitude;
    float random_rotation_magnitude;
    short periodic_function;
    float periodic_period;
    float periodic_weight;
    s_tag_reference sound;
    // breaking effect:
    float forward_velocity;
    float forward_radius;
    float forward_exponent;
    float outward_velocity;
    float outward_radius;
    float outward_exponent;
};

typedef char damage_definition_size[(sizeof(damage_definition) == 0x4c) ? 1 : -1];
typedef char damage_effect_damage_offset[(offsetof(s_damage_effect_definition, damage) == 0x10) ? 1 : -1];
typedef char damage_effect_definition_size[(sizeof(s_damage_effect_definition) == 0xf0) ? 1 : -1];
typedef char damage_effect_category_offset[(offsetof(s_damage_effect_definition, damage.category) == 0x12) ? 1 : -1];
typedef char damage_effect_player_responses_offset[(offsetof(s_damage_effect_definition, player_responses) == 0x78) ? 1 : -1];
typedef char damage_effect_sound_index_offset[(offsetof(s_damage_effect_definition, sound.index) == 0xd4) ? 1 : -1];

#endif // OBJECTS_DAMAGE_EFFECT_DEFINITIONS_H
