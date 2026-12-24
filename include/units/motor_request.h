#ifndef UNITS_MOTOR_REQUEST_H
#define UNITS_MOTOR_REQUEST_H

#include <stddef.h>

#include "math/real_math_types.h"
#include "units/motor_enums.h"

// A motor task, its initiating action, and task-specific parameters.
class c_motor_request
{
public:
    // Task and payload are initialized by the setup operation.
    c_motor_request() : m_initialized(false), m_force(false) {}

    bool valid() const { return m_initialized; }
    bool force() const { return m_force; }
    void set_force(bool force) { m_force = force; }

    void setup_stun(e_action action_index)
    {
        action = action_index;
        m_task = _motor_task_stun;
        m_initialized = true;
    }

    void setup_accelerate(e_action action_index, real_vector3d *acceleration)
    {
        action = action_index;
        m_task = _motor_task_accelerate;
        m_accelerate.acceleration = *acceleration;
        m_initialized = true;
    }

    void setup_notify_physics_built()
    {
        action = _action_none;
        m_task = _motor_task_notify_physics_built;
        m_initialized = true;
    }

    void setup_handle_simulation_warp(e_action action_index)
    {
        action = action_index;
        m_task = _motor_task_handle_simulation_warp;
        m_initialized = true;
    }

    void setup_force_airborne(e_action action_index)
    {
        action = action_index;
        m_task = _motor_task_force_airborne;
        m_initialized = true;
    }

    void setup_force_heavy(e_action action_index, bool heavy)
    {
        action = action_index;
        m_task = _motor_task_force_heavy;
        m_force_heavy.heavy = heavy;
        m_initialized = true;
    }

    void setup_die(e_action action_index, bool relax)
    {
        action = action_index;
        m_task = _motor_task_die;
        m_die.immediate = relax;
        m_initialized = true;
    }

    // March: relaxation_type is c_motor_request::e_force_relaxation_type (its values are not attested).
    void setup_force_relaxation_state(e_action action_index, long relaxation_type, bool interrupt)
    {
        action = action_index;
        m_task = _motor_task_force_relaxation_state;
        m_force_relaxation_state.force_relaxation_type = relaxation_type;
        m_force_relaxation_state.fixup_position = interrupt;
        m_initialized = true;
    }

    void setup_land(e_action action_index, const real_point3d *point, const real_vector3d *vector, float scale)
    {
        action = action_index;
        m_task = _motor_task_land;
        m_land.landing_speed = scale;
        if (point && vector)
        {
            m_land.point = *point;
            m_land.alignment = *vector;
            m_land.anchor_valid = true;
        }
        else
        {
            m_land.anchor_valid = false;
        }
        m_initialized = true;
    }

    void setup_open(e_action action_index, bool immediate, bool pause)
    {
        action = action_index;
        m_task = _motor_task_open;
        m_open.immediate = immediate;
        m_open.startup_only = pause;
        m_initialized = true;
    }

    void setup_weapon_stow(e_action action_index)
    {
        action = action_index;
        m_task = _motor_task_weapon_stow;
        m_initialized = true;
    }

    void setup_weapon_draw(e_action action_index, bool alternate, bool instant)
    {
        action = action_index;
        m_task = _motor_task_weapon_draw;
        m_weapon_draw.to_weapon_up = alternate;
        m_weapon_draw.immediate = instant;
        m_initialized = true;
    }

    void setup_grenade(e_action action_index)
    {
        action = action_index;
        m_task = _motor_task_grenade;
        m_initialized = true;
    }

    void setup_exit(e_action action_index, bool animate, bool exit_to_default, bool seat_exit_flag_1, bool immediate)
    {
        action = action_index;
        m_task = _motor_task_exit;
        m_exit.exit_to_standing = exit_to_default;
        m_exit.immediate = immediate;
        m_exit.attempt_idle_exit = animate;
        m_exit.exit_and_detach = seat_exit_flag_1;
        m_initialized = true;
    }

