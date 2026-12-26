#ifndef EFFECTS_PARTICLE_SYSTEM_DEFINITIONS_H
#define EFFECTS_PARTICLE_SYSTEM_DEFINITIONS_H

#include <stddef.h>
#include "tag_files/tag_groups.h"

class c_particle_definition;
class c_particle_emitter_definition;

// values of c_particle_system_definition::m_environment, effect_part_definition::environment
enum
{
    _effect_environment_anywhere = 0,
    _effect_environment_air,
    _effect_environment_water,
    _effect_environment_vacuum,
    NUMBER_OF_EFFECT_ENVIRONMENTS
};

// Particle system definition layout and flag accessors, including the
// coordinate system, location, environment, disposition, and camera mode.
class c_particle_system_definition {
public:
    // bits of c_particle_system_definition::m_flags
    enum
    {
        _particle_system_freeze_when_offscreen_bit = 0,
        _particle_system_continue_when_offscreen_bit,
        _particle_system_lod_always_1_bit,
        _particle_system_lod_same_in_splitscreen_bit,
        _particle_system_disabled_in_splitscreen_bit,
        _particle_system_disabled_for_debugging_bit,
        _particle_system_inherit_effect_velocity_bit,
        _particle_system_invisible_bit,
        _particle_system_render_when_zoomed_bit,
        _particle_system_force_cpu,
        _particle_system_force_gpu,
        _particle_system_near_fade_override,
        _particle_system_die_when_orphaned,
        _particle_system_gpu_occlusion,
        _particle_system_gpu_bit
    };

    unsigned char m_priority;
private:
    // 'prt3' reference; March c_particle_system_definition::get_particle_definition reads its index.
    s_tag_reference m_particle;
public:
    long m_location_index;
    unsigned short m_coordinate_system;
    short m_environment;
    short m_disposition;
    unsigned short m_camera_mode;
    short m_sort_bias;
    unsigned short m_flags;
private:
    char spare_after_flags[4];
public:
    float m_near_fade_range;
    float m_near_fade_cutoff;
    float m_near_fade_override;
public:
    float m_lod_in_distance;
    float m_lod_in_feather_distance;
    float m_inverse_lod_in_feather_distance;
    float m_lod_out_distance;
    float m_lod_out_feather_distance;
    float m_inverse_lod_out_feather_distance;
private:
    c_typed_tag_block<c_particle_emitter_definition> m_emitters;
    char spare_after_emitters[0x5c - 0x58];
public:
    __forceinline unsigned short get_coordinate_system() const { return m_coordinate_system; }
    __forceinline unsigned short get_camera_mode() const { return m_camera_mode; }
    __forceinline long get_particle_definition_index() const { return m_particle.index; }
    __forceinline long get_emitter_count() const { return m_emitters.count(); }
    __forceinline const c_particle_emitter_definition *get_emitter(long emitter_index) const;
    __forceinline float get_sort_bias() const { return (float)m_sort_bias * 0.05f; }
    __forceinline unsigned char get_priority() const { return m_priority; }
    __forceinline bool get_allowed_to_create() const {
        unsigned char result = (m_flags >> _particle_system_disabled_for_debugging_bit) & 1;
        return !result;
    }
    __forceinline bool get_valid() const {
        bool result;
        if (m_particle.index == -1 ||
            !TAG_GET('prt3', const c_particle_definition, m_particle.index) ||
            m_emitters.count() <= 0)
            result = false;
        else
            result = true;
        return result;
    }
    __forceinline bool get_freeze_when_offscreen() const { return (m_flags & FLAG(_particle_system_freeze_when_offscreen_bit)) != 0; }
    __forceinline bool get_lod_always_1() const {
        unsigned char result = (m_flags >> _particle_system_lod_always_1_bit) & 1;
        return result != 0;
    }
    __forceinline bool get_lod_same_in_splitscreen() const {
        unsigned char result = (m_flags >> _particle_system_lod_same_in_splitscreen_bit) & 1;
        return result != 0;
    }
    __forceinline unsigned char get_render_when_zoomed() const {
        unsigned char result = (m_flags >> _particle_system_render_when_zoomed_bit) & 1;
        return result;
    }
    __forceinline unsigned char get_particle_system_die_when_orphaned() const {
        unsigned char result = (m_flags >> _particle_system_die_when_orphaned) & 1;
        return result;
    }
    __forceinline bool get_invisible() const {
        unsigned char result = (m_flags >> _particle_system_invisible_bit) & 1;
        return result != 0;
    }
    __forceinline bool get_gpu_occlusion() const {
        unsigned char result = (m_flags >> _particle_system_gpu_occlusion) & 1;
        return result != 0;
    }
    __forceinline const c_particle_definition *get_particle_definition() const {
        if (m_particle.index != -1)
            return TAG_GET('prt3', const c_particle_definition, m_particle.index);
        else
            return 0;
    }
};

typedef char particle_system_definition_size[(sizeof(c_particle_system_definition) == 0x5c) ? 1 : -1];
typedef char particle_system_definition_coordinate_offset[(offsetof(c_particle_system_definition, m_coordinate_system) == 0x18) ? 1 : -1];
typedef char particle_system_definition_location_offset[(offsetof(c_particle_system_definition, m_location_index) == 0x14) ? 1 : -1];
typedef char particle_system_definition_m_environment_offset[(offsetof(c_particle_system_definition, m_environment) == 0x1a) ? 1 : -1];
typedef char particle_system_definition_m_disposition_offset[(offsetof(c_particle_system_definition, m_disposition) == 0x1c) ? 1 : -1];
typedef char particle_system_definition_camera_offset[(offsetof(c_particle_system_definition, m_camera_mode) == 0x1e) ? 1 : -1];

typedef char particle_system_definition_m_near_fade_range_offset[(offsetof(c_particle_system_definition, m_near_fade_range) == 0x28) ? 1 : -1];
#endif // EFFECTS_PARTICLE_SYSTEM_DEFINITIONS_H
