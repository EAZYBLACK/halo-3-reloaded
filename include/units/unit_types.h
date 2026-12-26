#ifndef UNITS_UNIT_TYPES_H
#define UNITS_UNIT_TYPES_H

#include "cseries/cseries_wrapped.h"
#include "math/real_math_types.h"
#include "objects/object_reference_types.h"
#include "objects/object_types.h"
#include "game/game_types.h"
#include "units/unit_control.h"
#include "units/unit_passenger_iterator.h"
#include "units/unit_seat.h"
#include "objects/object_datum.h"
#include "ai/sector_ref.h"

// bits of s_player_control_input::unit_control_flags, _unit_datum::control_flags, player_action::control_flags
enum
{
    _unit_control_crouch_modifier_bit = 0,
    _unit_control_jump_bit,
    _unit_control_vision_mode_bit,
    _unit_control_exact_facing_bit,
    _unit_control_use_equipment_bit,
    _unit_control_melee_attack_bit,
    _unit_control_melee_lunge_bit,
    _unit_control_lean_left_bit,
    _unit_control_lean_right_bit,
    _unit_control_lunge_bit,
    _unit_control_cheat_jetpack_bit,
    _unit_control_boost_bit,
    _unit_control_turn_boost_bit,
    _unit_control_phantoms_active_bit,
    _unit_control_e_brake_bit,
    _unit_control_lower_weapon_bit = 14,
    _unit_control_gaze_bit,
    _unit_control_lock_facing_to_aiming_bit,
    _unit_control_walk_bit,
    _unit_control_primary_weapon_primary_trigger_bit,
    _unit_control_primary_weapon_secondary_trigger_bit,
    _unit_control_primary_weapon_predicted_primary_trigger_bit,
    _unit_control_primary_weapon_predicted_secondary_trigger_bit,
    _unit_control_primary_weapon_power_toggle_bit,
    _unit_control_secondary_weapon_primary_trigger_bit,
    _unit_control_secondary_weapon_secondary_trigger_bit,
    _unit_control_secondary_weapon_predicted_primary_trigger_bit,
    _unit_control_secondary_weapon_predicted_secondary_trigger_bit,
    _unit_control_secondary_weapon_power_toggle_bit,
    _unit_control_throw_grenade_bit,
    _unit_control_reload_primary_bit,
    _unit_control_reload_secondary_bit,
    _unit_control_tertiary_weapon_bit
};

enum e_unit_map_editor_helper_flags { _unit_map_editor_detached_from_world };
enum e_unit_control_context { _unit_control_context_0 };

enum e_unit_flags
{
    _unit_controllable_bit = 0,
    _unit_actively_controlled_bit,  // unit_set_actively_controlled sets it; update_control reports driver+gunner updated; died clears it
    _unit_exact_facing_bit,
    _unit_active_camouflaged_bit,  // simulation_game_units: the unit state's active_camouflage_active mirrors this bit
    _unit_super_camouflaged_bit,  // unit_active_camouflage_enable(hold) sets it; the fade update holds the secondary fade at 1 while set
    _unit_ignore_hard_pings_bit,
    _unit_placed_here_dead_bit,  // unit_place sets it when scenario flags&1 kills the unit at spawn (no readers in tree)
    _unit_ignored_by_actors_bit,
    _unit_preferred_target_bit,
    _unit_no_falling_damage_bit,
    _unit_active_camo_cheat_enabled_bit,
    _unit_aim_without_turning_bit,
    _unit_not_enterable_by_player_bit,  // unit_place sets it from scenario flags&4; consider_nearby_seats ignores such targets for players
    _unit_spawned_actors_bit,
    _unit_vision_mode_on_bit,
    _unit_doesnt_drop_items_bit,
    _unit_desires_tight_camera_track,
    _unit_cannot_blink_bit,
    _unit_impervious_bit,
    _unit_suspended_bit,
    _unit_running_blindly_bit,  // unit_start_running_blindly sets it; update_control runs the blind-steering branch while set
    _unit_possessed_by_recording_bit,  // update_control skips the driver-control copy while set (no setters in tree)
    _unit_crouching_bit,  // mirrors control flag 0 (crouch); vehicles read it as the descend input
    _unit_enable_eye_tracking,
    _unit_acceleration_prevent_actions_bit,  // seat_acceleration_update sets it past the stun threshold; actions blocks actions while set
    _unit_acceleration_detach_unit_bit,  // seat_acceleration_update sets it past the eject threshold; update submits _action_vehicle_exit_immediate
    _unit_acceleration_clear_bit,
    _unit_integrated_light_on_bit,  // update_vision_mode toggles it with the arbiter sound and timer; died clears it for players
    _unit_velocity_exceeds_motion_sensor_threshold_bit,
    _unit_only_takes_damage_from_players_team_bit,
    _unit_doesnt_auto_openclose
};

