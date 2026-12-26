// ailibxbox/swarms.obj: from the records 0xad6a0 0x2263d8 0x226568 0x524580 0x524598 0x5245b8 0x524680 0x524810 0x524c80 0x524d80 0x524e58 0x524f48 0x525030 0x5251d8 0x525328 0x525488 0x526198 0x526308 0x526458 0x5267d8 0x5268f0 0x526b00 0x526b80 0x526d28 0x526e48 0x526f60 0x527060 0x5271e8 0x527330 0x527560 0x5276a0 0x5277c8 0x527898 0x527990 0x527b10 0x527d58 0x527fe8 0x5280a0 0x5281e0 0x528238 0x5282a8 0x528348 0x528368 0x528408 0x528420 0x528440 0x5284e0 0x5284f8 0x528518 0x70d088 0x70d0a0
#include "tag_files/string_ids.h"
#include "tag_files/tag_groups.h"
#include "math/real_math_constants.h"
// @address 0x3b08c k_real_math_origin3d
#include "physics/character_physics_globals.h"
// @address 0x3b08c k_real_math_zero_vector3d_storage
#include "scenario/scenario_kill_trigger_volumes_state_types.h"
#include "ai/ai_tls_data.h"
#include "ai/ai_information_data.h"
#include "memory/tls_globals.h"
#include "creatures/creature_datum.h"
#include "units/unit_types.h"
#include "physics/character_physics_mode_ground_datum.h"
#include "math/real_math.h"
#include "math/point_math.h"
#include "math/real_constant_pool.h"
#include "memory/data_types.h"
#include "tag_files/tag_types.h"
#include "game/game_time_types.h"
#include "objects/object_reference_types.h"
#include "objects/object_types.h"
#include "ai/sector_ref.h"
#include "objects/object_iterator.h"
#include "units/motor_enums.h"
#include "ai/prop_ref_datum.h"
#include <string.h>
#include "ai/actors.h"
#include "cache/restricted_memory_regions.h"
#include "motor/action_system.h"
#include "objects/objects.h"
#include "ai/ai.h"
#include "ai/ai_flocks.h"
#include "ai/clump.h"
#include "ai/props.h"
#include "ai/squads.h"
#include "ai/swarms.h"
#include "creatures/creatures.h"
#include "items/projectiles.h"
#include "motor/motor_system.h"
#include "objects/lights.h"
#include "physics/havok.h"
#include "ai/character_definitions.h"
#include "memory/data.h"
#include "motor/motor_animation.h"
#include "units/motor_task.h"
#include "math/real_math_types.h"
#include "cache/restricted_memory.h"
#include "ai/prop_state.h"
#include "ai/prop_datum.h"
#include "ai/actor_datum.h"
#include "ai/swarm_creature_iterator_types.h"
#include "ai/prop_stimulus_types.h"
#include "cache/cache_files.h"
#include "ai/swarm_spawner_types.h"
#include "cache/restricted_memory_layout.h"
#include "cache/restricted_memory_registration.h"
#include "ai/actor_moving_globals.h"
#include "cache/restricted_memory_regions_inline.h"
#include "scenario/scenario_kill_trigger_volumes.h"
#include "ai/swarm_spawner_definition.h"
#include "ai/actor_type_flood_types.h"
#include "ai/squad_definitions.h"
#include "objects/object_placement.h"
#include "math/matrix_math.h"
#include "objects/object_type_definition.h"
#include "scenario/scenario_tag.h"
#include "scenario/scenario.h"
#include "ai/ai_reference_frame.h"
#include <math.h>
#include "scenario/scenario_objects.h"
#include "cseries/crt_xdk.h"
#include "units/action_request.h"
#include "ai/dialogue_event.h"
#include "ai/ai_dialogue.h"
#include "cseries/cseries.h"
#include "objects/object_header.h"
#include "objects/object_markers_inline.h"
#include "math/random_math_range.h"
#include "game/game_time_inline.h"
#include "units/motor_request.h"
#include "ai/dialogue_event_types.h"
extern "C" {
#include "ai/swarm_spawner_globals.h"
#include "cseries/string_literal_pool.h"
}
// @address 0x1201f24 g_swarm_data
// @address 0x1201fbc g_swarm_spawners
// @address 0x1202080 g_spawner_globals
// @flags /TP /O2 /Oc
// @address 0x236f88 ?__tls_set_g_scenario_kill_trigger_volumes_state_allocator@@YAXPAX@Z
// @address 0x541800 swarm_spawner_new_from_defintion
// @address 0x1e6a08 ?restricted_region_free_member@@YAXJJ@Z
// @address 0x53e418 ?__tls_set_g_spawner_globals_allocator@@YAXPAX@Z

__declspec(thread) s_data_array *g_swarm_data;
__declspec(thread) s_swarm_spawner *g_swarm_spawners;
__declspec(thread) s_spawner_globals *g_spawner_globals;

struct s_scenario_object_block {
    long count;
    TAG_POINTER(char) address;
};

void __tls_set_g_scenario_kill_trigger_volumes_state_allocator(void *new_address)
{
    g_scenario_kill_trigger_volumes_state = (s_scenario_kill_trigger_volumes_state *)new_address;
}

namespace {
static __forceinline swarm_datum *swarm_get(long index)
{
    return datum_get<swarm_datum>(g_swarm_data, index);
}
}

namespace {
static __forceinline swarm_creature_state *creature_link(creature_datum *creature)
{
    swarm_creature_state *link;
    if (creature->creature.ai_state_type == _ai_creature_state_swarm)
        link = (swarm_creature_state *)((char *)creature + creature->creature.ai_state_storage.offset);
    else
        link = 0;
    return link;
}
static __forceinline creature_datum *swarms_creature_iterator_next_inline(swarm_creature_iterator *iterator)
{
    creature_datum *creature = 0;
    long creature_index = iterator->next_creature_index;
    if (creature_index != -1) {
        iterator->creature_index = creature_index;
        creature = (creature_datum *)object_get(creature_index);
        swarm_creature_state *link = creature_link(creature);
        if (link != 0) iterator->next_creature_index = link->next_swarm_creature_index;
        else iterator->next_creature_index = -1;
    }
    return creature;
}
static __forceinline void creature_control(long creature_index, const s_creature_control_data *control)
{
    creature_datum *creature = (creature_datum *)object_get(creature_index);
    creature->creature.control_data = *control;
}
}
void swarms_dispose_from_old_map()
{
    c_object_iterator<creature_datum> iterator;
    iterator.begin(_object_mask_creature, 0);
    while (iterator.next()) {
        swarm_creature_state *link = creature_link(iterator.get_datum());
        if (link != 0) {
            link->swarm_index = -1;
            link->actor_index = -1;
            link->next_swarm_creature_index = -1;
        }
    }
    g_swarm_data->valid = false;
}
void actor_detach_swarm(long actor_index)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    if (actor->swarm_index != -1) {
        swarm_datum *swarm = swarm_get(actor->swarm_index);
        long swarm_index = actor->swarm_index;
        actor->swarm_index = -1;
        swarm->actor_index = -1;
        swarm_creature_iterator iterator;
        iterator.creature_index = -1;
        iterator.next_creature_index = swarm_get(swarm_index)->first_swarm_creature_index;
        creature_datum *creature;
        while ((creature = swarms_creature_iterator_next_inline(&iterator)) != 0) {
            swarm_creature_state *link = creature_link(creature);
            if (link != 0)
                link->actor_index = -1;
        }
    }
}

void swarm_spawner_end(short spawner_index)
{
    s_swarm_spawner *spawner = &g_swarm_spawners[spawner_index];
    if (spawner->swarm_index != -1) {
        swarm_datum *swarm = swarm_get(spawner->swarm_index);
        swarm->connected_to_spawner = false;
    }
    spawner->object_index = -1;
    spawner->swarm_index = -1;
    spawner->lifetime_ticks = 0;
}

void swarm_spawners_handle_deleted_object(long deleted_object_index)
{
    for (short spawner_index = 0; spawner_index < 5; spawner_index++) {
        if (g_swarm_spawners[spawner_index].object_index == deleted_object_index) {
            s_swarm_spawner *spawner = &g_swarm_spawners[spawner_index];
            if (spawner->swarm_index != -1) {
                swarm_datum *swarm = swarm_get(spawner->swarm_index);
                swarm->connected_to_spawner = false;
            }
            spawner->object_index = -1;
            spawner->swarm_index = -1;
            spawner->lifetime_ticks = 0;
        }
    }
}
// @address 0x542018 ?swarm_creature_iterator_next@@YAPAUcreature_datum@@PAUswarm_creature_iterator@@@Z
// match: 0x542018: pointer __restrict qualifier prevents alias reload
creature_datum *swarm_creature_iterator_next(swarm_creature_iterator *__restrict iterator)
{
  creature_datum *creature = 0;
  long object_index = iterator->next_creature_index;
  if (object_index != -1) {
    iterator->creature_index = object_index;
    creature = (creature_datum *)((s_object_header *)object_header_data->data)[(unsigned short)object_index].datum;
    swarm_creature_state *link;
    if (creature->creature.ai_state_type == _ai_creature_state_swarm)
      link = (swarm_creature_state *)((char *)creature + creature->creature.ai_state_storage.offset);
    else
      link = 0;
    if (link != 0)
      iterator->next_creature_index = link->next_swarm_creature_index;
    else
      iterator->next_creature_index = -1;
  }
  return creature;
}

