#ifndef ANIMATIONS_ANIMATION_DATA_H
#define ANIMATIONS_ANIMATION_DATA_H

#include <stddef.h>
#include "math/real_math_types.h"

class c_animation_data_sizes
{
public:
    __forceinline long total_size() const
    {
        return m_default_data + m_compressed_data + m_static_node_flags
            + m_animated_node_flags + m_movement_data + m_pill_offset_data
            + m_uncompressed_data;
    }
    __forceinline bool contains_movement_data() const { return m_movement_data != 0; }
    __forceinline bool contains_pill_offset_data() const { return m_pill_offset_data != 0; }
    __forceinline long get_pill_offset_data_size() const { return m_pill_offset_data; }
    // March 827f9ad8/827f9b18 and 827f9dd0/827f9e10.
    __forceinline long get_animated_node_flags_data_size() const { return m_animated_node_flags; }
    __forceinline long get_animated_node_flags_data_offset() const
    {
        return m_default_data + m_compressed_data + m_static_node_flags;
    }
    __forceinline long get_static_node_flags_data_size() const { return m_static_node_flags; }
    __forceinline long get_static_node_flags_data_offset() const
    {
        return m_default_data + m_compressed_data;
    }
    __forceinline long get_pill_offset_data_offset() const
    {
        return m_default_data + m_compressed_data + m_static_node_flags
            + m_animated_node_flags + m_movement_data;
    }

    signed char m_static_node_flags;
    signed char m_animated_node_flags;
    short m_movement_data;
    short m_pill_offset_data;
    short m_default_data;
    long m_uncompressed_data;
    long m_compressed_data;
};

// values of c_animation_data::m_movement_data_type, c_model_animation::frame_info_type
enum
{
    _animation_frame_info_none = 0,
    _animation_frame_info_xy_translation,
    _animation_frame_info_xy_translation_yaw_rotation,
    _animation_frame_info_xyz_translation_yaw_rotation,
    NUMBER_OF_ANIMATION_FRAME_INFO_TYPES
};

class c_animation_data
{
public:
    c_animation_data() : m_data(0), m_data_sizes(0), m_node_count(0), m_movement_data_type(_animation_frame_info_none) {}
    ~c_animation_data() {}
    bool valid() const;
    __forceinline long total_size() const { return m_data_sizes->total_size(); }
    __forceinline void setup(const unsigned char *data_address, long node_count, long movement_data_type,
        long frame_count, const c_animation_data_sizes *data_sizes)
    {
        m_data = data_address;
        m_data_sizes = data_sizes;
        m_movement_data_type = (unsigned char)movement_data_type;
        m_node_count = (unsigned char)node_count;
        m_frame_count = (short)frame_count;
    }
    void get_motion_data_for_frame(long frame_index, real_point3d *position, real_vector3d *position_delta) const;
    __forceinline bool contains_pill_offset_data() const { return m_data_sizes->contains_pill_offset_data(); }
    __forceinline const unsigned char *get_data(long offset, long size) const { return m_data + offset; }
    // March animation_data.h:307 (827f9b78): the two component sizes are real locals.
    __forceinline const unsigned char *get_flag_data(long offset, long size, long flag_offset) const
    {
        long aligned_component_size = ((m_node_count + 31) >> 5) * 4;
        offset += aligned_component_size * flag_offset;
        long component_size = size / 3;
        // March asserts component_size * 3 == size.
        return get_data(offset, component_size);
    }
    __forceinline const unsigned long *get_animated_rotation_flags() const
    {
        return (const unsigned long *)get_flag_data(m_data_sizes->get_animated_node_flags_data_offset(),
            m_data_sizes->get_animated_node_flags_data_size(), 0);
    }
    __forceinline const unsigned long *get_animated_translation_flags() const
    {
        return (const unsigned long *)get_flag_data(m_data_sizes->get_animated_node_flags_data_offset(),
            m_data_sizes->get_animated_node_flags_data_size(), 1);
    }
    __forceinline const unsigned long *get_animated_scale_flags() const
    {
        return (const unsigned long *)get_flag_data(m_data_sizes->get_animated_node_flags_data_offset(),
            m_data_sizes->get_animated_node_flags_data_size(), 2);
    }
    __forceinline const unsigned long *get_static_rotation_flags() const
    {
        return (const unsigned long *)get_flag_data(m_data_sizes->get_static_node_flags_data_offset(),
            m_data_sizes->get_static_node_flags_data_size(), 0);
    }
    __forceinline const unsigned long *get_static_translation_flags() const
    {
        return (const unsigned long *)get_flag_data(m_data_sizes->get_static_node_flags_data_offset(),
            m_data_sizes->get_static_node_flags_data_size(), 1);
    }
    __forceinline const unsigned long *get_static_scale_flags() const
    {
        return (const unsigned long *)get_flag_data(m_data_sizes->get_static_node_flags_data_offset(),
            m_data_sizes->get_static_node_flags_data_size(), 2);
    }
    // March 82870988; the flag words are indexed by node, least-significant bit first.
    __forceinline bool node_contains_animated_translation_data(short node_index) const
    {
        return (get_animated_translation_flags()[node_index >> 5] & (1 << (node_index & 31))) != 0;
    }
    __forceinline const unsigned char *get_pill_offset_data() const
    {
        return get_data(m_data_sizes->get_pill_offset_data_offset(), m_data_sizes->get_pill_offset_data_size());
    }

    const unsigned char *m_data;
    const c_animation_data_sizes *m_data_sizes;
    unsigned char m_node_count;
    unsigned char m_movement_data_type;
    short m_frame_count;
};

#if !defined(_WIN64) && !defined(__LP64__)
typedef char animation_data_sizes_size[(sizeof(c_animation_data_sizes) == 0x10) ? 1 : -1];
typedef char animation_data_sizes_default_offset[(offsetof(c_animation_data_sizes, m_default_data) == 6) ? 1 : -1];
typedef char animation_data_sizes_compressed_offset[(offsetof(c_animation_data_sizes, m_compressed_data) == 12) ? 1 : -1];
typedef char animation_data_size[(sizeof(c_animation_data) == 12) ? 1 : -1];
typedef char animation_data_frame_count_offset[(offsetof(c_animation_data, m_frame_count) == 10) ? 1 : -1];
#endif

// Functions defined in tu/blamlibxbox/animation_data.cpp.

extern "C" void animation_data_merge_flags(const c_animation_data *buffer, unsigned char *destination);

#endif // ANIMATIONS_ANIMATION_DATA_H