// bits of _unit_datum::ai_flags
enum e_unit_ai_flags
{
    _unit_ai_pathfinding_attached_bit = 0,
    _unit_ai_destroyed_when_no_driver_bit
};

// values of _unit_datum::special_death_type, s_simulation_damage_aftermath_event_data::special_death_type, s_damage_response_data::special_death_type
enum e_object_damage_aftermath_special_damage_type
{
    _object_damage_aftermath_special_damage_type_none = 0,
    _object_damage_aftermath_special_damage_type_headshot,
    _object_damage_aftermath_special_damage_type_melee,
    _object_damage_aftermath_special_damage_type_shotgun,
    _object_damage_aftermath_special_damage_type_collision,
    k_object_damage_aftermath_special_damage_type_count
};

// values of _unit_datum::delayed_damage_category, damage_definition::category
enum
{
    _damage_category_none = 0,
    _damage_category_falling,
    _damage_category_bullet,
    _damage_category_grenade,
    _damage_category_highexplosive,
    _damage_category_sniper,
    _damage_category_melee,
    _damage_category_flame,
    _damage_category_mountedweapon,
    _damage_category_vehicle,
    _damage_category_plasma,
    _damage_category_needle,
    _damage_category_shotgun,
    NUMBER_OF_DAMAGE_CATEGORIES
};