template<>
void *t_restricted_allocation_manager<k_game_state_update_region,
    static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_spawner_globals_allocator>::reserve_memory(
    const char *name, const char *type, unsigned int size, long alignment_bits)
{
    // match: 0x542220: assume materializes the alignment_bits argument as li r7,0 for add_member
    __assume(alignment_bits == 0);
    m_member_index = restricted_region_register_member(k_game_state_update_region, name, type, size, alignment_bits, __tls_set_g_spawner_globals_allocator, 0, 0);
    m_thread_id = g_registered_thread_index;
    return restricted_region_get_member_address(k_game_state_update_region, m_member_index);
}

// @address 0x53e408 ?__tls_set_g_swarm_spawners_allocator@@YAXPAX@Z

// @address 0x237118 ?deallocate@?$t_restricted_allocation_manager@$00$0A@$0A@$1?__tls_set_g_scenario_kill_trigger_volumes_state_allocator@@YAXPAX@Z@@UAAXPAX@Z
template<> void t_restricted_allocation_manager<k_game_state_update_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_scenario_kill_trigger_volumes_state_allocator>::deallocate(void *allocation)
{
    int value = m_member_index;
    g_scenario_kill_trigger_volumes_state = 0;
    restricted_region_free_member(k_game_state_update_region, value);
}

// 0x524580
// @address 0x53e3f0 ?__tls_set_g_swarm_data_allocator@@YAXPAX@Z
void __tls_set_g_swarm_data_allocator(void *new_address)
{
    data_set_new_base_address(&g_swarm_data, (s_data_array *)new_address);
}

// 0x524598
void __tls_set_g_swarm_spawners_allocator(void *new_address)
{
    g_swarm_spawners = (s_swarm_spawner *)new_address;
}

// @address 0x53eaf0 actor_attach_swarm
void actor_attach_swarm(long actor_index, long swarm_index)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    swarm_datum *swarm = swarm_get(swarm_index);
    if (actor->swarm_index != swarm_index) {
        if (actor->swarm_index != -1) actor_detach_swarm(actor_index);
        if (swarm->actor_index != -1) actor_detach_swarm(swarm->actor_index);
        actor->swarm_index = swarm_index;
        swarm->actor_index = actor_index;
        swarm_creature_iterator iterator;
        iterator.next_creature_index = swarm_get(swarm_index)->first_swarm_creature_index;
        iterator.creature_index = -1;
        creature_datum *creature;
        while ((creature = swarms_creature_iterator_next_inline(&iterator)) != 0) {
            swarm_creature_state *link = creature_link(creature);
            if (link) link->actor_index = actor_index;
        }
    }
}

// 0x524f48
// @address 0x53edb8 ?swarm_add_creature@@YA_NJJ@Z
bool swarm_add_creature(long swarm_index, long creature_index)
{
    bool added = false;
    swarm_datum *swarm = swarm_get(swarm_index);
    creature_datum *creature = (creature_datum *)object_get(creature_index);
    if (creature->creature.ai_state_type == _ai_creature_state_swarm) {
        swarm_creature_state *link = creature_link(creature);
        if (link != 0 && link->swarm_index == -1) {
            link->next_swarm_creature_index = swarm->first_swarm_creature_index;
            swarm->first_swarm_creature_index = creature_index;
            link->swarm_index = swarm_index;
            link->actor_index = swarm->actor_index;
            creature_set_actively_controlled(creature_index, true);
            unsigned char nondeterministic = (creature->creature.flags >> _creature_from_spawner_bit) & 1;
            if (nondeterministic != 0) {
                s_spawner_globals *globals = g_spawner_globals;
                globals->creatures_count = globals->creatures_count + 1;
            }
            added = true;
            swarm->member_count++;
        }
    }
    return added;
}

// @address 0x540648 ?swarm_creature_control@@YAXJ@Z
void swarm_creature_control(long creature_index)
{
    creature_datum *creature = (creature_datum *)object_get(creature_index);
    swarm_creature_state *state = creature->creature.ai_state_type == _ai_creature_state_swarm
        ? (swarm_creature_state *)((char *)object_get(creature_index) + creature->creature.ai_state_storage.offset) : 0;
    if (state) {
        s_creature_control_data control;
        creature_control_clear(&control);
        if (state->jump_targeted) control.control_flags |= FLAG(_creature_control_action_jump_bit); else control.control_flags &= ~FLAG(_creature_control_action_jump_bit);
        control.forward = state->desired_forward;
        control.up = state->desired_up;
        control.throttle = state->throttle;
        if (state->animation_request) {
            control.control_flags |= FLAG(_creature_control_action_initiate_bit);
            control.animation_mode = state->animation_mode_name;
            control.animation_state = state->animation_state_name;
            state->animation_request = false;
        }
        ((creature_datum *)object_get(creature_index))->creature.control_data = control;
    }
}

// @address 0x542128 ?deallocate@?$t_restricted_allocation_manager@$00$0A@$0A@$1?__tls_set_g_swarm_data_allocator@@YAXPAX@Z@@UAAXPAX@Z
template<> void t_restricted_allocation_manager<k_game_state_update_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_swarm_data_allocator>::deallocate(void *allocation)
{
    g_swarm_data = 0;
    restricted_region_free_member(k_game_state_update_region, m_member_index);
}

// @address 0x5422d8 ?deallocate@?$t_restricted_allocation_manager@$00$0A@$0A@$1?__tls_set_g_spawner_globals_allocator@@YAXPAX@Z@@UAAXPAX@Z
template<> void t_restricted_allocation_manager<k_game_state_update_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_spawner_globals_allocator>::deallocate(void *allocation)
{
    g_spawner_globals = 0;
    restricted_region_free_member(k_game_state_update_region, m_member_index);
}

// @address 0x542148 ?reserve_memory@?$t_restricted_allocation_manager@$00$0A@$0A@$1?__tls_set_g_swarm_spawners_allocator@@YAXPAX@Z@@QAAPAXPBD0IJ@Z
template<>
void *t_restricted_allocation_manager<k_game_state_update_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_swarm_spawners_allocator>::reserve_memory(
    const char *name, const char *type, unsigned int size, long alignment_bits)
{
    int member_index = restricted_memory_register_member(&g_restricted_regions[k_game_state_update_region], name, type, size, 0,
        __tls_set_g_swarm_spawners_allocator, 0, 0);
    unsigned int offset = g_restricted_regions[k_game_state_update_region].get_member_offset(member_index);
    void *address = g_restricted_address[k_game_state_update_region] + offset;
    int owner = g_registered_thread_index;
    m_thread_id = owner;
    m_member_index = member_index;
    g_swarm_spawners = (s_swarm_spawner *)address;
    return g_restricted_address[k_game_state_update_region] + g_restricted_regions[k_game_state_update_region].get_member_offset(member_index);
}

// @address 0x5421e8 ?allocate@?$t_restricted_allocation_manager@$00$0A@$0A@$1?__tls_set_g_swarm_spawners_allocator@@YAXPAX@Z@@UAAPAXIPBD@Z
template<> void *t_restricted_allocation_manager<k_game_state_update_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_swarm_spawners_allocator>::allocate(unsigned int size, const char *name)
{
    return reserve_memory(name, "", size, 0);
}

// @address 0x542200 ?deallocate@?$t_restricted_allocation_manager@$00$0A@$0A@$1?__tls_set_g_swarm_spawners_allocator@@YAXPAX@Z@@UAAXPAX@Z
template<> void t_restricted_allocation_manager<k_game_state_update_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_swarm_spawners_allocator>::deallocate(void *allocation)
{
    int value = m_member_index;
    g_swarm_spawners = 0;
    restricted_region_free_member(k_game_state_update_region, value);
}

// @address 0x5422c0 ?allocate@?$t_restricted_allocation_manager@$00$0A@$0A@$1?__tls_set_g_spawner_globals_allocator@@YAXPAX@Z@@UAAPAXIPBD@Z
template<> void *t_restricted_allocation_manager<k_game_state_update_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_spawner_globals_allocator>::allocate(unsigned int size, const char *name)
{
    return reserve_memory(name, "", size, 0);
}

// 0x527990

// match: 0x541800: __restrict on definition preserves swarm_spawner_new_from_defintion's loads
extern "C" void swarm_spawner_new_from_defintion(swarm_spawner_definition *__restrict spawner_def, s_swarm_spawner *spawner)
{
    spawner->character_definition_index = spawner_def->reference.character_definition_index;
        spawner->object_index = spawner_def->reference.object_index; spawner->marker = spawner_def->reference.marker_name;
    if (spawner_def->reference.marker_name)
    {
        memcpy(&spawner->local_transform, &k_real_math_identity_matrix_storage, sizeof(real_matrix4x3));
        spawner->node_index = -1;
    }
    else
    {
        memcpy(&spawner->local_transform, spawner_def->local_transform, sizeof(real_matrix4x3));
        spawner->node_index = spawner_def->node_index;
    }
    unsigned long *seed = tls_random_seed();
    game_time_globals_definition *game_time = game_time_globals;
    spawner->flags = 0;
    spawner->swarm_index = -1;
    spawner->lifetime_ticks = spawner_def->lifetime_ticks;
    spawner->time_between_min = spawner_def->time_between_min;
    spawner->time_between_max = spawner_def->time_between_max;
    spawner->yaw_min = spawner_def->yaw_min;
    spawner->yaw_max = spawner_def->yaw_max;
    spawner->pitch_min = spawner_def->pitch_min;
    spawner->pitch_max = spawner_def->pitch_max;
    spawner->velocity_min = spawner_def->velocity_min;
    spawner->velocity_max = spawner_def->velocity_max;
    spawner->form_lifetime_min = spawner_def->form_lifetime_min;
    spawner->form_lifetime_max = spawner_def->form_lifetime_max;
    spawner->ticks_until_next_creation = (short)game_seconds_to_ticks_round(_real_random_range(seed, spawner_def->time_between_min, spawner_def->time_between_max));
    if (spawner_def->lifetime_ticks <= 1) spawner->flags |= FLAG(_swarm_spawner_explode_bit);
}

