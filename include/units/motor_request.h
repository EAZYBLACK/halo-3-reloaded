#ifndef UNITS_MOTOR_REQUEST_H
#define UNITS_MOTOR_REQUEST_H

#include <stddef.h>

#include "math/real_math_types.h"
#include "units/motor_enums.h"

enum e_action_hoist;

// values of c_motor_request::resurrection_type
enum
{
    _resurrect_type_none = 0,
    _resurrect_type_front,
    _resurrect_type_back,
    _resurrect_type_infect_front,
    _resurrect_type_infect_back,
    k_resurrect_type_count
};

// values of c_motor_request::corner_type, firing_position::cornering_type, c_biped_bunker_state::m_bunker_type
enum
{
    _action_corner_none = 0,
    _action_corner_left,
    _action_corner_right,
    _action_bunker,
    k_action_corner_type_count
};

// values of c_motor_request::ping_type, s_damage_aftermath_result_data::ping_type, action_request::ping_type
enum
{
    _unit_ping_none = 0,
    _unit_ping_soft,
    _unit_ping_hard,
    _unit_ping_death_soft,
    _unit_ping_death = 3,
    _unit_ping_death_feigned,
    _unit_ping_death_airborne,
    _unit_ping_death_flying,
    _unit_ping_death_hard,
    k_unit_ping_count
};

// A task for the body: what to do, the action that asked for it, and the details that task needs.
class c_motor_request
{
public:
    enum e_force_relaxation_type
    {
        _force_relaxation_type_finish = 0,
        _force_relaxation_type_exit = 1,
        _force_relaxation_type_start = 2
    };

    // Task and payload are initialized by the setup operation.
    c_motor_request() : m_initialized(false), m_force(false) {}

    bool valid() const { return m_initialized; }
    bool force() const { return m_force; }
    void set_force(bool force) { m_force = force; }

    __forceinline void setup_jump(e_action action, const real_vector2d *alignment, bool boosted)
    {
        m_action = action;
        m_task = _motor_task_jump;
        if (alignment)
        {
            m_jump.alignment = *alignment;
            m_jump.alignment_valid = true;
        }
        else m_jump.alignment_valid = false;
        m_jump.boosted = boosted;
        m_initialized = true;
    }

    void setup_stun(e_action action)
    {
        m_action = action;
        m_task = _motor_task_stun;
        m_initialized = true;
    }

    void setup_accelerate(e_action action, const real_vector3d *acceleration)
    {
        m_action = action;
        m_task = _motor_task_accelerate;
        m_accelerate.acceleration = *acceleration;
        m_initialized = true;
    }

    __forceinline void setup_dash(e_action action, long target_unit_index, long ticks_until_attack, bool uber_dash)
    {
        m_action = action;
        m_task = _motor_task_dash;
        m_dash.target_unit_index = target_unit_index;
        m_dash.ticks_until_attack = ticks_until_attack;
        m_dash.uber_dash = uber_dash;
        m_initialized = true;
    }

    void setup_land(e_action action, const real_point3d *point, const real_vector3d *alignment, float landing_speed)
    {
        m_action = action;
        m_task = _motor_task_land;
        m_land.landing_speed = landing_speed;
        if (point && alignment)
        {
            m_land.point = *point;
            m_land.alignment = *alignment;
            m_land.anchor_valid = true;
        }
        else
        {
            m_land.anchor_valid = false;
        }
        m_initialized = true;
    }

    void setup_notify_physics_built()
    {
        m_action = _action_none;
        m_task = _motor_task_notify_physics_built;
        m_initialized = true;
    }

    void setup_force_airborne(e_action action)
    {
        m_action = action;
        m_task = _motor_task_force_airborne;
        m_initialized = true;
    }

    void setup_handle_simulation_warp(e_action action)
    {
        m_action = action;
        m_task = _motor_task_handle_simulation_warp;
        m_initialized = true;
    }

    void setup_force_relaxation_state(e_action action, e_force_relaxation_type force_relaxation_type, bool fixup_position)
    {
        m_action = action;
        m_task = _motor_task_force_relaxation_state;
        m_force_relaxation_state.force_relaxation_type = force_relaxation_type;
        m_force_relaxation_state.fixup_position = fixup_position;
        m_initialized = true;
    }

    void setup_force_heavy(e_action action, bool heavy)
    {
        m_action = action;
        m_task = _motor_task_force_heavy;
        m_heavy.heavy = heavy;
        m_initialized = true;
    }

    void setup_die(e_action action, bool immediate)
    {
        m_action = action;
        m_task = _motor_task_die;
        m_die.immediate = immediate;
        m_initialized = true;
    }

