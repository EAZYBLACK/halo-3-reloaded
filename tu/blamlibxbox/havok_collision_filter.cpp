// blamlibxbox/havok_collision_filter.obj: from the records 0x105330 0x105678 0x105700 0x105b40 0x105ca8 0x25eeb8 0x262370 0x262488 0x262560 0x262590 0x2626a0 0x262790 0x262880 0x262d08 0x262d70 0x262d78 0x262d80 0x262d88
// @flags /TP /O2 /Oc
#include "objects/object_datum.h"
#include <stddef.h>
#include "memory/datum_index.h"
#include "physics/physics_model_primitive.h"
#include "phys/phys_dynamics.h"
#include "phys/phys_group_filter.h"
#include "phys/phys_transform_shape.h"
#include "phys/phys_bounding_shape.h"
#include "physics/havok_component_class.h"
#include "physics/havok_component_globals.h"
#include "physics/havok_environment_surface_shape.h"
#include "physics/havok_environment_mopp_bv_tree_shape.h"
#include "memory/data_types.h"
#include "memory/tls_globals.h"
#include "physics/havok_monitor_storage.h"
// @address 0x76b940 g_havok_globals
// @address 0x115b70 group_filter_is_disabled_shape_vs_phantom_collision
// @address 0x273c70 ?havok_initialize_collision_filter@@YAPAVphys_group_filter@@XZ
// @address 0x270378 ?havok_group_soft_surface_sink_class_get@@YA?AW4e_soft_surface_sink_class@@W4e_havok_group@@@Z
// @address 0x273878 ?allows_collision@c_group_filter@@UBA?AVphys_bool@@ABUphys_ray_input@@ABVphys_shape@@ABVphys_shape_container@@I@Z
// @address 0x273980 havok_collision_filter_get_primitive
// @address 0x273a90 group_filter_is_phantom_shape_a_versus_phantom_b_collision
// @address 0x115540 group_filter_is_phantom_shape_versus_phantom_collision
// @address 0x1155c8 group_filter_is_phantom_shape_versus_environment_collision
// @address 0x273760 ?allows_collision@c_group_filter@@UBA?AVphys_bool@@ABVphys_collider@@0@Z
// @address 0x273b80 group_filter_is_no_collision_with_environment_rigid_body_vs_environment
// @address 0x115a08 group_filter_collidable_b_evalulate_primitive_collision_group
// @address 0x63bf30 ??0phys_group_filter@@QAA@XZ
// @address 0x63be40 ?disable_layer_bits@phys_group_filter@@QAAXII@Z
// @address 0x63bd78 ?enable_collisions_by_mask@phys_group_filter@@QAAXII@Z
// @address 0x63bdd0 ?enable_collisions_between@phys_group_filter@@QAAXHH@Z
// @address 0x63be08 ?disable_layer_pair@phys_group_filter@@QAAXHH@Z
// @address 0x620448 ?allocate_chunk@phys_thread_memory@@QAAPAXHW4phys_memory_class@@@Z
// @address 0x63bd28 ?allows_collision@phys_group_filter@@UBA?AVphys_bool@@ABUphys_ray_input@@ABVphys_shape@@ABVphys_shape_container@@I@Z
// @address 0x63c020 ?allows_collision@phys_group_filter@@UBA?AVphys_bool@@ABVphys_collider@@0@Z
// @address 0x63c030 ?allows_collision@phys_group_filter@@UBA?AVphys_bool@@ABUphys_world_ray_input@@ABVphys_collider@@@Z
#include "physics/havok_collision_filter.h"
#include "physics/havok_component.h"
#include "physics/havok_runtime_pool.h"

#include "physics/havok_collision_surface_shape.h"
#include "physics/havok_shape_key.h"



#include "phys/phys_base_types.h"