// @address 0x53f048 ?swarm_target_get_info@@YA_NFJPAJPATreal_point3d@@1@Z
// match: 0x53f048: pointer __restrict qualifier prevents alias reload
bool swarm_target_get_info(short target_type, long target_index, long * __restrict object_index, union real_point3d * origin, union real_point3d * __restrict head_position)
{
 bool result=false;
 *object_index=-1;
 if(target_index!=-1) {
  switch(target_type) {
  case _swarm_target_object:
  {
      creature_datum *datum = (creature_datum *)object_get(target_index);
      *object_index = target_index;
      object_get_origin(target_index, origin);
      *head_position = datum->object.bounding_sphere_center;
      result = true;
      break;
  }
  case _swarm_target_prop:
  {
      prop_ref_datum *ref = datum_get<prop_ref_datum>(tls_prop_ref_data(), target_index);
      prop_state *state = (prop_state *)prop_state_get(ref);
      *object_index = ref->object_index;
      *origin = state->body_position;
      *head_position = state->head_position;
      result = true;
      break;
  }
  case _swarm_target_actor:
  {
      actor_datum *datum = datum_get<actor_datum>(actor_data, target_index);
      *object_index = datum->unit_index;
      *origin = datum->position.body_position;
      *head_position = datum->position.head_position;
      result = true;
      break;
  }
  default: *object_index=-1; break;
  }
 }
 return result;
}
// @address 0x540970 creature_state_refresh
extern "C" void creature_state_refresh(long creature_index, swarm_creature_state *creature_state)
{
 creature_datum *creature=(creature_datum *)object_get(creature_index);
 object_get_origin(creature_index,&creature_state->position);
 creature_state->surface_index=-1;
 if(creature->object.parent_object_index!=-1) creature_state->flags |= FLAG(_swarm_creature_attached_to_object_bit);
 else creature_state->flags &= ~FLAG(_swarm_creature_attached_to_object_bit);
}

namespace {
static __forceinline creature_datum *swarm_object_get(long object_index)
{
    return (creature_datum *)((s_object_header *)object_header_data->data)[(unsigned short)object_index].datum;
}
static __forceinline actor_datum *swarm_actor_get(long actor_index)
{
    unsigned long absolute_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(actor_index);
    return &((actor_datum *)actor_data->data)[absolute_index];
}
}

// @address 0xbd480 ?swarm_spawners_update@@YAXXZ
void swarm_spawners_update()
{
    for (short spawner_index = 0; spawner_index < 5; spawner_index++) {
        s_swarm_spawner *spawner = &g_swarm_spawners[spawner_index];
        if ((spawner->flags & FLAG(_swarm_spawner_started_bit)) && spawner->lifetime_ticks > 0) {
            spawner->ticks_until_next_creation--;
            if (spawner->ticks_until_next_creation <= 0) {
                swarm_spawner_new_creature(spawner_index);
                float delay = _real_random_range(tls_random_seed(), spawner->time_between_min, spawner->time_between_max);
                spawner->ticks_until_next_creation = (short)game_seconds_to_ticks_round(delay);
            }
            spawner->lifetime_ticks--;
            if (spawner->lifetime_ticks <= 0)
                swarm_spawner_end(spawner_index);
        }
    }
}

// @address 0x53ecc8 ?swarm_delete@@YAXJ@Z
void swarm_delete(long swarm_index)
{
    swarm_datum *swarm = swarm_get(swarm_index);
    if (swarm->member_count > 0) {
        while (swarm->first_swarm_creature_index != -1)
            swarm_remove_creature(swarm_index, swarm->first_swarm_creature_index, true, false);
    }
    if (swarm->actor_index != -1) {
        actor_datum *actor = swarm_actor_get(swarm->actor_index);
        if (actor->swarm_index == swarm_index)
            actor->swarm_index = -1;
    }
    if (swarm->connected_to_spawner) {
        for (short spawner_index = 0; spawner_index < 5; spawner_index++) {
            s_swarm_spawner *spawner = &g_swarm_spawners[spawner_index];
            if (spawner->swarm_index == swarm_index)
                spawner->swarm_index = -1;
        }
    }
    ::datum_delete(g_swarm_data, swarm_index);
}

// @address 0x53eea0 ?swarm_remove_creature@@YA_NJJ_N0@Z
bool swarm_remove_creature(long swarm_index, long creature_index, bool allow_creature_delete, bool allow_actor_delete)
{
    bool removed = false;
    swarm_datum *swarm = swarm_get(swarm_index);
    long *object_index = &swarm->first_swarm_creature_index;
    while (*object_index != -1) {
        creature_datum *creature = swarm_object_get(*object_index);
        swarm_creature_state *link = creature_link(creature);
        if (!link)
            break;
        if (*object_index == creature_index) {
            *object_index = link->next_swarm_creature_index;
            creature_set_actively_controlled(creature_index, false);
            removed = true;
            break;
        }
        object_index = &link->next_swarm_creature_index;
    }
    if (removed) {
        creature_datum *creature = swarm_object_get(creature_index);
        swarm_creature_state *link = creature_link(creature);
        if (allow_creature_delete) {
            ::clump_handle_deleted_object(creature_index);
            object_delete(creature_index);
        }
        if (link) {
            link->swarm_index = -1;
            link->actor_index = -1;
            link->next_swarm_creature_index = -1;
        }
        swarm->member_count--;
        unsigned char nondeterministic = (creature->creature.flags >> _creature_from_spawner_bit) & 1;
        if (nondeterministic != 0) {
            s_spawner_globals *globals = g_spawner_globals;
            globals->creatures_count = globals->creatures_count - 1;
        }
        if (swarm->member_count == 0 && allow_actor_delete) {
            if (swarm->actor_index != -1)
                ::actor_delete(swarm->actor_index, false);
            swarm_delete(swarm_index);
        }
    }
    return removed;
}

namespace {
static __forceinline bool swarm_actor_infection_immune(long actor_index)
{
    character_general_properties *properties = character_definition_general_properties_get(swarm_actor_get(actor_index)->character_definition_index);
    bool immune = false;
    if (properties && (properties->flags & FLAG(_character_general_hero_bit)))
        immune = true;
    return immune;
}
}

namespace {
}
// @address 0x540cb8 ?swarm_perception_creature_from_swarm@@YAJJPAUactor_position_data@@J@Z
long swarm_perception_creature_from_swarm(long swarm_index, actor_position_data *sense_position, long existing_creature_index)
{
    long closest_creature_index = -1;
    float closest_distance = 3.402823466e+38f;
    swarm_creature_iterator iterator;
    swarm_creature_iterator_new(swarm_index, &iterator);
    creature_datum *creature;
    while ((creature = swarms_creature_iterator_next_inline(&iterator)) != 0) {
        swarm_creature_state *link = creature_link(creature);
        float distance = distance_squared3d(&link->position, &sense_position->body_position);
        if (link->flags & FLAG(_swarm_creature_attached_to_object_bit))
            distance *= 2.25f;
        else if (iterator.creature_index == existing_creature_index)
            distance *= 0.36f;
        if (distance < closest_distance) {
            closest_distance = distance;
            closest_creature_index = iterator.creature_index;
        }
    }
    return closest_creature_index;
}
// @address 0x540b98 ?swarm_perception_find_sense_position@@YA_NJPBTreal_point3d@@PAUactor_position_data@@@Z
bool swarm_perception_find_sense_position(long swarm_index, const real_point3d *position, actor_position_data *sense_position)
{
    swarm_datum *swarm = swarm_get(swarm_index);
    float best_distance = 3.402823466e+38f;
    long best = -1;
    bool result = false;
    swarm_creature_iterator iterator;
    swarm_creature_iterator_new(swarm_index, &iterator);
    creature_datum *creature;
    while ((creature = swarms_creature_iterator_next_inline(&iterator)) != 0) {
        swarm_creature_state *link = creature_link(creature);
        float distance = distance_squared3d(&link->position, position);
        if (distance < best_distance) {
            best_distance = distance;
            best = iterator.creature_index;
        }
    }
    if (best != -1) {
        actor_input_sample_position(swarm->actor_index, best, sense_position);
        result = true;
    }
    return result;
}

namespace {

}
// @address 0x540dd0 ?swarm_handle_creature_death@@YAXJJF@Z
void swarm_handle_creature_death(long creature_index, long damage_owner_object_index, short damage_category)
{
    creature_datum *creature = swarm_object_get(creature_index);
    swarm_creature_state *link = creature_link(creature);
    if (link != 0 && link->actor_index != -1 && link->swarm_index != -1) {
        swarm_datum *swarm = swarm_get(link->swarm_index);
        long responsible_unit = ai_get_unit_responsible_for_damage(damage_owner_object_index, damage_category != _damage_category_vehicle);
        float damage = 1.0f / swarm->member_count;
        swarm->num_killed++;
        swarm->last_kill_time = game_time_get();
        actor_handle_damage(link->actor_index, damage_category, 0, responsible_unit, damage, &k_real_math_zero_vector3d_storage);
    }
}

