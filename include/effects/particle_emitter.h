#ifndef EFFECTS_PARTICLE_EMITTER_H
#define EFFECTS_PARTICLE_EMITTER_H

#include "math/matrix_math_types.h"
#include "cseries/cseries.h"

class c_particle_system;
class c_particle_system_definition;
class c_particle_emitter_definition;
class c_particle_state_list;
class c_particle_emitter;
class c_particle;

// Functions defined in tu/blamlibxbox/particle_emitter.cpp.

extern "C" {
extern bool g_particle_emitter_type_created[4];
}

extern "C" long particle_emitter_new(unsigned char type, long location_index, long unit_index);
extern "C" void particle_emitter_register_allocator_init(void);
extern "C" void particle_emitter_install_allocator(void);
extern "C" long particle_emitter_pulse(c_particle_emitter *emitter, float delta_time, c_particle_state_list *particle_states);

class c_particle_emitter
{
public:
    // bits of c_particle_emitter::m_flags
    enum
    {
        _emitter_passed_visibility_last_frame_bit = 0,
        _emitter_failed_visibility_last_frame_bit,
        _emitter_matrix_initialized_bit,
        _emitter_was_frame_advanced_this_frame_bit
    };

    struct s_property_values
    {
        union
        {
            real_point3d m_translational_offset;
            real_vector3d translational_offset;
        };
        real_vector3d direction;
        float emission_radius;
        float emission_angle;
        float particle_axis_angle;
        float particle_lifespan;
        float particle_speed;
        float particle_angular_velocity;
        float emission_rate;
        float starting_count;
        float max_count;
    };

    static void initialize_for_map();
    static void dispose_from_map();
    static void dispose_from_game();
    __forceinline s_property_values *get_property_values() { return &m_property_values; }
    const real_point3d *get_position_world(real_point3d *buffer, const c_particle_system *system,
        const c_particle_system_definition *system_def) const;
    float calc_matrix(const c_particle_emitter_definition *emitter_def, const c_particle_system *system,
        const c_particle_state_list *particle_states);
    __forceinline void set_rendered_last_frame(bool rendered)
    {
        if (rendered)
            m_flags |= FLAG(_emitter_passed_visibility_last_frame_bit);
        else
            m_flags |= FLAG(_emitter_failed_visibility_last_frame_bit);
    }

    short m_identifier;
    unsigned short m_particle_cpu_count;
    unsigned short m_flags;
    unsigned short m_header;
    long m_particle_list_head;
    long m_next_sibling_index;
    long m_emitter_gpu_index;
    long m_parent_location_index;
    long m_definition_block_index;
    s_property_values m_property_values;
    float m_particle_accumulator;
    real_matrix4x3 m_matrix;

private:
    friend long particle_emitter_pulse(c_particle_emitter *emitter, float delta, c_particle_state_list *state_list);
    void spawn_particle(c_particle_state_list *particle_states, c_particle_system *system,
        const c_particle_emitter_definition *emitter_def, const real_point3d &previous_position, float particle_t, float delta_time, float scale);
    void set_matrix_initialized(bool initialized)
    {
        if (initialized)
            m_flags |= FLAG(_emitter_matrix_initialized_bit);
        else
            m_flags &= ~FLAG(_emitter_matrix_initialized_bit);
    }
};

typedef char particle_emitter_properties_size[(sizeof(c_particle_emitter::s_property_values) == 0x3c) ? 1 : -1];
typedef char particle_emitter_size[(sizeof(c_particle_emitter) == 0x90) ? 1 : -1];


extern "C" c_particle working_particle;
extern "C" float particle_emitter_calc_matrix(c_particle_emitter *emitter, const c_particle_emitter_definition *emitter_def,
    const c_particle_system *system, const c_particle_state_list *particle_states);

extern "C" int particle_emitter_frame_advance(c_particle_emitter *emitter, c_particle_state_list *particle_states, float delta_time);

extern "C" void particle_emitter_render(c_particle_emitter *emitter, long pass);

#endif // EFFECTS_PARTICLE_EMITTER_H
