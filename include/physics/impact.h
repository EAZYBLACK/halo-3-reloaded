#ifndef PHYSICS_IMPACT_H
#define PHYSICS_IMPACT_H

#include <stddef.h>
#include "math/matrix_math_types.h"
#include "game/materials.h"
#include "physics/physics_model_constraint_reference.h"

class c_impact {                                 /* 180 bytes */
public:
    // bits of c_impact::m_flags
    enum e_flags
    {
        _flag_active_bit = 0,
        _flag_havok_component_b_is_dominant_bit,
        k_flag_count
    };

    enum e_type { _type_friction,_type_contact,_type_constraint,_type_water };
    struct s_contact_description;
    bool includes_point(const s_contact_description *contact_description, bool spatial_check);
    unsigned short identifier;
    unsigned char m_flags;
    signed char m_score_sorted_order;
    e_type type;
    float m_score;
    short m_reference_count;
    // Unreferenced ticks saturate at 126.
    signed char m_ticks_unreferenced;
    signed char m_sweetener_size;
    signed char m_state;
    signed char m_vehicle_friction_point_index;
    unsigned char m_vehicle_friction_point_sound_only;
    bool m_vehicle_friction_point_breaking;
    long m_last_time_in_collision_state;
    signed char m_ticks_at_collision_state;
    char m_queued_collision;
    float m_best_collision_scale;
    float m_queued_collision_scale;
    unsigned char m_ticks_at_impulse_effect_state;
    signed char m_looping_effect_state;
    unsigned char m_ticks_at_looping_effect_state;
    signed char m_desired_looping_effect_state;
    unsigned char m_ticks_desiring_looping_effect_state;
    long m_object_index_a;
    long m_object_index_b;
    c_global_material_type m_global_material_index_a;
    c_global_material_type m_global_material_index_b;
    long m_looping_sound_index_a;
    long m_looping_sound_definition_index_a;
    long m_looping_sound_index_b;
    long m_looping_sound_definition_index_b;
    long m_effect_index_a;
    long m_effect_secondary_index_a;
    long m_effect_index_b;
    float m_collision_magnitude;
    float m_grinding_magnitude;
    float m_grinding_scale, m_rolling_scale;
    real_vector3d m_effect_direction;
    real_vector3d m_normal;
    real_point3d m_world_space_position;
    real_point3d m_rigid_body_space_position_a;
    real_point3d m_rigid_body_space_position_b;
    float m_last_pre_simulation_velocity_squared_maximum;
    signed char m_last_pre_simulation_velocity_squared_age;
    signed char m_ticks_at_looping_state;
    long m_last_collision_effect_game_time;
    float m_last_collision_effect_scale;
    union { unsigned short constraint_type; s_physics_model_constraint_reference m_constraint_reference; };
    enum e_states
    {
        _state_collision,
        _state_contact,
        _state_rolling,
        _state_grinding
    };
    static bool included_in_impact_space(const real_point3d *, const real_vector3d *, const real_point3d *, const real_vector3d *, float *);
    static __forceinline long create(const s_contact_description *description, e_states state);
    bool is_managing_effect() const;
    friend void impact_delete(long);
    long get_object_index_a() const { return m_object_index_a; }
    long get_object_index_b() const { return m_object_index_b; }
    __forceinline c_global_material_type get_global_material_index_a() const { return m_global_material_index_a; }
    __forceinline c_global_material_type get_global_material_index_b() const { return m_global_material_index_b; }
    __forceinline const real_point3d *get_world_space_position() const { return &m_world_space_position; }
    __forceinline bool is_between_pair_of_dynamic_rigid_bodies() const { return get_object_index_b() != -1; }
    void queue_collision(float scale);
    void update_state(long impact_datum_index, long rigid_body_index_a, long rigid_body_index_b);
    void update_effects(long impact_datum_index, long rigid_body_index_a, long rigid_body_index_b);
    void remove_reference(long impact_datum_index, bool lifecycle_event);
    void update(long impact_datum_index);
    void update_vehicle_impact_sound_only(long impact_datum_index);
    void update_vehicle_impact(long impact_datum_index, const s_contact_description *contact_description,
        const real_vector3d *effect_direction, float grinding_magnitude, bool breaking);
    void update_looping_sound(struct s_sound_location *sound_source, float *scale);
    __forceinline e_type get_type() const { return type; }
    __forceinline long get_reference_count() const { return m_reference_count; }
    __forceinline void disconnect_from_physics()
    {
        if (get_type() != _type_water && get_type() != _type_friction)
            m_reference_count = 0;
    }
    static __forceinline void initialize_contact_description(s_contact_description *description, e_type type, bool use_marker,
        long object_index_a, long node_index_a, c_global_material_type material_a,
        long object_index_b, long node_index_b, c_global_material_type material_b,
        const real_point3d *position, const real_vector3d *normal, long vehicle_friction_point_index,
        const s_physics_model_constraint_reference *constraint_reference);
    static float calculate_score(const real_point3d *point, e_states state);
    __forceinline void add_reference(long impact_datum_index)
    {
        m_reference_count++;
    }
private:
    static inline float get_impact_state_score_scale(e_states state);
    void calculate_rigid_body_indexes(long, long *, long *);
    bool currently_playing_looping_sound(long impact_datum_index, long looping_sound_definition_index);
    void halt_managed_effects(bool, bool halt_sound_effects);
    void update_rigid_body_space_positions(const real_point3d *world_space_position, long rigid_body_index_a, long rigid_body_index_b);
    void calculate_impact_matrix(long object_index, real_matrix3x3 *matrix);
public:
    static bool passes_the_character_test(long object_index_a, long object_index_b, const real_point3d *position, const real_vector3d *normal);
    static void calculate_water_surface_vector(real_point3d *point, real_vector3d *vector);
    void calculate_effect_parameters(long, long, long, real_point3d *, real_vector3d *, real_vector3d *, real_vector3d *, float *, float *, bool);
};