#include "phys/phys_thread_memory.h"
// Compiler-generated: the vtables of c_group_filter, its deleting destructor and the this-adjusting thunks of its
// secondary vtables.
// @address 0x232c ??_7c_group_filter@@6Bphys_ref_object@@@
// @address 0x40cd0 ??_7c_group_filter@@6Bphys_collider_pair_filter@@@
// @address 0xc98 ??_7c_group_filter@@6Bphys_compound_shape_filter@@@
// @address 0x40cd8 ??_7c_group_filter@@6Bphys_ray_compound_shape_filter@@@
// @address 0x40ce0 ??_7c_group_filter@@6Bphys_ray_collider_filter@@@
// @address 0x65a318 ??_Gc_group_filter@@UAAPAXI@Z
// @address 0x274170 ??_Ec_group_filter@@W7AAPAXI@Z
// @address 0x274178 ??_Ec_group_filter@@WM@AAPAXI@Z
// @address 0x274160 ??_Ec_group_filter@@WBA@AAPAXI@Z
// @address 0x274168 ??_Ec_group_filter@@WBE@AAPAXI@Z
struct phys_ray_input;
struct phys_world_ray_input;
struct phys_collision_input;
class phys_shape;
class phys_shape_container;
class phys_collision_proxy;
class c_group_filter : public phys_group_filter {
public:
    c_group_filter() {}
    virtual phys_bool allows_collision(const phys_collider &a, const phys_collider &b) const;
    virtual phys_bool allows_collision(const phys_collision_input &input,
        const phys_collision_proxy &body_a,
        const phys_collision_proxy &body_b,
        const phys_shape_container &container_b,
        unsigned int key_b) const;
    virtual phys_bool allows_collision(const phys_ray_input &input,
        const phys_shape &shape,
        const phys_shape_container &container,
        unsigned int key) const;
    virtual phys_bool allows_collision(const phys_world_ray_input &input,
        const phys_collider &collidable) const;
private:
    __forceinline bool is_environment_mopp_versus_mopp_collision(
        const phys_collision_proxy &body_a,
        const phys_shape_container &container_b,
        unsigned int key_b) const;
    __forceinline bool is_disable_gravity_lift_rigid_body_collision(
        unsigned long collision_filter_info_a,
        unsigned long collision_filter_info_b,
        const phys_collision_proxy &body_a,
        const phys_shape_container &b_container,
        unsigned int b_key) const;
    __forceinline bool is_dead_environment_shape_key(
        long havok_group_a,
        const phys_shape &b_shape,
        unsigned int b_key) const;
    __forceinline bool is_primitive_collision(
        const phys_collision_proxy &body_a,
        const phys_collision_proxy &body_b,
        const phys_shape_container &container_b,
        unsigned int key_b,
        bool *is_collision_enabled) const;
    char m_storage[256 - sizeof(phys_group_filter)];
};


// @address 0x273950 ?allows_collision@c_group_filter@@UBA?AVphys_bool@@ABUphys_world_ray_input@@ABVphys_collider@@@Z

namespace {
static __forceinline bool havok_collision_filter_is_convex_shape(const phys_shape *shape)
{
    bool convex = false;
    switch (shape->get_type_id()) {
    case PHYS_SHAPE_CONVEX:
    case PHYS_SHAPE_SPHERE:
    case PHYS_SHAPE_TRIANGLE:
    case PHYS_SHAPE_BOX:
    case PHYS_SHAPE_CAPSULE:
    case PHYS_SHAPE_CONVEX_HULL:
    case PHYS_SHAPE_CONVEX_OFFSET:
    case PHYS_SHAPE_CONVEX_XFORM:
    case PHYS_SHAPE_USER0:
        convex = true;
        break;
    }
    return convex;
}
}


typedef char phys_shape_buffer[512];

namespace {
static __forceinline bool havok_collision_filter_is_environment_rigid_body(const phys_rigid_body *body)
{
    phys_rigid_body *const *environment_bodies = g_havok_globals.environment_bodies;
    bool result = false;
    for (long i = 0; i < 16; i++) {
        if (environment_bodies[i] == body) {
            result = true;
            break;
        }
    }
    return result;
}
}