// Unit state following object_datum.
struct _unit_datum {
    object_header_block_reference motor_tasks; // (unit_animation: object_header_block_get(unit, &unit->motor_tasks))
    union {
        object_header_block_reference motor_state;
        struct {
            short motor_state_size;
            union {
                short motor_offset;
                short motor_state_offset;
            };
        };
    };
    union {
        object_header_block_reference action;
        struct {
            short action_size;
            short action_offset;
        };
    };
    long actor_index;
    long simulation_actor_index;
    union {
        unsigned long unit_flags;
        unsigned short unit_flags_words[2];
        unsigned char unit_flags_bytes[4];
        c_flags_no_init<e_unit_flags, unsigned long, 31> m_unit_flags;
    };
    e_game_team team_index;
    long player_index;
    long last_player_index;
    long game_time_at_last_unit_effect;
    unsigned long control_flags;
    long desired_animation_seat;
    union { real_vector3d facing_vector; real_vector3d desired_facing_vector; };
    real_vector3d desired_aiming_vector;
    union
    {
        real_vector3d aiming_vector;
        real_point3d aiming_vector_as_point;
    };
    real_vector3d aiming_velocity;
    real_vector3d desired_looking_vector;
    union {
        real_vector3d looking_vector;
        real_vector2d facing;
    };
    real_vector3d looking_velocity;
    real_point3d gaze_position;
    real_vector3d throttle;
    real_vector3d animation_throttle;
    union {
        unsigned char control_context_identifier;
        c_flags_no_init<e_unit_control_context, unsigned char, 8> control_context;
    };
    signed char aiming_speed;
    signed char special_death_type;
    char pad20b;
    float primary_trigger;
    float secondary_trigger;
    s_aim_assist_targeting_result aim_assist_data;
    long persistent_control_timer;
    unsigned long persistent_control_flags;
    signed char weapon_drop_delay_ticks;
    signed char left_eye_node;
    signed char right_eye_node;
    unsigned char horizontal_aiming_change;
    unsigned char primary_fire_timer;
    unsigned char secondary_fire_timer;
    short parent_seat_index;
    float ambient_illumination;
    float self_illumination;
    float mouth_aperture;
    float mouth_time;
    union {
        s_unit_weapon_set current_weapon_set;
        // simulation_request_pickup_weapon transfers the complete set in one word.
        unsigned long current_weapon_set_storage;
        struct {
            short weapon_set_identifier;
            union {
                struct {
                    signed char current_weapon_index;
                    union { signed char desired_weapon_index; signed char secondary_weapon_index; };
                };
                signed char current_weapon_indices[2];
            };
        };
    };
    union {
        s_unit_weapon_set desired_weapon_set;
        unsigned long desired_weapon_set_storage; // Complete 4-byte transfer used by simulation updates.
        struct {
            short desired_weapon_set_identifier;
            union {
                signed char desired_weapon_indices[2];
                signed char hidden_weapon_index;
            };
        };
    };
    long weapon_object_indices[4];
    long weapon_last_used_at_game_time[4];
    long equipment_object_index;
    long equipment_pickup_time;
    short last_unit_effect_type;
    signed char current_grenade_index;
    signed char desired_grenade_index;
    signed char grenade_counts[4];
    signed char current_zoom_level;
    signed char desired_zoom_level;
    char seat_acceleration_update_countdown;
    unsigned char aiming_change;
    long weapon_control_last_active_time;
    long motion_control_unit_index;
    long weapon_control_unit_index;
    long last_vehicle_index;
    long game_time_at_last_vehicle_exit;
    short fake_squad_index;
    union {
        unsigned char impulse_vehicle_from_seat_ticks;             // PC port: aliased with seat_impulse_ticks counter (>1)
        signed char seat_impulse_ticks;
    };
    // Enabled seat-acceleration definitions, one bit per definition.
    signed char seat_power_valid_flags;
    union {
        float seat_power[2];
        float throttle_scale;
    };
    float integrated_light_power;
    float integrated_light_battery;
    float integrated_night_vision_power;
    real_vector3d seat_acceleration;
    real_point3d seat_acceleration_memory[6];
    short seat_acceleration_memory_index;
    long last_seat_acceleration_reset_from_warping_time;
    union {
        short predicted_seat_index;
        short predicted_vehicle_seat_index;
    };
    short pad31e;
    long predicted_vehicle_index;
    long predicted_player_index;
    long predicted_simulation_actor_index;
    union { long predicted_simulation_actor_squad_index; long simulation_actor_squad_index; };
    long predicted_simulation_actor_fire_team_index;
    union { long predicted_simulation_actor_starting_location_index; long simulation_actor_starting_location_index; };
    unit_predicted_weapon_state predicted_weapon_state[4];
    union { float active_camouflage; float active_camo_regrowth; };
    union { float active_camouflage_maximum; float active_camo_maximum; };
    float active_camouflage_super_amount;
    float active_camouflage_regrowth;
    c_flags_no_init<e_unit_map_editor_helper_flags, unsigned char, 1> map_editor_helper_flags;
    short emp_timer;
    short emp_campaign_metagame_timer;
    short pad36e;
    union { float crouch_amount; float crouch; };                        // (motor_system_biped)
    unsigned short delayed_damage_category;
    short delayed_damage_timer;
    float delayed_damage_peak;
    long delayed_damage_owner_object_index;
    long flaming_death_attacker_object_index;
    float run_blindly_angle;
    float run_blindly_angular_velocity;
    long time_of_death;
    float movement_stun;
    short movement_stun_ticks;
    short killing_spree_count;
    long killing_spree_last_time;
    unit_attacker attackers[4];
    unsigned char attacker_damage_reporting_infos[4];
    float boost_time;
    float boost_dead_time;
    long last_enemies_moving_nearby_tick;
    long last_damaged_tick;
    // First contact tick in the current soft-ceiling damage interval.
    long last_in_soft_kill_volume_time;
    long last_in_phantom_volume_time;
    object_header_block_reference animation_storage; // (s_unit_animation: unit_animation reads it, hs_function called its offset animation_storage_offset)
    union {
        object_header_block_reference speech_storage;
        struct { short speech_storage_size; short speech_storage_offset; };
    };
    unsigned long ai_flags;
    c_sector_ref ai_sector;            // (March unit_get_pathfinding_get_attached_sector; valid while flags400 bit 0 is set)
    long debug_unit_input[16];
};

