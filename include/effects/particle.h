#ifndef EFFECTS_PARTICLE_H
#define EFFECTS_PARTICLE_H

#include "math/real_math_types.h"
#include "math/matrix_math_types.h"
#include <stddef.h>
#include "cache/restricted_memory_regions.h"

enum e_particle_attachment_type
{
    _particle_attachment_type_birth = 0,
    _particle_attachment_type_collision,
    _particle_attachment_type_death
};

// Functions defined in tu/blamlibxbox/particle.cpp.

struct s_data_array;
extern "C" { extern __declspec(thread) s_data_array *g_particle_data; }

void __tls_set_g_light_volume_system_allocator(void *new_address);
typedef t_restricted_allocation_manager<k_game_state_render_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_light_volume_system_allocator> t_particle_restricted_allocation_manager;
extern t_particle_restricted_allocation_manager g_memory_pool_allocator;

class c_light_volume;
struct s_light_volume_spawn_parameters {
    real_matrix4x3 matrix;
};

long light_volume_location_create(unsigned char priority, long parent_index, s_light_volume_spawn_parameters *matrix, long random_seed);
extern "C" void light_volume_system_initialize_for_map(void);
extern "C" void light_volume_location_destroy(int datum_index);
extern "C" void light_volume_render(c_light_volume *light_volume);

class c_particle;
union real_vector3d;
class c_light_volume_location;

long light_volume_create(unsigned char priority, long parent_index, long definition_block_index, unsigned long random_seed);
void __tls_set_g_light_volume_location_allocator(void *new_address);
extern "C" void light_volume_location_add_sibling(c_light_volume_location *node, int sibling_index);
void __tls_set_g_light_volume_allocator(void *new_address);
extern "C" void light_volume_destroy(int datum_index);
struct s_particle_attachment;
class c_particle_collision_event;
class c_particle_state_list;

extern "C" void particle_play_attachments(const c_particle *particle, long type, long particle_index,
    const c_particle_collision_event *event_info, const c_particle_state_list *particle_states);

class c_particle
{
public:
    // bits of c_particle::m_flags
    enum
    {
        _particle_flag_deleted_bit = 0,
        _particle_flag_colliding_bit,
        _particle_flag_spawned_bit,
        _particle_flag_at_rest_bit,
        _particle_flag_potentially_at_rest_bit,
        k_random_seed_count_per_particle = 8
    };

    struct s_property_values
    {
        float m_manual_rotation;
        float m_animation_rate;
        real_vector3d m_self_acceleration;
    };

    short m_identifier;
    unsigned short m_flags;
    long m_next_particle;
    long m_parent_emitter_index;
    unsigned long m_gpu_address;
    float m_age;
    float m_inverse_lifespan;
    float m_emission_time;
    unsigned short m_random_seed[8];
    union {
        real_point3d m_position;
        real_vector3d m_position_vector;
    };
    real_vector3d m_velocity;
    float m_angular_velocity;
    float m_physical_rotation;
    real_argb_color m_initial_color;
    real_vector3d m_axis;
    s_property_values m_property_values;

    static __forceinline void initialize_for_map();
    static __forceinline void dispose_from_map();
    __forceinline bool get_run_physics() const { return !(m_flags & 0x48) && m_age <= 1.0f; }

    __forceinline long get_emitter_index() const { return m_parent_emitter_index; }

private:
    void spawn_sound(const s_particle_attachment *attachment, const c_particle_collision_event *) const;
    friend void particle_play_attachments(const c_particle *, long, long, const c_particle_collision_event *,
        const c_particle_state_list *);
};

// Spawn clears the trailing fields and update reads acceleration, so this layout must stay fixed.
typedef char particle_size[(sizeof(c_particle) == 0x7c) ? 1 : -1];
typedef char particle_flags_offset[(offsetof(c_particle, m_flags) == 2) ? 1 : -1];
typedef char particle_position_offset[(offsetof(c_particle, m_position) == 0x2c) ? 1 : -1];
typedef char particle_properties_offset[(offsetof(c_particle, m_property_values) == 0x68) ? 1 : -1];
typedef char particle_animation_offset[(offsetof(c_particle, m_property_values.m_animation_rate) == 0x6c) ? 1 : -1];
typedef char particle_acceleration_offset[(offsetof(c_particle, m_property_values.m_self_acceleration) == 0x70) ? 1 : -1];

#endif // EFFECTS_PARTICLE_H