    void setup_animation(e_action action_index, long mode, long animation, float interpolation,
        const real_vector3d *facing, bool skip_default_mode)
    {
        action = action_index;
        m_task = _motor_task_animation;
        m_animation.animation = animation;
        m_animation.mode_name = mode;
        m_animation.interpolation = interpolation;
        m_animation.disallow_default_mode = skip_default_mode;
        if (facing)
        {
            m_animation.alignment_valid = true;
            m_animation.alignment = *facing;
        }
        else
        {
            m_animation.alignment_valid = false;
        }
        m_initialized = true;
    }

    // March: config is e_unit_weapon_config (no shared header defines it yet).
    void setup_weapon_animation(e_action action_index, long animation, long config, float interpolation)
    {
        action = action_index;
        m_task = _motor_task_weapon_animation;
        m_weapon_animation.animation_name = animation;
        m_weapon_animation.weapon_config = config;
        m_weapon_animation.interpolation_time = interpolation;
        m_initialized = true;
    }

    // Setup operations owned by actions.cpp.

    void setup_leap_anticipation(e_action action_index, long animation_name, long animation_index,
        float interpolation, const real_vector3d *direction);
    __forceinline void setup_dash(long action_index, long target_object_index, long ticks, bool flag)
    {
        action = (e_action)(action_index);
        m_task = _motor_task_dash;
        dash.target_unit_index = target_object_index;
        dash.ticks_until_attack = ticks;
        dash.uber_dash = flag;
        m_initialized = true;
    }
    __forceinline void setup_melee(long action_index, long animation_name, const real_vector2d *direction, bool flag)
    {
        action = (e_action)(action_index);
        m_task = _motor_task_melee;
        melee.melee_animation = animation_name;
        if (direction) { melee.alignment_vector = *direction; melee.alignment_valid = true; }
        else melee.alignment_valid = false;
        melee.use_interpolation = flag;
        m_initialized = true;
    }
    __forceinline void setup_resurrect(long a, short p, short q)
    {
        action = (e_action)(a);
        m_task = _motor_task_resurrect;
        resurrect.resurrection_type=p;
        resurrect.resurrection_ticks=q;
        m_initialized=true;
    }
    __forceinline void setup_animation(long a, long b, long c, float d, const real_point3d *v, bool e)
    {
        action = (e_action)(a);
        m_task = _motor_task_animation;
        animation.animation_name=c;
        animation.mode_name=b;
        animation.interpolation_time=d;
        animation.disallow_default_mode=e;
        if(v) { animation.alignment_valid=true; animation.alignment=*v; }
        else animation.alignment_valid=false;
        m_initialized=true;
    }
    __forceinline void setup_posture(long action_, long posture_, const real_point3d *position_,
        const real_vector3d *forward_, bool a_, bool b_)
    {
        action = (e_action)(action_);
        m_task = _motor_task_posture;
        posture.mode_name=posture_;
        posture.point=*position_;
        posture.alignment=*forward_;
        posture.immediate=a_;
        posture.use_posture_physics=b_;
        m_initialized=true;
    }
    __forceinline void setup_jump(long action_index, unsigned char flag, const real_point2d *point)
    {
        action = (e_action)(action_index);
        m_task = _motor_task_jump;
        if(point)
        {
        jump.alignment_as_point=*point;
        jump.alignment_valid=true;
        }
        else jump.alignment_valid=false;
        jump.boosted=flag;
        m_initialized=true;
    }
    __forceinline void setup_ping(long action_index, signed char ping_type, signed char region, short direction, const real_vector3d *vector)
    {
        action = (e_action)(action_index);
        m_task = _motor_task_ping;
        ping.ping_type = (e_motor_task)(ping_type);
        ping.damage_part=region;
        ping.damage_direction=direction;
        if(vector) { ping.alignment_valid=true; ping.alignment_vector=*vector; }
        else ping.alignment_valid=false;
        m_initialized=true;
    }
    __forceinline void setup_surge(long action_index, float value)
    {
        action = (e_action)(action_index);
        m_task = _motor_task_surge;
        surge.time=value;
        m_initialized=true;
    }
    __forceinline void setup_board(long action_index)
    {
        m_force=false;
        m_initialized=true;
        action = (e_action)(action_index);
        m_task = _motor_task_board;
    }
    __forceinline void setup_transient_posture(long a, long anim, long g, const real_point3d *point, const real_vector3d *vector)
    {
        action = (e_action)(a);
        m_task = _motor_task_transient_posture;
        transient_posture.mode_name=anim;
        transient_posture.state_name=g;
        transient_posture.position=*point;
        transient_posture.alignment=*vector;
        m_initialized=true;
    }
    __forceinline void setup_hoist(long a, long height, const real_point3d *point, const real_vector3d *vector)
    {
        action = (e_action)(a);
        m_task = _motor_task_hoist;
        hoist.height=height;
        hoist.position=*point;
        hoist.alignment=*vector;
        m_initialized=true;
    }
    __forceinline void setup_phase(long a, const real_point3d *point, float t)
    {
        action = (e_action)(a);
        m_task = _motor_task_phase;
        phase.destination=*point;
        phase.time=t;
        m_initialized=true;
    }
    __forceinline void setup_leap_recovery(long a, long b, long c, float t, const real_vector3d *v)
    {
        action = (e_action)(a);
        m_task = _motor_task_leap_recovery;
        leap.animation_name=c;
        leap.mode_name=b;
        leap.interpolation_time=t;
        if(v) { leap.alignment_valid=true; leap.alignment=*v; }
        else leap.alignment_valid=false;
        m_initialized=true;
    }
    __forceinline void setup_land(long action_index,const real_point3d *point,const real_vector3d *vector,float scale)
    {
        action = (e_action)(action_index);
        m_task = _motor_task_land;
        land.landing_speed=scale;
        if(point && vector)
        {
        land.point=*point;
        land.alignment=*vector;
        land.anchor_valid=true;
        }
        else land.anchor_valid=false;
        m_initialized=true;
    }
    __forceinline void setup_play_animation(long action_index, long graph, long animation, bool custom, bool loop, long object,
        const real_point3d *point, const real_vector3d *vector, bool interpolate, bool extra_arg)
    {
        action = (e_action)(action_index);
        m_task = _motor_task_play_animation;
        play_animation.animation_graph_index=graph;
        play_animation.animation_name_id=animation;
        play_animation.interpolate=custom;
        play_animation.relative_object_index=object;
        play_animation.enable_looping=interpolate;
        play_animation.hold_last_frame=loop;
        if(object==-1 && point && vector) { play_animation.position=*point; play_animation.alignment=*vector; play_animation.alignment_and_position_valid=true; }
        else play_animation.alignment_and_position_valid=false;
        play_animation.animate_to_death=extra_arg;
        m_initialized=true;
    }

