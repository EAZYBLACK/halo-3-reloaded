#ifndef UNITS_ACTION_REQUEST_H
#define UNITS_ACTION_REQUEST_H

#include <stddef.h>

#include "ai/interaction_target.h"
#include "math/real_math_types.h"
#include "units/motor_enums.h"
#include "units/weapon_addition_method_types.h"

// values of action_request::melee_prediction_type, s_simulation_unit_melee_initiate_event_data::melee_prediction_type
enum
{
    _unit_melee_prediction_local = 0,
    _unit_melee_prediction_client,
    _unit_melee_prediction_remote,
    k_unit_melee_prediction_type_count
};

// values of action_request::melee_player_type, s_simulation_unit_melee_initiate_event_data::player_melee_type
enum
{
    _unit_melee_player_type_none = 0,
    _unit_melee_player_type_strike,
    _unit_melee_player_type_dash,
    _unit_melee_player_type_lunge_unaimed,
    k_unit_melee_player_type_count
};

// values of action_request::melee_direction
enum
{
    _unit_melee_direction_front = 0,
    _unit_melee_direction_back,
    _unit_melee_direction_offhand,
    _unit_melee_direction_tackle,
    _unit_melee_direction_left,
    _unit_melee_direction_right,
    k_unit_melee_direction_count
};

// What a character is asked to do: the action, then the details that action needs.
struct action_request {
    e_action type;
    union {
        // Weapons, grenades and equipment.
        struct { bool force_immediate_switch, force_immediate_interrupt, switch_silently; } weapon_switch;
        struct { bool dont_ready_next_weapon, suppress_network_event; } weapon_drop;
        struct { long weapon_index; e_weapon_addition_method add_weapon_mode; } weapon_pickup;
        struct { long player_index; } weapon_trade;
        struct { bool to_weapon_up; } weapon_draw;
        struct { long equipment_index; } equipment_pickup;
        struct {
            bool network_predicted;
            bool network_throw_immediate;
            bool network_death_grenade;        // dropped by someone who died holding it

            real_point3d network_aiming_origin;
            real_vector3d network_aiming_vector;
        } grenade;
        struct {
            long spawner_object_definition_index;
            bool network_predicted;
            bool network_throw_immediate;
            bool network_death_equipment;

            real_point3d network_aiming_origin;
            real_vector3d network_aiming_vector;
        } equipment;

        // Melee and smashing.
        struct { short melee_direction; bool align_facing; real_vector2d alignment_vector; } melee_ai;
        struct {
            short melee_player_type;
            short melee_prediction_type;
            bool ignore_melee_suppression_timer;
            bool target_unit_override;
            long target_unit_index;
        } melee_player;
        struct { short smash_direction, smash_blind; long object_index; } smash;

        // Vehicles.
        struct { long vehicle_index; short seat_index; bool immediate, force_entry; } vehicle_enter;
        struct { bool exit_to_standing, detach; } vehicle_exit;
        struct { bool exit_to_standing, detach; } vehicle_exit_and_detach;
        struct { bool kill, immediate; } vehicle_ejection;
        struct { long flipper_unit_index; } vehicle_flip;
        struct { bool immediate, startup_only; } vehicle_open_or_close;
        struct { bool immediate; } takeoff;
        struct { bool alignment_valid; real_vector3d alignment; } deploy_turret;

        // Getting about.
        struct { real_point3d position; real_vector2d alignment; bool immediate; } climb_attach;
        struct { short type; real_vector3d alignment; real_point3d point; } climb_detach;
        struct { real_point3d point; real_vector3d alignment; short corner_type; } wall_lean;
        struct { real_point3d point; real_vector3d alignment; c_interaction_target target; } vault;
        struct { real_point3d point; real_vector3d alignment; c_interaction_target target; } hoist;
        struct { short perch_type; real_point3d point; real_vector3d alignment; } perch;
        struct { real_point3d target_point; } perch_jump;
        struct { real_point3d point; real_vector3d alignment; } land;
        struct { real_point3d destination; real_vector3d normal; } leap;
        struct { real_vector3d arrival_velocity; real_vector3d normal; } leap_recovery;
        struct { bool align_facing; real_vector2d alignment_vector; bool boosted; } jump;
        struct { bool phase_destination_valid; real_point3d phase_destination; float time; } surge;
        struct { real_point3d phase_destination; float time; } phase;

        // Animations and reactions.
        struct {
            signed char interpolation_type;
            bool valid_alignment;
            long animation;
            real_vector3d alignment;
            bool disallow_default_mode;
        } ai_impulse;
        struct { signed char ping_type, damage_part; real_vector3d incoming_direction; bool incoming_direction_valid; } ping;
        struct {
            real_point3d point;
            real_vector3d alignment;
            bool point_and_alignment_valid;
            long mode_name;
            bool immediate, use_posture_physics;
        } posture;
        struct { bool patrol_exit, immediate; } posture_exit;
        struct {
            long animation_graph_index;
            long animation_name_id;
            bool interpolate;
            bool hold_last_frame;

