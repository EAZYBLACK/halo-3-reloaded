#ifndef UNITS_UNIT_DEFINITIONS_H
#define UNITS_UNIT_DEFINITIONS_H

#include <stddef.h>
#include "cseries/cseries_wrapped.h"
enum e_unit_definition_flags
{
    _unit_has_circular_aiming_angles_bit = 0,
    _unit_is_destroyed_after_dying_bit,
    _unit_has_slow_animation_interpolation_bit,
    _unit_fires_from_camera_bit,
    _unit_has_entrance_points_inside_bounding_sphere_bit,
    _unit_does_not_show_readied_weapon_bit,
    _unit_causes_passenger_dialogue_bit,
    _unit_resists_pings_bit,
    _unit_melee_attack_is_fatal_bit,
    _unit_does_not_reorient_during_pings_bit,
    _unit_has_no_aiming_bit,
    _unit_simple_creature_bit,
    _unit_impact_melee_attaches_bit,
    _unit_impact_melee_die_on_shield_bit,
    _unit_cannot_open_doors_automatically_bit,
    _unit_melee_attackers_cannot_attach_bit,
    _unit_never_unsuspecting_bit,
    _unit_doesnt_transfer_flashlight_function_bit,
    _unit_runs_around_flaming_bit,
    _unit_top_level_for_aoe_damage_bit,
    _unit_is_special_bit,
    _unit_ignored_by_autoaiming_bit,
    _unit_shields_fry_infection_forms_bit,
    _unit_unused2_bit,
    _unit_unused3_bit,
    _unit_turret_controls_parent_gunner_bit,
    _unit_turret_receives_parent_gunner_bit,
    _unit_turret_is_primary_gun_bit,
    _unit_has_boost_bit,
    _unit_allow_aim_while_opening_or_closing,
    k_unit_definition_flags_count = 29
};
#include "tag_files/tag_types.h"
#include "units/unit_seat.h"
#include "units/unit_camera.h"
#include "objects/object_definitions.h"

// Unit-tag fields shared by unit and camera readers.
// Offsets include the object definition. The trailing fields are read by the biped/giant paths.
struct unit_definition : _object_definition
{
    union {
        unsigned long flags;
        // TagTool UnitFlagBits is one 32-bit word (cache_swap converts it whole); units.cpp reads flags_high & 1 as
        // bit 16, NotInstantlyKilledByMelee (retail 0x82327440 lhz r11,248(r11)). Its high half is at +2 on x86.
        struct {
#if defined(_XBOX) && !defined(__clang__)
            unsigned short flags_high;
            unsigned short flags_low;
#else
            unsigned short flags_low;
            unsigned short flags_high;
#endif
        };
        c_flags_no_init<e_unit_definition_flags, unsigned long, 29> m_flags;
    };
    short default_team;
    short constant_sound;
    s_tag_block campaign_metagame_bucket_block;
    s_tag_reference integrated_light_toggle_effect;
    float camera_field_of_view;
    float camera_impulse_stiffness;
    s_unit_camera camera;
    unit_seat_acceleration acceleration;
    float soft_ping_threshold;
    float soft_ping_minimum_interrupt_time;                    // actions.cpp ping recovery

    float hard_ping_threshold;
    float hard_ping_minimum_interrupt_time;
    float hard_death_threshold;
    float feign_death_threshold;
    float feign_death_time;
    float dive_distance;
    float stunned_movement_threshold;
    float feign_death_chance;
    float feign_death_repeat_chance;
    s_tag_reference automatic_spawn_character;
    short spawn_actor_lower_bound;
    short spawn_actor_upper_bound;
    float spawn_throw_velocity;
    float aiming_velocity_maximum;
    float aiming_acceleration_maximum;
    float casual_aiming_modifier;
    float looking_velocity_maximum;
    float looking_acceleration_maximum;
    long hand_nodes[2];
    long preferred_gun_node;
    s_tag_reference melee_damage;
    s_tag_reference boarding_melee_damage;
    s_tag_reference boarding_melee_response;
    s_tag_reference eviction_melee_damage;
    s_tag_reference eviction_melee_response;
    s_tag_reference landing_melee_damage;
    s_tag_reference flurry_melee_damage;
    s_tag_reference obstacle_smash_damage;
    short blip_type;
    short item_owner_size; // item_adjust_scale selects its inventory size pair from +0x25a
    s_tag_block postures;
    c_typed_tag_block<s_tag_reference> huds;
    s_tag_block dialogue_variants;
    float grenade_velocity;
    short grenade_type;
    short grenade_count;
    s_tag_block powered_seats;
    s_tag_block initial_weapons;
    c_typed_tag_block<unit_seat> seats;
    float emp_disabled_time;
    s_tag_reference emp_disabled_effect;
    s_tag_reference boost_collision_damage;
    float boost_peak_power;
    float boost_rise_time;
    float boost_peak_time;
    float boost_fall_time;
    float boost_dead_time;
    float lipsync_interpolation_weight;
    float lipsync_decay_weight;
    s_tag_reference exit_and_detach_damage;
    s_tag_reference exit_and_detach_weapon;
};

typedef char unit_definition_camera_offset[(offsetof(unit_definition, camera) == 0x124) ? 1 : -1];