// @address 0x541058 ai_allow_attachment
// match: 0x541058: pointer __restrict qualifier prevents alias reload
extern "C" bool ai_allow_attachment(long biped_index, bool *__restrict allow_infection_ref)
{
    bool result = true;
    if (allow_infection_ref) {
        *allow_infection_ref = false;
        s_object_header *header = object_header_get(biped_index);
        if ((1 << header->object_type) & _object_mask_biped) {
            unit_datum *unit = (unit_datum *)header->datum;
            if (unit->object.body_vitality < 0.4f && unit->unit.player_index == -1) {
                if (unit->unit.actor_index == -1 || !swarm_actor_infection_immune(unit->unit.actor_index))
                    *allow_infection_ref = true;
            }
        }
    }
    if (action_executing(biped_index, _action_get_infected) || action_executing(biped_index, _action_hostile_morph) || action_executing(biped_index,
        _action_morph))
        result = false;
    return result;
}

// @address 0x10cdf8 ?internal_object_get_markers_by_string_id@@YAFJJPAUobject_marker@@F_N@Z
// @address 0xbdc38 ?matrix4x3_transform_point@@YAPATreal_point3d@@PBUreal_matrix4x3@@PBT1@PAT1@@Z
// @address 0xfd3f0 ?matrix4x3_transform_vector@@YAPATreal_vector3d@@PBUreal_matrix4x3@@PBT1@PAT1@@Z
// @address 0xd18b8 ?euler_angles2d_from_vector3d@@YAPATreal_euler_angles2d@@PAT1@PBTreal_vector3d@@@Z

static __forceinline void swarms_starting_location_point_set(c_ai_point3d *point, const real_point3d *source)
{
    point->m_point = *source;
    point->location[0] = -1;
    point->location[1] = -1;
}

static __forceinline bool swarm_creature_flag_test(unsigned short flags, long bit)
{
    return ((flags >> bit) & 1) != 0;
}
// 0x526198

// @address 0x53f198
void creature_generate_up_vector(long creature_index, swarm_creature_state *creature_state)
{
    bool generated = false;
    creature_datum *creature = (creature_datum *)object_get(creature_index);
    if (creature->creature.physics.m_mode == c_character_physics_component::_mode_ground && !swarm_creature_flag_test(creature->creature.flags, _creature_airborne_bit)) {
        creature_state->desired_up = *creature->creature.physics.get_mode_ground()->get_ground_plane();
        real_vector3d left;
        cross_product3d(&creature_state->desired_up, &creature_state->desired_forward, &left);
        if (normalize3d(&left) > 0.0f) {
            cross_product3d(&left, &creature_state->desired_up, &creature_state->desired_forward);
            if (normalize3d(&creature_state->desired_forward) != 0.0f) {
                generated = true;
            }
        }
    } else {
        generate_up_vector3d(&creature_state->desired_forward, &creature_state->desired_up);
        generated = true;
    }
    if (!generated)
        object_get_orientation(creature_index, &creature_state->desired_forward, &creature_state->desired_up);
}
// @address 0x540008 ?swarm_creature_infect@@YA_NJJPBUobject_marker@@PBTreal_vector3d@@@Z
bool swarm_creature_infect(long creature_index, long object_index, struct object_marker const * marker, union real_vector3d const * forward_ref)
{
    creature_datum *creature = (creature_datum *)object_get(creature_index);
    bool result = true;
    bool orientation = false;
    real_vector3d left, forward;
    cross_product3d(&marker->matrix.forward, forward_ref, &left);
    if (normalize3d(&left) > 0.0f) {
        cross_product3d(&left, &marker->matrix.forward, &forward);
        if (normalize3d(&forward) > 0.0f) orientation = true;
    }
    if (orientation) object_set_position_direct(creature_index, &marker->matrix.position, &forward, &marker->matrix.forward, 0, false);
    else object_set_position_direct(creature_index, &marker->matrix.position, 0, 0, 0, false);
    object_attach_to_node(object_index, creature_index, marker->node_index);
    swarm_creature_state *state = creature->creature.ai_state_type == _ai_creature_state_swarm
        ? (swarm_creature_state *)((char *)creature + creature->creature.ai_state_storage.offset) : 0;
    if (state) { state->animation_request = true; state->animation_mode_name = _string_id_global__combat; state->animation_state_name = _string_id_global__infect; }
    return result;
}

// @address 0x5413d0 ?swarm_freeze@@YAXJ@Z
void swarm_freeze(long swarm_index)
{
    swarm_creature_iterator iterator;
    iterator.next_creature_index = swarm_get(swarm_index)->first_swarm_creature_index;
    iterator.creature_index = -1;
    for (;;) {
        creature_datum *creature = swarms_creature_iterator_next_inline(&iterator);
        if (creature == 0)
            break;
        s_creature_control_data control;
        memset(&control, 0, sizeof(control));
        control.animation_mode = _string_id_global__combat;
        control.animation_state = _string_id_global__idle;
        control.forward = k_real_math_identity_matrix_storage.forward;
        control.up = k_real_math_identity_matrix_storage.up;
        ::object_get_orientation(iterator.creature_index, &control.forward, &control.up);
        swarm_object_get(iterator.creature_index)->creature.control_data = control;
        swarm_object_get(iterator.creature_index)->creature.flags &= ~FLAG(_creature_actively_controlled_bit);
    }
}

// @address 0x541638 ?swarm_spawner_new@@YAFPAUswarm_spawner_definition@@@Z
short swarm_spawner_new(swarm_spawner_definition *spawner_def)
{
    short spawner_index = -1;
    for (short index = 0; index < 5; index = (short)(index + 1))
    {
        if (g_swarm_spawners[index].lifetime_ticks <= 0)
        {
            spawner_index = index;
            break;
        }
    }
    if (spawner_index != -1)
    {
        bool success = false;
        if (g_spawner_globals->creatures_count < 25)
        {
            if (spawner_def != 0) swarm_spawner_new_from_defintion(spawner_def, (s_swarm_spawner *)&g_swarm_spawners[spawner_index]);
            actor_starting_location_definition starting_location;
            success = swarm_spawner_starting_location_new(&starting_location, spawner_index);
        }
        if (success == 0) spawner_index = -1;
    }
    return spawner_index;
}

// Gives a newly spawned creature the spawner's form lifetime (a random value in its range, in ticks).
// @address 0x541708 ?spawner_initialize_creature@@YAXFJ@Z
void spawner_initialize_creature(short spawner_index, long creature_index)
{
    s_swarm_spawner *spawner = &g_swarm_spawners[spawner_index];
    creature_datum *creature = swarm_object_get(creature_index);
    swarm_spawner_accelerate_creature(spawner_index, creature_index);
    if (spawner->form_lifetime_min > 0.0f && spawner->form_lifetime_max > 0.0f) {
        float lifetime = _real_random_range(tls_random_seed(), spawner->form_lifetime_min, spawner->form_lifetime_max);
        creature->creature.lifetime_ticks = (short)game_seconds_to_ticks_round(lifetime);
    }
}

static const float k_swarms_degrees_to_radians = 0.017453292f;

static __forceinline void swarms_perlin_state_initialize(s_perlin_state *state)
{
    state->random_offset_ticks = 0;
    state->random_offset_total_ticks = -1;
    state->previous_random_offset = k_real_math_origin3d;
}
// @address 0x53e680 ?swarm_create_creature@@YAJJJJPAUactor_starting_location_definition@@_N1@Z
long swarm_create_creature(long swarm_index, long character_definition_index, long creature_definition_index,
    actor_starting_location_definition *starting_location, bool place_exactly, bool from_spawner)
{
    object_placement_data placement;
    long object_index = -1;
    bool success = false;
    object_placement_data_new(&placement, creature_definition_index, -1, 0);
    ai_point_get_position(&starting_location->position, &placement.position);
    if ((starting_location->flags & FLAG(_actor_swarm_lock_on_position_bit)) != 0) {
        vectors3d_from_euler_angles2d(&placement.forward, &placement.up, &starting_location->facing_angles);
    } else {
        real_vector3d angle;
        vector3d_from_angle(&angle, _real_random_range(tls_random_seed(), -3.1415927f, 3.1415927f));
        if ((starting_location->flags & FLAG(_actor_infection_form_explode_bit)) != 0) {
            float velocity = _real_random_range(tls_random_seed(), 2.0f, 3.0f);
            float pitch = _real_random_range(tls_random_seed(), 15.0f * k_swarms_degrees_to_radians, 1.5707964f);
            placement.forward = angle;
            real_vector3d up;
            up.i = 0.0f;
            up.j = 0.0f;
            up.k = 1.0f;
            real_vector3d axis;
            axis.i = angle.j * up.k - angle.k * up.j;
            axis.j = angle.k * up.i - angle.i * up.k;
            axis.k = angle.i * up.j - angle.j * up.i;
            rotate_vector_about_axis(&angle, &axis, (float)sin(pitch), (float)cos(pitch));
            point_from_line3d(&placement.position, &angle, 0.1f, &placement.position);
            point_from_line3d(&placement.position, &up, 0.1f, &placement.position);
            placement.translational_velocity.i = angle.i * velocity;
            placement.translational_velocity.j = angle.j * velocity;
            placement.translational_velocity.k = angle.k * velocity;
        } else {
            if (!place_exactly) {
                real_vector3d displacement = { _real_random_range(tls_random_seed(), -0.5f, 0.5f), _real_random_range(tls_random_seed(), -0.5f, 0.5f), 0.0f };
                point_from_line3d(&placement.position, &displacement, 1.0f, &placement.position);
            }
            placement.forward = angle;
        }
    }
    if (starting_location->variant_name == 0)
        placement.variant_name = actor_select_character_variant(character_definition_index);
    else
        placement.variant_name = starting_location->variant_name;
    placement.ai_state_type = _ai_creature_state_swarm;
    placement.ai_state_size = 192;
    placement.ai_state_alignment_bits = 2;
    object_index = object_new(&placement);
    if (object_index != -1) {
        creature_datum *creature = swarm_object_get(object_index);
        if (creature->creature.ai_state_type == _ai_creature_state_swarm) {
            swarm_creature_state *state = (swarm_creature_state *)((char *)creature + creature->creature.ai_state_storage.offset);
            if (state != 0) {
                state->flags = 0;
                state->actor_index = -1;
                state->combat_target_prop_index = -1;
                state->next_swarm_creature_index = -1;
                state->surface_index = -1;
                state->swarm_index = -1;
                state->position = k_real_math_origin3d;
                state->infection_target_pref_index = -1;
                state->centering = false;
                state->stuck_ticks = 0;
                state->stuck_point = k_real_math_origin3d;
                swarms_perlin_state_initialize(&state->perlin);
                if (from_spawner)
                    creature->creature.flags |= FLAG(_creature_from_spawner_bit);
                if (swarm_add_creature(swarm_index, object_index)) {
                    creature_state_refresh(object_index, state);
                    success = true;
                }
            }
        }
        if (!success) {
            object_delete(object_index);
            object_index = -1;
        }
    }
    return object_index;
}