    bool m_initialized;
    bool m_force;

    e_motor_task m_task;
    e_action action;
    union
    {
        struct { bool boosted; bool alignment_valid; real_vector2d alignment; } m_jump;                       // 1
        struct { real_vector3d acceleration; } m_accelerate;                                                        // 3
        struct { long target_unit_index; long ticks_until_attack; bool uber_dash; } m_dash;                                            // 4
        struct { long force_relaxation_type; bool fixup_position; } m_force_relaxation_state;                                   // 8
        struct { bool heavy; } m_force_heavy;                                                                        // 9
        struct { bool kill; bool immediate; } m_ejection;                                                            // 11
        struct { bool immediate; } m_takeoff;                                                                          // 12
        struct { short perch_type; real_point3d point; real_vector3d alignment; } m_perch;        // 13
        struct { bool anchor_valid; real_point3d point; real_vector3d alignment; float landing_speed; } m_land;     // 14
        struct { real_point3d point; real_vector2d alignment; bool immediate; } m_attach;                                    // 15
        struct { long type_value; real_vector3d alignment; real_point3d point; } m_detach;                            // 16
        struct { real_point3d point; real_vector3d alignment; short corner_type; } m_bunker;                               // 17, 18
        struct { long melee_animation; real_vector2d alignment_vector; bool alignment_valid; bool use_interpolation; } m_melee;             // 19
        struct { short resurrection_type; short resurrection_ticks; } resurrect;                                                             // 20 (March: m_resurrect)
        struct { long attacking_mover_index; } m_get_infected;                                                           // 21
        struct { long target_mover_index; short ticks; } m_infect;                                                 // 22
        struct { bool immediate; bool startup_only; } m_open;                                                               // 23, 24
        struct { long flipper_unit_index; } m_flip;                                                                         // 25
        struct { long unit_index; short seat_index; bool immediate; } m_unit_enter;                                 // 26
        struct { long animation_name; long weapon_config; float interpolation_time; } m_weapon_animation;                            // 27
        struct { bool to_weapon_up; bool immediate; } m_weapon_draw;                                                      // 29
        struct { bool exit_to_standing; bool immediate; bool attempt_idle_exit; bool exit_and_detach; } m_exit;                // 31
        struct { bool exit_to_standing; bool immediate; bool attempt_idle_exit; } m_posture_exit;                               // 32
        struct
        {
            signed char type;
            signed char damage_part;
            short damage_direction;
            bool alignment_valid;

