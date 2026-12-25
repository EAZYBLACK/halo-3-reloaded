#ifndef UNITS_ACTION_REQUEST_H
#define UNITS_ACTION_REQUEST_H

#include <stddef.h>

#include "math/real_math_types.h"

struct s_action_hoist_reference {
    long object_index;
    long interaction_type;
};

struct action_request {
    union {
        long action;
        long type;
    };
    union {
        char payload[0x30];
        char data[0x30];
        struct { bool alignment_valid; real_vector3d alignment; } deploy;
        struct {
            union { long unit_index; long target_index; };
            short seat_index;
            bool immediate_entry;
            bool force_entry;
        };
        struct {
            union {
                long weapon;
                struct { bool immediate; bool simulated; bool force; };
            };
            union {
                long mode;
                struct {
                    real_point3d network_aiming_origin;
                    real_vector3d network_aiming_vector;
                } grenade;
            };
        };
        struct { short squad_index, fire_team_index, starting_location_index; } emit_ai;
        struct { short direction, smash_blind; long smash_object_index; long target_unit_index; } melee;
        struct { short melee_direction; bool align_facing; real_vector2d alignment_vector; } melee_ai;
        struct { short melee_player_type, melee_prediction_type; unsigned char ignore_melee_suppression_timer, target_unit_override; long target_unit_index; } melee_player;
        struct {
            short thrash_ticks;
            short type;
        } resurrect;
        struct { long value; short index; char mode; bool flag; } update;
        struct { unsigned char a, b; } bytes;
        struct { long vehicle_index; short seat_index; bool immediate; bool force_entry; } seat;
        struct { long vehicle_index; short seat_index; bool immediate; bool force_entry; } enter_vehicle;
        struct {
            long character_definition_index;
            long muffin_definition_index;
            bool propagate;
            bool morph_to_pending;
            signed char target_form;
            bool hostile;
        } initial_animation;
        struct { unsigned char flag; unsigned char value; } evict;
        struct { bool immediate; bool startup_only; } open;
        struct { bool exit_to_standing; bool detach; } exit_vehicle;
        // Replicated grenade initiation and equipment throw requests (actions 56/57).
        struct {
            bool network_predicted, network_throw_immediate, network_death_grenade;

            real_point3d network_aiming_origin;
            real_vector3d network_aiming_vector;
        } grenade_initiate;
        struct {
            long spawner_object_definition_index;
            bool network_predicted, network_throw_immediate, network_death_equipment;

            real_point3d network_aiming_origin;
            real_vector3d network_aiming_vector;
        } throw_item;
        struct { long target_mover_index; short ticks; } infection;
        struct { long equipment_index; } equipment_pickup;
        struct {
            long character_definition_index;
            long muffin_definition_index;
            union { bool propagate; unsigned char propagate_value; };
            bool morph_to_pending;
            union { char target_form; signed char target_form_signed; };
            bool hostile;
        } morph;
        // actor_impulse_submit (0x516ac0), action 42: an unnormalized flags byte at +0x18.
        struct { unsigned char interpolation_type, valid_alignment; long animation; real_vector3d alignment; unsigned char disallow_default_mode; } impulse;
        struct { char ping_type; bool has_vector; real_vector3d incoming_direction; bool incoming_direction_valid; } motor;
        struct { unsigned short perch_type; real_point3d point; real_vector3d alignment; } motion;
        struct { real_point3d position; real_vector3d velocity; unsigned short value; } vectors;
        struct { real_point3d position; real_vector2d alignment; bool immediate; } attach;
        struct { signed char interpolation_type; bool valid_alignment; long animation; real_point3d alignment; bool disallow_default_mode; } animation;
        struct { signed char phase_destination_valid; real_point3d phase_destination; float time; } surge;
        struct { real_point3d point; real_vector3d alignment; bool point_and_alignment_valid; long mode_name; bool immediate, use_posture_physics; } posture;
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
        } play;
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
        struct {
            real_point3d point;
            real_vector3d alignment;
            long target_hint_ref;
            bool target_object_interaction;
        } hint;
        // land, transient posture, hoist and phase requests; a jump request keeps its flag at +0x10
        struct {
            real_point3d position;
            union {
                real_vector3d alignment;
                unsigned char jump_boosted;
            };
        };
        struct { bool align_facing; union { real_point2d alignment_vector_as_point; real_vector2d alignment_vector; }; } jump;
        struct { real_vector3d arrival_velocity; real_vector3d normal; } leap_recovery;
        struct { real_point3d destination; real_vector3d normal; } leap_anticipation;
        struct { signed char ping_type, damage_part; real_vector3d incoming_direction; bool incoming_direction_valid; } ping;
        struct { real_point3d point; real_vector3d alignment; s_action_hoist_reference target; } hoist;
        struct { real_point3d phase_destination; float time; } phase;
        struct { real_point3d phase_destination; float time; } surge_finished;
        struct { short melee_player_type, melee_prediction_type; unsigned char ignore_melee_suppression_timer, target_unit_override; long target_unit_index; } command;
    };
};