typedef char impact_size[(sizeof(c_impact) == 180) ? 1 : -1];
typedef char impact_sweetener_offset[(offsetof(c_impact, m_sweetener_size) == 0x0f) ? 1 : -1];
typedef char impact_reference_score_offset[(offsetof(c_impact, m_best_collision_scale) == 0x1c) ? 1 : -1];
typedef char impact_object_a_offset[(offsetof(c_impact, m_object_index_a) == 0x2c) ? 1 : -1];
typedef char impact_m_last_collision_effect_game_time_offset[(offsetof(c_impact, m_last_collision_effect_game_time) == 0xa8) ? 1 : -1];

struct c_impact::s_contact_description
{
    bool new_contact;
    unsigned char type;
    short explicit_pad0;
    long object_index_a;
    long rigid_body_index_a;
    c_global_material_type global_material_a;
    long object_index_b;
    long rigid_body_index_b;
    c_global_material_type global_material_b;
    real_point3d world_space_position;
    real_vector3d normal;
    long vehicle_friction_point_index;
    bool vehicle_friction_point_sound_only;
    unsigned char explicit_pad1;
    short explicit_pad2;
    union
    {
        struct { short constraint_type, constraint_index; };
        s_physics_model_constraint_reference constraint_reference;
    };
};

typedef char impact_contact_size[(sizeof(c_impact::s_contact_description) == 0x40) ? 1 : -1];
typedef char impact_contact_global_material_a_offset[(offsetof(c_impact::s_contact_description, global_material_a) == 0x0c) ? 1 : -1];
typedef char impact_contact_global_material_b_offset[(offsetof(c_impact::s_contact_description, global_material_b) == 0x18) ? 1 : -1];
typedef char impact_contact_world_space_position_offset[(offsetof(c_impact::s_contact_description, world_space_position) == 0x1c) ? 1 : -1];
typedef char impact_contact_normal_offset[(offsetof(c_impact::s_contact_description, normal) == 0x28) ? 1 : -1];
typedef char impact_contact_friction_offset[(offsetof(c_impact::s_contact_description, vehicle_friction_point_index) == 0x34) ? 1 : -1];
typedef char impact_contact_disconnected_offset[(offsetof(c_impact::s_contact_description, vehicle_friction_point_sound_only) == 0x38) ? 1 : -1];
typedef char impact_contact_constraint_offset[(offsetof(c_impact::s_contact_description, constraint_reference) == 0x3c) ? 1 : -1];

// Clear contact alignment bytes together with the contact fields.
__forceinline void c_impact::initialize_contact_description(s_contact_description *description, e_type type, bool use_marker,
    long object_index_a, long node_index_a, c_global_material_type material_a,
    long object_index_b, long node_index_b, c_global_material_type material_b,
    const real_point3d *position, const real_vector3d *normal, long vehicle_friction_point_index,
    const s_physics_model_constraint_reference *constraint_reference)
{
    description->type = (unsigned char)type;
    description->new_contact = use_marker;
    description->explicit_pad0 = 0;
    description->object_index_a = object_index_a;
    description->rigid_body_index_a = node_index_a;
    description->global_material_a = material_a;
    description->object_index_b = object_index_b;
    description->rigid_body_index_b = node_index_b;
    description->global_material_b = material_b;
    description->world_space_position = *position;
    description->normal = *normal;
    description->vehicle_friction_point_index = vehicle_friction_point_index;
    description->vehicle_friction_point_sound_only = 0;
    description->explicit_pad1 = 0;
    description->explicit_pad2 = 0;
    if (constraint_reference == 0) {
        description->constraint_reference.constraint_type = -1;
        description->constraint_reference.constraint_type_index = -1;
    } else {
        description->constraint_reference = *constraint_reference;
    }
}

#endif
