// objectslibxbox/widgets.obj: from the records 0xfc488 0x335830 0x335928 0x335a70 0x335bc0 0x335cd0 0x335dc0 0x335e48 0x335f20 0x336098 0x336128 0x336208 0x3362a8 0x55aea8
#include "geometry/geometry_sampling.h"
#include "ai/ai_tls_data.h"
// @flags /TP /O2 /J /Oc
#include "memory/data_types.h"
#include "memory/tls_data_arrays.h"
#include "math/matrix_math_types.h"
#include "math/real_math.h"
#include "tag_files/tag_types.h"
// @address 0x34bf68 ?set_real_quaternion@c_short_quaternion@@QAAXPAUreal_quaternion@@@Z
// @address 0x34b7f8 ?widget_type_new_on_object@@YAXJFJ@Z
// @address 0x574d10 ?__tls_set_g_flocks_data_allocator@@YAXPAX@Z
#include <vectorintrinsics.h>
#include "cache/restricted_memory_regions.h"
#include "gpu_particle/particle_block.h"
#include "objects/widgets/widgets.h"
#include "objects/widgets/widget_types.h"
#include "memory/data.h"
#include "effects/transparent_sort_layer_types.h"
#include "cache/cache_files.h"
#include "render/render_objects_static_lighting.h"
#include "math/unit_vector_quantization.h"
#include "math/word_quantized_position.h"
#include "objects/object_header.h"
#include "math/matrix_math.h"
#include "cache/restricted_memory_layout.h"
#include "objects/widgets/widget_allocator.h"
#include "tag_files/tag_groups.h"

#include "math/short_quaternion.h"

#include "objects/object_definitions.h"
#include "cache/restricted_memory_registration.h"
#include "multithreading/thread_tls.h"

// @address 0x1201f60 g_widget_data
__declspec(thread) s_data_array *g_widget_data;

static __forceinline widget_type_definition *widgets_type_get(short type)
{
    return &widget_type_table()[type];
}
// @address 0x34b700 ?widgets_dispose_from_old_structure_bsp@@YAXK@Z
void widgets_dispose_from_old_structure_bsp(unsigned long deactivating_structure_bsp_mask)
{
    struct s_widgets_dispose_iterator
    {
        widget_datum *datum;
        s_data_iterator iterator;
    };
    struct s_widgets_dispose_query
    {
        long structure_index;
        s_location location;
    };
    widget_datum *datum;
    s_widgets_dispose_iterator iterator;
    iterator.iterator.absolute_index = -1;
    iterator.iterator.index = -1;
    iterator.iterator.data = g_widget_data;
    datum = (widget_datum *)data_iterator_next(&iterator.iterator);
    iterator.datum = datum;
    while (datum != 0)
    {
        if ((widget_type_table()[datum->type].flags & FLAG(_widget_can_be_unnattached_from_object_bit)) != 0)
        {
            widget_type_definition *type_definition = widgets_type_get(datum->type);
            if (type_definition->get_location != 0)
            {
                real_point3d position;
                s_widgets_dispose_query query;
                type_definition->get_location(datum->type_datum_index, &position, &query.location, &query.structure_index);
                if (query.structure_index == -1 && (deactivating_structure_bsp_mask & (1 << (signed char)query.location.cluster_reference.bsp_index)) != 0)
                {
                    type_definition->delete_proc(datum->type_datum_index);
                    ::datum_delete(g_widget_data, iterator.iterator.index);
                }
            }
        }
        datum = (widget_datum *)data_iterator_next(&iterator.iterator);
        iterator.datum = datum;
    }
}

void c_short_quaternion::set_real_quaternion(real_quaternion *quaternion)
{
    quaternion_normalize(quaternion);
    i = (short)(quaternion->v.i * 32767.0f);
    j = (short)(quaternion->v.j * 32767.0f);
    k = (short)(quaternion->v.k * 32767.0f);
    w = (short)(quaternion->w * 32767.0f);
}

void widget_type_new_on_object(long object_index, short type, long definition_index)
{
    object_datum *object = object_get(object_index);
    if (type != -1 && definition_index != -1)
    {
        widget_type_definition *type_definition = widgets_type_get(type);
        long widget_index = ::datum_new(g_widget_data);
        if (widget_index != -1)
        {
            widget_datum *widget = datum_get<widget_datum>(g_widget_data, widget_index);
            widget->type = type;
            if (type_definition->new_proc)
            {
                real_matrix4x3 matrix;
                matrix4x3_identity(&matrix);
                widget->type_datum_index = type_definition->new_proc(definition_index, object_index, &matrix);
                if (widget->type_datum_index != -1)
                {
                    widget->next_widget_index = object->first_widget_index;
                    object->first_widget_index = widget_index;
                }
                else
                {
                    ::datum_delete(g_widget_data, widget_index);
                }
            }
            else
            {
                widget->next_widget_index = object->first_widget_index;
                object->first_widget_index = widget_index;
                widget->type_datum_index = -1;
            }
        }
    }
}

