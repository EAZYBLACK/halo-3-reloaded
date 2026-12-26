// blamlibxbox/havok_vehicle_physics_definitions.obj: from the records 0xdc560 0x2de828
// @flags /TP /O2 /Oc
#include "math/real_math_types.h"
#include <stddef.h>
#include "tag_files/tag_types.h"
#include "tag_files/tag_groups.h"
#include "physics/havok_vehicle_physics_definitions.h"
// @address 0x2f4178 ?havok_vehicle_physics_definition_fixup@@YAXPAUs_havok_vehicle_physics_definition@@@Z
// @address 0x6366a8 ??0phys_list_shape@@QAA@Vphys_fixup_tag@@@Z
// @address 0x6360e0 ?recompute_bounds_extents@phys_list_shape@@QAAXXZ


#include "physics/physics_model_shape_internal.h"
#include "physics/havok_vehicle_physics.h"
#ifdef HALO3_64BIT
#include "physics/havok_tag_unpack_64.h"

static void unpack_havok_vehicle_physics_shapes_64(s_tag_block *block)
{
    if (block->count <= 0 || tag_block_is_unpacked_64(block))
        return;

    s_vehicle_phantom_shape_definition *dst = (s_vehicle_phantom_shape_definition *)havok_unpack_alloc_64(
        (size_t)block->count * sizeof(s_vehicle_phantom_shape_definition));
    const char *src_base = (const char *)block->address;
    for (long i = 0; i < block->count; i++)
    {
        const char *src = src_base + (size_t)i * 0x330;
        dst[i].list_shape.m_edge_weld_disabled = (*(const char *)(src + 0x14)) != 0;
        memcpy(&dst[i].list_shape.m_child_info.m_size, src + 0x1c, sizeof(int));
        memcpy(&dst[i].list_shape.m_child_info.m_capacity_and_flags, src + 0x20, sizeof(int));
        memcpy(&dst[i].list_shape.m_aabb_half_extents, src + 0x30, sizeof(phys_vec4));
        memcpy(&dst[i].list_shape.m_aabb_center, src + 0x40, sizeof(phys_vec4));
        memcpy(&dst[i].multisphere_count, src + 0x50, sizeof(long));
        memcpy(&dst[i].flags, src + 0x54, sizeof(long));
        memcpy(&dst[i].aabb_phantom_rectangle, src + 0x58, sizeof(real_rectangle3d));

        for (long s = 0; s < 4; s++)
        {
            const char *sphere_src = src + 0x70 + (size_t)s * 0xa0;
            memcpy(&dst[i].multisphere_shapes[s].m_sphere_count, sphere_src + 0x10, sizeof(int));
            memcpy(dst[i].multisphere_shapes[s].m_sphere_array, sphere_src + 0x20,
                sizeof(phys_vec4) * phys_multi_sphere_shape::MULTI_SPHERE_MAX);
        }

        for (long c = 0; c < 4; c++)
        {
            const char *child_src = src + 0x2f0 + (size_t)c * 0x10;
            memcpy(&dst[i].list_shape_children[c].m_collision_filter_info, child_src + 0x04, sizeof(unsigned int));
            memcpy(&dst[i].list_shape_children[c].m_shape_size, child_src + 0x08, sizeof(int));
            memcpy(&dst[i].list_shape_children[c].m_child_shape_count, child_src + 0x0c, sizeof(int));
        }
    }
    block->address = dst;
    tag_block_mark_unpacked_64(block);
}
#endif

//  0xdc560 ?havok_vehicle_physics_get_phantom_aabb@@@@
bool havok_vehicle_physics_get_phantom_aabb(const s_havok_vehicle_physics_definition *physics, real_rectangle3d *aabb)
{
    bool result = false;
    if (physics->phantom_shapes_block.count != 0) {
        s_vehicle_phantom_shape_definition *shapes = (s_vehicle_phantom_shape_definition *)tag_block_get_element_with_size(
            &physics->phantom_shapes_block, 0, sizeof(s_vehicle_phantom_shape_definition));
        if ((shapes->flags & FLAG(_vehicle_phantom_shape_has_aabb_phantom_bit)) != 0) {
            *aabb = shapes->aabb_phantom_rectangle;
            result = true;
        }
    }
    return result;
}

void havok_vehicle_physics_definition_fixup(s_havok_vehicle_physics_definition *physics)
{
    if (physics->phantom_shapes_block.count != 0)
    {
#ifdef HALO3_64BIT
        unpack_havok_vehicle_physics_shapes_64(&physics->phantom_shapes_block);
#endif
        s_vehicle_phantom_shape_definition *shapes = (s_vehicle_phantom_shape_definition *)tag_block_get_element_with_size(
            &physics->phantom_shapes_block, 0, sizeof(s_vehicle_phantom_shape_definition));

        for (long shape_index = 0; shape_index < shapes->multisphere_count; shape_index++)
        {
            c_multi_sphere_shape *multi_sphere_shape = new (&shapes->multisphere_shapes[shape_index]) c_multi_sphere_shape(phys_fixup_tag());
        }

        if (shapes->multisphere_count > 0)
        {
            phys_list_shape::child_shape_entry *child_infos = shapes->list_shape_children;

            for (long shape_index = 0; shape_index < shapes->multisphere_count; shape_index++)
            {
                child_infos[shape_index].m_proxy_shape = &shapes->multisphere_shapes[shape_index];
                child_infos[shape_index].m_collision_filter_info = 0;
                const_cast<phys_shape *>(child_infos[shape_index].m_proxy_shape)->set_user_data(shape_index + 1);
            }

            c_list_shape *list_shape = new (&shapes->list_shape) c_list_shape(phys_fixup_tag());
            shapes->list_shape.m_child_info.m_data = shapes->list_shape_children;
            shapes->list_shape.recompute_bounds_extents();
        }
    }
}
