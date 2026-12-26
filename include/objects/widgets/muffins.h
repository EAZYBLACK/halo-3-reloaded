#ifndef OBJECTS_WIDGETS_MUFFINS_H
#define OBJECTS_WIDGETS_MUFFINS_H

// Functions defined in tu/objectslibxbox/muffins.cpp.

#include <stddef.h>
#include "math/matrix_math_types.h"
#include "cache/restricted_memory_regions.h"

struct s_data_array;
struct s_muffin_type;

void __tls_set_g_muffin_data_allocator(void *new_address);

// The muffin data allocator (restricted region 3), defined in muffins.cpp.
extern t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_muffin_data_allocator> g_muffin_data_allocator;

// The muffin data array (thread-local slot; muffins_initialize creates it, "muffin", 10 x 0x1890).
extern "C" {
extern __declspec(thread) s_data_array *g_muffin_data;
}
static __forceinline s_data_array *&tls_muffin_data() { return g_muffin_data; }

struct s_muffin
{
    // bits of s_muffin::flags
    enum e_flags
    {
        _muffin_initialize_bit = 0,
        _muffin_visible_bit,
        _muffin_dead_bit,
        _muffin_immortal_bit,
        _muffin_matrices_valid_bit
    };

    unsigned char flags;
    unsigned char type_index;
    unsigned char attached_node_index;
    unsigned char mesh_index;
    unsigned short event_delay;
    unsigned char scale;
    long marker_name;
    long birth_time;
    real_point3d jiggle_position;
    real_vector3d jiggle_velocity;
    real_matrix4x3 fixed_node_to_muffin_matrix;
    real_matrix4x3 fixed_world_to_muffin_matrices[2];
};

struct s_muffin_datum
{
    short identifier;
    unsigned char flags;
    unsigned char muffin_count;
    s_muffin muffins[32];
    long definition_index;
    long object_index;
    float time_accumulator;

    static s_muffin_datum *get(long muffin_datum_index);
};

#if defined(_M_PPCBE) || defined(_XBOX)
typedef char muffin_piece_size[(sizeof(s_muffin) == 0xc4) ? 1 : -1];
typedef char muffin_piece_fixed_node_to_muffin_matrix_offset[(offsetof(s_muffin, fixed_node_to_muffin_matrix) == 0x28) ? 1 : -1];
typedef char muffin_datum_size[(sizeof(s_muffin_datum) == 0x1890) ? 1 : -1];
typedef char muffin_datum_object_offset[(offsetof(s_muffin_datum, object_index) == 0x1888) ? 1 : -1];
#endif

void muffins_dispose();
void __tls_set_g_havok_proxy_data_allocator(void *new_address);
void muffins_transfer_to_new_object(long old_object_index, long new_object_index);
bool object_has_muffins(long object_index);
void muffins_initialize(void);
void muffins_delete(long muffin_datum_index);
long muffins_new(long muffin_definition_index, long object_index, real_matrix4x3 *unattached_matrix);
void muffins_render_debug(long object_index, long muffin_index);
void muffins_render_opaque(long muffin_index, long entry_point);
bool muffins_get_is_transparent(long muffin_index);
void muffins_update(float dt);
void muffins_transfer(long object_widget_index, long old_object_index, long new_object_index);

extern "C" void muffin_kill_muffin(s_muffin *piece, s_muffin_datum *muffin,
    const s_muffin_type *piece_definition);
extern "C" void muffins_initialize_for_new_map();
extern "C" void muffins_dispose_from_old_map();
bool muffin_create(long muffin_datum_index, long object_index);

#endif // OBJECTS_WIDGETS_MUFFINS_H
