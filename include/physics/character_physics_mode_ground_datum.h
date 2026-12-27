#ifndef PHYSICS_CHARACTER_PHYSICS_MODE_GROUND_DATUM_H
#define PHYSICS_CHARACTER_PHYSICS_MODE_GROUND_DATUM_H

#include "math/matrix_math_types.h"
#include "game/materials.h"
#include "cseries/cseries.h"

struct s_character_physics_move_output_datum;
struct s_character_physics_move_input_datum;
struct s_character_physics_update_output_datum;
struct s_character_physics_update_input_datum;
struct s_havok_contact_point_reference;

// Persistent state for the ground character-physics mode: contact, support and landing data.
class c_character_physics_mode_ground_datum {
public:
    // bits of c_character_physics_mode_ground_datum::m_flags
    enum e_flag
    {
        _collision_surface_ground_plane_bit = 0,
        _in_slip_surface_volume_bit
    };

    // March 82c38590 and 82c38748: initialization precedes the shared reset; disposal is empty.
    __forceinline void initialize()
    {
        // Keep the datum independent of the math helper header's CRT declarations.
        extern const real_vector3d *global_zero_vector3d;
        extern const real_vector3d *global_up3d;
        m_last_time_animation_velocity = -1;
        m_last_localized_physics_velocity = *global_zero_vector3d;
        m_ground_physics_update_ticks = 0;
        m_ground_plane = *global_up3d;
        m_flags = 0;
        initialize_internal(true);
    }
    __forceinline void dispose() {}
    void move(s_character_physics_move_output_datum *, const s_character_physics_move_input_datum *);
    void update(s_character_physics_update_output_datum *, const s_character_physics_update_input_datum *);
    void snap_facing(real_vector3d *, real_vector3d *, const s_character_physics_update_input_datum *);
    __forceinline c_global_material_type get_ground_material_type() const { return m_ground_material_type; }
    __forceinline bool ground_contact_offset_disabled() const { return (m_flags & FLAG(_collision_surface_ground_plane_bit)) != 0; }
    float get_ground_plane_contact_offset() const;
    __forceinline void set_ground_plane(const real_vector3d *ground_plane) { m_ground_plane = *ground_plane; }
    __forceinline long get_support_havok_component_index() const { return m_support_havok_component_index; }
    __forceinline long get_support_rigid_body_index() const { return m_support_havok_component_rigid_body_index; }
    __forceinline const real_matrix4x3 *get_support_havok_component_matrix() const { return &m_support_havok_component_matrix; }

    // March 82c3a8f8, 82c3c498, 82c3c548 and 82c3c580: direct field return/set, no named locals.
    __forceinline float get_landing_velocity() { return m_landing_velocity; }
    __forceinline const real_vector3d *get_ground_plane() const { return &m_ground_plane; }
    __forceinline long get_support_object_index() const { return m_support_object_index; }
    __forceinline void notify_in_slip_surface_volume() { m_flags |= FLAG(_in_slip_surface_volume_bit); }

private:
    void initialize_internal(bool);
    void update_animation(s_character_physics_update_output_datum *, const s_character_physics_update_input_datum *);
    bool update_localized_physics_space_linear_velocity(const s_character_physics_update_input_datum *, real_vector3d *, real_vector3d *, real_matrix3x3 *);
    bool update_ground_velocity(const s_character_physics_update_input_datum *, real_vector3d *, real_matrix3x3 *);
    void update_internal(s_character_physics_update_output_datum *, const s_character_physics_update_input_datum *, bool, const real_vector3d *);
    void set_contact(long, const s_havok_contact_point_reference *, const real_vector3d *);
    bool calculate_ground_contact(const s_character_physics_move_input_datum *, bool, const real_vector3d *,
        real_vector3d *, s_havok_contact_point_reference *, float *, long *);
    void build_composite_ground_plane(const s_character_physics_move_input_datum *, const real_matrix3x3 *,
        bool, const real_vector3d *, const s_havok_contact_point_reference *, long, real_vector3d *);

    real_vector3d m_last_localized_physics_velocity;
    long m_last_time_animation_velocity;
    real_vector3d m_last_animation_velocity;
    long m_support_havok_component_index;
    long m_support_havok_component_rigid_body_index;
    real_matrix4x3 m_support_havok_component_matrix;
    long m_surface_index;
    long m_support_object_index;
    c_global_material_type m_ground_material_type;
    unsigned char m_ground_physics_update_ticks;
    unsigned char m_flags;
    real_vector3d m_ground_plane;
    float m_landing_velocity;
};

typedef char character_physics_ground_size[(sizeof(c_character_physics_mode_ground_datum) == 0x74) ? 1 : -1];

#endif // PHYSICS_CHARACTER_PHYSICS_MODE_GROUND_DATUM_H