static __forceinline s_scenario_object_block *swarms_identifier_scenario_datums(scenario *scenario, long object_type, long *datum_size)
{
    // match: 0x541980: range assumption keeps table-index scheduling in swarm_spawner_new_swarm's inline instance
    __assume(object_type >= 0 && object_type < 14);
    object_type_definition *const *slot = &object_type_definitions[object_type];
    object_type_definition *definition = *slot;
    long offset = (short)definition->placement_tag_block_offset;
    long size = (short)definition->placement_tag_block_element_size;
    if (datum_size) *datum_size = size;
    return (s_scenario_object_block *)((char *)scenario + offset);
}

// Searches the given scenario (unlike c_object_identifier::find_scenario_object_from_scenario, which
// uses the global one); kept local because this build emits bl for cross-unit calls.
static __forceinline s_scenario_object_datum *swarms_find_scenario_object_in_scenario(
    const c_object_identifier *identifier, scenario *scenario, long *scenario_datum_index)
{
    s_scenario_object_datum *result = 0;
    long source = identifier->m_source;
    if (source == _object_source_editor || source == _object_source_structure_object) {
        if (object_type_definitions[identifier->m_type]->placement_tag_block_offset != -1) {
            long datum_size = 0;
            s_scenario_object_block *datums = swarms_identifier_scenario_datums(scenario, identifier->m_type, &datum_size);
            for (long index = 0; index < datums->count; index++) {
                s_scenario_object_datum *scenario_object = (s_scenario_object_datum *)(datums->address + index * datum_size);
                if (scenario_object->object_identifier.is_equal(identifier)) {
                    result = scenario_object;
                    if (scenario_datum_index)
                        *scenario_datum_index = index;
                    break;
                }
            }
        }
    }
    return result;
}

// @address 0x541980 ?swarm_spawner_new_swarm@@YAXF@Z
void swarm_spawner_new_swarm(short spawner_index)
{
    actor_starting_location_definition starting_location;
    if (!swarm_spawner_starting_location_new(&starting_location, spawner_index))
        return;
    s_swarm_spawner *spawner = &g_swarm_spawners[spawner_index];
    short squad_index = -1;
    if ((spawner->flags & FLAG(_swarm_spawner_explode_bit)) != 0)
    {
        starting_location.flags = FLAG(_actor_infection_form_explode_bit);
        starting_location.swarm_count = 3;
    }
    if (spawner->object_index != -1)
    {
        unit_datum *object = (unit_datum *)((s_object_header *)object_header_data->data)[DATUM_INDEX_TO_ABSOLUTE_INDEX(spawner->object_index)].datum;
        if (((1 << object->object.object_identifier.m_type) & _object_mask_scenery) != 0)
        {
            scenario *scenario = global_scenario;
            s_scenario_object_datum *scenario_object = swarms_find_scenario_object_in_scenario(&object->object.object_identifier, scenario, 0);
            if (scenario_object)
            {
                short scenario_squad_index = static_cast<s_scenario_scenery *>(scenario_object)->ai_squad_index;
                if (scenario_squad_index >= 0 && scenario_squad_index < scenario->ai_squads.count)
                    squad_index = scenario_squad_index;
            }
        }
        else if ((((1 << object->object.object_identifier.m_type) & _object_mask_unit) != 0) && object->unit.actor_index != -1)
            squad_index = (short)swarm_actor_get(object->unit.actor_index)->squad_index;
    }
    long actor_index = actor_place(spawner->character_definition_index, squad_index, -1, &starting_location, 4);
    if (actor_index != -1)
    {
        actor_datum *actor = swarm_actor_get(actor_index);
        actor_set_active(actor_index, true);
        long swarm_index = actor->swarm_index;
        if (swarm_index != -1)
        {
            swarm_datum *swarm = swarm_get(swarm_index);
            swarm->connected_to_spawner = true;
            spawner->swarm_index = swarm_index;
            spawner_initialize_creature(spawner_index, swarm->first_swarm_creature_index);
        }
    }
    if ((spawner->flags & FLAG(_swarm_spawner_explode_bit)) != 0)
        swarm_spawner_end(spawner_index);
}

// @address 0x541b38 ?swarm_spawner_starting_location_new@@YA_NPAUactor_starting_location_definition@@F@Z
static __forceinline float swarms_spawner_random_range(unsigned long *seed, float minimum, float maximum)
{
    random_seed_next(seed);
    float fraction = (float)(*seed >> 16) * (1.0f / 65535.0f);
    float result = fraction * (maximum - minimum) + minimum;
    return result;
}

bool swarm_spawner_starting_location_new(actor_starting_location_definition *starting_location, short spawner_index)
{
    bool success = true;
    s_swarm_spawner *spawner = &g_swarm_spawners[spawner_index];
    real_point3d position = k_real_math_origin3d;
    real_vector3d facing;
    if (spawner->object_index != -1) {
        if (spawner->marker != _string_id_empty_string) {
            object_marker marker;
            if (object_get_markers_by_string_id(spawner->object_index, spawner->marker, &marker, 1) > 0) {
                position = marker.matrix.position;
                facing = marker.matrix.forward;
            } else {
                success = false;
            }
        } else {
            const object_datum *object = object_get(spawner->object_index);
            long node_count = object->node_matrices.size / sizeof(real_matrix4x3);
            real_matrix4x3 *node_matrices = (real_matrix4x3 *)object_header_block_get(object, &object->node_matrices);
            if (spawner->node_index >= 0 && spawner->node_index < node_count) {
                real_matrix4x3 *node_matrix = &node_matrices[spawner->node_index];
                matrix4x3_transform_point(node_matrix, &spawner->position, &position);
                matrix4x3_transform_vector(node_matrix, &spawner->facing, &facing);
            } else {
                success = false;
            }
        }
    } else {
        position = spawner->position;
        facing = spawner->facing;
    }
    if (success) {
        ::starting_location_new(starting_location);
        swarms_starting_location_point_set(&starting_location->position, &position);
        euler_angles2d_from_vector3d(&starting_location->facing_angles, &facing);
        starting_location->facing_angles.yaw = swarms_spawner_random_range(
                                            tls_random_seed(), spawner->yaw_min, spawner->yaw_max) +
            starting_location->facing_angles.yaw;
        starting_location->facing_angles.pitch = swarms_spawner_random_range(
                                              tls_random_seed(), spawner->pitch_min, spawner->pitch_max) +
            starting_location->facing_angles.pitch;
        starting_location->roll = 0.0f;
        starting_location->flags = FLAG(_actor_swarm_lock_on_position_bit);
        starting_location->swarm_count = 1;
    }
    return success;
}

// @address 0x53e4f0 ?swarm_place@@YAJJPAUactor_starting_location_definition@@F@Z
long swarm_place(long character_definition_index, actor_starting_location_definition *starting_location, short flags)
{
    character_definition *character = (character_definition *)tag_get('char', character_definition_index);
    character_general_properties *properties = character_definition_general_properties_get(character_definition_index);
    long swarm_index = -1;
    if ((properties->flags & FLAG(_character_general_swarm_bit)) != 0 && character->creature_reference.index != -1) {
        swarm_index = datum_new(g_swarm_data);
        if (swarm_index != -1) {
            long creature_index = character->creature_reference.index;
            swarm_datum *swarm = swarm_get(swarm_index);
            swarm->actor_index = -1;
            swarm->first_swarm_creature_index = -1;
            swarm->member_count = 0;
            swarm->original_member_count = 0;
            swarm->swarm_center = k_real_math_origin3d;
            swarm->num_killed = 0;
            swarm->anchor = k_real_math_origin3d;
            swarm->anchor_valid = 0;
            swarm->connected_to_spawner = false;
            short count = 10;
            if (starting_location->swarm_count > 0)
                count = starting_location->swarm_count;
            for (short i = 0; i < count; i++)
                swarm_create_creature(swarm_index, character_definition_index, creature_index, starting_location, i == 0, (flags & 4) != 0);
            if (swarm->member_count <= 0) {
                swarm_delete(swarm_index);
                swarm_index = -1;
            } else {
                swarm->original_member_count = swarm->member_count;
            }
        }
    }
    return swarm_index;
}

// @address 0x541dc8 swarm_spawner_new_creature
void swarm_spawner_new_creature(short spawner_index)
{
    s_swarm_spawner *spawner = &g_swarm_spawners[spawner_index];
    if (spawner->swarm_index == -1) {
        swarm_spawner_new_swarm(spawner_index);
    } else {
        actor_starting_location_definition starting_location;
        if (swarm_spawner_starting_location_new(&starting_location, spawner_index)) {
            character_definition *character = (character_definition *)tag_get('char', spawner->character_definition_index);
            long object_index = swarm_create_creature(spawner->swarm_index, spawner->character_definition_index, character->creature_reference.index, &starting_location,
                false, true);
            if (object_index != -1)
                spawner_initialize_creature(spawner_index, object_index);
        }
    }
}