typedef char action_request_grenade_network_predicted_offset[(offsetof(action_request, grenade_initiate.network_predicted) == 4) ? 1 : -1];
typedef char action_request_throw_network_predicted_offset[(offsetof(action_request, throw_item.network_predicted) == 8) ? 1 : -1];
typedef char action_request_target_offset[(offsetof(action_request, target_index) == 4) ? 1 : -1];

typedef char action_request_impulse_animation_offset[(offsetof(action_request, impulse.animation) == 8) ? 1 : -1];
typedef char action_request_impulse_alignment_offset[(offsetof(action_request, impulse.alignment) == 0xc) ? 1 : -1];
typedef char action_request_impulse_disallow_default_mode_offset[(offsetof(action_request, impulse.disallow_default_mode) == 0x18) ? 1 : -1];

typedef char action_request_morph_definition_offset[(offsetof(action_request, morph.character_definition_index) == 4) ? 1 : -1];
typedef char action_request_morph_widget_offset[(offsetof(action_request, morph.muffin_definition_index) == 8) ? 1 : -1];
typedef char action_request_morph_flags_offset[(offsetof(action_request, morph.propagate_value) == 0xc) ? 1 : -1];
typedef char action_request_morph_target_form_signed_offset[(offsetof(action_request, morph.target_form_signed) == 0xe) ? 1 : -1];
typedef char action_request_morph_team_offset[(offsetof(action_request, morph.hostile) == 0xf) ? 1 : -1];

typedef char action_request_emit_ai_offset[(offsetof(action_request, emit_ai.starting_location_index) == 8) ? 1 : -1];

typedef char action_request_size[(sizeof(action_request) == 0x34) ? 1 : -1];
typedef char action_request_vehicle_index_offset[(offsetof(action_request, enter_vehicle.vehicle_index) == 4) ? 1 : -1];
typedef char action_request_target_form_offset[(offsetof(action_request, initial_animation.target_form) == 0xe) ? 1 : -1];

typedef char action_request_deploy_alignment_layout[(offsetof(action_request, deploy.alignment) == 0x8) ? 1 : -1];
typedef char action_request_melee_ai_alignment_vector_layout[(offsetof(action_request, melee_ai.alignment_vector) == 0x8) ? 1 : -1];
typedef char action_request_melee_player_target_unit_index_layout[(offsetof(action_request, melee_player.target_unit_index) == 0xc) ? 1 : -1];
typedef char action_request_grenade_initiate_network_aiming_origin_layout[(offsetof(action_request, grenade_initiate.network_aiming_origin) == 0x8) ? 1 : -1];
typedef char action_request_throw_item_network_aiming_origin_layout[(offsetof(action_request, throw_item.network_aiming_origin) == 0xc) ? 1 : -1];
typedef char action_request_motor_incoming_direction_layout[(offsetof(action_request, motor.incoming_direction) == 0x8) ? 1 : -1];
typedef char action_request_motion_point_layout[(offsetof(action_request, motion.point) == 0x8) ? 1 : -1];
typedef char action_request_animation_alignment_layout[(offsetof(action_request, animation.alignment) == 0xc) ? 1 : -1];
typedef char action_request_surge_phase_destination_layout[(offsetof(action_request, surge.phase_destination) == 0x8) ? 1 : -1];
typedef char action_request_mode_name_mode_name_layout[(offsetof(action_request, posture.mode_name) == 0x20) ? 1 : -1];
typedef char action_request_play_relative_object_index_layout[(offsetof(action_request, play.relative_object_index) == 0x10) ? 1 : -1];
typedef char action_request_play_position_layout[(offsetof(action_request, play.position) == 0x18) ? 1 : -1];
typedef char action_request_custom_animation_relative_object_index_layout[(offsetof(action_request, custom_animation.relative_object_index) == 0x10) ? 1 : -1];
typedef char action_request_custom_animation_position_layout[(offsetof(action_request, custom_animation.position) == 0x18) ? 1 : -1];
typedef char action_request_jump_alignment_vector_as_point_layout[(offsetof(action_request, jump.alignment_vector_as_point) == 0x8) ? 1 : -1];
typedef char action_request_ping_incoming_direction_layout[(offsetof(action_request, ping.incoming_direction) == 0x8) ? 1 : -1];
typedef char action_request_command_target_unit_index_layout[(offsetof(action_request, command.target_unit_index) == 0xc) ? 1 : -1];
typedef char action_request_alignment_layout[(offsetof(action_request, alignment) == 0x10) ? 1 : -1];
typedef char action_request_jump_boosted_layout[(offsetof(action_request, jump_boosted) == 0x10) ? 1 : -1];

#endif // UNITS_ACTION_REQUEST_H