    __forceinline void setup_board(e_action action)
    {
        m_force = false;
        m_initialized = true;
        m_action = action;
        m_task = _motor_task_board;
    }

    void setup_exit(e_action action, bool attempt_idle_exit, bool exit_to_standing, bool exit_and_detach, bool immediate)
    {
        m_action = action;
        m_task = _motor_task_exit;
        m_exit.exit_to_standing = exit_to_standing;
        m_exit.immediate = immediate;
        m_exit.attempt_idle_exit = attempt_idle_exit;
        m_exit.exit_and_detach = exit_and_detach;
        m_initialized = true;
    }

    void setup_open(e_action action, bool immediate, bool startup_only)
    {
        m_action = action;
        m_task = _motor_task_open;
        m_open.immediate = immediate;
        m_open.startup_only = startup_only;
        m_initialized = true;
    }

    // weapon_config is an e_unit_weapon_config.
    void setup_weapon_animation(e_action action, long animation_name, long weapon_config, float interpolation_time)
    {
        m_action = action;
        m_task = _motor_task_weapon_animation;
        m_weapon_animation.animation_name = animation_name;
        m_weapon_animation.weapon_config = weapon_config;
        m_weapon_animation.interpolation_time = interpolation_time;
        m_initialized = true;
    }

    void setup_weapon_stow(e_action action)
    {
        m_action = action;
        m_task = _motor_task_weapon_stow;
        m_initialized = true;
    }

    void setup_weapon_draw(e_action action, bool to_weapon_up, bool immediate)
    {
        m_action = action;
        m_task = _motor_task_weapon_draw;
        m_weapon_draw.m_to_weapon_up = to_weapon_up;
        m_weapon_draw.m_immediate = immediate;
        m_initialized = true;
    }

    void setup_grenade(e_action action)
    {
        m_action = action;
        m_task = _motor_task_grenade;
        m_initialized = true;
    }

    __forceinline void setup_melee(e_action action, long melee_animation, const real_vector2d *alignment_vector, bool use_interpolation)
    {
        m_action = action;
        m_task = _motor_task_melee;
        m_melee.melee_animation = melee_animation;
        if (alignment_vector) { m_melee.alignment_vector = *alignment_vector; m_melee.alignment_valid = true; }
        else m_melee.alignment_valid = false;
        m_melee.use_interpolation = use_interpolation;
        m_initialized = true;
    }

    __forceinline void setup_ping(e_action action, signed char ping_type, signed char damage_part, short damage_direction,
        const real_vector3d *alignment_vector)
    {
        m_action = action;
        m_task = _motor_task_ping;
        m_ping.ping_type = ping_type;
        m_ping.damage_part = damage_part;
        m_ping.damage_direction = damage_direction;
        if (alignment_vector) { m_ping.alignment_valid = true; m_ping.alignment_vector = *alignment_vector; }
        else m_ping.alignment_valid = false;
        m_initialized = true;
    }

    __forceinline void setup_animation(e_action action, long mode_name, long animation_name, float interpolation_time,
        const real_vector3d *alignment, bool disallow_default_mode)
    {
        m_action = action;
        m_task = _motor_task_animation;
        m_animation.animation_name = animation_name;
        m_animation.mode_name = mode_name;
        m_animation.interpolation_time = interpolation_time;
        m_animation.disallow_default_mode = disallow_default_mode;
        if (alignment) { m_animation.alignment_valid = true; m_animation.alignment = *alignment; }
        else m_animation.alignment_valid = false;
        m_initialized = true;
    }

    __forceinline void setup_posture(e_action action, long mode_name, const real_point3d *point, const real_vector3d *alignment,
        bool immediate, bool use_posture_physics)
    {
        m_action = action;
        m_task = _motor_task_posture;
        m_posture.m_mode_name = mode_name;
        m_posture.m_point = *point;
        m_posture.m_alignment = *alignment;
        m_posture.m_immediate = immediate;
        m_posture.m_use_posture_physics = use_posture_physics;
        m_initialized = true;
    }

    __forceinline void setup_transient_posture(e_action action, long mode_name, long state_name, const real_point3d *position,
        const real_vector3d *alignment)
    {
        m_action = action;
        m_task = _motor_task_transient_posture;
        m_transient_posture.mode_name = mode_name;
        m_transient_posture.state_name = state_name;
        m_transient_posture.position = *position;
        m_transient_posture.alignment = *alignment;
        m_initialized = true;
    }