typedef char unit_types_seat_power_offset[(offsetof(_unit_datum, seat_power) == 0x14c) ? 1 : -1];
typedef char unit_types_game_time_at_last_unit_effect_offset[(offsetof(_unit_datum, game_time_at_last_unit_effect) == 0x24) ? 1 : -1];
typedef char unit_types_last_unit_effect_type_offset[(offsetof(_unit_datum, last_unit_effect_type) == 0x128) ? 1 : -1];
typedef char unit_types_secondary_camouflage_fade_offset[(offsetof(_unit_datum, active_camouflage_super_amount) == 0x200) ? 1 : -1];
typedef char unit_types_last_damaged_tick_offset[(offsetof(_unit_datum, last_damaged_tick) == 0x28c) ? 1 : -1];

// Biped, vehicle and giant state follows this common unit state.
struct unit_datum {
    object_datum object;
    _unit_datum unit;
};
typedef unit_datum s_unit_datum;

typedef char unit_types_last_vehicle_offset[(offsetof(unit_datum, unit.last_vehicle_index) == 0x2a0) ? 1 : -1];
typedef char unit_types_last_vehicle_exit_offset[(offsetof(unit_datum, unit.game_time_at_last_vehicle_exit) == 0x2a4) ? 1 : -1];
typedef char unit_types_seat_impulse_ticks_offset[(offsetof(unit_datum, unit.seat_impulse_ticks) == 0x2aa) ? 1 : -1];
typedef char unit_types_seat_power_valid_flags_offset[(offsetof(_unit_datum, seat_power_valid_flags) == 0x14b) ? 1 : -1];
typedef char unit_types_last_in_soft_kill_volume_time_offset[(offsetof(_unit_datum, last_in_soft_kill_volume_time) == 0x290) ? 1 : -1];

typedef char unit_types_desired_weapon_storage_offset[(offsetof(unit_datum, unit.desired_weapon_set_storage) == 0x25c) ? 1 : -1];

typedef char unit_types_current_weapon_storage_offset[(offsetof(unit_datum, unit.current_weapon_set_storage) == 0x258) ? 1 : -1];