            real_vector3d alignment_vector;
        } m_ping;                                                                                                    // 33
        struct { bool immediate; } m_die;                                                                                // 34
        struct
        {
            long mode_name;
            long animation;
            float interpolation;
            bool alignment_valid;
            bool disallow_default_mode;

            union
            {
                real_vector3d alignment;               // full facing vector, written by setup_animation
                real_vector2d alignment_2d;            // horizontal facing, read by ground animation
            };
        } m_animation;                                                                                               // 35, posture animation
        struct { long mode_name; real_point3d position; real_vector3d alignment; bool immediate; bool use_posture_physics; } m_posture; // 36
        struct { long mode_name; long state_name; real_point3d position; real_vector3d alignment; } m_transient_posture;    // 37
        struct { long height; real_point3d position; real_vector3d alignment; } m_hoist;                               // 38
        struct
        {
            long animation_graph_index;
            long animation_name;
            bool interpolate;

            long object_index;
            bool enable_looping;
            bool hold_last_frame;
            bool alignment_and_position_valid;

            real_point3d position;
            real_vector3d alignment;
            bool animate_to_death;
        } m_custom_animation;                                                                                        // 39
        struct { float time; } m_surge;                                                                          // 44
        struct { real_point3d destination; float time; } m_phase;                                                   // 45

        struct { bool anchor_valid; real_point3d point; real_vector3d alignment; float landing_speed; } land;
        struct { unsigned char boosted; bool alignment_valid; real_point2d alignment_as_point; } jump;
        struct { long value; short index; char mode; } update;
        struct { unsigned char a, b, c, d; } bytes;
        struct { unsigned short perch_type; real_point3d point; real_vector3d alignment; } motion;
        struct { real_point3d position; real_vector3d velocity; unsigned short value; } vectors;
        struct { long type_value; real_point3d a; real_vector3d b; } aligned_vectors;
        struct { real_point3d position; real_vector2d alignment; bool immediate; } attach;
        struct { long mode_name, animation_name; float interpolation_time; bool alignment_valid, disallow_default_mode; real_point3d alignment; } animation;
        struct { long mode_name, animation_name; float interpolation_time; bool alignment_valid; real_vector3d alignment; } leap;
        struct { long melee_animation; real_vector2d alignment_vector; bool alignment_valid, use_interpolation; } melee;
        struct { long animation_name; long weapon_config; float interpolation_time; unsigned char a, b; } flurry;
        struct { float time; } surge;
        struct { long mode_name; real_point3d point; real_vector3d alignment; bool immediate, use_posture_physics; } posture;
        struct
        {
            long animation_graph_index, animation_name_id;
            bool interpolate;