__forceinline bool c_group_filter::is_environment_mopp_versus_mopp_collision(
    const phys_collision_proxy &body_a,
    const phys_shape_container &container_b,
    unsigned int key_b) const
{
    bool result = false;
    if (body_a.get_shape()->get_type_id() == PHYS_SHAPE_BVH_TREE)
    {
        const phys_rigid_body *rigid_body_a = phys_get_rigid_body(body_a.get_root_collider());
        if (rigid_body_a != 0 && ::havok_entity_get_havok_component_index(rigid_body_a) == -1)
        {
            __declspec(align(16)) phys_shape_buffer buffer;
            const phys_shape *shape_b = container_b.get_child_shape(key_b, buffer);
            result = shape_b != 0 && shape_b->get_type_id() == PHYS_SHAPE_BVH_TREE;
        }
    }
    return result;
}

__forceinline bool c_group_filter::is_disable_gravity_lift_rigid_body_collision(
    unsigned long collision_filter_info_a,
    unsigned long collision_filter_info_b,
    const phys_collision_proxy &body_a,
    const phys_shape_container &b_container,
    unsigned int b_key) const
{
    long group_a = collision_filter_info_a & 0x1f;
    long group_b = collision_filter_info_b & 0x1f;
    bool result = false;
    if (group_b == 8 && b_key != (unsigned int)-1)
    {
        __declspec(align(16)) phys_shape_buffer buffer;
        const phys_shape *shape_b = b_container.get_child_shape(b_key, buffer);
        if (shape_b->get_type_id() != PHYS_SHAPE_BOUNDING)
        {
            unsigned long mask = 0x10622;
            result = ((1 << group_a) & mask) == 0;
        }
    }
    return result;
}

__forceinline bool c_group_filter::is_dead_environment_shape_key(
    long havok_group_a,
    const phys_shape &b_shape,
    unsigned int b_key) const
{
    bool result = false;
    unsigned long user_data = b_shape.get_user_data();
    const c_environment_surface_shape *surface_shape = 0;
    switch (user_data)
    {
    case k_environment_surface_shape_user_data:
        surface_shape = (const c_environment_surface_shape *)&b_shape;
        break;
    case k_environement_body_user_data:
        surface_shape = ((const c_environment_mopp_bv_tree_shape *)&b_shape)->get_environment_surface_shape();
        break;
    }
    if (surface_shape != 0)
    {
        long surface_index;
        long sink_class;
        long type;
        values_from_shape_key(&surface_index, &sink_class, &type, b_key);
        if (type == 1 && sink_class != _soft_surface_sink_class_all && havok_group_soft_surface_sink_class_get((e_havok_group)havok_group_a) != sink_class)
        {
            result = true;
        }
        else
        {
            result = !surface_shape->is_key_alive(b_key);
        }
    }
    return result;
}

__forceinline bool c_group_filter::is_primitive_collision(
    const phys_collision_proxy &body_a,
    const phys_collision_proxy &body_b,
    const phys_shape_container &container_b,
    unsigned int key_b,
    bool *is_collision_enabled) const
{
    __declspec(align(16)) phys_shape_buffer buffer;
    const phys_shape *shape_b;
    if (key_b != (unsigned int)-1)
    {
        shape_b = container_b.get_child_shape(key_b, buffer);
    }
    else
    {
        shape_b = body_b.get_shape();
    }
    return group_filter_collidable_b_evalulate_primitive_collision_group(
        this,
        &body_a,
        &body_b,
        shape_b,
        is_collision_enabled) != 0;
}