// @address 0x541e80 ?swarm_spawner_accelerate_creature@@YAXFJ@Z
void swarm_spawner_accelerate_creature(short spawner_index, long creature_index)
{
    s_swarm_spawner *spawner = &g_swarm_spawners[spawner_index];
    float vz = 0.0f;
    real_vector3d velocity;
    ::object_get_orientation(creature_index, &velocity, 0);
    float minimum = spawner->velocity_min;
    float maximum = spawner->velocity_max;
    float speed = _real_random_range(tls_random_seed(), minimum, maximum);
    float vx = velocity.i * speed;
    float vy = velocity.j * speed;
    vz = velocity.k * speed;
    velocity.i = vx;
    velocity.j = vy;
    velocity.k = vz;
    object_set_velocities_internal(creature_index, &velocity, 0, false);
    havok_object_set_velocities(creature_index, &velocity, 0, true);
    if (!(vy * vy + (vx * vx + vz * vz) <= 9.999999e-9f))
    {
        object_set_at_rest(creature_index, false);
        object_wake(creature_index);
        object_set_requires_motion(creature_index);
    }
}

// A swarm creature finished its action: remove it (or let its flock handle the death).
// @address 0x5422f8 ?ai_handle_creature_delete@@YAXJ@Z
void ai_handle_creature_delete(long creature_index)
{
    creature_datum *creature = swarm_object_get(creature_index);
    unsigned long link_type = creature->creature.ai_state_type;
    if (link_type >= _ai_creature_state_flock) {
        if (link_type != _ai_creature_state_flock)
            return;
        flock_handle_creature_delete(creature_index);
        return;
    }
    if (creature->object.identifier_type != _object_type_creature)
        return;
    swarm_creature_state *link = creature_link(swarm_object_get(creature_index));
    if (link == 0 || link->swarm_index == -1)
        return;
    if (link->infection_target_pref_index != -1) {
        prop_ref_datum *prop_ref = datum_get<prop_ref_datum>(tls_prop_ref_data(), link->infection_target_pref_index);
        prop_datum *prop = datum_get<prop_datum>(prop_data, prop_ref->prop_index);
        prop->flags &= ~FLAG(_prop_flag_resurrecting);
        link->infection_target_type = -1;
    }
    swarm_remove_creature(link->swarm_index, creature_index, false, true);
}

// @address 0x540ed0 ?swarm_creature_handle_action_finished@@YAXJJJ@Z
void swarm_creature_handle_action_finished(long creature_index, long, long)
{
    creature_datum *creature = swarm_object_get(creature_index);
    swarm_creature_state *link = creature_link(creature);
    if (link == 0)
        return;
    long parent_index = creature->object.parent_object_index;
    if (parent_index == -1)
        return;
    s_object_header *parent_header = object_header_get(parent_index);
    if (parent_header->object_type != _object_type_biped)
        return;
    object_datum *unit = (object_datum *)parent_header->datum;
    short squad_index = -1;
    actor_datum *actor = 0;
    if (link->actor_index != -1)
    {
        actor = swarm_actor_get(link->actor_index);
        squad_index = (short)actor->squad_index;
    }
    if (!(bool)((unit->damage_flags >> _object_dead_bit) & 1))
        return;
    long actor_index = actor_resurrect(parent_index, creature->creature.team_index, link->infection_target_type, squad_index);
    if (actor)
    {
        if (actor->clump_index != -1 && actor_index != -1)
        {
            clump_add_actor(actor->clump_index, actor_index);
            if (actor->target_prop_index != -1)
            {
                prop_ref_datum *prop_ref = datum_get<prop_ref_datum>(tls_prop_ref_data(), actor->target_prop_index);
                prop_perceive(actor_index, prop_ref->object_index, -1, _prop_stimulus_none, 0, -1, link->actor_index, actor->target_prop_index);
            }
        }
        if (actor->disposable && actor_index != -1)
            swarm_actor_get(actor_index)->disposable = true;
    }
    if (link->swarm_index != -1)
        swarm_remove_creature(link->swarm_index, creature_index, true, true);
}

// @address 0x542088 ?allocate@?$t_restricted_allocation_manager@$00$0A@$0A@$1?__tls_set_g_swarm_data_allocator@@YAXPAX@Z@@UAAPAXIPBD@Z
template<> void *t_restricted_allocation_manager<k_game_state_update_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_swarm_data_allocator>::allocate(unsigned int size, const char *name)
{
  int member_index = restricted_memory_register_member(&g_restricted_regions[k_game_state_update_region], name, "", size, 0,
                                  __tls_set_g_swarm_data_allocator, 0, 0);
  unsigned int offset = g_restricted_regions[k_game_state_update_region].get_member_offset(member_index);
  data_set_new_base_address(&g_swarm_data, (s_data_array *)(g_restricted_address[k_game_state_update_region] + offset));
  m_member_index = member_index;
  m_thread_id = g_registered_thread_index;
  return g_restricted_address[k_game_state_update_region] + g_restricted_regions[k_game_state_update_region].get_member_offset(member_index);
}

// @address 0x1fccf8 ?data_set_new_base_address@@YAXPAPAUs_data_array@@PAU1@@Z
// @address 0xbf7d0 ?prop_state_get@@YAPAUprop_state@@PBUprop_ref_datum@@@Z
// @address 0xb0318 ?action_executing@@YA_NJW4e_action@@@Z
// @address 0xa9e58 ?object_get_origin@@YAPATreal_point3d@@JPAT1@@Z
// @address 0x512d78 ?ai_get_unit_responsible_for_damage@@YAJJ_N@Z
// @address 0xe3ab0 ?creature_set_actively_controlled@@YAXJ_N@Z
// @address 0xbdad0 ?character_definition_general_properties_get@@YAPAUcharacter_general_properties@@J@Z
// @address 0x577ca0 ?flock_handle_creature_delete@@YAXJ@Z
// @address 0xf2ae0 ?havok_object_set_velocities@@YAXJPBTreal_vector3d@@0_N@Z
// @address 0xf2a78 ?object_wake@@YAXJ@Z
// @address 0xf2ec8 ?object_set_requires_motion@@YAXJ@Z

namespace {

}

// @address 0x541510 ?swarm_creature_moving_jump@@YA_NJMMPBTreal_point3d@@PATreal_vector3d@@@Z
bool swarm_creature_moving_jump(long creature_index, float ideal_velocity, float max_velocity, const real_point3d *target_position, real_vector3d *jump_velocity)
{
    real_point3d origin;
    float minimum_speed;
    float jump_speed;
    real_vector3d direction;
    object_get_origin(creature_index, &origin);
    bool success = projectile_aim_ballistic(0.9f, 1.0f, &origin, target_position, &minimum_speed, 0, 0, false, &direction, &jump_speed, 0, 0, 0, 0);
    if (!success)
    {
        if (minimum_speed > 0.0f && minimum_speed < 2.7f)
        {
            float retry_speed = minimum_speed + 0.01f;
            success = projectile_aim_ballistic(retry_speed, 1.0f, &origin, target_position, &minimum_speed, 0, 0, false, &direction, &jump_speed, 0, 0, 0, 0);
        }
    }
    if (success)
        scale_vector3d(&direction, jump_speed, jump_velocity);
    return success;
}
// @address 0x5409f0 ?swarm_input_update@@YAXJ@Z
void swarm_input_update(long swarm_index)
{
    swarm_datum *swarm = swarm_get(swarm_index);
    if (swarm->actor_index != -1) {
        actor_datum *actor =
            datum_get<actor_datum>(actor_data, swarm->actor_index);
        long creature_index = swarm->first_swarm_creature_index;
        swarm->swarm_center = k_real_math_origin3d;
        swarm->member_count = 0;
        while (creature_index != -1) {
            creature_datum *creature = (creature_datum *)object_get(creature_index);
            swarm_creature_state *state;
            if (creature->creature.ai_state_type == _ai_creature_state_swarm)
                state = (swarm_creature_state *)((char *)creature + creature->creature.ai_state_storage.offset);
            else
                state = 0;
            if (state != 0) {
                creature_state_refresh(creature_index, state);
                add_points3d(&state->position, &swarm->swarm_center, &swarm->swarm_center);
                ++swarm->member_count;
                creature_index = state->next_swarm_creature_index;
            } else {
                break;
            }
        }
        if (swarm->member_count > 0)
            scale_point3d(&swarm->swarm_center, 1.0f / (float)swarm->member_count, &swarm->swarm_center);
        memset(&actor->position, 0, offsetof(actor_datum, player_weighting) + sizeof(actor->player_weighting) - offsetof(actor_datum, position));
        actor->root_vehicle_index = -1;
        actor->gunning_unit_index = -1;
        actor->sector_ref.clear();
        actor->pathfinding_location_valid = false;
        actor_input_sample_position(swarm->actor_index, swarm->first_swarm_creature_index, &actor->position);
    }
}