typedef char unit_types_size_unit_datum[(sizeof(unit_datum) == 0x448) ? 1 : -1];
typedef char unit_types_offset_unit[(offsetof(unit_datum, unit) == 0x160) ? 1 : -1];
typedef char unit_types_offset_time_of_death[(offsetof(unit_datum, unit.time_of_death) == 0x38c) ? 1 : -1];
typedef char unit_types_offset_time_of_death[(offsetof(unit_datum, unit.time_of_death) == 0x38c) ? 1 : -1];
typedef char unit_types_offset_player_index[(offsetof(unit_datum, unit.player_index) == 0x17c) ? 1 : -1];
typedef char unit_types_offset_seat_acceleration[(offsetof(unit_datum, unit.seat_acceleration) == 0x2c0) ? 1 : -1];
typedef char unit_types_offset_acceleration_history[(offsetof(unit_datum, unit.seat_acceleration_memory) == 0x2cc) ? 1 : -1];
typedef char unit_types_offset_acceleration_cursor[(offsetof(unit_datum, unit.seat_acceleration_memory_index) == 0x314) ? 1 : -1];
typedef char unit_types_offset_acceleration_reset[(offsetof(unit_datum, unit.last_seat_acceleration_reset_from_warping_time) == 0x318) ? 1 : -1];
typedef char unit_types_offset_motor_state[(offsetof(unit_datum, unit.motor_state) == 0x164) ? 1 : -1];
typedef char unit_types_offset_action[(offsetof(unit_datum, unit.action) == 0x168) ? 1 : -1];
typedef char unit_types_offset_mouth_aperture[(offsetof(unit_datum, unit.mouth_aperture) == 0x250) ? 1 : -1];
typedef char unit_types_offset_ambient_illumination[(offsetof(unit_datum, unit.ambient_illumination) == 0x248) ? 1 : -1];
typedef char unit_types_offset_self_illumination[(offsetof(unit_datum, unit.self_illumination) == 0x24c) ? 1 : -1];
typedef char unit_types_offset_mouth_time[(offsetof(unit_datum, unit.mouth_time) == 0x254) ? 1 : -1];
typedef char unit_types_offset_map_editor_helper_flags[(offsetof(unit_datum, unit.map_editor_helper_flags) == 0x368) ? 1 : -1];
typedef char unit_types_offset_emp_timer[(offsetof(unit_datum, unit.emp_timer) == 0x36a) ? 1 : -1];
typedef char unit_types_offset_flaming_death_attacker[(offsetof(unit_datum, unit.flaming_death_attacker_object_index) == 0x380) ? 1 : -1];
typedef char unit_types_offset_time_of_death[(offsetof(unit_datum, unit.time_of_death) == 0x38c) ? 1 : -1];
typedef char unit_types_offset_last_nearby_enemies[(offsetof(unit_datum, unit.last_enemies_moving_nearby_tick) == 0x3e8) ? 1 : -1];
typedef char unit_types_offset_last_phantom_volume[(offsetof(unit_datum, unit.last_in_phantom_volume_time) == 0x3f4) ? 1 : -1];
typedef char unit_types_offset_debug_unit_input[(offsetof(unit_datum, unit.debug_unit_input) == 0x408) ? 1 : -1];

typedef char unit_types_offset_persistent_control[(offsetof(unit_datum, unit.persistent_control_timer) == 0x238) ? 1 : -1];
typedef char unit_types_offset_dialogue[(offsetof(unit_datum, unit.speech_storage) == 0x3fc) ? 1 : -1];

typedef char unit_desired_aiming_offset[(offsetof(unit_datum, unit.desired_aiming_vector) == 0x19c) ? 1 : -1];
typedef char unit_desired_looking_offset[(offsetof(unit_datum, unit.desired_looking_vector) == 0x1c0) ? 1 : -1];

typedef char control_context_identifier_offset[(offsetof(unit_datum, unit.control_context_identifier) == 0x208) ? 1 : -1];
typedef char unit_movement_stun_offset[(offsetof(unit_datum, unit.movement_stun) == 0x390) ? 1 : -1];

typedef char unit_flags_byte_offset[(offsetof(unit_datum, unit.unit_flags_bytes) == 0x174) ? 1 : -1];

typedef char unit_types_offset_animation_throttle[(offsetof(unit_datum, unit.animation_throttle) == 0x1fc) ? 1 : -1];

typedef char unit_flags_words_offset[(offsetof(unit_datum, unit.unit_flags_words) == 0x174) ? 1 : -1];

typedef char unit_boost_time_offset[(offsetof(unit_datum, unit.boost_time) == 0x3e0) ? 1 : -1];
typedef char unit_boost_dead_time_offset[(offsetof(unit_datum, unit.boost_dead_time) == 0x3e4) ? 1 : -1];

#endif // UNITS_UNIT_TYPES_H