// @address 0x1151f8 ?allows_collision@c_group_filter@@UBA?AVphys_bool@@ABUphys_collision_input@@ABVphys_collision_proxy@@1ABVphys_shape_container@@I@Z
phys_bool c_group_filter::allows_collision(
    const phys_collision_input &input,
    const phys_collision_proxy &body_a,
    const phys_collision_proxy &body_b,
    const phys_shape_container &container_b,
    unsigned int key_b) const
{
    const phys_collider *collidable_a = body_a.get_root_collider();
    const phys_collider *collidable_b = body_b.get_root_collider();
    bool is_collision_enabled = false;
    if (is_environment_mopp_versus_mopp_collision(body_a, container_b, key_b))
    {
        is_collision_enabled = false;
    }
    else if (is_disable_gravity_lift_rigid_body_collision(
                 collidable_a->get_collision_filter_info(),
                 collidable_b->get_collision_filter_info(),
                 body_a,
                 container_b,
                 key_b))
    {
        is_collision_enabled = false;
    }
    else if (is_dead_environment_shape_key(
                 collidable_a->get_collision_filter_info() & 0x1f,
                 *body_b.get_shape(),
                 key_b))
    {
        is_collision_enabled = false;
    }
    else if (!group_filter_is_phantom_shape_versus_phantom_collision(this, collidable_a, collidable_b, &is_collision_enabled)
          && !group_filter_is_phantom_shape_versus_environment_collision(
                  &body_a,
                  &body_b,
                  &container_b,
                  key_b)
          && !is_primitive_collision(body_a, body_b, container_b, key_b, &is_collision_enabled))
    {
        if (group_filter_is_disabled_shape_vs_phantom_collision(collidable_a, collidable_b, &body_a, &body_b, &container_b, key_b))
        {
            is_collision_enabled = false;
        }
        else
        {
            is_collision_enabled = phys_group_filter::allows_collision(
                collidable_a->get_collision_filter_info(),
                collidable_b->get_collision_filter_info());
        }
    }
    return phys_bool(is_collision_enabled);
}

extern "C" bool group_filter_is_phantom_shape_versus_environment_collision(const phys_collision_proxy *body_a, const phys_collision_proxy *body_b,
    const phys_shape_container *b_container, unsigned long b_key)
{
    const phys_collider *root_a = body_a->get_root_collider();
    const phys_collider *root_b = body_b->get_root_collider();
    bool result = false;
    if (havok_collision_filter_is_environment_rigid_body(phys_get_rigid_body(root_b)) && body_a->m_proxy_shape->get_type_id() == PHYS_SHAPE_BOUNDING) result = true;
    else if (havok_collision_filter_is_environment_rigid_body(phys_get_rigid_body(root_a))) {
        __declspec(align(16)) phys_shape_buffer buffer;
        const phys_shape *s = b_container->get_child_shape(b_key, buffer);
        result = s != 0 && s->get_type_id() == PHYS_SHAPE_BOUNDING;
    }
    return result;
}

extern "C" bool group_filter_is_disabled_shape_vs_phantom_collision(const phys_collider *collidable_a, const phys_collider *collidable_b,
    const phys_collision_proxy *body_a, const phys_collision_proxy *body_b,
    const phys_shape_container *b_container, unsigned long b_key)
{
    const phys_rigid_body *rigid_b = phys_get_rigid_body(collidable_b);
    bool disabled = false;
    if (rigid_b && !havok_collision_filter_is_environment_rigid_body(rigid_b)) {
        __declspec(align(16)) phys_shape_buffer buffer;
        const phys_shape *s = b_container->get_child_shape(b_key, buffer);
        if (s->get_type_id() == PHYS_SHAPE_BOUNDING) {
            long component_b = ::havok_entity_get_havok_component_index(rigid_b);
            if (component_b != -1) {
                const phys_rigid_body *rigid_a = phys_get_rigid_body(collidable_a);
                if (rigid_a->m_motion.get_type_id() == phys_motion::MOTION_FIXED || rigid_a->m_motion.get_type_id() == phys_motion::MOTION_KEYFRAMED) {
                    disabled = true;
                } else {
                    long component_a = ::havok_entity_get_havok_component_index(rigid_a);
                    long rigid_index = ::havok_entity_get_havok_component_rigid_body_index(rigid_a);
                    if (component_a != -1 && component_a != component_b) {
                        long material = (long)((const phys_bounding_shape *)s)->get_child_shape()->get_user_data();
                        if (!entity_belongs_in_phantom(component_b, component_a, rigid_index, material)) {
                            disabled = true;
                        }
                    }
                }
            }
        }
    }
    return disabled;
}

