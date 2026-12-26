#ifndef EFFECTS_EFFECT_MESSAGE_H
#define EFFECTS_EFFECT_MESSAGE_H

#include "objects/object_reference_types.h"
#include "math/matrix_math_types.h"
#include "tag_files/tag_index.h"
#include "effects/effect_location_types.h"

// One request to the render thread to create, place or finish part of an effect.
struct s_effect_message
{
    // bits of s_effect_message::m_flags
    enum e_flags
    {
        _first_person_bit = 0,
        _particles_die_when_orphaned_bit,
        _attached_to_camera_bit,
        _weather_bit,
        _restarted_bit
    };

    static long x_last_referenced_particle_system_index;
    static long x_last_referenced_light_volume_system_index;
    static long x_last_referenced_contrail_system_index;
    static long x_last_referenced_beam_system_index;
    enum e_effect_message_queue_entry_type
    {
        k_create_particle_system,
        k_add_particle_system_location,
        k_initialize_particle_system,
        k_create_contrail_system,
        k_add_contrail_system_location,
        k_initialize_contrail_system,
        k_create_light_volume_system,
        k_add_light_volume_system_location,
        k_initialize_light_volume_system,
        k_create_beam_system,
        k_add_beam_system_location,
        k_initialize_beam_system,
        k_create_decal_system,
        k_effect_xsynced_bit,
        k_global_xsynced_bit,
        k_location_relocated,
        k_effect_restarted,
        k_event_restarted,
        k_effect_sample_lightmap,
    };

    struct s_create_generic
    {
        s_location m_location;
        unsigned long m_random_seed;
        float m_lifespan;
        float m_lightprobe_index;
        float m_effect_scale_a;
        float m_effect_scale_b;
        long m_object_index;
        long m_first_person_user_mask;
    };
    struct s_create_particle_system : s_create_generic
    {
        long m_particle_system_block_index;
        long m_breakable_surface_event_index;
    };
    struct s_create_part_generic : s_create_generic
    {
        long m_part_block_index;
    };
    struct s_create_contrail_system : s_create_part_generic {};
    struct s_create_light_volume_system : s_create_part_generic {};
    struct s_create_beam_system : s_create_part_generic {};

    struct s_add_location
    {
        real_matrix4x3 m_matrix;
        real_vector3d m_velocity;
    };
    struct s_add_particle_system_location : s_add_location {};
    struct s_add_contrail_system_location : s_add_location { unsigned long m_random_seed; };
    struct s_add_light_volume_system_location : s_add_location { unsigned long m_random_seed; };
    struct s_add_beam_system_location : s_add_location { unsigned long m_random_seed; };

    struct s_create_decal_system
    {
        real_point3d m_origin;
        real_vector3d m_velocity;
        long m_part_reference_index;
        long m_object_index;
        unsigned char m_part_priority;
    };
    struct s_location_relocated
    {
        long m_location_datum_index;
        real_matrix4x3 m_matrix;
    };

    long m_type; // e_effect_message_queue_entry_type
    long m_effect_datum_index;
    c_tag_index m_effect_definition_index;
    long m_event_datum_index;
    unsigned char m_event_block_index;
    unsigned char m_priority;
    unsigned short m_event_counter;
    long m_flags;
    union
    {
        s_create_particle_system m_create_particle_system;
        s_add_particle_system_location m_add_particle_system_location;
        s_create_contrail_system m_create_contrail_system;
        s_add_contrail_system_location m_add_contrail_system_location;
        s_create_light_volume_system m_create_light_volume_system;
        s_add_light_volume_system_location m_add_light_volume_system_location;
        s_create_beam_system m_create_beam_system;
        s_add_beam_system_location m_add_beam_system_location;
        s_create_decal_system m_create_decal_system;
        s_location_relocated m_location_relocated;
    };

    s_effect_message() {}
    s_effect_message(long effect_index, long event_index);
    s_effect_message(long effect_index);
    s_effect_message(long effect_index, long event_datum_index, unsigned char priority);
};
typedef char effect_message_size[(sizeof(s_effect_message) == 92) ? 1 : -1];
#endif // EFFECTS_EFFECT_MESSAGE_H
