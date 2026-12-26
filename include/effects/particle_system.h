#ifndef EFFECTS_PARTICLE_SYSTEM_H
#define EFFECTS_PARTICLE_SYSTEM_H

#include "cache/restricted_memory_region_types.h"
#include "effects/particle_states.h"
#include "objects/object_reference_types.h"
#include "math/real_math_types.h"
#include "tag_files/tag_index.h"
#include "effects/particle_location_runtime_types.h"

extern "C" void particle_system_initialize_for_game(void);
struct s_game_non_bsp_zone_set;
class c_scenario_resource_registry;
extern "C" void effects_prepare_for_non_bsp_zone_set_switch(const s_game_non_bsp_zone_set *old_non_bsp_zone_set, const s_game_non_bsp_zone_set *new_non_bsp_zone_set,
    c_scenario_resource_registry *pending_zone_registry);

class c_particle_state_list;
class c_particle_system;
class c_particle_definition;
class c_particle_system_definition;
class c_particle;
struct s_particle_location_datum;
struct s_observer_result;

namespace particle_system_lod { float compute_distance_fade(const c_particle_system *system, float distance); }
extern "C" int particle_location_update_emitters(s_particle_location_datum *location, c_particle_state_list *state_list, float delta);
extern "C" void particle_system_render(c_particle_system *system, long user_index, bool first_person, long pass);
extern "C" void particle_emitter_gpu_initialize_for_game(void);

class c_particle_system
{
public:
    // bits of c_particle_system::m_flags
    enum
    {
        _system_update_particles_bit = 0,
        _system_ever_frame_advanced_bit,
        _system_die_when_orphaned_bit,
        _system_should_live_bit,
        _system_should_pulse_bit,
        _system_should_frame_advance_bit,
        _system_should_render_bit,
        _system_attached_to_camera_bit,
        _system_is_weather_bit
    };

    static const s_observer_result *x_observer_result;
    static float x_distance_lod_scale;
    static long create(const c_particle_system_definition *definition, long effect_index, c_tag_index tag_definition_index,
        unsigned long definition_index, unsigned short event_index, unsigned short event_counter, unsigned long random_seed);
    static void initialize_for_map();
    static void dispose_from_map();
    static void dispose_from_game();
    static void initialize_for_new_structure_bsp();
    static void frame_advance_all(float delta_time);

    const c_particle_system_definition *get_particle_system_definition() const;
    const c_particle_definition *get_particle_definition() const;
    __forceinline float get_age() const { return m_age; }
    __forceinline float get_random_seed(unsigned long index) const { return m_random_seeds[index]; }
    __forceinline float get_exported_function(unsigned long index) const
    {
        switch (index)
        {
        case 0: return m_effect_scale_a;
        case 1: return m_effect_scale_b;
        }
        return 0.0f;
    }
    __forceinline long get_effect_index() const { return m_effect_index; }
    __forceinline long get_first_location_index() const { return m_first_location_index; }
    void initialize_particle(const c_particle_state_list *particle_states, c_particle *particle) const;
    unsigned short internal_random() const;
    float real_internal_random_range(float lower_bound, float upper_bound) const;
    void internal_random_direction3d(real_vector3d *direction) const;
    void query_effect();
    long frame_advance(float delta_time);
    long add_particle_location();
    void remove_further_particle_locations(long parent_location_index);

    unsigned short m_identifier;
    unsigned short m_header;
    float m_age;
    unsigned short m_flags;
    unsigned short m_particle_system_definition_index;
    long m_definition_index;
    unsigned char m_event_block_index;
    unsigned char m_priority;
    unsigned short m_event_counter;
    long m_effect_index;
    long m_lightprobe_index;
    long m_breakable_surface_event_index;
    s_location m_location;
    float m_effect_scale_a;
    float m_effect_scale_b;
    mutable unsigned long m_random_seed;
    float m_random_seeds[4];
    long m_first_location_index;
    long m_last_location_index;
    long m_next_sibling_index;
    long m_previous_sibling_index;
    long m_object_index;
    short m_first_person_user_mask;
    unsigned short m_particle_count;

private:
    friend void effects_prepare_for_non_bsp_zone_set_switch(const s_game_non_bsp_zone_set *, const s_game_non_bsp_zone_set *, c_scenario_resource_registry *);
    void release_particles();
    __forceinline void set_flag(unsigned short mask, bool value)
    {
        if (value)
            m_flags |= mask;
        else
            m_flags &= ~mask;
    }
};

typedef char particle_system_size[(sizeof(c_particle_system) == 0x58) ? 1 : -1];


extern "C" bool g_particle_system_last_allocation_succeeded[];
extern "C" char k_particle_emitter_array_name[];
template<long, void (*)(void *), void (*)(void *), void (*)(void *)>
class t_restricted_allocation_manager;
void __tls_set_g_memory_pool_allocator(void *new_address);
void __tls_set_g_particle_system_data_array_allocator(void *new_address);
extern t_restricted_allocation_manager<k_game_state_render_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_memory_pool_allocator> g_particle_allocator;
extern t_restricted_allocation_manager<k_game_state_render_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_particle_system_data_array_allocator> g_particle_system_allocator;


extern "C" void effect_update_particle_system(c_particle_system *particle_system);

extern "C" long particle_system_calculate_pass(const c_particle_system *system, long player_index, bool *out_first_person);
#endif // EFFECTS_PARTICLE_SYSTEM_H