// @address 0x115540 group_filter_is_phantom_shape_versus_phantom_collision
extern "C" bool group_filter_is_phantom_shape_versus_phantom_collision(const c_group_filter *filter, const phys_collider *collidable_a,
    const phys_collider *collidable_b, bool *is_collision_enabled)
{
    if (collidable_b->get_type_id() != 2 && collidable_a->get_type_id() != 2) {
        return false;
    }
    return group_filter_is_phantom_shape_a_versus_phantom_b_collision(collidable_a, collidable_b, is_collision_enabled)
        || group_filter_is_phantom_shape_a_versus_phantom_b_collision(collidable_b, collidable_a, is_collision_enabled);
}


e_soft_surface_sink_class havok_group_soft_surface_sink_class_get(e_havok_group havok_group)
{
  switch (havok_group) {
  case _havok_group_bipeds:
    return _soft_surface_sink_class_biped;
  case _havok_group_crates:
  case _havok_group_super_collidable_crates:
  case _havok_group_vehicles:
  case _havok_group_huge_vehicles:
  case _havok_group_vehicle_friction_points:
    return _soft_surface_sink_class_crates;
  case _havok_group_dead_bipeds:
  case _havok_group_super_collidable_ragdoll_bipeds:
  case _havok_group_ragdoll_bipeds:
    return _soft_surface_sink_class_dead_biped;
  case _havok_group_small_crates:
  case _havok_group_item:
  case _havok_group_collidable_item:
  case _havok_group_gravity_lift:
  case _havok_group_creatures:
    return _soft_surface_sink_class_debris;
  default:
    return _soft_surface_sink_class_none;
  }
}

phys_bool c_group_filter::allows_collision(const phys_ray_input &input,
    const phys_shape &shape,
    const phys_shape_container &container,
    unsigned int key) const
{
    int shape_type = shape.m_type;
    unsigned int mismatch = 0;
    if (shape_type == PHYS_SHAPE_USER0 && (static_cast<const c_collision_surface_shape &>(shape).m_flags & 1) != 0) {
        int key_group = (key >> 16) & 0x1fff;
        if ((key & 0xe0000000u) == 0x20000000u && key_group != 5) {
            e_soft_surface_sink_class shape_group = havok_group_soft_surface_sink_class_get((e_havok_group)(input.m_filter_info & 0x1f));
            if (shape_group != key_group) {
                mismatch = 1;
            }
        }
    }

    bool enabled;
    if ((mismatch & 0xff) != 0) {
        enabled = false;
    } else if (shape_type == PHYS_SHAPE_USER0 && (static_cast<const c_collision_surface_shape &>(shape).m_flags & 2) != 0) {
        enabled = false;
    } else {
        enabled = phys_group_filter::allows_collision(input, shape, container, key);
    }
    return phys_bool(enabled);
}

phys_bool c_group_filter::allows_collision(const phys_world_ray_input &input,
    const phys_collider &collidable) const
{
    return phys_group_filter::allows_collision(input, collidable);
}

