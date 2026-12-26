#ifndef PHYSICS_HAVOK_CONTACT_POINT_H
#define PHYSICS_HAVOK_CONTACT_POINT_H

#include "game/materials.h"
#include "math/real_math_types.h"
#include <stddef.h>
#include "cseries/crt_xdk.h"
#include "cseries/cseries.h"
#include "physics/collision_surface_types.h"

class phys_rigid_body;
class phys_vec4;
class phys_dynamics_contact_manager;
class phys_shape;
struct phys_contact_point_props;

// Contact point shared by the havok listeners and collision damage code.
class c_havok_contact_point
{
public:
    // bits of c_havok_contact_point::m_life_cycle_flags
    enum
    {
        _life_cycle_flag_is_new = 0,
        _life_cycle_flag_is_deleted
    };

    c_havok_contact_point() {}
    c_havok_contact_point(unsigned short contact_point_id, long structure_bsp_index, unsigned int environment_shape_key, long surface_index,
        long other_object_index,
        unsigned char flags, phys_rigid_body *rigid_body, phys_rigid_body *other_rigid_body, float friction, float restitution,
        c_global_material_type material_a, c_global_material_type material_b);
    bool matches_contact_description(unsigned short contact_point_id, long contact_structure_bsp_index, long contact_havok_component_index,
        long rigid_body_index_a, long rigid_body_index_b) const
    {
        return m_contact_point_id == contact_point_id
            && m_structure_bsp_index == contact_structure_bsp_index
            && m_contact_havok_component_index == contact_havok_component_index
            && rigid_body_index_a == m_rigid_body_index_a
            && rigid_body_index_b == m_rigid_body_index_b;
    }
    __forceinline bool is_physics_only_surface() const { return (m_surface_flags & (1 << _collision_surface_invisible_bit)) != 0; }
    __forceinline bool is_climbable_surface() const { return (m_surface_flags & (1 << _collision_surface_climbable_bit)) != 0; }
    void get_surface_normal(real_vector3d *surface_normal) const;
    void update(bool new_point, const phys_vec4 *position, const phys_vec4 *normal, phys_dynamics_contact_manager *dynamics_contact_mgr,
        const phys_shape *contact_shape, bool reversed_normal, long havok_component_index, long rigid_body_index);
    bool get_life_cycle_flag_is_deleted() const { return (bool)(_rotl(m_life_cycle_flags, 32 - _life_cycle_flag_is_deleted) & 1); }
    void notify_is_deleted() { m_life_cycle_flags |= FLAG(_life_cycle_flag_is_deleted); }
    void update_contact_point_properties(phys_contact_point_props *properties, long havok_component_index);
    // Inline accessors for the contacted component, object, and surface normal.
    __forceinline long get_contact_havok_component_index() const { return m_contact_havok_component_index; }
    __forceinline long get_contact_point_object_index() const { return m_contact_point_object_index; }
    __forceinline const real_vector3d *get_normal() const { return &m_normal; }
    // March accessors: 82a63930, 82a63968, 82a63c50, 82a63c90, 82b798b8.
    __forceinline long get_impact_datum_index() const { return m_impact_datum_index; }
    __forceinline void set_impact_datum_index(long impact_datum_index) { m_impact_datum_index = impact_datum_index; }
    __forceinline long get_rigid_body_index_a() const { return m_rigid_body_index_a; }
    __forceinline long get_rigid_body_index_b() const { return m_rigid_body_index_b; }
    __forceinline long get_structure_bsp_index() const { return m_structure_bsp_index; }
    __forceinline unsigned long get_environment_shape_key() const { return m_environment_shape_key; }
    __forceinline c_global_material_type get_global_material_type_b() const { return m_global_material_type_b; }
    __forceinline const real_point3d *get_position() const { return &m_position; }
    __forceinline c_global_material_type calculate_global_material_type_a() const
    {
        return global_material_resolve_underwater_material_proxy(m_global_material_type_a, &m_position);
    }
    c_global_material_type calculate_global_material_type_b() const;

    unsigned long m_environment_shape_key;
    long m_impact_datum_index;
    long m_surface_index;
    c_global_material_type m_global_material_type_a;
    c_global_material_type m_global_material_type_b;
    long m_contact_havok_component_index;
    long m_contact_point_object_index;
    real_point3d m_position;
    real_vector3d m_normal;
    float m_distance;
    float m_friction;
    float m_restitution;
    unsigned short m_contact_point_id;
    short m_life_cycle_flags;
    unsigned char m_surface_flags;
    signed char m_rigid_body_index_a;
    signed char m_rigid_body_index_b;
    signed char m_structure_bsp_index;
};

typedef char havok_contact_point_size[(sizeof(c_havok_contact_point) == 68) ? 1 : -1];
typedef char havok_contact_point_life_cycle_flags_offset[(offsetof(c_havok_contact_point, m_life_cycle_flags) == 0x3e) ? 1 : -1];

#endif
