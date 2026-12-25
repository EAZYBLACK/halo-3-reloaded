#ifndef PHYSICS_CHARACTER_PHYSICS_MODE_DEAD_H
#define PHYSICS_CHARACTER_PHYSICS_MODE_DEAD_H

#include "math/real_math_types.h"
#include "game/game_time_types.h"

struct s_character_physics_move_input_datum;
struct s_character_physics_move_output_datum;
struct s_character_physics_update_input_datum;
struct s_character_physics_update_output_datum;

// March methods belong to physics/character_physics_mode_dead.cpp.
// Ground-contact counters saturate at 254.
class c_character_physics_mode_dead_datum
{
public:
    // March 82c23438: no locals; the safe position uses the origin, the velocities the zero vector.
    __forceinline void initialize()
    {
        extern const real_vector3d *global_up3d;
        extern const real_point3d *global_origin3d;
        extern const real_vector3d *global_zero_vector3d;
        m_resting_surface_normal = *global_up3d;
        m_object_relative_safe_position = *global_origin3d;
        m_contact_with_ground_ticks = 0;
        m_on_restable_slope_ticks = 0;
        m_relaxation_ticks = 0;
        m_active_ticks = 0;
        m_near_zero_velocity_ticks = 0;
        m_on_fixed_surface = false;
        m_dead_size = 0;
        m_local_physics_last_velocity = *global_zero_vector3d;
        m_time_of_death_node_acceleration = -1;
        m_death_node_index = -1;
        m_death_node_acceleration = *global_zero_vector3d;
        m_z_transition_start_time = -1;
    }
    // March 82c238a0.
    __forceinline void dispose() {}
    void notify_entered_ragdoll(bool entered);
    float get_ragdoll_transition_fraction();
    float get_ragdoll_z_offset_fraction();
    void update(s_character_physics_update_output_datum *physics_output, const s_character_physics_update_input_datum *physics_input);
    bool can_relax() const;
    bool on_relaxable_surface() const;
    void snap_facing(real_vector3d *forward, real_vector3d *up, const s_character_physics_update_input_datum *physics_input);
    // March 82c24670.
    __forceinline void update_animation(s_character_physics_update_output_datum *physics_output, const s_character_physics_update_input_datum *physics_input) {}
    __forceinline void set_death_node_acceleration(long death_node_index, const real_vector3d *death_node_acceleration)
    {
        m_death_node_index = death_node_index;
        m_time_of_death_node_acceleration = game_time_globals->time;
        m_death_node_acceleration = *death_node_acceleration;
    }
    bool get_death_node_acceleration(long *node_index, real_vector3d *acceleration);
    // March 82c247d0 / 82c24820.
    __forceinline void set_object_relative_safe_position(real_point3d *safe_position) { m_object_relative_safe_position = *safe_position; }
    __forceinline const real_point3d *get_object_relative_safe_position() const { return &m_object_relative_safe_position; }
    void move(s_character_physics_move_output_datum *physics_output, const s_character_physics_move_input_datum *physics_input);
    // March 82c24cd8: clear the two contact counters, not boolean aliases of them.
    __forceinline void notify_off_ground() { m_contact_with_ground_ticks = 0; m_on_restable_slope_ticks = 0; }
    __forceinline long get_dead_size() const { return m_dead_size; }
    // March 82c24df0.
    __forceinline const real_vector3d *get_resting_surface_normal() const
    {
        extern const real_vector3d *global_up3d;
        return m_contact_with_ground_ticks ? &m_resting_surface_normal : global_up3d;
    }

public: // Shared datum fields used by the inlined dead-motor operations.
    real_vector3d m_resting_surface_normal;
    unsigned char m_on_restable_slope_ticks;
    unsigned char m_contact_with_ground_ticks;
    unsigned char m_relaxation_ticks;
    unsigned char m_active_ticks;
    unsigned char m_near_zero_velocity_ticks;
    bool m_on_fixed_surface;
    unsigned char m_dead_size;
    real_vector3d m_local_physics_last_velocity;
    real_point3d m_object_relative_safe_position;
    long m_z_transition_start_time;
    long m_time_of_death_node_acceleration;
    long m_death_node_index;
    real_vector3d m_death_node_acceleration;
};

typedef char character_physics_dead_size[(sizeof(c_character_physics_mode_dead_datum) == 0x44) ? 1 : -1];

#endif // PHYSICS_CHARACTER_PHYSICS_MODE_DEAD_H