extern "C" inline const s_physics_model_primitive *havok_collision_filter_get_primitive(const phys_shape *shape)
{
    const s_physics_model_primitive *primitive = 0;
    if (shape->get_type_id() == PHYS_SHAPE_CONVEX_OFFSET || shape->get_type_id() == PHYS_SHAPE_CONVEX_XFORM) {
        shape = ((const phys_convex_xform_shape *)shape)->get_child_shape();
    } else if (shape->get_type_id() == PHYS_SHAPE_TRANSFORM) {
        shape = ((const phys_transform_shape *)shape)->get_child_shape();
    }
    if (shape->get_type_id() != PHYS_SHAPE_USER0 && havok_collision_filter_is_convex_shape(shape)) {
        uintptr_t user_data = shape->get_user_data();
        if (user_data != 0 && (user_data < 1 || user_data > 16)) {
            primitive = (const s_physics_model_primitive *)user_data;
        }
    }
    return primitive;
}


inline bool group_filter_is_phantom_shape_a_versus_phantom_b_collision(const phys_collider *collidable_a,const phys_collider *collidable_b,bool *is_collision_enabled)
{
 bool result=false;
 if(collidable_b->get_type_id()==2) {
  long b_index=::havok_entity_get_havok_component_index(phys_get_world_object(collidable_b));
  if(b_index!=-1) {
   int type=((s_object_header *)tls_object_header_data()->data)[datum_index_to_absolute_index(
       ((c_havok_component *)g_havok_component_data->data
           + datum_index_to_absolute_index(b_index))->get_object_index())].object_type;
   if(((1<<type)&_object_mask_physically_simulated)==0) {
    long a_index=::havok_entity_get_havok_component_index(phys_get_world_object(collidable_a));
    if(a_index!=-1) {
     c_havok_component *havok_component=(c_havok_component *)g_havok_component_data->data + (datum_index_to_absolute_index(a_index));
     *is_collision_enabled=(havok_component->m_flags & FLAG(c_havok_component::_has_phantom_shape_in_at_least_one_rigid_body_bit)) != 0;
     result=true;
    }
   }
  }
 }
 return result;
}


// @address 0x115a08 group_filter_collidable_b_evalulate_primitive_collision_group
extern "C" unsigned char group_filter_collidable_b_evalulate_primitive_collision_group(const phys_group_filter *filter,
    const phys_collision_proxy *body_a, const phys_collision_proxy *body_b, const phys_shape *shape_b, bool *is_collision_enabled)
{
    const s_physics_model_primitive *primitive_a = body_a->m_proxy_shape ? havok_collision_filter_get_primitive(body_a->m_proxy_shape) : 0;
    const s_physics_model_primitive *primitive_b = shape_b ? havok_collision_filter_get_primitive(shape_b) : 0;
    const signed char *group_a = &primitive_a->proxy_collision_group;
    const signed char *group_b = &primitive_b->proxy_collision_group;
    unsigned char has_a = primitive_a != 0 && (unsigned char)*group_a != 255;
    unsigned char has_b = primitive_b != 0 && (unsigned char)*group_b != 255;
    bool result = false;
    if (has_a || has_b) {
    const phys_collider *root_a = body_a->get_root_collider();
    int filter_a = root_a->get_collision_filter_info();
    const phys_collider *root_b = body_b->get_root_collider();
    int filter_b = root_b->get_collision_filter_info();
    if (has_a) {
        filter_a = (filter_a & 0xffff0000) | *group_a;
    }
    if (has_b) {
        filter_b = (filter_b & 0xffff0000) | *group_b;
    }
    *is_collision_enabled = filter->allows_collision((unsigned int)filter_b, (unsigned int)filter_a);
        result = true;
    }
    return result;
}

extern "C" bool group_filter_is_no_collision_with_environment_rigid_body_vs_environment(const phys_collider *collidable_a,const phys_collider *collidable_b) {
 const phys_rigid_body *body_a=phys_get_rigid_body(collidable_a);
 const phys_rigid_body *body_b=phys_get_rigid_body(collidable_b);
 bool result=false;
 if(body_a && body_b && (body_b->m_motion.m_type==phys_motion::MOTION_FIXED || body_b->m_motion.m_type==phys_motion::MOTION_KEYFRAMED)) {
  long component_index=::havok_entity_get_havok_component_index(body_a);
  if(component_index!=-1) {
   long body_index=::havok_entity_get_havok_component_rigid_body_index(body_a);
   c_havok_component *component =
       (c_havok_component *)g_havok_component_data->data + (datum_index_to_absolute_index(component_index));
   result=component->get_rigid_body_does_not_collide_with_environment(body_index);
  }
 }
 return result;
}