    __forceinline void setup_hoist(e_action action, e_action_hoist height, const real_point3d *position, const real_vector3d *alignment)
    {
        m_action = action;
        m_task = _motor_task_hoist;
        m_hoist.height = height;
        m_hoist.position = *position;
        m_hoist.alignment = *alignment;
        m_initialized = true;
    }

    __forceinline void setup_resurrect(e_action action, short resurrection_type, short resurrection_ticks)
    {
        m_action = action;
        m_task = _motor_task_resurrect;
        m_resurrect.resurrection_type = resurrection_type;
        m_resurrect.resurrection_ticks = resurrection_ticks;
        m_initialized = true;
    }

    __forceinline void setup_play_animation(e_action action, long animation_graph_index, long animation_name_id, bool interpolate,
        bool hold_last_frame, long relative_object_index, const real_point3d *position, const real_vector3d *alignment,
        bool enable_looping, bool animate_to_death)
    {
        m_action = action;
        m_task = _motor_task_play_animation;
        m_custom_animation.animation_graph_index = animation_graph_index;
        m_custom_animation.animation_name_id = animation_name_id;
        m_custom_animation.interpolate = interpolate;
        m_custom_animation.relative_object_index = relative_object_index;
        m_custom_animation.enable_looping = enable_looping;
        m_custom_animation.hold_last_frame = hold_last_frame;
        if (relative_object_index == -1 && position && alignment)
        {
            m_custom_animation.position = *position;
            m_custom_animation.alignment = *alignment;
            m_custom_animation.alignment_and_position_valid = true;
        }
        else m_custom_animation.alignment_and_position_valid = false;
        m_custom_animation.animate_to_death = animate_to_death;
        m_initialized = true;
    }

    // Defined in actions.cpp.
    void setup_leap_anticipation(e_action action, long mode_name, long animation_name, float interpolation_time,
        const real_vector3d *alignment);

    __forceinline void setup_leap_recovery(e_action action, long mode_name, long animation_name, float interpolation_time,
        const real_vector3d *alignment)
    {
        m_action = action;
        m_task = _motor_task_leap_recovery;
        m_animation.animation_name = animation_name;
        m_animation.mode_name = mode_name;
        m_animation.interpolation_time = interpolation_time;
        if (alignment) { m_animation.alignment_valid = true; m_animation.alignment = *alignment; }
        else m_animation.alignment_valid = false;
        m_initialized = true;
    }

    __forceinline void setup_surge(e_action action, float time)
    {
        m_action = action;
        m_task = _motor_task_surge;
        m_surge.m_time = time;
        m_initialized = true;
    }

    __forceinline void setup_phase(e_action action, const real_point3d *destination, float time)
    {
        m_action = action;
        m_task = _motor_task_phase;
        m_phase.destination = *destination;
        m_phase.m_time = time;
        m_initialized = true;
    }

    bool m_initialized;
    bool m_force;

    e_motor_task m_task;
    e_action m_action;
    union
    {
        // Moving, dying and falling.
        struct { real_vector3d acceleration; } m_accelerate;
        struct { bool boosted, alignment_valid; real_vector2d alignment; } m_jump;
        struct { long mode_name; real_point3d destination; real_vector3d destination_normal; } m_leap;
        struct { long target_unit_index, ticks_until_attack; bool uber_dash; } m_dash;
        struct { e_force_relaxation_type force_relaxation_type; bool fixup_position; } m_force_relaxation_state;
        struct { bool immediate; } m_die;
        struct { bool anchor_valid; real_point3d point; real_vector3d alignment; float landing_speed; } m_land;
        struct { bool heavy; } m_heavy;

        // Vehicles and anything a body can hold on to.
        struct { long unit_index; short seat_index; bool immediate; } m_unit_enter;
        struct { bool exit_to_standing, immediate, attempt_idle_exit, exit_and_detach; } m_exit;
        struct { bool kill, immediate; } m_ejection;
        struct { bool immediate; } m_takeoff;
        struct { short perch_type; real_point3d point; real_vector3d alignment; } m_perch;
        struct { real_point3d position; real_vector2d alignment; bool immediate; } m_attach;
        struct { short type; real_vector3d alignment; real_point3d point; } m_detach;
        struct { bool immediate, startup_only; } m_open;
        struct { bool immediate, startup_only; } m_close;
        struct { long flipper_unit_index; } m_flip;
        struct { real_point3d point; real_vector3d alignment; short corner_type; } m_bunker_close;
        struct { real_point3d point; real_vector3d alignment; short corner_type; } m_bunker_open;