typedef char unit_definition_offset_camera_field_of_view[(offsetof(unit_definition, camera_field_of_view) == 0x11c) ? 1 : -1];
typedef char unit_definition_offset_flags[(offsetof(unit_definition, flags) == 0xf8) ? 1 : -1];
typedef char unit_definition_offset_acceleration[(offsetof(unit_definition, acceleration) == 0x160) ? 1 : -1];
typedef char unit_definition_offset_hand_nodes[(offsetof(unit_definition, hand_nodes) == 0x1cc) ? 1 : -1];
typedef char unit_definition_offset_melee_damage[(offsetof(unit_definition, melee_damage.index) == 0x1e4) ? 1 : -1];
typedef char unit_definition_offset_eviction_melee_response[(offsetof(unit_definition, eviction_melee_response.index) == 0x224) ? 1 : -1];
typedef char unit_definition_offset_huds[(offsetof(unit_definition, huds) == 0x268) ? 1 : -1];
typedef char unit_definition_offset_grenade_velocity[(offsetof(unit_definition, grenade_velocity) == 0x280) ? 1 : -1];
typedef char unit_definition_offset_grenade_type[(offsetof(unit_definition, grenade_type) == 0x284) ? 1 : -1];
typedef char unit_definition_offset_seats[(offsetof(unit_definition, seats) == 0x2a0) ? 1 : -1];
typedef char unit_definition_offset_boost_peak_power[(offsetof(unit_definition, boost_peak_power) == 0x2d0) ? 1 : -1];
typedef char unit_definition_offset_boost_fall_time[(offsetof(unit_definition, boost_fall_time) == 0x2dc) ? 1 : -1];

typedef char unit_definition_acceleration_offset[(offsetof(unit_definition, acceleration_scale) == 0x14) ? 1 : -1];
typedef char unit_definition_child_offset[(offsetof(unit_definition, crate_object_reference.index) == 0x50) ? 1 : -1];
typedef char unit_definition_object_flags_offset[(offsetof(unit_definition, object_flags) == 2) ? 1 : -1];

typedef char unit_definition_gunner_character_offset[(offsetof(unit_definition, automatic_spawn_character.index) == 0x1ac) ? 1 : -1];

typedef char unit_definition_soft_ping_minimum_interrupt_time_offset[(offsetof(unit_definition, soft_ping_minimum_interrupt_time) == 0x178) ? 1 : -1];
typedef char unit_definition_hard_ping_minimum_interrupt_time_offset[(offsetof(unit_definition, hard_ping_minimum_interrupt_time) == 0x180) ? 1 : -1];

typedef char unit_definition_blip_size_offset[(offsetof(unit_definition, blip_type) == 0x258) ? 1 : -1];

typedef char unit_sweetener_offset[(offsetof(unit_definition, sweetener_size) == 0x1a) ? 1 : -1];
typedef char unit_material_effects_offset[(offsetof(unit_definition, material_effects.index) == 0x8c) ? 1 : -1];
typedef char unit_smash_damage_offset[(offsetof(unit_definition, obstacle_smash_damage.index) == 0x254) ? 1 : -1];

typedef char unit_definition_metagame_offset[(offsetof(unit_definition, campaign_metagame_bucket_block) == 0x100) ? 1 : -1];

typedef char unit_dive_distance_offset[(offsetof(unit_definition, dive_distance) == 0x190) ? 1 : -1];

typedef char unit_definition_boarding_melee_damage_index_offset[(offsetof(unit_definition, boarding_melee_damage.index) == 0x1f4) ? 1 : -1];
typedef char unit_definition_boarding_melee_response_index_offset[(offsetof(unit_definition, boarding_melee_response.index) == 0x204) ? 1 : -1];
typedef char unit_definition_eviction_melee_damage_index_offset[(offsetof(unit_definition, eviction_melee_damage.index) == 0x214) ? 1 : -1];
typedef char unit_definition_landing_melee_damage_index_offset[(offsetof(unit_definition, landing_melee_damage.index) == 0x234) ? 1 : -1];
typedef char unit_definition_flurry_melee_damage_index_offset[(offsetof(unit_definition, flurry_melee_damage.index) == 0x244) ? 1 : -1];
typedef char unit_definition_emp_disabled_effect_index_offset[(offsetof(unit_definition, emp_disabled_effect.index) == 0x2bc) ? 1 : -1];
typedef char unit_definition_exit_and_detach_damage_index_offset[(offsetof(unit_definition, exit_and_detach_damage.index) == 0x2f8) ? 1 : -1];
typedef char unit_definition_exit_and_detach_weapon_index_offset[(offsetof(unit_definition, exit_and_detach_weapon.index) == 0x308) ? 1 : -1];
typedef char unit_definition_size[(sizeof(unit_definition) == 0x30c) ? 1 : -1];
typedef char unit_definition_integrated_light_offset[(offsetof(unit_definition, integrated_light_toggle_effect) == 0x10c) ? 1 : -1];
typedef char unit_definition_feign_death_offset[(offsetof(unit_definition, feign_death_threshold) == 0x188) ? 1 : -1];
typedef char unit_definition_spawn_throw_velocity_offset[(offsetof(unit_definition, spawn_throw_velocity) == 0x1b4) ? 1 : -1];
typedef char unit_definition_postures_offset[(offsetof(unit_definition, postures) == 0x25c) ? 1 : -1];
typedef char unit_definition_dialogue_variants_offset[(offsetof(unit_definition, dialogue_variants) == 0x274) ? 1 : -1];
typedef char unit_definition_boost_collision_offset[(offsetof(unit_definition, boost_collision_damage) == 0x2c0) ? 1 : -1];
typedef char unit_definition_lipsync_offset[(offsetof(unit_definition, lipsync_interpolation_weight) == 0x2e4) ? 1 : -1];

#endif // UNITS_UNIT_DEFINITIONS_H