phys_bool c_group_filter::allows_collision(const phys_collider &a, const phys_collider &b) const
{
    bool collision = false;
    bool both_lists = a.get_shape() != 0 &&
        a.m_proxy_shape->get_type_id() == PHYS_SHAPE_BVH_TREE &&
        b.get_shape() != 0 &&
        b.m_proxy_shape->get_type_id() == PHYS_SHAPE_BVH_TREE;
    if (!both_lists) {
        if (!group_filter_is_phantom_shape_versus_phantom_collision(this, &a, &b, &collision)
            && !group_filter_is_no_collision_with_environment_rigid_body_vs_environment(&a, &b)) {
            const phys_shape *shape_b = b.m_proxy_shape;
            if (!group_filter_collidable_b_evalulate_primitive_collision_group(this, &a, &b, shape_b, &collision))
            {
                collision = phys_group_filter::allows_collision(a, b);
            }
        }
    }
    return phys_bool(collision);
}


phys_group_filter *havok_initialize_collision_filter()
{
    phys_group_filter *filter = new c_group_filter();
    filter->enable_collisions_by_mask(~0u, ~0u);
    filter->disable_layer_pair(_havok_group_small_crates, _havok_group_small_crates);
    filter->disable_layer_pair(_havok_group_small_crates, _havok_group_creatures);
    filter->disable_layer_pair(_havok_group_small_crates, _havok_group_bipeds);
    filter->disable_layer_pair(_havok_group_small_crates, _havok_group_vehicles);
    filter->disable_layer_pair(_havok_group_small_crates, _havok_group_vehicle_friction_points);
    filter->disable_layer_pair(_havok_group_small_crates, _havok_group_item);
    filter->disable_layer_pair(_havok_group_creatures, _havok_group_creatures);
    filter->disable_layer_pair(_havok_group_creatures, _havok_group_bipeds);
    filter->disable_layer_pair(_havok_group_creatures, _havok_group_item);
    filter->disable_layer_bits(1u << _havok_group_dead_bipeds, ~FLAG(_havok_group_default));
    filter->enable_collisions_between(_havok_group_dead_bipeds, _havok_group_environment);
    filter->enable_collisions_between(_havok_group_dead_bipeds, _havok_group_super_collidable_crates);
    filter->enable_collisions_between(_havok_group_dead_bipeds, _havok_group_early_mover_machines);
    filter->enable_collisions_between(_havok_group_dead_bipeds, _havok_group_machines);
    filter->enable_collisions_between(_havok_group_dead_bipeds, _havok_group_huge_vehicles);
    filter->disable_layer_bits(1u << _havok_group_ragdoll_bipeds, ~FLAG(_havok_group_default));
    filter->enable_collisions_between(_havok_group_ragdoll_bipeds, _havok_group_environment);
    filter->enable_collisions_between(_havok_group_ragdoll_bipeds, _havok_group_early_mover_machines);
    filter->enable_collisions_between(_havok_group_ragdoll_bipeds, _havok_group_huge_vehicles);
    filter->disable_layer_bits(1u << _havok_group_super_collidable_ragdoll_bipeds, ~FLAG(_havok_group_default));
    filter->enable_collisions_between(_havok_group_super_collidable_ragdoll_bipeds, _havok_group_environment);
    filter->enable_collisions_between(_havok_group_super_collidable_ragdoll_bipeds, _havok_group_machines);
    filter->enable_collisions_between(_havok_group_super_collidable_ragdoll_bipeds, _havok_group_early_mover_machines);
    filter->enable_collisions_between(_havok_group_super_collidable_ragdoll_bipeds, _havok_group_huge_vehicles);
    filter->disable_layer_pair(_havok_group_machines, _havok_group_machines);
    filter->disable_layer_pair(_havok_group_machines, _havok_group_early_mover_machines);
    filter->disable_layer_pair(_havok_group_machines, _havok_group_environment);
    filter->disable_layer_pair(_havok_group_early_mover_machines, _havok_group_early_mover_machines);
    filter->disable_layer_pair(_havok_group_early_mover_machines, _havok_group_environment);
    filter->disable_layer_bits(1u << _havok_group_only_collide_with_environment, ~FLAG(_havok_group_default));
    filter->enable_collisions_between(_havok_group_only_collide_with_environment, _havok_group_environment);
    filter->disable_layer_pair(_havok_group_vehicle_friction_points, _havok_group_bipeds);
    filter->disable_layer_pair(_havok_group_vehicle_friction_points, _havok_group_creatures);
    filter->disable_layer_pair(_havok_group_vehicle_friction_points, _havok_group_item);
    filter->disable_layer_pair(_havok_group_vehicle_friction_points, _havok_group_collidable_item);
    filter->disable_layer_pair(_havok_group_vehicle_friction_points, _havok_group_small_crates);
    filter->disable_layer_pair(_havok_group_vehicle_friction_points, _havok_group_gravity_lift);
    filter->disable_layer_pair(_havok_group_item, _havok_group_item);
    filter->disable_layer_pair(_havok_group_item, _havok_group_bipeds);
    filter->disable_layer_pair(_havok_group_item, _havok_group_vehicles);
    filter->disable_layer_bits(1u << _havok_group_projectiles, ~FLAG(_havok_group_default));
    filter->enable_collisions_between(_havok_group_projectiles, _havok_group_crates);
    filter->enable_collisions_between(_havok_group_projectiles, _havok_group_super_collidable_crates);
    filter->enable_collisions_between(_havok_group_projectiles, _havok_group_machines);
    filter->enable_collisions_between(_havok_group_projectiles, _havok_group_early_mover_machines);
    filter->enable_collisions_between(_havok_group_projectiles, _havok_group_item);
    filter->enable_collisions_between(_havok_group_projectiles, _havok_group_collidable_item);
    filter->enable_collisions_between(_havok_group_projectiles, _havok_group_gravity_lift);
    filter->enable_collisions_between(_havok_group_projectiles, _havok_group_vehicles);
    filter->enable_collisions_between(_havok_group_projectiles, _havok_group_huge_vehicles);
    filter->enable_collisions_between(_havok_group_gravity_lift, _havok_group_super_collidable_crates);
    filter->enable_collisions_between(_havok_group_gravity_lift, _havok_group_huge_vehicles);
    filter->enable_collisions_between(_havok_group_gravity_lift, _havok_group_early_mover_machines);
    filter->enable_collisions_between(_havok_group_gravity_lift, _havok_group_machines);
    filter->disable_layer_bits(1u << _havok_group_proxy, ~FLAG(_havok_group_default));
    filter->disable_layer_bits(1u << _havok_group_expensive_plant, ~FLAG(_havok_group_default));
    filter->enable_collisions_between(_havok_group_expensive_plant, _havok_group_proxy);
    filter->disable_layer_bits(1u << _havok_group_small_expensive_plant, ~FLAG(_havok_group_default));
    filter->disable_layer_bits(1u << _havok_group_behemoth, ~FLAG(_havok_group_default));
    filter->enable_collisions_between(_havok_group_behemoth, _havok_group_environment);
    filter->enable_collisions_between(_havok_group_behemoth, _havok_group_behemoth);
    filter->enable_collisions_between(_havok_group_behemoth, _havok_group_huge_vehicles);
    return filter;
}