// @address 0x34b940 ?widget_delete_type_datum@@YAXJJ_N@Z
void widget_delete_type_datum(long object_index, long delete_widget_type_index, bool actually_delete)
{
    if (delete_widget_type_index != -1)
    {
        object_datum *object = object_get(object_index);
        long widget_index = object->first_widget_index;
        if (widget_index != -1)
        {
            widget_datum *widget = datum_get<widget_datum>(g_widget_data, widget_index);
            if (widget->type_datum_index == delete_widget_type_index)
            {
                widget_type_definition *type_definition = widgets_type_get(widget->type);
                long next_widget_index = widget->next_widget_index;
                widget->next_widget_index = -1;
                object->first_widget_index = next_widget_index;
                if (actually_delete)
                {
                    if (widget->type_datum_index != -1)
                        type_definition->delete_proc(widget->type_datum_index);
                    ::datum_delete(g_widget_data, widget_index);
                }
            }
            else
            {
                while (widget_index != -1)
                {
                    widget_datum *current = datum_get<widget_datum>(g_widget_data, widget_index);
                    long next_widget_index = current->next_widget_index;
                    if (next_widget_index != -1)
                    {
                        widget_datum *next = datum_get<widget_datum>(g_widget_data, next_widget_index);
                        if (next->type_datum_index == delete_widget_type_index)
                        {
                            current->next_widget_index = next->next_widget_index;
                            next->next_widget_index = -1;
                            if (actually_delete)
                            {
                                widget_type_definition *next_type_definition = widgets_type_get(next->type);
                                if (next->type_datum_index != -1)
                                    next_type_definition->delete_proc(next->type_datum_index);
                                ::datum_delete(g_widget_data, next_widget_index);
                            }
                            widget_index = -1;
                        }
                        else
                            widget_index = next_widget_index;
                    }
                    else
                        widget_index = -1;
                }
            }
        }
    }
}

// @address 0x34ba90 ?widget_submit_transparent@@YAXJ@Z
void widget_submit_transparent(long widget_index)
{
    struct s_widgets_submit_query
    {
        long structure_index;
        s_location location;
    };
    widget_datum *datum = datum_get<widget_datum>(g_widget_data, widget_index);
    widget_type_definition *type_definition = widgets_type_get(datum->type);
    bool transparent = (widget_type_table()[datum->type].flags & FLAG(_widget_all_are_transparent_bit)) != 0 ||
        (type_definition->get_is_transparent != 0 && type_definition->get_is_transparent(datum->type_datum_index) != 0);
    if (transparent && type_definition->transparent_render != 0 && type_definition->get_location != 0)
    {
        real_point3d position;
        s_widgets_submit_query query;
        type_definition->get_location(datum->type_datum_index, &position, &query.location, &query.structure_index);
        c_transparency_renderer::add_element(
            &position, 0, 0.0f, _transparent_sort_layer_normal, type_definition->transparent_render, 0, datum->type_datum_index, 0.0f);
    }
}

// @address 0x34bba0 ?widgets_render_opaque@@YAXJJ@Z
void widgets_render_opaque(long object_index, long entry_point)
{
    long datum_index = object_get(object_index)->first_widget_index;
    while (datum_index != -1)
    {
        widget_datum *datum = datum_get<widget_datum>(g_widget_data, datum_index);
        widget_type_definition *type_definition = widgets_type_get(datum->type);
        bool skip = (widget_type_table()[datum->type].flags & FLAG(_widget_all_are_transparent_bit)) != 0 ||
            (type_definition->get_is_transparent != 0 && type_definition->get_is_transparent(datum->type_datum_index) != 0);
        if (!skip && type_definition->shader_render_proc != 0)
            type_definition->shader_render_proc(datum->type_datum_index, entry_point);
        datum_index = datum->next_widget_index;
    }
}

// @address 0x34bc90 ?get_real_vector3d@c_dword_unit_vector@@QBAXPATreal_vector3d@@@Z
void c_dword_unit_vector::get_real_vector3d(real_vector3d *vector) const
{
    unsigned long packed = m_vector;
    __vector4 shift_r = __vspltisw(-16);
    __vector4 unpacked = __vspltw(__lvlx(&packed, 0), 0);
    shift_r = __vsrw(__lvx(&k_dhenn3_unpack_shift, 0), shift_r);
    unpacked = __vslw(unpacked, __lvx(&k_dhenn3_unpack_shift, 0));
    unpacked = __vsraw(unpacked, shift_r);
    unpacked = __vcfsx(unpacked, 0);
    unpacked = __vmulfp(unpacked, __lvx(&k_dhenn3_unpack_scale, 0));
    vector->i = unpacked.x;
    vector->j = unpacked.y;
    vector->k = unpacked.z;
    normalize3d(vector);
}

void __tls_set_g_flocks_data_allocator(void *new_address)
{
    data_set_new_base_address(&g_flocks_data, (s_data_array *)new_address);
}

