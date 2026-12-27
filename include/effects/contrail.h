#ifndef EFFECTS_CONTRAIL_H
#define EFFECTS_CONTRAIL_H

#include <stddef.h>

#include "memory/data.h"
#include "memory/data_typed_access.h"
#include "math/matrix_math_types.h"
#include "effects/effect_array_globals.h"
#include "gpu_particle/gpu_particle_globals.h"

class c_contrail;
class c_contrail_profile;
class c_contrail_states;
extern "C" __declspec(thread) s_data_array *g_contrail_data_array;
extern "C" void contrail_extend(c_contrail *, unsigned long, c_contrail_states *, bool, const real_point3d *, float);

class c_contrail {
public:
    // bits of c_contrail::flags
    enum
    {
        _contrail_should_frame_advance_bit = 0,
        _contrail_initialized_bit
    };

    static void initialize_for_map();
    static void dispose_from_game();
    long identifier;
    long m_next_sibling_index;
    long m_contrail_gpu_index;
    long m_first_profile_index;
    long m_definition_block_index;
    long m_parent_location_index;
    unsigned long flags;
    mutable unsigned long random_seed_starter;
    float random_seed[2];
    float profile_accumulator;
    real_point3d previous_profile_position;
    float length;
    union { unsigned long m_emission_rate; float emission_rate; };
    union { unsigned long m_profile_lifespan; float profile_lifespan; };
    union { real_vector2d uv_offset; struct { float initial0, initial1; }; };
    static long create(unsigned char priority, long parent_index, long definition_block_index, unsigned long random_seed);
    void pulse(float delta_time, bool force_profile, c_contrail_states *contrail_states);
private:
    void initialize_profile(c_contrail_profile *contrail_profile, c_contrail_states *contrail_states, const real_point3d *direction, float distance);
    void create_profile(unsigned long priority, c_contrail_states *contrail_states, bool temporary, const real_point3d *direction, float distance);
    friend void contrail_extend(c_contrail *contrail, unsigned long queue_context, c_contrail_states *states, bool temporary,
        const real_point3d *direction, float delta_distance);
public:
    __forceinline float real_internal_random_range(float lower_bound, float upper_bound) const;
    static __forceinline c_contrail *get(long datum_index)
    {
        return datum_get_absolute<c_contrail>(g_contrail_data_array, static_cast<unsigned short>(datum_index));
    }
    __forceinline bool get_should_frame_advance() const { return (flags & FLAG(_contrail_should_frame_advance_bit)) != 0; }
    __forceinline long get_next_sibling_index() const { return m_next_sibling_index; }
    __forceinline void set_should_frame_advance(bool should_frame_advance) { if (should_frame_advance) flags |= FLAG(_contrail_should_frame_advance_bit); else flags &= ~FLAG(_contrail_should_frame_advance_bit); }
    __forceinline void frame_advance(float delta_time);
    static void destroy(long datum_index);
    static void dispose_from_map();
    void render() const;
    __forceinline void submit() const;
private:
    static void render_callback(const void *user_data, long user_context);
  friend class c_contrail_location;
};


typedef char contrail_size[(sizeof(c_contrail) == 0x4c) ? 1 : -1];
typedef char contrail_initial0_offset[(offsetof(c_contrail, initial0) == 0x44) ? 1 : -1];

#endif
