#ifndef EFFECTS_CONTRAIL_SYSTEM_H
#define EFFECTS_CONTRAIL_SYSTEM_H
#include <stddef.h>
#include "memory/data_types.h"
#include "effects/effect_array_globals.h"
#include "math/matrix_math_types.h"
#include "cseries/cseries.h"

enum e_effect_pass
{
    _effect_pass_opaque = 0,
    _effect_pass_transparent,
    _effect_pass_distortion,
    _effect_pass_first_person,
    k_max_effect_pass
};

class c_contrail_system {
public:
    // bits of c_contrail_system::m_flags
    enum
    {
        _contrail_system_should_live_bit = 0,
        _contrail_system_should_pulse_bit,
        _contrail_system_should_frame_advance_bit,
        _contrail_system_should_render_bit,
        _contrail_system_ever_frame_advanced_bit
    };

    unsigned short identifier;
    long m_effect_index;
    unsigned char m_event_block_index;
    unsigned char m_priority;
    short m_event_counter;
    long m_part_block_index;
    long definition_index;
    long m_lightprobe_index;
    long m_first_location_index;
    unsigned short m_flags;
    unsigned char m_camera_mode;
    signed char m_first_person_user_mask;
    float m_age;
    float m_effect_scale_a;
    float m_effect_scale_b;
    long m_lod;
    static long create(unsigned char priority, long definition_index, long effect_index, unsigned char event_block_index, long event_counter, long effect_definition_index, unsigned char camera_mode);
    static __forceinline c_contrail_system *get(long datum_index)
    {
        return &((c_contrail_system *)g_contrail_system_data->data)[(unsigned short)datum_index];
    }
    static void initialize_for_map();
    static void dispose_from_map();
    static void dispose_from_game();
    void frame_advance(float delta_time);
    void query_effect(float delta_time);
    void pulse(float delta_time, bool force_profile);
    static void frame_advance_all(float delta_time);
    long add_contrail_location(const real_matrix4x3 *matrix, unsigned long random_seed);
    static void submit_all(long user_index, long pass);
    __forceinline bool get_should_pulse() const { return (bool)((m_flags >> _contrail_system_should_pulse_bit) & 1); }
    __forceinline bool get_should_frame_advance() const { return (bool)((m_flags >> _contrail_system_should_frame_advance_bit) & 1); }
    __forceinline bool get_should_live() const { return (m_flags & FLAG(_contrail_system_should_live_bit)) != 0; }
    __forceinline void set_flag(unsigned short mask, bool value) { if (value) m_flags |= mask; else m_flags &= ~mask; }
};
typedef char contrail_system_size[(sizeof(c_contrail_system) == 0x30) ? 1 : -1];
typedef char contrail_system_effect_offset[(offsetof(c_contrail_system, m_effect_index) == 4) ? 1 : -1];
typedef char contrail_system_scale_offset[(offsetof(c_contrail_system, m_effect_scale_a) == 0x24) ? 1 : -1];
typedef char contrail_system_m_lod_offset[(offsetof(c_contrail_system, m_lod) == 0x2c) ? 1 : -1];
#endif