            long relative_object_index;
            bool enable_looping;
            bool alignment_and_position_valid;

            real_point3d position;
            real_vector3d alignment;
            bool animate_to_death;
        } custom_animation;

        // The Flood and the rest of the AI.
        struct { long target_mover_index; short ticks; } infect;
        struct { long attacker_mover_index; } get_infected;
        struct { short thrash_ticks, type; } resurrect;
        struct {
            long character_definition_index;
            long muffin_definition_index;
            bool propagate;
            bool morph_to_pending;
            signed char target_form;
            bool hostile;
        } morph;
        struct { signed char source_form; } morph_arrival;
        struct { short squad_index, fire_team_index, starting_location_index; } emit_ai;
        struct { bool stow_weapon; } berserk;
    };
};

typedef char action_request_size[(sizeof(action_request) == 0x34) ? 1 : -1];
typedef char action_request_payload_offset[(offsetof(action_request, weapon_switch) == 4) ? 1 : -1];
typedef char action_request_grenade_origin_offset[(offsetof(action_request, grenade.network_aiming_origin) == 0x8) ? 1 : -1];
typedef char action_request_grenade_vector_offset[(offsetof(action_request, grenade.network_aiming_vector) == 0x14) ? 1 : -1];
typedef char action_request_equipment_origin_offset[(offsetof(action_request, equipment.network_aiming_origin) == 0xc) ? 1 : -1];
typedef char action_request_equipment_vector_offset[(offsetof(action_request, equipment.network_aiming_vector) == 0x18) ? 1 : -1];
typedef char action_request_melee_ai_alignment_offset[(offsetof(action_request, melee_ai.alignment_vector) == 0x8) ? 1 : -1];
typedef char action_request_melee_player_target_offset[(offsetof(action_request, melee_player.target_unit_index) == 0xc) ? 1 : -1];
typedef char action_request_smash_object_offset[(offsetof(action_request, smash.object_index) == 0x8) ? 1 : -1];
typedef char action_request_vehicle_enter_seat_offset[(offsetof(action_request, vehicle_enter.seat_index) == 0x8) ? 1 : -1];
typedef char action_request_deploy_turret_alignment_offset[(offsetof(action_request, deploy_turret.alignment) == 0x8) ? 1 : -1];
typedef char action_request_climb_attach_immediate_offset[(offsetof(action_request, climb_attach.immediate) == 0x18) ? 1 : -1];
typedef char action_request_climb_detach_point_offset[(offsetof(action_request, climb_detach.point) == 0x14) ? 1 : -1];
typedef char action_request_wall_lean_corner_offset[(offsetof(action_request, wall_lean.corner_type) == 0x1c) ? 1 : -1];
typedef char action_request_hoist_target_offset[(offsetof(action_request, hoist.target) == 0x1c) ? 1 : -1];
typedef char action_request_perch_point_offset[(offsetof(action_request, perch.point) == 0x8) ? 1 : -1];
typedef char action_request_leap_normal_offset[(offsetof(action_request, leap.normal) == 0x10) ? 1 : -1];
typedef char action_request_jump_alignment_offset[(offsetof(action_request, jump.alignment_vector) == 0x8) ? 1 : -1];
typedef char action_request_jump_boosted_offset[(offsetof(action_request, jump.boosted) == 0x10) ? 1 : -1];
typedef char action_request_surge_time_offset[(offsetof(action_request, surge.time) == 0x14) ? 1 : -1];
typedef char action_request_ai_impulse_alignment_offset[(offsetof(action_request, ai_impulse.alignment) == 0xc) ? 1 : -1];
typedef char action_request_ai_impulse_default_mode_offset[(offsetof(action_request, ai_impulse.disallow_default_mode) == 0x18) ? 1 : -1];
typedef char action_request_ping_direction_offset[(offsetof(action_request, ping.incoming_direction) == 0x8) ? 1 : -1];
typedef char action_request_posture_mode_offset[(offsetof(action_request, posture.mode_name) == 0x20) ? 1 : -1];
typedef char action_request_custom_animation_object_offset[(offsetof(action_request, custom_animation.relative_object_index) == 0x10) ? 1 : -1];
typedef char action_request_custom_animation_position_offset[(offsetof(action_request, custom_animation.position) == 0x18) ? 1 : -1];
typedef char action_request_morph_flags_offset[(offsetof(action_request, morph.propagate) == 0xc) ? 1 : -1];
typedef char action_request_morph_target_form_offset[(offsetof(action_request, morph.target_form) == 0xe) ? 1 : -1];
typedef char action_request_emit_ai_location_offset[(offsetof(action_request, emit_ai.starting_location_index) == 8) ? 1 : -1];

#endif // UNITS_ACTION_REQUEST_H