// @address 0x34bd18 ?get_real_point3d@c_word_quantized_position@@QBAXPBTreal_rectangle3d@@PATreal_point3d@@@Z
void c_word_quantized_position::get_real_point3d(const real_rectangle3d *bounding_box, real_point3d *position) const
{
    float x_extent = bounding_box->x1 - bounding_box->x0;
    float y_extent = bounding_box->y1 - bounding_box->y0;
    float z_extent = bounding_box->z1 - bounding_box->z0;

    ::set_real_point3d(position, bounding_box->x0, bounding_box->y0, bounding_box->z0);
    if (x_extent > 0.0f)
        position->x = bounding_box->x0 + x_extent * ((float)m_position[0] / 65535.0f);
    if (y_extent > 0.0f)
        position->y = bounding_box->y0 + y_extent * ((float)m_position[1] / 65535.0f);
    if (z_extent > 0.0f)
        position->z = bounding_box->z0 + z_extent * ((float)m_position[2] / 65535.0f);
}
#define WIDGETS_MAX(a, b) ((a) > (b) ? (a) : (b))
#define WIDGETS_MIN(a, b) ((a) < (b) ? (a) : (b))
#define WIDGETS_PIN(value, lower, upper) WIDGETS_MIN(WIDGETS_MAX(value, lower), upper)

// @address 0x34bdf0 ?set_real_point3d@c_word_quantized_position@@QAAXPBTreal_rectangle3d@@PBTreal_point3d@@@Z
void c_word_quantized_position::set_real_point3d(const real_rectangle3d *bounding_box, const real_point3d *position)
{
    float x_extent = bounding_box->x1 - bounding_box->x0;
    float y_extent = bounding_box->y1 - bounding_box->y0;
    float z_extent = bounding_box->z1 - bounding_box->z0;
    m_position[2] = 0;
    m_position[1] = 0;
    m_position[0] = 0;
    if (x_extent > 0.0f)
        m_position[0] = (unsigned short)(WIDGETS_PIN((position->x - bounding_box->x0) / x_extent, 0.0f, 1.0f) * 65535.0f);
    if (y_extent > 0.0f)
        m_position[1] = (unsigned short)(WIDGETS_PIN((position->y - bounding_box->y0) / y_extent, 0.0f, 1.0f) * 65535.0f);
    if (z_extent > 0.0f)
        m_position[2] = (unsigned short)(WIDGETS_PIN((position->z - bounding_box->z0) / z_extent, 0.0f, 1.0f) * 65535.0f);
}

__forceinline void c_short_quaternion::get_real_quaternion(real_quaternion *quaternion) const
{
    quaternion->v.i = (float)i / 32767.0f;
    quaternion->v.j = (float)j / 32767.0f;
    quaternion->v.k = (float)k / 32767.0f;
    quaternion->w = (float)w / 32767.0f;
    quaternion_normalize(quaternion);
}

// @address 0x34bff8 ?get_real_matrix4x3@c_short_quaternion@@QBAXPAUreal_matrix4x3@@@Z
void c_short_quaternion::get_real_matrix4x3(real_matrix4x3 *matrix) const
{
    real_quaternion quaternion;
    get_real_quaternion(&quaternion);
    matrix4x3_rotation_from_quaternion(matrix, &quaternion);
}

// the restricted-memory allocator family (region 3, layout 3): the template as camera_scripting.cpp declares it

template<> void *t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_widget_data_allocator>::allocate(
    unsigned int size, const char *name)
{
    long member_index = restricted_memory_register_member(&g_restricted_regions[k_game_state_shared_region], name, "", size, 0,
        __tls_set_g_widget_data_allocator, 0, 0);
    data_set_new_base_address(&g_widget_data, (s_data_array *)restricted_region_get_member_address(k_game_state_shared_region, member_index));
    m_member_index = member_index;
    m_thread_id = get_current_thread_index();
    return restricted_region_get_member_address(k_game_state_shared_region, member_index);
}

template<> void t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_widget_data_allocator>::deallocate(void *memory)
{
    g_widget_data = 0;
    restricted_region_free_member(k_game_state_shared_region, m_member_index);
}

// the object's widgets, one widget_type_new_on_object per element of its definition's list

static __forceinline short widgets_type_index_from_id(unsigned long id)
{
    short index = -1;
    for (short j = 0; j < 4; j++)
    {
        if (widgets_type_get(j)->group_tag == id)
        {
            index = j;
            break;
        }
    }
    return index;
}

// @address 0x10c350 ?widgets_new@@YAXJ@Z
void widgets_new(long object_index)
{
    object_datum *object = object_get(object_index);
    _object_definition *definition = TAG_GET('obje', _object_definition, object->definition_index);
    object->first_widget_index = -1;
    for (short i = 0; i < definition->widgets.count; i++)
    {
        s_tag_reference *element = TAG_BLOCK_GET_ELEMENT(&definition->widgets, i, s_tag_reference);
        short type = widgets_type_index_from_id(element->group_tag);
        widget_type_new_on_object(object_index, type, element->index);
    }
}

typedef t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_widget_data_allocator> t_widget_data_allocator;
// @address 0x7bdbb8 ?g_widget_data_allocator@@3V?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_widget_data_allocator@@YAXPAX@Z@@A
t_widget_data_allocator g_widget_data_allocator;
