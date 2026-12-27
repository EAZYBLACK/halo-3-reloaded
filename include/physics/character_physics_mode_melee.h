#ifndef PHYSICS_CHARACTER_PHYSICS_MODE_MELEE_H
#define PHYSICS_CHARACTER_PHYSICS_MODE_MELEE_H

// Functions defined in tu/blamlibxbox/character_physics_mode_melee.cpp that other units call.

#include "cseries/cseries.h"
#include "cseries/cseries_wrapped.h"
#include "math/real_math_types.h"

struct s_character_physics_update_output_datum;
struct s_character_physics_update_input_datum;

struct s_melee_clamp_data
{
    unsigned long flags;
    float maximum;
    long target_unit_index;
    long count;
    real_vector3d initial_aiming_vector;
    real_vector3d initial_velocity;                         // +28
};

class c_character_physics_mode_melee_datum
{
public:
    __forceinline void initialize();
    __forceinline bool is_initialized() const { return ((m_flags.get_unsafe() >> _has_target_bit) & 1) != 0; }
    __forceinline long get_time_to_target() const { return m_time_to_target; }
    __forceinline bool is_uber_dash() const { return (m_flags.get_unsafe() & FLAG(_uber_dash_bit)) != 0; }
    __forceinline long get_exit_invisible_crouched_uber_melee_offset() const { return m_exit_invisible_crouched_uber_melee_offset; }
    __forceinline bool is_running_invisible_crouched_uber_melee() const { return (m_flags.get_unsafe() & (1 << _invisible_crouched_uber_melee_bit)) != 0; }
    __forceinline bool is_invisible_crouched_uber_melee_physics_initialized() const { return (m_flags.get_unsafe() & (1 << _invisible_crouched_uber_melee_physics_initialized_bit)) != 0; }
    __forceinline void start_invisible_crouched_uber_melee(long offset)
    {
        m_exit_invisible_crouched_uber_melee_offset = offset;
        m_flags.set_unsafe(m_flags.get_unsafe() | (1 << _invisible_crouched_uber_melee_physics_initialized_bit));
    }
    __forceinline void decrement_invisible_crouched_uber_melee_offset()
    {
        if (m_exit_invisible_crouched_uber_melee_offset != 0)
            m_exit_invisible_crouched_uber_melee_offset += m_exit_invisible_crouched_uber_melee_offset > 0 ? -1 : 1;
    }
    __forceinline long get_target_unit_index() const { return m_melee_target_biped_index; }
    __forceinline const real_vector3d *get_initial_aiming_vector() const { return &m_initial_aiming_vector; }
    __forceinline void clear_target_unit_index() { m_melee_target_biped_index = NONE; }
    __forceinline void set_flag(long bit, bool value)
    {
        if (value)
            m_flags.set_unsafe(m_flags.get_unsafe() | (1 << bit));
        else
            m_flags.set_unsafe(m_flags.get_unsafe() & ~(1 << bit));
    }
    __forceinline void setup_dash(bool uber_dash, bool multiplayer_dash, bool invisible_crouched_uber_melee, long target_unit_index, long count,
        const real_vector3d *position, const real_vector3d *velocity)
    {
        m_melee_target_biped_index = target_unit_index;
        m_melee_ticks_until_attack = count;
        m_initial_aiming_vector = *position;
        m_initial_velocity = *velocity;
        set_flag(_uber_dash_bit, uber_dash);
        set_flag(_multiplayer_dash_bit, multiplayer_dash);
        set_flag(_invisible_crouched_uber_melee_bit, invisible_crouched_uber_melee);
        set_flag(_dash_setup_bit, true);
    }
    __forceinline void exit_invisible_crouched_uber_melee(long final_offset)
    {
        m_exit_invisible_crouched_uber_melee_offset = final_offset;
        m_flags.set_unsafe(m_flags.get_unsafe() & ~((1 << _invisible_crouched_uber_melee_bit) | (1 << _invisible_crouched_uber_melee_physics_initialized_bit)));
    }
    void update(s_character_physics_update_output_datum *physics_output, const s_character_physics_update_input_datum *physics_input);

private:
    void update_internal(s_character_physics_update_output_datum *physics_output, float physics_radius, float target_physics_radius, bool has_target,
        const real_vector3d *target_velocity, const real_point3d *target_position, const real_vector3d *aiming, const real_vector3d *velocity,
        const real_point3d *position);

public:
    enum e_flags
    {
        _uber_dash_bit = 0,
        _multiplayer_dash_bit,
        _has_target_bit,
        _limited_travel_bit,
        _invisible_crouched_uber_melee_bit,
        _invisible_crouched_uber_melee_physics_initialized_bit,
        _started_decelerating_bit,
        _finished_decelerating_bit,
        _dash_setup_bit,
        k_flags_count
    };

private:
    c_flags_no_init<e_flags, unsigned long, 8> m_flags;       // +0
    float m_maximum_distance;                                        // +4
    long m_melee_target_biped_index;                               // +8
    long m_melee_ticks_until_attack;                                           // +12
    real_vector3d m_initial_aiming_vector;                   // +16
    real_vector3d m_initial_velocity;                        // +28
    float m_initial_target_velocity_dot_vector;                                  // +40
    real_point3d m_target_position;                                   // +44
    real_vector3d m_target_vector;                               // +56
    real_vector3d m_target_velocity;                                // +68
    float m_target_distance;                                       // +80
    float m_maximum_speed_per_tick;                                           // +84
    long m_time_to_target;                                 // +88
    long m_counter;                                   // +92
    long m_maximum_counter;                                  // +96
    float m_deceleration_end_speed_per_tick;                                  // +100
    float m_deceleration_per_tick;                                   // +104
    long m_exit_invisible_crouched_uber_melee_offset;         // +108
};

struct s_rate_input
{
    unsigned long flags;                                    // +0
    float maximum;                                          // +4
    long target_unit_index;                                  // +8
    long count;                                             // +12
};

extern "C" bool character_physics_mode_melee_datum_pin_localized_velocity(const s_melee_clamp_data *data, real_vector3d *velocity);



#endif // PHYSICS_CHARACTER_PHYSICS_MODE_MELEE_H