// @address 0x5411a0 ?ai_swarm_creature_handle_attach@@YA_NJJ@Z
bool ai_swarm_creature_handle_attach(long creature_index, long impact_biped_index)
{
    creature_datum *creature = (creature_datum *)object_get(creature_index);
    bool infectable = false;
    bool result = false;
    if (ai_allow_attachment(impact_biped_index, &infectable) && infectable) {
        action_request attach;
        memset(&attach, 0, sizeof(attach));
        attach.type = _action_get_infected;
        attach.get_infected.attacker_mover_index = creature_index;
        if (action_submit(impact_biped_index, &attach)) {
            float minimum = 3.0f;
            float maximum = 5.0f;
            if (creature->creature.ai_state_type == _ai_creature_state_swarm) {
                swarm_creature_state *link = (swarm_creature_state *)((char *)creature + creature->creature.ai_state_storage.offset);
                if (link->actor_index != -1) {
                    character_swarm_properties *properties = character_definition_swarm_multi_properties_get(link->actor_index);
                    if (properties->infect_time_min > 0.0f)
                        minimum = properties->infect_time_min;
                    if (properties->infect_time_max > 0.0f)
                        maximum = properties->infect_time_max;
                }
            }
            action_request infect;
            memset(&infect, 0, sizeof(infect));
            const float &infection_time = _real_random_range(tls_random_seed(), minimum, maximum);
            infect.type = _action_infect;
            infect.infect.target_mover_index = impact_biped_index;
            infect.infect.ticks = (short)game_seconds_to_ticks_round(infection_time);
            if (action_submit(creature_index, &infect)) {
                c_dialogue_event event(_dialogue_infecting, impact_biped_index, creature_index, -1, -1, 0);
                ai_dialogue_event(&event);
                result = true;
            } else {
                c_motor_task *task = motor_task_find_by_action(impact_biped_index, _action_get_infected);
                if (task)
                    motor_system_interrupted(impact_biped_index, task, true);
            }
        }
    }
    return result;
}

// @address 0x540178 ?swarm_action_execute_command_script@@YA_NJJPATreal_vector3d@@0@Z
bool swarm_action_execute_command_script(long actor_index, long creature_index, real_vector3d *facing_direction, real_vector3d *throttle)
{
    creature_datum *creature = (creature_datum *)object_get(creature_index);
    bool result = false;
    swarm_creature_state *state = creature_link(creature);
    s_atom_control *command = &state->obey;
    if (state->obey.status == _cs_executing) {
        if (command->simple_control_flags & (1 << _simple_control_directmovement_bit)) {
            *facing_direction = command->directmovement_vector;
            *throttle = *global_forward3d;
            result = true;
        } else if (command->simple_control_flags & (1 << _simple_control_point_destination)) {
            real_point3d origin;
            real_vector3d direction;
            object_get_origin(creature_index, &origin);
            ai_vector_from_points3d(&origin, &command->point, &direction);
            if (normalize3d(&direction) > 0.0f) {
                *facing_direction = direction;
                *throttle = *global_forward3d;
                result = true;
            }
        }
    }
    if (!result)
        *throttle = *global_zero_vector3d;
    return result;
}

static __forceinline float swarms_movement_magnitude(const real_vector3d *v)
{
    return sqrtf(v->k*v->k + (v->i*v->i + v->j*v->j));
}
static __forceinline float swarms_movement_distance_squared(const real_point3d *a, const real_point3d *b)
{
    float dx = b->x - a->x;
    float dy = b->y - a->y;
    float dz = b->z - a->z;
    return dx*dx + (dz*dz + dy*dy);
}
// @address 0x5402c8 ?swarm_movement_update@@YAXJJ@Z
void swarm_movement_update(long actor_index, long creature_index)
{
    creature_datum *creature = (creature_datum *)object_get(creature_index);
    swarm_creature_state *state = creature_link(creature);
    if (state) {
        character_swarm_properties *properties = character_definition_swarm_multi_properties_get(actor_index);
        if (properties) {
            union { real_point3d point; real_vector3d vector; } offset;
            memcpy(&offset, global_zero_vector3d, sizeof(offset));
            perlin_state_update(&state->perlin, 1.0f, properties->perlin_offset_period_min, properties->perlin_offset_period_max, true, &offset.point);
            actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
            float threshold = actor->combat_status <= _actor_combat_status_idle ? properties->perlin_idle_movement_threshold : properties->perlin_combat_movement_threshold;
            if (fabsf(offset.point.x) < threshold) offset.point.x = 0.0f;
            if (fabsf(offset.point.y) < threshold) offset.point.y = 0.0f;
            if (state->last_action == _swarm_action_none) {
                if (normalize3d(&offset.vector) > 0.0f) {
                    state->desired_forward = offset.vector;
                    creature_generate_up_vector(creature_index, state);
                    state->throttle.i = properties->perlin_offset_scale;
                    state->throttle.j = 0.0f;
                    state->throttle.k = 0.0f;
                }
            } else {
                scale_vector3d(&offset.vector, properties->perlin_offset_scale, &offset.vector);
                add_vectors3d(&state->throttle, &offset.vector, &state->throttle);
            }
            state->throttle.i = PIN(state->throttle.i, -1.0f, 1.0f);
            state->throttle.j = PIN(state->throttle.j, -1.0f, 1.0f);
            state->throttle.k = PIN(state->throttle.k, -1.0f, 1.0f);
            if (swarms_movement_magnitude(&state->throttle) > 0.0f) {
                float distance = properties->stuck_distance > 0.0f ? properties->stuck_distance : 0.05f;
                float time = properties->stuck_time > 0.0f ? properties->stuck_time : 2.0f;
                if (swarms_movement_distance_squared(&state->position, &state->stuck_point) < distance*distance) {
                    ++state->stuck_ticks;
                } else {
                    state->stuck_ticks = 0;
                    state->stuck_point = state->position;
                }
                if (state->stuck_ticks > game_seconds_to_ticks_round(time) && creature_index != -1) {
                    object_datum *object = object_get(creature_index);
                    object->damage_flags |= 1 << _object_die_act_of_god_bit;
                    object_wake(creature_index);
                }
            }
        }
    }
}

// @address 0x540760 ?swarm_update@@YAXJ@Z
void swarm_update(long actor_index)
{
    actor_datum *actor = swarm_actor_get(actor_index);
    long time = game_time_get();
    swarm_datum *swarm = swarm_get(actor->swarm_index);
    if (game_ticks_to_seconds(time - swarm->last_kill_time) > 2.0f)
        swarm->num_killed = 0;
    swarm_creature_iterator iterator;
    swarm_creature_iterator_new(actor->swarm_index, &iterator);
    while (swarms_creature_iterator_next_inline(&iterator))
        swarm_creature_update(actor_index, iterator.creature_index);
    swarm_creature_iterator_new(actor->swarm_index, &iterator);
    while (swarms_creature_iterator_next_inline(&iterator))
        swarm_movement_update(actor_index, iterator.creature_index);
    swarm_creature_iterator_new(actor->swarm_index, &iterator);
    while (swarms_creature_iterator_next_inline(&iterator))
        swarm_creature_control(iterator.creature_index);
}

static __forceinline creature_datum *swarms_update_object_get(long index)
{ return (creature_datum *)object_get(index); }
static __forceinline float swarms_update_magnitude_squared2d(const real_vector3d *v)
{ return v->i*v->i + v->j*v->j; }

static __forceinline bool swarms_update_creature_is_busy(long creature_index)
{ return swarm_creature_flag_test(swarms_update_object_get(creature_index)->creature.flags, _creature_action_playing_bit); }
// @rdata 0x82024330
static const float swarms_update_maximum_delay = 3.0f;
static __forceinline unsigned long swarms_update_target_is_acting(long object_index)
{
    return object_index != -1 && ((1 << object_header_get(object_index)->object_type) & _object_mask_mover) != 0 &&
        (action_executing(object_index, _action_get_infected) || action_executing(object_index, _action_morph) ||
            action_executing(object_index, _action_hostile_morph));
}
static __forceinline void swarms_update_attached_creature(const long &creature_index, creature_datum *creature, swarm_creature_state *state,
    long target_object, bool target_info, const real_point3d &target_point)
{

        if (swarms_update_creature_is_busy(creature_index))
            return;
        if (!target_info)
            return;
        long long ticks = state->action_ticks;
        float seconds = game_time_globals->tick_length * (float)ticks;
        if (seconds > 1.0f || action_executing(target_object, _action_get_infected) || action_executing(target_object, _action_hostile_morph) ||
            action_executing(target_object, _action_morph))
        {
            long current_creature = -1;
            current_creature = creature_index;
            object_detach(current_creature);
            creature->creature.attached_cooldown_timer = (char)game_seconds_to_ticks_round(1.0f);
            real_point3d origin;
            object_get_origin(current_creature, &origin);
            real_vector3d dir;
            dir.i = origin.x - target_point.x;
            dir.j = origin.y - target_point.y;
            dir.k = 0.0f;
            if (normalize3d(&dir) > 0.0f) {
                real_point3d jump_point;
                point_from_line3d(&origin, &dir, 1.0f, &jump_point);
                if (swarm_creature_moving_jump(current_creature, 0.9f, 2.7f, &jump_point, &state->jump_velocity))
                    state->jump_targeted = true;
            }
        }

}
// NOTE: keep the gotos below: the structured equivalent re-nests this function and changes codegen.
static __forceinline void swarms_update_infection_target(long creature_index, creature_datum *creature, swarm_creature_state *state,
    long target_object, bool target_info, real_vector3d *facing, real_vector3d *up)
{

        if (!target_info)
            return;
        bool found = false;
        long long tick_now = game_time_globals->tick_rate;
        short marker_kind;
        long marker_id;
        object_marker marker;
        float dot;
        if (state->action_ticks > (int)((float)tick_now * 10.0f + 0.5f))
            goto invalid_target;
        marker_kind = state->infection_target_type;
        switch (marker_kind) {
        case _resurrect_type_infect_front:
            marker_id = _string_id_global__infection_front;
            break;
        case _resurrect_type_infect_back:
            marker_id = _string_id_global__infection_back;
            break;
        default:
            goto no_marker;
        }
        if (object_get_markers_by_string_id(target_object, marker_id, &marker, 1) > 0)
            found = true;
    no_marker:
        if (found) {
            long current_creature = -1;
            current_creature = creature_index;
            real_point3d origin;
            object_get_origin(current_creature, &origin);
            real_vector3d dir;
            dir.i = marker.matrix.position.x - origin.x;
            dir.j = marker.matrix.position.y - origin.y;
            dir.k = marker.matrix.position.z - origin.z;
            float dist = normalize3d(&dir);
            if (dist > 0.0f) {
            *facing = dir;
            *up = *global_forward3d;
            if (dist < 0.2f) {
                swarm_creature_infect(current_creature, target_object, &marker, &dir);
            } else if (creature->creature.physics.m_mode == c_character_physics_component::_mode_ground && !swarm_creature_flag_test(creature->creature.flags, _creature_airborne_bit)) {
                const real_vector3d *ground_plane = creature->creature.physics.get_mode_ground()->get_ground_plane();
                dot = (ground_plane->j * dir.j + ground_plane->i * dir.i) + ground_plane->k * dir.k;
                if (dot < -0.99f || (ground_plane->k > 0.70710677f && dot > 0.99f))
                    goto invalid_target;
            }
            }
        }
        goto check_target;
    invalid_target:
        found = false;
    check_target:
        if (!found) {
            state->infection_target_pref_index = -1;
        }

}
// @address 0x53f2f8 ?swarm_creature_update@@YAXJJ@Z
static __forceinline float swarms_update_random_range(unsigned long *seed, float minimum, float maximum)
{
    random_seed_next(seed);
    return minimum + ((float)(*seed >> 16) * (1.0f / 65535.0f)) * (maximum - minimum);
}

