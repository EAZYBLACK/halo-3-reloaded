#ifndef RASTERIZER_XENON_COMMAND_BUFFER_CACHE_TYPES_H
#define RASTERIZER_XENON_COMMAND_BUFFER_CACHE_TYPES_H

typedef struct _D3DRECT D3DRECT;
#include <xtl.h>
#include <stddef.h>
#include "math/real_math_types.h"
#include "cseries/cseries.h"
#include "rasterizer/xenon/command_buffer_cache_entry_types.h"
#include "rasterizer/xenon/rasterizer_xenon_main.h"

// Remembers the recorded graphics commands of each mesh part, so that a part drawn again is replayed instead of set up again
// (the use_command_buffers setting). An entry is thrown away when a resource it was recorded with has moved since.
struct D3DCommandBuffer;
class c_render_method;
struct geometry_material;
struct s_mesh;
struct s_part;
struct s_render_geometry;

struct s_cached_command_buffer {
    unsigned int key_low;
    unsigned int key_high;
    union {
        unsigned int unused;
        D3DCommandBuffer *buffer;
    };
    unsigned int flags;
    union
    {
        unsigned int key_range;
        struct { unsigned short key_index; unsigned short key_count; };
    };
};

struct s_rasterizer_xenon_mask
{
    union
    {
        unsigned __int64 words[5];
        struct { unsigned __int64 groups; unsigned __int64 bits[4]; };
    };
};

struct s_command_buffer_resource_snapshot
{
    unsigned __int64 key;
};

class c_command_buffer_cache
{
public:
    c_command_buffer_cache();
    bool initialize();
    void reset();
    bool new_entry(s_command_buffer_cache_entry **out_entry, unsigned __int64 data, long type);
    s_command_buffer_resource_snapshot *new_resource_snapshot(s_command_buffer_cache_entry *request);
    s_cached_command_buffer **find_entry(unsigned __int64 key, unsigned int type);
    bool cache_if_needed_and_render(unsigned __int64 p0, const s_render_geometry *geometry, const s_mesh *mesh, const s_part *part, int mode, const geometry_material *materials);
    void set_dynamic_render_state(s_cached_command_buffer *cached, long context, const c_render_method *render_method, const s_mesh *mesh, long entry_point);
    unsigned char record(s_cached_command_buffer *cached, const c_render_method *render_method, long tag_index, const s_render_geometry *geometry, const s_mesh *part, const s_part *range, long mode);
    unsigned char record_streams(s_command_buffer_cache_entry *request, const s_render_geometry *owner, const s_mesh *part, long *index_type);
    unsigned char record_render_method(s_cached_command_buffer *request, const c_render_method *render_method, long vertex_type, long transfer_type, long entry_point);
    void initialize_masks();
    void begin_frame();
    s_command_buffer_cache_entry m_entries[3072];
    long m_entry_count;
    s_cached_command_buffer *hash_table[12287];
    union { unsigned int constant_data[4096][4]; real_vector4d constants[4096]; };
    union { unsigned int constant_keys[4096]; long constant_registers[4096]; };
    long m_constant_count;
    s_command_buffer_resource_snapshot m_resource_snapshots[12288];
    long m_resource_snapshot_count;
    void *m_physical_buffer;
    unsigned int physical_offset;
    void *m_runtime_buffer;
    unsigned int runtime_offset;
    void *m_command_buffer;
    long submit_count;
    long m_recorded_snapshot_count;
    bool alternate_entry_point;
    long m_tiling_configuration;
    long m_command_buffer_flags;
    long m_tile_count;
    const D3DRECT *m_tile_rects;
    s_rasterizer_xenon_mask pixel_constant_masks[2];
    s_rasterizer_xenon_mask vertex_constant_mask;
    long transparent;
    D3DTAGCOLLECTION state_a;
    D3DTAGCOLLECTION transparent_state;
    D3DTAGCOLLECTION opaque_state;
    long collision_overflow_count;
    long collision_count;
    long command_buffer_build_count;
    long command_buffer_invalidation_count;
    long command_buffer_clone_failure_count;
    long texture_entry_count;
};

STATIC_ASSERT_ABI32(offsetof(c_command_buffer_cache, constant_registers) == 0x2b000, command_buffer_cache_registers_offset);
STATIC_ASSERT(sizeof(s_rasterizer_xenon_mask) == 40, command_buffer_cache_memory_layout_1);
STATIC_ASSERT(sizeof(s_command_buffer_resource_snapshot) == 8, command_buffer_cache_memory_layout_2);
STATIC_ASSERT_ABI32(offsetof(c_command_buffer_cache, hash_table) == 0xf004, command_buffer_cache_memory_layout_3);
STATIC_ASSERT_ABI32(offsetof(c_command_buffer_cache, constant_data) == 0x1b000, command_buffer_cache_memory_layout_4);
STATIC_ASSERT_ABI32(offsetof(c_command_buffer_cache, m_resource_snapshots) == 0x2f008, command_buffer_cache_memory_layout_5);
STATIC_ASSERT_ABI32(offsetof(c_command_buffer_cache, pixel_constant_masks) == 0x47040, command_buffer_cache_memory_layout_6);
STATIC_ASSERT_ABI32(offsetof(c_command_buffer_cache, state_a) == 0x470c0, command_buffer_cache_memory_layout_7);
STATIC_ASSERT_ABI32(offsetof(c_command_buffer_cache, transparent) == 0x470b8, command_buffer_cache_memory_layout_9);
STATIC_ASSERT_ABI32(sizeof(c_command_buffer_cache) == 0x47150, command_buffer_cache_memory_layout_8);

#endif