        // Weapons and animations.
        struct { long animation_name, weapon_config; float interpolation_time; } m_weapon_animation;
        struct { bool m_to_weapon_up, m_immediate; } m_weapon_draw;
        struct { long melee_animation; real_vector2d alignment_vector; bool alignment_valid, use_interpolation; } m_melee;
        struct { signed char ping_type, damage_part; short damage_direction; bool alignment_valid; real_vector3d alignment_vector; } m_ping;
        struct
        {
            long mode_name;
            long animation_name;
            float interpolation_time;
            bool alignment_valid;
            bool disallow_default_mode;

            real_vector3d alignment;
        } m_animation;
        struct { long m_mode_name; real_point3d m_point; real_vector3d m_alignment; bool m_immediate, m_use_posture_physics; } m_posture;
        struct { long mode_name, state_name; real_point3d position; real_vector3d alignment; } m_transient_posture;
        struct { e_action_hoist height; real_point3d position; real_vector3d alignment; } m_hoist;
        struct
        {
            long animation_graph_index;
            long animation_name_id;
            bool interpolate;

            long relative_object_index;
            bool enable_looping;
            bool hold_last_frame;
            bool alignment_and_position_valid;

            real_point3d position;
            real_vector3d alignment;
            bool animate_to_death;
        } m_custom_animation;

        // The Flood and the Forerunners.
        struct { short resurrection_type, resurrection_ticks; } m_resurrect;
        struct { long target_mover_index; short m_ticks; } m_infect;
        struct { long m_attacking_mover_index; } m_get_infected;
        struct { float m_time; } m_surge;
        struct { real_point3d destination; float m_time; } m_phase;
    };
};

typedef char motor_request_size[(sizeof(c_motor_request) == 0x3c) ? 1 : -1];
typedef char motor_request_task_offset[(offsetof(c_motor_request, m_task) == 0x4) ? 1 : -1];
typedef char motor_request_action_offset[(offsetof(c_motor_request, m_action) == 0x8) ? 1 : -1];
typedef char motor_request_payload_offset[(offsetof(c_motor_request, m_accelerate) == 0xc) ? 1 : -1];
typedef char motor_request_jump_alignment_offset[(offsetof(c_motor_request, m_jump.alignment) == 0x10) ? 1 : -1];
typedef char motor_request_leap_normal_offset[(offsetof(c_motor_request, m_leap.destination_normal) == 0x1c) ? 1 : -1];
typedef char motor_request_land_point_offset[(offsetof(c_motor_request, m_land.point) == 0x10) ? 1 : -1];
typedef char motor_request_perch_point_offset[(offsetof(c_motor_request, m_perch.point) == 0x10) ? 1 : -1];
typedef char motor_request_attach_immediate_offset[(offsetof(c_motor_request, m_attach.immediate) == 0x20) ? 1 : -1];
typedef char motor_request_detach_point_offset[(offsetof(c_motor_request, m_detach.point) == 0x1c) ? 1 : -1];
typedef char motor_request_bunker_corner_offset[(offsetof(c_motor_request, m_bunker_open.corner_type) == 0x24) ? 1 : -1];
typedef char motor_request_melee_valid_offset[(offsetof(c_motor_request, m_melee.alignment_valid) == 0x18) ? 1 : -1];
typedef char motor_request_ping_alignment_offset[(offsetof(c_motor_request, m_ping.alignment_vector) == 0x14) ? 1 : -1];
typedef char motor_request_animation_alignment_offset[(offsetof(c_motor_request, m_animation.alignment) == 0x1c) ? 1 : -1];
typedef char motor_request_posture_immediate_offset[(offsetof(c_motor_request, m_posture.m_immediate) == 0x28) ? 1 : -1];
typedef char motor_request_transient_posture_alignment_offset[(offsetof(c_motor_request, m_transient_posture.alignment) == 0x20) ? 1 : -1];
typedef char motor_request_hoist_alignment_offset[(offsetof(c_motor_request, m_hoist.alignment) == 0x1c) ? 1 : -1];
typedef char motor_request_custom_animation_object_offset[(offsetof(c_motor_request, m_custom_animation.relative_object_index) == 0x18) ? 1 : -1];
typedef char motor_request_custom_animation_position_offset[(offsetof(c_motor_request, m_custom_animation.position) == 0x20) ? 1 : -1];
typedef char motor_request_custom_animation_to_death_offset[(offsetof(c_motor_request, m_custom_animation.animate_to_death) == 0x38) ? 1 : -1];
typedef char motor_request_infect_ticks_offset[(offsetof(c_motor_request, m_infect.m_ticks) == 0x10) ? 1 : -1];
typedef char motor_request_phase_time_offset[(offsetof(c_motor_request, m_phase.m_time) == 0x18) ? 1 : -1];

#endif // UNITS_MOTOR_REQUEST_H