void swarm_creature_update(long actor_index, long creature_index)
{
    actor_datum *actor = swarm_actor_get(actor_index);
    creature_datum *creature = swarms_update_object_get(creature_index);
    character_swarm_properties *properties = character_definition_swarm_multi_properties_get(actor_index);
    if (creature->creature.ai_state_type != _ai_creature_state_swarm)
        return;
    swarm_creature_state *state = (swarm_creature_state *)((char *)creature + creature->creature.ai_state_storage.offset);
    if (state == 0)
        return;
    if (properties == 0)
        return;
    swarm_datum *swarm = swarm_get(actor->swarm_index);
    if (!state->jump_targeted && !swarm_creature_flag_test(creature->creature.flags, _creature_airborne_bit) && state->attack_delay_ticks > 0)
        state->attack_delay_ticks--;
    unsigned char target_acting = false;
    short mode = (signed char)actor->swarm_action;
    short target_type = (signed char)actor->swarm_target_type;
    long target = actor->swarm_target_index;
    long target_object;
    real_point3d target_point;
    real_point3d target_point2;
    object_marker marker;
    if (TEST_BIT(state->flags, _swarm_creature_attached_to_object_bit)) {
        mode = _swarm_action_attached_to_enemy;
        target_type = _swarm_target_object;
        target = creature->object.parent_object_index;
        } else if (state->infection_target_pref_index != -1) {
        mode = _swarm_action_infect;
        target_type = _swarm_target_prop;
        target = state->infection_target_pref_index;
        }
    bool target_info = swarm_target_get_info(target_type, target, &target_object, &target_point, &target_point2);
    if (target_info)
        target_acting = (unsigned char)swarms_update_target_is_acting(target_object);
    bool target_available = target_info;
    state->desired_forward = creature->object.forward;
    state->desired_up = creature->object.up;
    state->throttle = *global_zero_vector3d;
    if (mode != state->last_action)
        state->action_ticks = 0;
    else
        state->action_ticks++;
    switch (mode) {
    case _swarm_action_none: {
        if (swarm->anchor_valid == 0) {
            swarm->anchor = swarm->swarm_center;
            swarm->anchor_valid = 1;
        }
        float dist2 = distance_squared3d(&state->position, &swarm->anchor);
        if (state->centering != 0 || dist2 > 9.0f) {
            if (dist2 < 1.0f) {
                state->centering = false;
            } else {
                real_vector3d direction;
                vector_from_points3d(&state->position, &swarm->anchor, &direction);
                if (normalize3d(&direction) > 0.0f) {
                    state->desired_forward = direction;
                    state->throttle = *global_forward3d;
                }
                state->centering = true;
            }
        }
        break;
    }
    case _swarm_action_attack_target:
    case _swarm_action_swarm_target: {
        bool advance = false;
        if (target_available) {
            if (!target_acting) {
                real_vector3d toward;
                vector_from_points3d(&state->position, &target_point, &toward);
                float planar_dist2 = swarms_update_magnitude_squared2d(&toward);
                if (normalize3d(&toward) > 0.0f && !state->jump_targeted && !creature->creature.m_flags.test(_creature_airborne_bit)) {
                    if (state->attack_delay_ticks <= 0) {
                        state->desired_forward = toward;
                        state->throttle = *global_forward3d;
                        float dot = dot_product3d(&creature->object.forward, &state->desired_forward);
                        if (dot > 0.95f) {
                            real_vector3d offset;
                            real_point3d jump_point;
                            vector_from_points3d(&target_point, &target_point2, &offset);
                            point_from_line3d(&target_point, &offset, 0.75f, &jump_point);
                            if (swarm_creature_moving_jump(creature_index, 0.9f, 2.7f, &jump_point, &state->jump_velocity)) {
                                float delay = swarms_update_random_range(tls_random_seed(), 1.0f, swarms_update_maximum_delay);
                                state->jump_targeted = true;
                                state->attack_delay_ticks = (short)game_seconds_to_ticks_round(delay);
                            }
                        } else if (planar_dist2 < 0.09f) {
                            state->attack_delay_ticks = (short)game_seconds_to_ticks_round(swarms_update_random_range(tls_random_seed(), 1.0f,
                                swarms_update_maximum_delay));
                        }
                    } else {
                        advance = true;
                    }
                }
            } else {
                advance = true;
            }
        }
        if (!advance)
            break;
    }
    case _swarm_action_hound: {
        if (!target_available)
            break;
        real_vector3d toward;
        vector_from_points3d(&state->position, &target_point, &toward);
        float dist = normalize3d(&toward);
        if (dist <= 0.0f)
            break;
        float near_dist = properties->hound_min_distance;
        float far_dist = properties->hound_max_distance;
        if (target_acting) {
            near_dist *= 0.5f;
            far_dist *= 0.5f;
        }
        state->desired_forward = toward;
        if (dist > far_dist) {
            state->throttle = *global_forward3d;
            if (state->perlin.random_offset.x < 0.0f)
                state->perlin.random_offset.x = 0.0f;
            if (state->perlin.previous_random_offset.x >= 0.0f)
                break;
            state->perlin.previous_random_offset.x = 0.0f;
            break;
        }
        if (dist >= near_dist)
            break;
        state->throttle = *global_backward3d;
        if (state->perlin.random_offset.x > 0.0f)
            state->perlin.random_offset.x = 0.0f;
        if (state->perlin.previous_random_offset.x <= 0.0f)
            break;
        state->perlin.previous_random_offset.x = 0.0f;
        break;
    }
    case _swarm_action_attached_to_enemy: {
        swarms_update_attached_creature(creature_index, creature, state, target_object, target_available, target_point);
        break;
    }
    case _swarm_action_infect: {
        swarms_update_infection_target(creature_index, creature, state, target_object, target_available, (&state->desired_forward), (&state->throttle));
        break;
    }
    case _swarm_action_scatter: {
        if (!target_available)
            break;
        real_vector3d toward;
        vector_from_points3d(&target_point, &state->position, &toward);
        float dist = normalize3d(&toward);
        if (dist <= 0.0f)
            break;
        if (dist < properties->scatter_radius) {
        state->desired_forward = toward;
        state->throttle = *global_forward3d;
        real_vector3d anchor;
        vector_from_points3d(&swarm->swarm_center, &state->position, &anchor);
        if (normalize3d(&anchor) <= 0.0f)
            break;
        float seconds = game_ticks_to_seconds(state->action_ticks);
        seconds = (seconds > 0.0f ? seconds : 0.0f) < swarms_update_maximum_delay
            ? (seconds > 0.0f ? seconds : 0.0f) : swarms_update_maximum_delay;
        scale_vector3d(&anchor, 2.0f * (1.0f - seconds / swarms_update_maximum_delay), &anchor);
        add_vectors3d(&anchor, &state->desired_forward, &state->desired_forward);
        if (normalize3d((&state->desired_forward)) == 0.0f)
            state->desired_forward = toward;
        } else {

            scale_vector3d(&toward, -1.0f, &state->desired_forward);
            state->throttle = *global_zero_vector3d;
        }
        break;
    }
    case _swarm_action_obey: {
        swarm_action_execute_command_script(actor_index, creature_index, (&state->desired_forward), (&state->throttle));
    }
    }
    state->last_action = mode;
    if (mode != _swarm_action_none)
        swarm->anchor_valid = 0;
    creature_generate_up_vector(creature_index, state);
}

extern "C" {
typedef t_restricted_allocation_manager<k_game_state_update_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_swarm_data_allocator> c_swarm_data_allocator;
c_swarm_data_allocator g_swarm_data_allocator;
typedef t_restricted_allocation_manager<k_game_state_update_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_swarm_spawners_allocator> c_swarm_spawner_allocator;
c_swarm_spawner_allocator g_swarm_spawner_allocator;
typedef t_restricted_allocation_manager<k_game_state_update_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_spawner_globals_allocator> c_swarm_nondeterministic_counter_allocator;
c_swarm_nondeterministic_counter_allocator g_spawner_globals_allocator;
}