            long relative_object_index;
            bool enable_looping, hold_last_frame, alignment_and_position_valid;

            real_point3d position;
            real_vector3d alignment;
            bool animate_to_death;
        } play_animation;
        struct { long mode_name, state_name; real_point3d position; real_vector3d alignment; } transient_posture;
        struct { long height; real_point3d position; real_vector3d alignment; } hoist;
        struct { real_point3d destination; float time; } phase;
        struct { long target_unit_index; long ticks_until_attack; bool uber_dash; } dash;
        struct { signed char ping_type, damage_part; short damage_direction; bool alignment_valid; real_vector3d alignment_vector; } ping;
    };

};

typedef char motor_request_size[(sizeof(c_motor_request) == 0x3c) ? 1 : -1];
typedef char motor_request_detach_point_offset[(offsetof(c_motor_request, m_detach.point) == 0x1c) ? 1 : -1];
typedef char motor_request_animation_alignment_2d_offset[(offsetof(c_motor_request, m_animation.alignment_2d) == 0x1c) ? 1 : -1];
typedef char motor_request_infect_target_offset[(offsetof(c_motor_request, m_infect.target_mover_index) == 0xc) ? 1 : -1];
typedef char motor_request_infect_ticks_offset[(offsetof(c_motor_request, m_infect.ticks) == 0x10) ? 1 : -1];
typedef char motor_request_posture_immediate_offset[(offsetof(c_motor_request, m_posture.immediate) == 0x28) ? 1 : -1];
typedef char motor_request_posture_exit_offset[(offsetof(c_motor_request, m_posture.use_posture_physics) == 0x29) ? 1 : -1];

typedef char motor_request_m_task_layout[(offsetof(c_motor_request, m_task) == 0x4) ? 1 : -1];
typedef char motor_request_action_layout[(offsetof(c_motor_request, action) == 0x8) ? 1 : -1];
typedef char motor_request_m_jump_alignment_layout[(offsetof(c_motor_request, m_jump.alignment) == 0x10) ? 1 : -1];
typedef char motor_request_m_perch_point_layout[(offsetof(c_motor_request, m_perch.point) == 0x10) ? 1 : -1];
typedef char motor_request_m_land_point_layout[(offsetof(c_motor_request, m_land.point) == 0x10) ? 1 : -1];
typedef char motor_request_m_ping_alignment_vector_layout[(offsetof(c_motor_request, m_ping.alignment_vector) == 0x14) ? 1 : -1];
typedef char motor_request_m_animation_alignment_layout[(offsetof(c_motor_request, m_animation.alignment) == 0x1c) ? 1 : -1];
typedef char motor_request_m_custom_animation_object_index_layout[(offsetof(c_motor_request, m_custom_animation.object_index) == 0x18) ? 1 : -1];
typedef char motor_request_m_custom_animation_position_layout[(offsetof(c_motor_request, m_custom_animation.position) == 0x20) ? 1 : -1];
typedef char motor_request_m_custom_animation_animate_to_death_layout[(offsetof(c_motor_request, m_custom_animation.animate_to_death) == 0x38) ? 1 : -1];
typedef char motor_request_jump_alignment_as_point_layout[(offsetof(c_motor_request, jump.alignment_as_point) == 0x10) ? 1 : -1];
typedef char motor_request_motion_point_layout[(offsetof(c_motor_request, motion.point) == 0x10) ? 1 : -1];
typedef char motor_request_animation_alignment_layout[(offsetof(c_motor_request, animation.alignment) == 0x1c) ? 1 : -1];
typedef char motor_request_leap_alignment_layout[(offsetof(c_motor_request, leap.alignment) == 0x1c) ? 1 : -1];
typedef char motor_request_play_animation_position_layout[(offsetof(c_motor_request, play_animation.position) == 0x20) ? 1 : -1];
typedef char motor_request_ping_alignment_vector_layout[(offsetof(c_motor_request, ping.alignment_vector) == 0x14) ? 1 : -1];

#endif // UNITS_MOTOR_REQUEST_H
