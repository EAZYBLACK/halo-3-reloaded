#ifndef EFFECTS_PARTICLE_LOCATION_RUNTIME_TYPES_H
#define EFFECTS_PARTICLE_LOCATION_RUNTIME_TYPES_H
#include <stddef.h>
#include <string.h>
#include "math/matrix_math_types.h"
#include "memory/data_types.h"
#include "tag_files/tag_types.h"
#include "cseries/cseries.h"
class c_particle_system_definition;
// Mirrors effect_event_definition with a typed particle block (same shape as s_particle_movement_effect_event).
struct s_particle_location_effect_event
{
    long name;
    unsigned long flags;
    unsigned char limit_type;
    float skip_fraction;
    real_bounds delay_bounds;
    real_bounds duration_bounds;
    s_tag_block parts;
    s_tag_block accelerations;
    c_typed_tag_block<c_particle_system_definition> particle_systems;
};
typedef char particle_location_event_size[(sizeof(s_particle_location_effect_event) == 0x44) ? 1 : -1];
// A particle location record carrying its random seed, system index and level of detail.
class c_particle_location
{
public:
    // bits of c_particle_location::m_flags
    enum
    {
        _location_first_person_bit = 0,
        _location_bounding_sphere_initialized_bit,
        _location_passed_visibility_last_frame_bit,
        _location_failed_visibility_last_frame_bit,
        _location_ever_pulsed_bit
    };

    short identifier;
    unsigned char m_random_seed;
    char reserved_identifier;
    unsigned long m_flags;
    long m_emitter_list_head;
    long m_emitter_list_tail;
    long m_next_sibling_index;
    long m_parent_system_index;
    real_matrix4x3 m_matrix;
    float m_lod_amount;
    union { real_vector3d velocity; real_point3d m_bounding_sphere_center; };
    float m_bounding_sphere_radius;
    static __forceinline void initialize_for_map();
    static __forceinline void dispose_from_map();
    static __forceinline void dispose_from_game();
    float calc_lod_amount(long user_index) const;
    __forceinline const real_point3d *get_position() const { return &m_matrix.position; }
    __forceinline const real_matrix4x3 *get_matrix() const { return &m_matrix; }
    __forceinline void set_matrix(const real_matrix4x3 *matrix) { memcpy(&m_matrix, matrix, sizeof(m_matrix)); }
    __forceinline void set_first_person(bool first_person)
    {
        if (first_person)
            m_flags |= FLAG(_location_first_person_bit);
        else
            m_flags &= ~FLAG(_location_first_person_bit);
    }
    __forceinline long get_next_location() const { return m_next_sibling_index; }
    __forceinline long get_parent_system_index() const { return m_parent_system_index; }
    __forceinline float get_lod_amount() const { return m_lod_amount; }
    __forceinline float get_bounding_sphere_radius() const { return m_bounding_sphere_radius; }
    __forceinline float get_random_seed() const { return m_random_seed * (1.0f / 255.0f); }
};
typedef char particle_location_record_size[(sizeof(c_particle_location) == 0x60) ? 1 : -1];
typedef char particle_location_record_system_offset[(offsetof(c_particle_location, m_parent_system_index) == 0x14) ? 1 : -1];
typedef char particle_location_record_lod_offset[(offsetof(c_particle_location, m_lod_amount) == 0x4c) ? 1 : -1];
// The simulation update and allocation paths share the complete location record.
struct s_particle_location_datum : c_particle_location
{
    __forceinline long get_index() const;
    __forceinline void add_to_list(long *first, long *last);
};
#endif
