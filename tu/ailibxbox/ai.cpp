// ailibxbox/ai.obj: from the records 0xa8a60 0xa95b0 0xb01f0 0xb8070 0xc4370 0xc8960 0xc8a60 0xc8ad8 0xcc3b8 0xf4f78 0xfac38 0x111030 0x236d90 0x4f71c8 0x4f71d8 0x4f75d8 0x4f7608 0x4f77d8 0x4f78a0 0x4f7a38 0x4f7bb8 0x4f7be0 0x4f7cb0 0x4f80c0 0x4f81a8 0x4f82c8 0x4f8308 0x4f8528 0x4f85f0 0x4f86a8 0x4f8a38 0x4f8bd8 0x4f8e28 0x4f8f38 0x4f8fc8 0x4f96c8 0x4f9908 0x4f9a68 0x4f9c80 0x4f9dc0 0x4f9fe0 0x4fa0d8 0x4fa238 0x4fa3a0 0x4fa480 0x4fa568 0x4faac8 0x4fab48 0x4fabe8 0x4fac00 0x54a620 0x55ac80 0x7089b0
#include "tag_files/string_ids.h"
#include "cseries/string_literal_pool.h"
#include "cache/restricted_memory.h"
#include "ai/ai_scratch.h"
#include "ai/actor_dynamic_firing_position.h"
#include "ai/ai_tls_data.h"
#include "effects/effect_event_data.h"
#include "ai/character_behavior_properties.h"
#include "ai/ai_dialogue_globals.h"
#include "ai/ai_information_data.h"
#include "memory/hashtable_reset.h"
#include "memory/hashtable.h"
#include "math/real_math_functions.h"
#include "ai/character_weapon_properties.h"
#include "physics/collision_test_vector.h"
#include "cseries/sort.h"
#include "game/game_globals.h"
#include "tag_files/tag_types.h"
#include "ai/clump_importance_types.h"
#include "ai/ai_player_types.h"
#include "ai/squad_data.h"
#include "math/real_math_types.h"
#include "math/real_math.h"
#include "game/game_globals_storage.h"
#include "math/matrix_math_types.h"
#include "objects/object_reference_types.h"
#include "objects/object_types.h"
#include "game/game_types.h"
#include "game/player_types.h"
#include "units/unit_passenger_iterator.h"
#include "ai/actor_globals.h"
#include "ai/clump_datum.h"
#include "ai/prop_ref_datum.h"
#include "ai/actor_datum.h"
#include "ai/ai_releasable_entry.h"
#include "ai/actor_type_flood_types.h"
#include "ai/prop_datum.h"
#include "ai/clump_actor_cursor_types.h"
#include <math.h>
#include <stdlib.h>
#include "game/game_time_types.h"
#include "objects/object_datum.h"
#include "objects/object_placement.h"
#include "objects/object_iterator.h"
#include "ai/actors.h"
#if !defined(_XBOX) || defined(__clang__)
#include "ai/actor_allocators.h"
#endif
#include "cache/restricted_memory_regions.h"
#include "objects/objects.h"
#include "objects/object_header_access.h"
#include "scenario/scenario.h"
#include "simulation/game_interface/simulation_game_action.h"
#include "units/units.h"
#include "ai/actor_firing_position.h"
#include "memory/data_types.h"
#include "ai/squad_types.h"
#include "ai/behavior_stimulus_types.h"
#include "units/vehicle_auto_control.h"
#include "scenario/scenario_tag.h"
#include "phys/phys_memory.h"
#include "ai/actor_prop_ref_iterator.h"
#include "ai/actor_stimulus.h"
#include "ai/actor_perception.h"
#include "ai/ai.h"
#include "ai/ai_debug_throttled_global.h"
#include "ai/ai_dialogue.h"
#include "ai/ai_script.h"
#include "ai/command_script_data.h"
#include "ai/objective_storage.h"
#include "ai/ai_dialogue_queue.h"
#include "ai/ai_player.h"
#include "ai/ai_reference_frame.h"
#include "ai/ai_vehicles.h"
#include "ai/behavior.h"
#include "ai/clump.h"
#include "ai/event_handling.h"
#include "ai/joint_behavior.h"
#include "ai/objectives.h"
#include "ai/prop_dialogue.h"
#include "ai/props.h"
#include "ai/squads.h"
#include "ai/swarms.h"
#include "effects/effects.h"
#include "objects/damage.h"
#include "objects/damage_owner.h"
#include "units/bipeds.h"
#include "units/vehicles.h"
#include "units/vehicle_datum.h"
#include "units/vehicle_definitions.h"
#include "units/unit_definitions.h"
#include "ai/squad_definitions.h"
#include "ai/ai_flocks.h"
#include "motor/action_system.h"
#include "physics/havok_memory.h"
#include "units/vehicle_type_component.h"
#include "ai/character_definitions.h"
#include "memory/data.h"
#include "memory/tls_globals.h"
#include "ai/ai_memory.h"
#include "game/game_allegiance.h"
#include "game/game_allegiance_types.h"
#include "cache/restricted_memory_layout.h"
#include "physics/collision_types.h"
#include "ai/ai_sound_volume_types.h"
#include "physics/memory_allocator_types.h"
#include "ai/swarm_creature_iterator_types.h"
#include "ai/sound_types.h"
#include "ai/prop_stimulus_types.h"
#include "ai/ai_scenario_definitions.h"
#include "cache/cache_files.h"
#include "ai/squad_iterator_types.h"
#include "memory/hashtable_types.h"
#include "ai/actor_firing_position_hash.h"
#include "game/game_time_inline.h"
#include "ai/ai_globals.h"
#include "ai/ai_player_tls.h"
#include "math/real_constant_pool.h"
#include <string.h>
#include "ai/actor_iterator.h"
#include "units/biped_types.h"
#include "ai/prop_view.h"
#include "objects/object_definitions.h"
#include "models/model_types.h"
#include "creatures/creature_datum.h"
#include "ai/swarm_spawner_definition.h"
#include "ai/swarm_spawner_types.h"
#include "items/weapon_definitions.h"
#include "physics/havok_memory_globals.h"
#include "ai/ai_globals_definition.h"
#include "ai/dialogue_event.h"
#include "ai/flock_instance_types.h"
#include "ai/team_dialogue_state.h"
#include "units/unit_dialogue_internals.h"
#include "items/equipment_definitions.h"
#include "effects/effect_datum.h"
#include "effects/effect_definitions.h"
#include "effects/effect_event_definitions.h"
#include "effects/effect_message.h"
#include "objects/damage_data.h"
#include "models/model_damage_info.h"
#include "ai/event_handling_sound_types.h"
#include "items/projectile_definitions.h"
#include "cseries/crt_xdk.h"
#include "physics/collisions.h"
#include "ai/ai_avoidance.h"
#include "cseries/cseries.h"
#include "tag_files/tag_groups.h"
#include "math/random_math_range.h"
#include "ai/clump_iterator.h"
#include "memory/datum_index.h"
#include "cseries/bit_operations.h"
#include "ai/actor_types.h"
#include "physics/collision_surface_types.h"
#include "ai/dialogue_event_types.h"
#include "game/game_simulation_types.h"
#include "units/motor_request.h"

struct line_of_fire_pill {
    bool spherical;
    real_point3d base;
    real_vector3d directed_height;
    long prop_index;
    long unit_index;
    float width;
};

struct u_ai_prop_iterator { prop_ref_datum *reference;s_data_iterator iterator; };

template <typename T> struct u_ai_sort_compare { typedef bool (*type)(T, T, const void *); };

template <typename T> struct u_ai_data_iterator {
    T *m_datum;
    s_data_iterator m_iterator;
    __forceinline void begin(s_data_array *data)
    {
        m_iterator.absolute_index = -1;
        m_iterator.index = -1;
        m_iterator.data = data;
    }
    __forceinline bool next()
    {
        m_datum = (T *)data_iterator_next(&m_iterator);
        return m_datum != 0;
    }
    __forceinline T *get_datum() const { return m_datum; }
    __forceinline long get_index() const { return m_iterator.index; }
};

union dispose_iterators { actor_iterator actors; clump_actor_cursor squads; };



union u_ai_update_iterators {
    clump_actor_cursor joint;
    actor_iterator freeze;
};

// @address 0x1201e70 ai_globals
__declspec(thread) ai_globals_type *ai_globals;
// @address 0x8b9e58 g_ai_scratch_buffers
s_ai_scratch_buffer g_ai_scratch_buffers[2];
// @address 0x8e69a6 g_ai_scratch_flags
char g_ai_scratch_flags[2];
// @compiler xdk6130
// @flags /TP /O2 /Oc
// @address 0x51c408 ?actor_erase@@YAXJ_N@Z
// @address 0xb89d0 ?actor_iterator_next@@YAPAUactor_datum@@PAUactor_iterator@@@Z
// @address 0x514b98 ?ai_player_state_get@@YAPAUai_player_state@@J@Z
// @address 0x2344c8 ?game_allegiance_provoke@@YAXW4e_game_team@@0@Z
// @address 0xbc528 ?object_try_and_get_and_verify_type@@YAPAXJK@Z

// @address 0x12c298 ?firing_position_ref_hash_compare@@YA_NPBX0@Z
namespace {
static __forceinline void hash_table_set_functions(s_hash_table *table, unsigned long (*hash_function)(void *),
    unsigned char (*compare_function)(void *, void *)) {
 table->hash_function = hash_function;
 table->compare_function = compare_function;
}
}

typedef void (*field_proc_t)(void *field);
/* Ordering predicate: true when a sorts before b (by the word at +8 descending, then by the byte at +0 ascending). */
// @address 0x1201f14 g_game_allegiance_globals
// @address 0x22578 k_real_zero_storage
// @address 0x3b0c4 k_real_math_identity_matrix_storage


// @address 0xd4190 ?ai_chance_this_tick@@YAMM@Z
float ai_chance_this_tick(float chance_per_second) {
 chance_per_second = ((chance_per_second > 0.0f ? chance_per_second : 0.0f) < 1.0f) ? (chance_per_second > 0.0f ? chance_per_second : 0.0f) : 1.0f;
 return 1.0f - (float)pow((double)(1.0f - chance_per_second), (double)game_tick_length());
}


// @address 0x511008 ?__tls_set_g_ai_globals_allocator@@YAXPAX@Z
void __tls_set_g_ai_globals_allocator(void *new_address)
{
 ai_globals = (ai_globals_type *)new_address;
}

// @address 0x511418 ?ai_dispose@@YAXXZ
void ai_dispose() {
 hash_table_dispose(g_actor_firing_position_hash);
}

// @address 0x5119f8 ?ai_initialize_for_saved_game@@YAXJ@Z
void ai_initialize_for_saved_game(long game_state_proc_flags) {
#if !defined(_XBOX) || defined(__clang__)
 // A checkpoint can contain the previous executable's allocator address.
 // Rebind it alongside the callbacks before hash_table_dispose can use it.
 g_actor_firing_position_hash->allocation = (c_allocation_base *)&g_actor_firing_position_hash_allocator;
#endif
 hash_table_set_functions(g_actor_firing_position_hash, (unsigned long (*)(void *))firing_position_ref_hash_function,
     (unsigned char (*)(void *, void *))firing_position_ref_hash_compare);
}

// @address 0x511a20 ?ai_globals_initialize_for_new_map@@YAXXZ
void ai_globals_initialize_for_new_map()
{
 memset(ai_globals, 0, sizeof(ai_globals_type));
 ai_globals->ai_active = true;
 ai_globals->ai_has_control_data = true;
 ai_globals->first_squadless_actor_index = -1;
 ai_globals->grenades_enabled = true;
 ai_globals->dialogue_enabled = true;
 ai_globals->last_squad_placed = -1;
 ai_globals->last_player_shooting_time = -1;
 ai_globals->infection_allowed_time = -1;
 ai_globals->current_objective_index = 0;
 memset(ai_globals->last_chatter_time, -1, sizeof(ai_globals->last_chatter_time));
 memset(ai_globals->last_talk_time, -1, sizeof(ai_globals->last_talk_time));
 memset(ai_globals->last_shout_time, -1, sizeof(ai_globals->last_shout_time));
 for (short index = 0; index < 8; ++index) {
  ai_globals->mission_critical_units[index].object_index = -1;
  ai_globals->mission_critical_units[index].character_definition_index = -1;
  ai_globals->mission_critical_units[index].teleport_range = 0.0f;
  ai_globals->mission_critical_units[index].teleport_ticks = 0;
  ai_globals->mission_critical_units[index].flags = 0;
 }
 ai_globals->current_mission_critical = -1;
}

// @address 0x12a9e8 ?squad_actor_iterator_new@@YAXPAUsquad_actor_iterator@@J_N@Z

// 0x4f80c0
void ai_erase(long squad_index, bool immediate)
{
 if (ai_globals->ai_initialized_for_map) {
  if (squad_index != -1) {
   squad_actor_iterator squad_iterator;
   squad_actor_iterator_new(&squad_iterator, squad_index, false);
   if (::squad_actor_iterator_next(&squad_iterator) == 0)
    return;
   do {
    actor_erase(squad_iterator.index, immediate);
   } while (::squad_actor_iterator_next(&squad_iterator) != 0);
   return;
  }
  actor_iterator iterator;
  iterator.m_iterator.absolute_index = -1;
  iterator.m_iterator.index = -1;
  iterator.active_only = false;
  iterator.m_iterator.data = actor_data;
  if (actor_iterator_next(&iterator) != 0) {
   do {
    actor_erase(iterator.index, immediate);
   } while (actor_iterator_next(&iterator) != 0);
  }
 }
}

// @address 0x512108 compare_releasable_inactive_squads
extern "C" int compare_releasable_inactive_squads(const potentially_releasable_squad *a, const potentially_releasable_squad *b)
{
    long pa = a->last_active_time;
    long pb = b->last_active_time;
    if (pb < pa)
        return 1;
    if (pb > pa)
        return 0;
    return a->squadless_actor < b->squadless_actor;
}



namespace {
}
namespace {
static __forceinline biped_datum *ai_unit_get_and_verify_type(long object_index, unsigned long type_mask)
{
    return (biped_datum *)datum_get<s_object_header>(object_header_data, object_index)->datum;
}
static __forceinline real_vector3d *ai_set_vector3d(real_vector3d *vector, float i, float j, float k)
{
    vector->i = i;
    vector->j = j;
    vector->k = k;
    return vector;
}
}
// @address 0x512430 ?ai_generate_line_of_fire_pill@@YAXJJPAUline_of_fire_pill@@@Z
void ai_generate_line_of_fire_pill(long unit_index, long prop_index, line_of_fire_pill *pill)
{
    biped_datum *object = ai_unit_get_and_verify_type(unit_index, _object_mask_biped);
    real_matrix4x3 *unit = (real_matrix4x3 *)((char *)object + object->object.node_matrices_offset);
    float height;
    float radius;
    ::biped_get_physics_pill_from_definition(unit_index, &pill->base, (float *)(&height), (float *)(&radius));
    pill->base.x = unit->position.x;
    pill->base.y = unit->position.y;
    pill->spherical = height == 0.0f;
    ai_set_vector3d(&pill->directed_height, 0.0f, 0.0f, height);
    pill->width = radius + 0.15f;
    pill->prop_index = prop_index;
    pill->unit_index = unit_index;
}



// @address 0x512d78 ?ai_get_unit_responsible_for_damage@@YAJJ_N@Z
long ai_get_unit_responsible_for_damage(long damage_owner_object_index, bool responsible_for_weapon_fire)
{
 long responsible_index = -1;
 if (damage_owner_object_index != -1) {
  unit_datum *datum = (unit_datum *)object_try_and_get_and_verify_type(damage_owner_object_index, _object_mask_unit);
  if (datum != 0) {
   if (responsible_for_weapon_fire && datum->unit.weapon_control_unit_index != -1) {
    responsible_index = datum->unit.weapon_control_unit_index;
   } else if (datum->unit.motion_control_unit_index != -1) {
    responsible_index = datum->unit.motion_control_unit_index;
   } else {
    responsible_index = damage_owner_object_index;
   }
  }
 }
 return responsible_index;
}


namespace {
static __forceinline prop_view *ai_damage_prop_view_get(const prop_ref_datum *reference)
{
    prop_view *view = 0;
    if (reference->tracking_index != -1) {
        tracking_datum *datum = datum_get<tracking_datum>(tracking_data, reference->tracking_index);
        if (datum)
            view = &datum->view;
    }
    return view;
}
// match: 0x513c00: the boolean helper preserves the parent-flag extraction before the root walk.
static __forceinline bool ai_damage_object_has_parent(const object_datum *object)
{
    return TEST_BIT(object->flags, _object_created_with_parent_bit);
}
static __forceinline long ai_damage_object_get_root(long object_index)
{
    while (object_index != -1) {
        biped_datum *object = ai_unit_get_and_verify_type(object_index, -1);
        if (!ai_damage_object_has_parent(&object->object))
            break;
        object_index = object->object.parent_object_index;
    }
    return object_index;
}
}
// @address 0x513c00 ?ai_handle_damage@@YAXJJFJMPBTreal_vector3d@@_N@Z
void ai_handle_damage(long unit_index, long damage_owner_object_index, short damage_category, long damage_aftermath_flags, float fraction,
    const real_vector3d *damage_velocity, bool delayed)
{
    if (ai_globals->ai_initialized_for_map && fraction >= 0.0f) {
        long responsible_unit_index = ai_get_unit_responsible_for_damage(damage_owner_object_index, damage_category != _damage_category_vehicle);
        biped_datum *responsible_unit = responsible_unit_index == -1 ? 0 : ai_unit_get_and_verify_type(responsible_unit_index, _object_mask_unit);
        biped_datum *unit = ai_unit_get_and_verify_type(unit_index, _object_mask_unit);
        if (responsible_unit && responsible_unit->unit.actor_index != -1) {
            long reference_index = ::prop_ref_get_acknowledged_by_object_index(responsible_unit->unit.actor_index, unit_index);
            if (reference_index != -1) {
                prop_ref_datum *reference = datum_get<prop_ref_datum>(prop_ref_data, reference_index);
                prop_view *view = ai_damage_prop_view_get(reference);
                if (view)
                    view->awareness_of_me += 0.2f;
            }
            if (responsible_unit->unit.player_index != -1 && unit->unit.parent_seat_index != -1 &&
                !game_team_is_enemy((e_game_team)responsible_unit->unit.team_index, (e_game_team)unit->unit.team_index)) {
                ai_player_state *player = ai_player_state_get(responsible_unit->unit.player_index);
                if (player) {
                    player->last_friendly_vehicle_shoot_time = game_time_globals->time;
                    player->last_friendly_vehicle_shoot_index = ai_damage_object_get_root(unit->object.parent_object_index);
                }
            }
        }
        if (unit->unit.actor_index != -1) {
            if (!delayed && damage_category != _damage_category_falling && unit->unit.actor_index != -1)
                actor_handle_damage(unit->unit.actor_index, damage_category, damage_aftermath_flags, responsible_unit_index,
                    fraction, damage_velocity);
            if (responsible_unit)
                game_allegiance_provoke(responsible_unit->unit.team_index, unit->unit.team_index);
        }
    }
}

// @address 0x514988 ?reserve_memory@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_ai_globals_allocator@@YAXPAX@Z@@QAAPAXPBD0IJ@Z
template<> void *t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_ai_globals_allocator>::reserve_memory(const char *name, const char *type, unsigned int size, long alignment_bits)
{
  int member_index = g_restricted_regions[k_game_state_shared_region].add_member(name, type, size, 0, __tls_set_g_ai_globals_allocator, 0, 0);
  unsigned int offset = g_restricted_regions[k_game_state_shared_region].get_member_offset(member_index);
  void *address = g_restricted_address[k_game_state_shared_region] + offset;
  int owner = g_registered_thread_index;
  m_thread_id = owner;
  m_member_index = member_index;
  ai_globals = (ai_globals_type *)address;
  return g_restricted_address[k_game_state_shared_region] + g_restricted_regions[k_game_state_shared_region].get_member_offset(member_index);
}

// @address 0x514a28 ?allocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_ai_globals_allocator@@YAXPAX@Z@@UAAPAXIPBD@Z
template<> void *t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_ai_globals_allocator>::allocate(unsigned int size, const char *name)
{
  return reserve_memory(name, "", size, 0);
}

// @address 0x1e6a08 ?restricted_region_free_member@@YAXJJ@Z

// @address 0x514a40 ?deallocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_ai_globals_allocator@@YAXPAX@Z@@UAAXPAX@Z
template<> void t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_ai_globals_allocator>::deallocate(void *memory)
{
  int member_index = m_member_index;
  ai_globals = 0;
  restricted_region_free_member(k_game_state_shared_region, member_index);
}

// Shared natural math helpers used by the AI queries.
namespace {
static __forceinline real_vector3d *u_ai_vector_from_points(const real_point3d *a, const real_point3d *b, real_vector3d *v) {
 v->i=b->x-a->x; v->j=b->y-a->y; v->k=b->z-a->z; return v;
}
static __forceinline real_point3d *u_ai_point_from_line(const real_point3d *p, const real_vector3d *v, float t, real_point3d *out) {
 const real_vector3d *direction=v;
 out->x=p->x+direction->i*t; out->y=p->y+direction->j*t; out->z=p->z+direction->k*t; return out;
}
static __forceinline real_vector3d *u_ai_cross(const real_vector3d *a, const real_vector3d *b, real_vector3d *out) {
 float k=a->i*b->j-a->j*b->i;
 float j=a->k*b->i-a->i*b->k;
 out->i=a->j*b->k-a->k*b->j; out->j=j; out->k=k; return out;
}
static __forceinline float u_ai_dot(const real_vector3d *a, const real_vector3d *b) {
 return a->i*b->i+a->j*b->j+a->k*b->k;
}
static __forceinline float u_ai_magnitude_squared(const real_vector3d *v) { return v->i*v->i+v->j*v->j+v->k*v->k; }
static __forceinline float u_ai_distance_squared(const real_point3d *a,const real_point3d *b) {
 real_vector3d v; return u_ai_magnitude_squared(u_ai_vector_from_points(a,b,&v));
}
static __forceinline real_vector3d *u_ai_scale(const real_vector3d *v,float scale,real_vector3d *out) {
 out->i=scale*v->i; out->j=scale*v->j; out->k=scale*v->k; return out;
}
static __forceinline float u_ai_triple(const real_vector3d *a,const real_vector3d *b,const real_vector3d *c) {
 real_vector3d cross; return u_ai_dot(u_ai_cross(a,b,&cross),c);
}
}
namespace {
static __forceinline float u_ai_distance(const real_point3d *a,const real_point3d *b) { return sqrtf(u_ai_distance_squared(a,b)); }
}


// @address 0xa9e58 ?object_get_origin@@YAPATreal_point3d@@JPAT1@@Z
// @address 0xbe2f0 ?actor_get_weapon@@YAJJ@Z
// @address 0xc4620 ?actor_is_giant@@YA_NPAUactor_datum@@@Z
// @address 0xd0258 ?character_weapon_properties_get@@YAPAUcharacter_weapon_properties@@JJ@Z
namespace {
static __forceinline actor_datum *u_ai_actor_get(long index) { return datum_get<actor_datum>(actor_data, index); }
static __forceinline long u_ai_root_object(long object_index) {
 long root=-1;
 while(object_index!=-1) { root=object_index;object_index=ai_unit_get_and_verify_type(object_index,-1)->object.parent_object_index; }
 return root;
}
static __forceinline void u_ai_prop_begin(u_ai_prop_iterator *iterator) {
 iterator->iterator.data=prop_ref_data;
 iterator->iterator.absolute_index=-1;iterator->iterator.index=-1;
}
static __forceinline bool u_ai_prop_next(u_ai_prop_iterator *iterator) {
 iterator->reference=(prop_ref_datum *)::data_iterator_next(&iterator->iterator);
 return iterator->reference!=0;
}
static __forceinline long u_ai_seconds_to_ticks_round(float seconds) { return (long)((float)game_time_globals->tick_rate*seconds+0.5f); }
}
// @rdata 0x82022e18
static const float ai_swarm_spawner_minimum_delay = 0.1f;
// @rdata 0x82022e1c
static const float ai_swarm_spawner_maximum_delay = 0.5f;
// @address 0x5142c0 ?ai_handle_effect_creation@@YAXHFHFMMPBUreal_matrix4x3@@@Z
void ai_handle_effect_creation(int character_definition_index, short ticks, int object_index, short node_index, float velocity_min, float velocity_max, const real_matrix4x3 *local_transform)
{
    if (ai_globals->ai_initialized_for_map) {
        character_general_properties *props = character_definition_general_properties_get(character_definition_index);
        if ((props->flags & FLAG(_character_general_swarm_bit)) != 0) {
            swarm_spawner_definition def;
            def.reference.marker_name = _string_id_empty_string;
            def.velocity_min = velocity_min;
            def.velocity_max = velocity_max;
            def.reference.character_definition_index = character_definition_index;
            def.lifetime_ticks = ticks;
            def.reference.object_index = object_index;
            def.node_index = node_index;
            def.local_transform = local_transform;
            def.yaw_min = 0.0f;
            def.yaw_max = 0.0f;
            def.pitch_min = 0.0f;
            def.pitch_max = 0.0f;
            def.form_lifetime_min = 0.0f;
            def.form_lifetime_max = 0.0f;
            def.time_between_min = ai_swarm_spawner_minimum_delay;
            def.time_between_max = ai_swarm_spawner_maximum_delay;
            short spawner = swarm_spawner_new(&def);
            if (spawner != -1) {
                ((s_swarm_spawner *)g_swarm_spawners)[spawner].flags |= FLAG(_swarm_spawner_started_bit);
                swarm_spawner_new_swarm(spawner);
            }
        }
    }
}
// @address 0x5143a8 ?actor_endangering_player@@YAJ_N0PAK@Z
long actor_endangering_player(bool must_be_attacking,bool build_player_mask,unsigned long *player_mask_out) {
 long time=game_time_globals->time;
 long result=-1;
 if(build_player_mask) *player_mask_out=0;
 u_ai_prop_iterator iterator;
 u_ai_prop_begin(&iterator);
 while(u_ai_prop_next(&iterator)) {
  prop_ref_datum *reference=iterator.reference;
  prop_datum *prop=datum_get<prop_datum>(prop_data, reference->prop_index);
  if(prop->player && prop->enemy) {
   biped_datum *unit=ai_unit_get_and_verify_type(prop->object_index,_object_mask_unit);
   if(unit->unit.player_index!=-1) {
    long actor_index=reference->actor_index;
    actor_datum *actor=u_ai_actor_get(actor_index);
    bool ignore=false;
    if(!actor->active) ignore=true;
    else if(actor->unit_index!=-1) {
     biped_datum *actor_unit=ai_unit_get_and_verify_type(actor->unit_index,-1);
     _object_definition *definition=(_object_definition *)tag_get(0, actor_unit->object.definition_index);
     if(definition->model.index!=-1) {
      s_model_definition *model=(s_model_definition *)tag_get(0, definition->model.index);
      if((model->flags&FLAG(_model_is_inconsequential_target_bit)) && reference->distance>2.5f) ignore=true;
     }
    } else if(actor->swarm_index!=-1 && unit->object.shield_vitality>=0.99f) {
     swarm_creature_iterator creature_iterator;
     creature_iterator.next_creature_index=datum_get<swarm_datum>(g_swarm_data, actor->swarm_index)->first_swarm_creature_index;
     creature_iterator.creature_index=-1;
     ignore=true;
     creature_datum *creature=swarm_creature_iterator_next(&creature_iterator);
     while(creature) {
      bool flying=false;
      _object_definition *definition =
          (_object_definition *)tag_get(0, creature->object.definition_index);
      if(definition->model.index!=-1) {
       s_model_definition *model=(s_model_definition *)tag_get(0, definition->model.index);
       if(model->flags&FLAG(_model_is_inconsequential_target_bit)) flying=true;
      }
      if(!flying) {ignore=false;break;}
      creature=swarm_creature_iterator_next(&creature_iterator);
     }
    }
    if(must_be_attacking && reference->distance>15.0f) {
     if(!actor->fire_state || actor->target_prop_index!=iterator.iterator.index) ignore=true;
    }
    if(!ignore) {
     bool target=false;
     real_point3d origin;
     object_get_origin(reference->object_index,&origin);
     float distance=u_ai_distance(&actor->position.body_position,&origin);
     if(distance<4.0f) {
      if(!build_player_mask) return actor_index;
      result=actor_index;
      *player_mask_out|=1<<(unsigned short)unit->unit.player_index;
      continue;
     }
     {
      if(actor->target_prop_index!=-1) {
       if(actor->target_prop_index==iterator.iterator.index) target=true;
       else {
        prop_ref_datum *target_reference=datum_get<prop_ref_datum>(prop_ref_data, actor->target_prop_index);
        if(target_reference->object_index!=-1
            && u_ai_root_object(target_reference->object_index)==u_ai_root_object(prop->object_index)) target=true;
       }
      }
      if(target) {
       long weapon_index=actor_get_weapon(actor_index);
       float range=actor_is_giant(actor)?60.0f:15.0f;
       if(weapon_index!=-1) {
        object_datum *weapon=(object_datum *)object_get_and_verify_type(weapon_index,_object_mask_weapon);
        character_weapon_properties *properties=character_weapon_properties_get(actor->character_index,weapon->definition_index);
        if(properties && ((properties->flags&FLAG(_weapon_properties_use_extended_safe_to_save_range)) || actor_is_giant(actor) || actor->gunner)) {
         range=range>properties->maximum_firing_range+5.0f?range:properties->maximum_firing_range+5.0f;
        }
       }
       if(reference->status>=_prop_status_acknowledged && reference->status<=_prop_status_becoming_orphaned && distance<range) {
        if(!build_player_mask) return actor_index;
      result=actor_index;
      *player_mask_out|=1<<(unsigned short)unit->unit.player_index;
        continue;
       }
       else if(reference->status>=_prop_status_orphan) {
        prop_view *view=ai_damage_prop_view_get(reference);
        if(view && distance<(actor_is_giant(actor)?50.0f:12.0f) && time-view->last_visible_time<u_ai_seconds_to_ticks_round(5.0f)) {
         if(!build_player_mask) return actor_index;
      result=actor_index;
      *player_mask_out|=1<<(unsigned short)unit->unit.player_index;
        }
       }
      }
     }

    }
   }
  }
 }
 return build_player_mask?result:-1;
}
// @address 0x5141e0 ?ai_handle_weapon_trade@@YAXJJJJ@Z
// @address 0x57ecf0 ?actor_dialogue_event@@YA_NJFJPAUai_information_data@@@Z
static __forceinline void u_ai_actor_handle_weapon_trade(long actor_index, long player_index, long old_weapon, long new_weapon)
{
 player_datum *player = datum_get<player_datum>(player_data, player_index);
 float new_value = 0.0f;
 float old_value = 0.0f;
 if (old_weapon != -1)
  old_value = ((weapon_definition *)tag_get(0, ai_unit_get_and_verify_type(old_weapon, _object_mask_weapon)->object.definition_index))
                  ->scariness;
 if (new_weapon != -1)
  new_value = ((weapon_definition *)tag_get(0, ai_unit_get_and_verify_type(new_weapon, _object_mask_weapon)->object.definition_index))
                  ->scariness;
 if (new_value > old_value)
  actor_dialogue_event(actor_index, _dialogue_weapon_trade_better, player->unit_index, NULL);
 else if (new_value < old_value)
  actor_dialogue_event(actor_index, _dialogue_weapon_trade_worse, player->unit_index, NULL);
 else
  actor_dialogue_event(actor_index, _dialogue_weapon_trade_equal, player->unit_index, NULL);
}
void ai_handle_weapon_trade(long actor_index, long player_index, long old_weapon_index, long new_weapon_index)
{
 if (ai_globals->ai_initialized_for_map)
  u_ai_actor_handle_weapon_trade(actor_index, player_index, old_weapon_index, new_weapon_index);
}

// @address 0x514908 ?ai_enemies_can_see_player@@YA_NPAJ@Z
bool ai_enemies_can_see_player(long *object_index) {
 long actor_index=actor_endangering_player(false,false,0);
 if(actor_index!=-1) {
  *object_index=u_ai_actor_get(actor_index)->unit_index;
  return true;
 }
 return false;
}

// @address 0xa651a0 g_havok_memory_globals



static __forceinline biped_datum *u_ai_object_get_and_verify_type(long index)
{
    return (biped_datum *)datum_get<s_object_header>(object_header_data, index)->datum;
}
static __forceinline void u_ai_clump_iterator_new(clump_actor_cursor *it)
{
    if (ai_globals->ai_initialized_for_map)
    {
        it->iterator.absolute_index = -1;
        it->iterator.index = -1;
        it->iterator.data = clump_data;
    }
}
static __forceinline real_vector2d *u_ai_set_vector2d(real_vector2d *v, float i, float j) { v->i = i; v->j = j; return v; }
static __forceinline float u_ai_magnitude_squared2d(const real_vector2d *v) { return v->i * v->i + v->j * v->j; }
static __forceinline float u_ai_magnitude2d(const real_vector2d *v) { return sqrtf(u_ai_magnitude_squared2d(v)); }
static __forceinline real_vector2d *u_ai_scale_vector2d(const real_vector2d *v, float scale, real_vector2d *result)
{
    result->i = v->i * scale;
    result->j = v->j * scale;
    return result;
}
static __forceinline float u_ai_normalize2d(real_vector2d *v)
{
    float length = u_ai_magnitude2d(v);
    if (fabsf(length - 0.0f) < 0.0001f)
        length = 0.0f;
    else
        u_ai_scale_vector2d(v, 1.0f / length, v);
    return length;
}
// @address 0xb9390 actor_resurrection_biped_safe
extern "C" bool actor_resurrection_biped_safe(long biped_index)
{
 s_game_globals *g = global_game_globals;
 biped_datum *biped = u_ai_object_get_and_verify_type(biped_index);
 bool result = true;
 float delay = 4.0f, pill_radius = 5.0f, clump_radius = 5.0f, combat_radius = 10.0f;
 if (g && g->ai_globals.count() > 0) {
  const s_ai_globals_definition *d = (const s_ai_globals_definition *)g->ai_globals.address;
  delay = d->resurrection_min_death_time; pill_radius = d->resurrection_projectile_distance; clump_radius = d->resurrection_idle_clump_distance; combat_radius = d->resurrection_dangerous_clump_distance;
 }
 if (game_time_globals->time - biped->unit.time_of_death < u_ai_seconds_to_ticks_round(delay)) {
  result = false;
 } else {
  real_point3d origin;
  object_get_origin(biped_index, &origin);
  c_object_iterator<biped_datum> projectiles;
  projectiles.begin(_object_mask_projectile, 0);
  for (;;) {
   if (projectiles.next()) {
    real_point3d projectile_origin;
    object_get_origin(projectiles.get_index(), &projectile_origin);
    real_vector2d direction;
    u_ai_set_vector2d(&direction, projectiles.get_datum()->object.translational_velocity.i,
        projectiles.get_datum()->object.translational_velocity.j);
    u_ai_normalize2d(&direction);
    if (point_in_pill2d(&origin.xy, &projectile_origin.xy, &direction, pill_radius)) {
     result = false;
     break;
    }
   } else {
    clump_actor_cursor it;
    u_ai_clump_iterator_new(&it);
    clump_datum *c;
    while ((c = (clump_datum *)clump_iterator_next(&it)) != 0) {
     if (c->active && game_team_is_enemy((e_game_team)biped->unit.team_index, (e_game_team)c->team_index)) {
      float radius = c->behavior_current_state > _group_state_idle ? combat_radius : clump_radius;
      float distance = distance3d(&origin, &c->position);
      if (distance < radius) {
       result = false;
       break;
      }
     }
    }
    break;
   }
  }
 }
 return result;
}

// @address 0x94740 ?data_iterator_next@@YAPAXPAUs_data_iterator@@@Z
// @address 0x53ecc8 ?swarm_delete@@YAXJ@Z

// @address 0x511fe8 ?ai_release_inactive_swarms@@YAJJPAEJPA_NPADJ@Z
static __forceinline void u_ai_swarm_iterator_new(clump_actor_cursor *it)
{
 if (ai_globals->ai_initialized_for_map) {
  it->iterator.data = g_swarm_data;
  it->iterator.absolute_index = -1;
  it->iterator.index = -1;
  it->index = -1;
 }
}
static __forceinline swarm_datum *u_ai_swarm_iterator_next(clump_actor_cursor *it)
{
 swarm_datum *result = 0;
 if (ai_globals->ai_initialized_for_map) {
  it->datum = (swarm_datum *)data_iterator_next(&it->iterator);
  if (it->datum != 0)
   result = (swarm_datum *)it->datum;
  it->index = it->iterator.index;
 }
 return result;
}

long ai_release_inactive_swarms(
    long garbage_collection_mode, unsigned char *working_memory, long working_memory_size, bool *more_to_release, char *description, long description_length)
{
 long released_count = 0;
 long released_actor_count = 0;
 clump_actor_cursor iterator;
 swarm_datum *swarm;
 u_ai_swarm_iterator_new(&iterator);
 while ((swarm = u_ai_swarm_iterator_next(&iterator)) != 0) {
  bool release = true;
  if (swarm->actor_index != -1) {
   actor_datum *actor = datum_get<actor_datum>(actor_data, swarm->actor_index);
   release = !actor->active && actor->last_active_time != -1;
  }
  if (release) {
   released_count++;
   released_actor_count += swarm->member_count;
   if (swarm->actor_index != -1)
    actor_erase(swarm->actor_index, true);
   else
    swarm_delete(iterator.index);
  }
 }
 *more_to_release = false;
 return released_actor_count;
}

// @address 0x512368 ?ai_release_inactive_squads@@YAJJPAEJPA_NPADJ@Z
long ai_release_inactive_squads(
    long garbage_collection_mode, unsigned char *working_memory, long working_memory_size, bool *more_to_release, char *description, long description_length)
{
 potentially_releasable_storage *storage = (potentially_releasable_storage *)working_memory;
 long released_count = 0;
 if (storage->next_release_index < storage->releasable_count) {
  potentially_releasable_squad *entry = &storage->releasable[storage->next_release_index];
  if (entry->squadless_actor) {
   released_count++;
   actor_erase(entry->squad_index, true);
  } else {
   squad_datum *squad = &((squad_datum *)squad_data->data)[(unsigned short)entry->squad_index];
   released_count += squad->current_count;
   ai_erase(entry->squad_index, true);
  }
  storage->next_release_index++;
 }
 potentially_releasable_storage *s = storage;
 *more_to_release = s->next_release_index < s->releasable_count;
 return released_count;
}

// @address 0xdc1d8 ?ai_scratch_allocate@@YAPAXI@Z
void *ai_scratch_allocate(unsigned int size)
{
    unsigned char *flags = (unsigned char *)g_ai_scratch_flags;
    int i;
    void *result = 0;
    if (!flags[1]) {
        flags[0] = g_havok_memory_globals.overflow_pool_memory != 0;
        if (flags[0])
            havok_memory_dispose_overflow_pool();
        char *memory = g_havok_memory_globals.overflow_memory_buffer;
        unsigned long buffer_size = sizeof(g_havok_memory_globals.overflow_memory_buffer) / 2;
        for (i = 0; i < 2; i++)
        {
            g_ai_scratch_buffers[i].in_use = 0;
            g_ai_scratch_buffers[i].size = buffer_size;
            g_ai_scratch_buffers[i].buffer = memory + buffer_size * i;
        }
        flags[1] = 1;
    }
    for (i = 0; i < 2; i++) {
        if (!g_ai_scratch_buffers[i].in_use) {
            g_ai_scratch_buffers[i].in_use = 1;
            result = g_ai_scratch_buffers[i].buffer;
            break;
        }
    }
    return result;
}


// @address 0x11f6b0 ?damage_compute_damage_owner_from_object_index@@YAXJPAUs_damage_owner@@@Z
// @address 0x36a178 ?vehicle_set_auto_turret@@YAXJJMMMJ@Z
namespace {
}
// @address 0x513ac0 ai_handle_equipment_release
extern "C" void ai_handle_equipment_release(long object_index, long creator_object_index)
{
    s_object_header *header = datum_get<s_object_header>(object_header_data, object_index);
    if ((1 << header->object_type) & _object_mask_vehicle) {
        biped_datum *unit = (biped_datum *)header->datum;
        vehicle_definition *definition =
            (vehicle_definition *)tag_get(0, unit->object.definition_index);
        if ((bool)(_rotl(definition->flags, 32 - _vehicle_ai_auto_turret) & 1)) {
            unit->unit.team_index = _campaign_team_default;
            if (game_globals->options.game_mode == _game_mode_campaign) {
                long character_index = ((unit_definition *)definition)->automatic_spawn_character.index;
                if (character_index != -1) {
                    s_damage_owner owner;
                    ::actor_create(object_index, character_index, -1, false);
                    damage_compute_damage_owner_from_object_index(object_index, (s_damage_owner *)&owner);
                    object_set_damage_owner(object_index, (const s_damage_owner *)&owner, true);
                    c_vehicle_auto_turret *auto_turret
                        = ((vehicle_datum *)ai_unit_get_and_verify_type(object_index, _object_mask_biped))->vehicle.type_component.get_auto_turret(object_index);
                    if (auto_turret != 0) {
                        c_vehicle_auto_turret *turret = auto_turret;
                        damage_compute_damage_owner_from_object_index(creator_object_index, &turret->m_damage_owner);
                        turret->m_damage_owner_valid = true;
                    }
                }
            } else {
                vehicle_set_auto_turret(object_index, -1, k_real_zero_storage, k_real_zero_storage, k_real_zero_storage, creator_object_index);
            }
            action_submit(object_index, _action_close);
        }
    }
}

// ---- claim 001: easy four ----

// @address 0x200f90 ?qsort_elements@@YAXPAXIIP6A_NPBX11@Z1@Z


// @address 0xca978 ?scenario_location_from_point@@YAXPAUs_location@@PBTreal_point3d@@@Z
// @address 0xd8780 ?ai_test_line_of_fire@@YA_NJJPBTreal_point3d@@PBTreal_vector3d@@PAJ@Z
bool ai_test_line_of_fire(long actor_index, long ignore_unit_index, const real_point3d *origin, const real_vector3d *vector, long *prop_index_reference)
{
    line_of_fire_pill pills[32];
    bool success = true;
    long value = -1;
    short count = ai_find_line_of_fire_friend_pills(actor_index, 32, pills);
    short pill_index;
    for (pill_index = 0; pill_index < count; pill_index++)
    {
        bool hit = false;
        if (pills[pill_index].unit_index == ignore_unit_index)
            continue;
        if (pills[pill_index].spherical)
            hit = fast_vector_intersects_sphere(origin, vector, &pills[pill_index].base, pills[pill_index].width);
        else
            hit = vector_intersects_pill3d(origin, vector, &pills[pill_index].base, &pills[pill_index].directed_height, pills[pill_index].width);
        if (hit)
        {
            success = false;
            value = pills[pill_index].prop_index;
            break;
        }
    }
    if (prop_index_reference)
        *prop_index_reference = value;
    return success;
}

// @address 0xd8880 ?ai_find_location@@YA_NPBTreal_point3d@@PAUs_location@@@Z
bool ai_find_location(const real_point3d *position, s_location *location)
{
    real_point3d p;
    p.x = position->x;
    p.y = position->y;
    p.z = position->z + 0.1f;
    scenario_location_from_point(location, &p);
    return location->cluster_reference.bsp_index != -1;
}

// @address 0xac7d8 ?game_team_is_enemy@@YA_NW4e_game_team@@0@Z
// @address 0x52eeb0 ?actor_stimulus_vehicle_eviction@@YAXJJ@Z
// @address 0x512c68 ?ai_try_vehicle_eviction@@YA_NJJ_N@Z
bool ai_try_vehicle_eviction(long actor_index, long requesting_unit_index, bool actually_evict)
{
    bool result = false;
    actor_datum *actor = (actor_datum *)(actor_data->data + ((unsigned short)actor_index) * sizeof(actor_datum));
    if (requesting_unit_index != -1) {
        biped_datum *unit = ai_unit_get_and_verify_type(requesting_unit_index, _object_mask_unit);
        if (unit->unit.player_index != -1 && !game_team_is_enemy(unit->unit.team_index, (e_game_team)actor->team_index)) {
            if (actor->root_vehicle_index != -1) {
                object_datum *vehicle = (object_datum *)ai_unit_get_and_verify_type(actor->root_vehicle_index, _object_mask_biped);
                if (((1 << vehicle->object_type) & _object_mask_vehicle) != 0) {
                    vehicle_definition *definition =
                        (vehicle_definition *)tag_get(0, vehicle->definition_index);
                    if (((_rotl(definition->flags, 32 - _vehicle_noncombat_bit) & 1) == 0)) {
                        result = true;
                        if (actually_evict)
                            actor_stimulus_vehicle_eviction(actor_index, unit->unit.player_index);
                    }
                }
            }
        }
    }
    return result;
}

// @address 0xf98e8 ?character_definition_vitality_properties_get@@YAPAUcharacter_vitality_properties@@J@Z

static __forceinline void u_ai_actor_handle_stun(long actor_index, float stun, const real_vector3d *direction)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    character_vitality_properties *vitality = character_definition_vitality_properties_get(actor->character_index);
    if (vitality != 0 && stun > vitality->ai_stun_threshold) {
        actor->stunned = true;
        actor->stun_level = stun;
        actor->stunned_vector = *direction;
        if (normalize3d(&actor->stunned_vector) == 0.0f)
            actor->stunned_vector = k_real_math_identity_matrix_storage.forward;
    }
}
// @address 0x513e20 ?ai_handle_stun@@YAXJMPBTreal_vector3d@@@Z
void ai_handle_stun(long unit_index, float stun, const real_vector3d *damage_velocity)
{
    if (ai_globals->ai_initialized_for_map) {
        biped_datum *unit = ai_unit_get_and_verify_type(unit_index, _object_mask_unit);
        if (unit->unit.actor_index != -1)
            u_ai_actor_handle_stun(unit->unit.actor_index, stun, damage_velocity);
    }
}
// @address 0x10cdf8 ?internal_object_get_markers_by_string_id@@YAFJJPAUobject_marker@@F_N@Z
// @address 0xbdd28 ?unit_get_body_position@@YA_NJPATreal_point3d@@@Z
// @address 0xafa98 ?object_get_center_of_mass@@YAPATreal_point3d@@JPAT1@@Z
// @address 0xc7e58 ?ai_get_center_of_mass@@YAXJPATreal_point3d@@@Z
void ai_get_center_of_mass(long object_index, real_point3d *center_of_mass)
{
    object_datum *object = datum_get<s_object_header>(object_header_data, object_index)->datum;
    long bits = 1 << object->identifier_type;
    if ((bits & _object_mask_unit) != 0) {
        unit_get_body_position(object_index, center_of_mass);
        return;
    }
    else if ((bits & _object_mask_creature) != 0) {
        object_marker marker;
        internal_object_get_markers_by_string_id(object_index, _string_id_global__body, &marker, 1, false);
        *center_of_mass = marker.matrix.position;
        return;
    }
    if (object->parent_object_index == -1 && object->havok_component_index != -1) {
        object_get_center_of_mass(object_index, center_of_mass);
        return;
    }
    *center_of_mass = object->bounding_sphere_center;
}

static __forceinline void u_ai7_actor_iterator_new(actor_iterator *iterator, bool active_only)
{
    if (ai_globals->ai_initialized_for_map) {
        iterator->m_iterator.absolute_index = -1;
        iterator->m_iterator.index = -1;
        iterator->active_only = active_only;
        iterator->m_iterator.data = actor_data;
    }
}
static __forceinline void u_ai7_squad_iterator_new(clump_actor_cursor *iterator)
{
    if (ai_globals->ai_initialized_for_map) {
        iterator->iterator.absolute_index = -1;
        iterator->iterator.index = -1;
        iterator->iterator.data = squad_data;
    }
}
static __forceinline void *u_ai7_location_invalidate(void *location)
{
    *(long *)location = -1;
    return location;
}
static __forceinline void u_ai7_squad_actor_iterator_new(squad_actor_iterator *iterator, long squad_index, bool active_only)
{
    if (ai_globals->ai_initialized_for_map) {
        iterator->squad_index = squad_index;
        iterator->index = -1;
        iterator->active_only = active_only;
        if (squad_index == -1)
            iterator->next_index = ai_globals->first_squadless_actor_index;
        else
            iterator->next_index = ((squad_datum *)squad_data->data)[(unsigned short)squad_index].first_actor_index;
    }
}

// @address 0x511878 ?ai_dispose_from_old_structure_bsp@@YAXK@Z
void ai_dispose_from_old_structure_bsp(unsigned long deactivating_structure_bsp_mask)
{
    if (ai_globals->ai_initialized_for_map) {
        flocks_dispose_from_bsp_mask(deactivating_structure_bsp_mask);
        union dispose_iterators iterators;
        u_ai7_actor_iterator_new(&iterators.actors, false);
        actor_datum *actor = actor_iterator_next(&iterators.actors);
        while (actor != 0) {
            if (actor->position.body_location.cluster_reference.bsp_index != -1
                && (((1 << actor->position.body_location.cluster_reference.bsp_index) & deactivating_structure_bsp_mask)) != 0) {
                actor_set_active(iterators.actors.index, false);
                u_ai7_location_invalidate(&actor->position.body_location);
            }
            actor = actor_iterator_next(&iterators.actors);
        }
        u_ai7_squad_iterator_new(&iterators.squads);
        squad_datum *squad = squad_iterator_next(&iterators.squads);
        if (squad != 0) {
            do {
                if ((squad->flags & FLAG(_squad_runtime_active_bit)) != 0) {
                    squad_actor_iterator squad_actors;
                    long squad_index = iterators.squads.index;
                    u_ai7_squad_actor_iterator_new(&squad_actors, squad_index, true);
                    if (::squad_actor_iterator_next(&squad_actors) == 0)
                        squad_deactivate(squad_index);
                }
                squad = squad_iterator_next(&iterators.squads);
            } while (squad != 0);
        }
    }
}
// @address 0x511618 ?ai_dispose_from_old_map@@YAXXZ
void ai_dispose_from_old_map()
{
    if (ai_globals->ai_initialized_for_map) {
        squad_data->valid = false;
        g_ai_squad_group_data->valid = false;
        clump_data->valid = false;
        joint_state_data()->valid = false;
        command_script_data->valid = false;
        dynamic_firing_set_data->valid = false;
        prop_data->valid = false;
        prop_ref_data->valid = false;
        tracking_data->valid = false;
        actor_data->valid = false;
        swarms_dispose_from_old_map();
        vocalization_record_data->valid = false;
        flocks_dispose_from_old_map();
        ai_globals->ai_initialized_for_map = false;
    }
}

/* ---------------------------------------------------------------- team status (0x4f9908) */

// @address 0xac870 ?game_team_is_ally@@YA_NW4e_game_team@@0@Z
// @address 0xc39f8 ?actor_compute_prop_salience@@YAXJJW4e_prop_stimulus@@@Z

static __forceinline void u_ai10_actor_iterator_new(actor_iterator *iterator, bool active_only)
{
    if (ai_globals->ai_initialized_for_map) {
        iterator->m_iterator.absolute_index = -1;
        iterator->m_iterator.index = -1;
        iterator->active_only = active_only;
        iterator->m_iterator.data = actor_data;
    }
}
static __forceinline void u_ai10_actor_prop_ref_iterator_new(actor_prop_ref_iterator *iterator, long actor_index)
{
    iterator->index = -1;
    iterator->next_index = datum_get<actor_datum>(actor_data, actor_index)->first_prop_ref_index;
}
static __forceinline prop_ref_datum *u_ai10_actor_prop_ref_iterator_next(actor_prop_ref_iterator *iterator)
{
    prop_ref_datum *result = 0;
    if (iterator->next_index != -1) {
        iterator->index = iterator->next_index;
        result = datum_get<prop_ref_datum>(prop_ref_data, iterator->next_index);
        iterator->next_index = result->actor_next_prop_ref_index;
    }
    return result;
}

// @address 0x513748 ?ai_update_team_status@@YAXXZ
void ai_update_team_status()
{
    actor_iterator iterator;
    actor_datum *actor;
    u_ai10_actor_iterator_new(&iterator, true);
    while ((actor = actor_iterator_next(&iterator)) != 0) {
        actor_prop_ref_iterator prop_iterator;
        prop_ref_datum *prop_ref;
        u_ai10_actor_prop_ref_iterator_new(&prop_iterator, iterator.index);
        while ((prop_ref = u_ai10_actor_prop_ref_iterator_next(&prop_iterator)) != 0) {
            biped_datum *object = (biped_datum *)ai_unit_get_and_verify_type(prop_ref->object_index, -1);
            if ((1 << object->object.object_type) & _object_mask_unit) {
                biped_datum *unit = object;
                prop_datum *prop = datum_get<prop_datum>(prop_data, prop_ref->prop_index);
                prop->team_index = (short)unit->unit.team_index;
                prop->enemy = game_team_is_enemy((e_game_team)actor->team_index, (e_game_team)prop->team_index);
                prop->ally = game_team_is_ally((e_game_team)actor->team_index, (e_game_team)prop->team_index);
                actor_compute_prop_salience(iterator.index, prop_iterator.index, _prop_stimulus_none);
            }
        }
    }
}

/* clumps (clump.obj): clump_data tls +0xa0, 0x108 each */
static __forceinline void u_ai11_clump_iterator_new(clump_actor_cursor *iterator)
{
    if (ai_globals->ai_initialized_for_map)
        { iterator->iterator.absolute_index = -1; iterator->iterator.index = -1; iterator->iterator.data = clump_data; }
}
static __forceinline clump_datum *u_ai11_clump_iterator_next(clump_actor_cursor *iterator)
{
    clump_datum *result = 0;
    if (ai_globals->ai_initialized_for_map) {
        iterator->datum = (clump_datum *)data_iterator_next(&iterator->iterator);
        if (iterator->datum)
            result = (clump_datum *)iterator->datum;
        iterator->index = iterator->iterator.index;
    }
    return result;
}
static __forceinline void u_ai11_clump_actor_iterator_new(clump_actor_iterator *iterator, long clump_index)
{
    iterator->next_index = datum_get<clump_datum>(clump_data, clump_index)->first_actor_index;
}
static __forceinline actor_datum *u_ai11_clump_actor_iterator_next(clump_actor_iterator *iterator)
{
    actor_datum *actor = 0;
    if (iterator->next_index != -1) {
        actor = datum_get<actor_datum>(actor_data, iterator->next_index);
        iterator->index = iterator->next_index;
        iterator->next_index = actor->clump_next_actor_index;
    }
    return actor;
}


// @address 0x5124e8 ?ai_find_line_of_fire_friend_pills@@YAFJFPAUline_of_fire_pill@@@Z
short ai_find_line_of_fire_friend_pills(long actor_index, short max_pill_count, line_of_fire_pill *pills)
{
    short count = 0;
    actor_datum *actor = u_ai_actor_get(actor_index);
    if (actor->clump_index != -1) {
        clump_actor_iterator actor_iterator;
        actor_datum *member;
        u_ai11_clump_actor_iterator_new(&actor_iterator, actor->clump_index);
        while ((member = (actor_datum *)u_ai11_clump_actor_iterator_next(&actor_iterator)) != 0) {
            if (actor_iterator.index == actor_index)
                continue;
            if (count >= 32)
                continue;
            long unit_index = member->unit_index;
            if (unit_index == -1)
                continue;
            if (member->root_vehicle_index != -1)
                continue;
            s_object_header *header = datum_get<s_object_header>(object_header_data, unit_index);
            if (header->object_type != _object_type_biped)
                continue;
            ai_generate_line_of_fire_pill(unit_index, -1, &pills[count]);
            count++;
        }
    }
    {
        actor_prop_ref_iterator prop_iterator;
        prop_ref_datum *prop_ref;
        u_ai10_actor_prop_ref_iterator_new(&prop_iterator, actor_index);
        while ((prop_ref = u_ai10_actor_prop_ref_iterator_next(&prop_iterator)) != 0) {
            prop_state *state;
            if (prop_ref->tracking_index != -1)
                state = &datum_get<tracking_datum>(tracking_data, prop_ref->tracking_index)->state;
            else
                state = &datum_get<prop_datum>(prop_data, prop_ref->prop_index)->state;
            prop_datum *prop = datum_get<prop_datum>(prop_data, prop_ref->prop_index);
            if (prop->enemy)
                continue;
            if (state->dead)
                continue;
            if (prop_ref->status != _prop_status_acknowledged)
                continue;
            if (state->vehicle_index != -1)
                continue;
            long target_object = prop_ref->object_index;
            s_object_header *target_header = datum_get<s_object_header>(object_header_data, target_object);
            biped_datum *target = (biped_datum *)target_header->datum;
            if (((1 << target->object.object_type) & _object_mask_biped) == 0)
                continue;
            if (count >= 32)
                continue;
            ai_generate_line_of_fire_pill(target_object, prop_iterator.index, &pills[count]);
            count++;
        }
    }
    if (game_globals->options.game_mode == _game_mode_campaign) {
        long team = actor->team_index;
        bool check_friendly = true;
        if (team == _campaign_team_player)
            check_friendly = false;
        else if (team != -1 && team <= 15u) {
            long bit = (team << 4) + 1;
            check_friendly = (g_game_allegiance_globals->friendly_bitvector[bit >> 5] & (1 << (bit & 31))) == 0;
        }
        if (check_friendly)
            return count;
    }
    {
        c_data_iterator<player_datum> player_iterator;
        player_datum *player;
        player_iterator.begin(player_data);
        while (player_iterator.next()) {
            player = player_iterator.get_datum();
            if (game_team_is_enemy((e_game_team)actor->team_index, (e_game_team)player->configuration.host.team_index))
                continue;
            if (player->unit_index == -1)
                continue;
            s_object_header *unit_header = datum_get<s_object_header>(object_header_data, player->unit_index);
            if (unit_header->object_type != _object_type_biped)
                continue;
            biped_datum *unit = (biped_datum *)unit_header->datum;
            if (unit->object.parent_object_index != -1
                && ai_get_root_vehicle(unit->object.parent_object_index) == actor->root_vehicle_index)
                continue;
            long prop = prop_ref_get_by_object_index(actor_index, player->unit_index, false, _clump_importance_ignore);
            ai_generate_line_of_fire_pill(player->unit_index, prop, &pills[count]);
            count++;
        }
    }
    return count;
}
/* props: tls +0x90, 196 each */

static __forceinline void u_ai11_clump_prop_iterator_new(actor_prop_ref_iterator *iterator, long clump_index)
{
    iterator->next_index = datum_get<clump_datum>(clump_data, clump_index)->first_prop_index;
}
static __forceinline prop_datum *u_ai11_clump_prop_iterator_next(actor_prop_ref_iterator *iterator)
{
    prop_datum *prop = 0;
    if (iterator->next_index != -1) {
        prop = datum_get<prop_datum>(prop_data, iterator->next_index);
        iterator->index = iterator->next_index;
        iterator->next_index = prop->next_prop_index;
    }
    return prop;
}
static __forceinline void u_ai11_clump_prop_ref_iterator_new(actor_prop_ref_iterator *iterator, long prop_index)
{
    iterator->next_index = datum_get<prop_datum>(prop_data, prop_index)->first_prop_ref_index;
}
static __forceinline prop_ref_datum *u_ai11_clump_prop_ref_iterator_next(actor_prop_ref_iterator *iterator)
{
    prop_ref_datum *ref = 0;
    if (iterator->next_index != -1) {
        ref = datum_get<prop_ref_datum>(prop_ref_data, iterator->next_index);
        iterator->index = iterator->next_index;
        iterator->next_index = ref->clump_next_prop_ref_index;
    }
    return ref;
}



// @address 0x513508 ?ai_handle_allegiance_status_changed@@YAXW4e_game_team@@0_N11@Z
void ai_handle_allegiance_status_changed(e_game_team team1_index, e_game_team team2_index, bool broken, bool permanently_broken, bool propagate_broken)
{
    if (ai_globals->ai_initialized_for_map) {
        if (propagate_broken)
            game_allegiance_propogate_broken(team1_index, team2_index, broken, permanently_broken);
        clump_actor_cursor iterator;
        clump_datum *clump;
        u_ai11_clump_iterator_new(&iterator);
        while ((clump = u_ai11_clump_iterator_next(&iterator)) != 0) {
            short other_team = -1;
            if (clump->team_index == team1_index)
                other_team = (short)team2_index;
            else if (clump->team_index == team2_index)
                other_team = (short)team1_index;
            if (other_team != -1) {
                unsigned short clump_index = (unsigned short)iterator.index;
                clump_actor_iterator actor_iterator;
                actor_datum *actor;
                u_ai11_clump_actor_iterator_new(&actor_iterator, clump_index);
                while ((actor = u_ai11_clump_actor_iterator_next(&actor_iterator)) != 0) {
                    if (actor->attached_vehicle_index != -1)
                        ai_vehicle_handle_allegiance_change(actor_iterator.index);
                }
                actor_prop_ref_iterator prop_iterator;
                prop_datum *prop;
                u_ai11_clump_prop_iterator_new(&prop_iterator, clump_index);
                while ((prop = u_ai11_clump_prop_iterator_next(&prop_iterator)) != 0) {
                    if (prop->team_index == other_team) {
                        if (!permanently_broken)
                            prop->ally = true;
                        prop->enemy = broken;
                        prop->flags |= FLAG(_prop_flag_ally_status_changed);
                        if (!broken && !permanently_broken) {
                            c_dialogue_event event(_dialogue_forgive, prop->object_index, -1, -1, -1, 0);
                            ai_dialogue_event(&event);
                        }
                        if (prop->enemy) {
                            actor_prop_ref_iterator ref_iterator;
                            prop_ref_datum *ref;
                            u_ai11_clump_prop_ref_iterator_new(&ref_iterator, prop_iterator.index);
                            while ((ref = u_ai11_clump_prop_ref_iterator_next(&ref_iterator)) != 0)
                                actor_compute_prop_salience(ref->actor_index, ref_iterator.index, _prop_stimulus_none);
                        }
                    }
                }
            }
        }
    }
}

// @address 0x7e41d4 g_ai_dialogue_records_allocator
// @address 0x7e41c8 g_team_dialogue_state_layout
// @address 0x7e41f8 g_spawner_globals_allocator
// @address 0x7e41e0 g_swarm_data_allocator
// @address 0x7e41ec g_swarm_spawner_allocator
// @address 0x7e5ea0 g_ai_clumps_allocator
// @address 0x7e5eac g_ai_joint_state_allocator
// @address 0x7e5ec8 g_ai_flocks_allocator
// @address 0x8b9e80 g_behavior_posture_variant_counts
// @address 0x23290 k_posture_variant_indices



// @address 0x5116e0 ?ai_initialize_for_new_structure_bsp@@YAXK@Z
void ai_initialize_for_new_structure_bsp(unsigned long activating_structure_bsp_mask)
{
    if (ai_globals->ai_initialized_for_map) {
        actor_iterator iterator;
        u_ai7_actor_iterator_new(&iterator, false);
        actor_datum *actor = actor_iterator_next(&iterator);
        while (actor != 0) {
            if (!actor->active && (unsigned char)actor->position.body_location.cluster_reference.bsp_index == 255) {
                long actor_index = iterator.index;
                if (actor_switch_bsp(actor_index) && actor->squad_index != -1 && (datum_get<squad_datum>(squad_data,
                    actor->squad_index)->flags & FLAG(_squad_runtime_active_bit)) != 0)
                    actor_set_active(actor_index, true);
            }
            actor = actor_iterator_next(&iterator);
        }
        ai_refresh_reference_frames();
        struct scenario *scenario = global_scenario;
        for (short index = 0; index < scenario->structure_bsp_references.count; ++index) {
        }
        for (short index = 0; index < scenario->ai_flock_instances.count; ++index) {
            const s_flock_instance *flock = &((s_flock_instance *)scenario->ai_flock_instances.address)[index];
            short bsp_index = flock->bsp_index;
            if (bsp_index >= 0 && bsp_index < scenario->structure_bsp_references.count && ((1 << bsp_index) & activating_structure_bsp_mask) != 0 &&
                (flock->flags & FLAG(_flock_initially_not_created_bit)) == 0)
                flock_place(index);
        }
    }
}

void __tls_set_g_spawner_globals_allocator(void *new_address);

// @address 0x511018 ?ai_initialize@@YAXXZ
void ai_initialize()
{
    ai_globals = (ai_globals_type *)g_ai_globals_layout_allocation.reserve_memory("ai globals", 0, 0x680, 0);
    memset(ai_globals, 0, sizeof(*ai_globals));
    tls_ai_players_set((ai_player_state *)g_ai_players_allocator.reserve_memory("ai player state globals", 0, 0xb0, 0));
    ai_players_reset();
    actors_initialize();
    g_swarm_data = data_new("swarm", 0x20, 0x34, 0, (c_allocation_base *)&g_swarm_data_allocator);
    g_swarm_spawners =
        (s_swarm_spawner *)((t_restricted_allocation_manager<k_game_state_update_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
            &__tls_set_g_swarm_spawners_allocator> *)&g_swarm_spawner_allocator)
            ->reserve_memory("swarm_spawner", 0, 600, 0);
    g_spawner_globals = (s_spawner_globals *)((t_restricted_allocation_manager<k_game_state_update_region, static_cast<void (*)(void *)>(0),
        static_cast<void (*)(void *)>(0), &__tls_set_g_spawner_globals_allocator> *)&g_spawner_globals_allocator)
        ->reserve_memory("spawner_globals", 0, sizeof(s_spawner_globals), 0);
    prop_data = data_new("prop", 0x100, 0xc4, 0, (c_allocation_base *)&g_ai_props_allocator);
    prop_ref_data = data_new("prop_ref", 0x400, 0x3c, 0, (c_allocation_base *)&g_ai_prop_ref_allocator);
    tracking_data = data_new("tracking", 100, 0x100, 0, (c_allocation_base *)&g_ai_prop_view_allocator);
    for (long index = 0; index < 7; ++index)
        style_all.bits[index] = -1;
    squad_data = data_new("squad", 0x14f, 0xb0, 0, (c_allocation_base *)&g_ai_squads_allocator);
    g_ai_squad_group_data = data_new("squad group", 0x82, 0x24, 0, (c_allocation_base *)&g_ai_squad_group_allocator);
    g_objectives_data = data_new("objectives", 100, 10, 0, (c_allocation_base *)&g_ai_objectives_allocator);
    g_tasks_records = (s_task_record *)g_ai_tasks_layout_allocation.reserve_memory("task records", 0, 0x445c0, 0);
    clump_data = data_new("clump", 0x14, 0x108, 0, (c_allocation_base *)&g_ai_clumps_allocator);
    joint_state_data() = data_new("joint state", 0x14, 0xcc, 0, (c_allocation_base *)&g_ai_joint_state_allocator);
    dynamic_firing_set_data = data_new("dynamic firing points", 0xf, 0x584, 0,
        (c_allocation_base *)&g_ai_dynamic_firing_set_allocator);
    command_script_data = data_new("command scripts", 0x28, 0x188, 0, (c_allocation_base *)&g_ai_command_script_allocator);
    for (short outer = 0; outer < 35; outer = (short)(outer + 1)) {
        long *row = k_posture_variant_indices[outer];
        short *count = &g_behavior_posture_variant_counts[outer];
        *count = 0;
        short inner = 0;
        do {
            if (row[inner] == 0)
                break;
            inner = (short)(inner + 1);
            *count = (short)(*count + 1);
        } while (inner < 10);
    }
    g_team_dialogue_state = (team_dialogue_state *)((t_restricted_allocation_manager<k_game_state_update_region, static_cast<void (*)(void *)>(0),
        static_cast<void (*)(void *)>(0), &__tls_set_g_team_dialogue_state_allocator> *)&g_team_dialogue_state_layout)
        ->reserve_memory("vocalization timers", 0, 0xfb8, 0);
    vocalization_record_data = data_new("vocalization records", 0xf, 0x5c, 0, (c_allocation_base *)&g_ai_dialogue_records_allocator);
    actor_move_initialize();
    behaviors_initialize();
    g_flocks_data = data_new("flocks", 10, 76, 0, (c_allocation_base *)&g_ai_flocks_allocator);
}

// @address 0x511448 ?ai_initialize_for_new_map@@YAXXZ
void ai_initialize_for_new_map()
{
    ai_globals_type *r31_globals;
    char *r9_base;
    short spawner_index;
    short dialogue_team_index;
    short reset_team_index;
    ai_globals_initialize_for_new_map();
    data_make_valid(actor_data);
    memset(g_ai_reference_frame_data, 0, 150 * sizeof(*g_ai_reference_frame_data));
    hash_table_reset(g_actor_firing_position_hash);
    data_make_valid(g_swarm_data);
    spawner_index = 0;
    r9_base = (char *)g_swarm_spawners;
    do {
        s_swarm_spawner *entry = &((s_swarm_spawner *)r9_base)[spawner_index];
        spawner_index = (short)(spawner_index + 1);
        entry->lifetime_ticks = 0;
        entry->object_index = -1;
    } while (spawner_index < 5);
    g_spawner_globals->creatures_count = 0;
    data_make_valid(prop_data);
    data_make_valid(prop_ref_data);
    data_make_valid(tracking_data);
    squads_initialize_for_new_map();
    objectives_initialize_for_new_map();
    data_make_valid(clump_data);
    data_make_valid(joint_state_data());
    data_make_valid(dynamic_firing_set_data);
    data_make_valid(command_script_data);
    // match: 0x511448: storing through global_script_context by name instead of this pointer changes
    // hs_runtime_update, task_exhaust and task_update (36/106/261 bytes)
    ai_script_context *script_context = &global_script_context;
    script_context->current_actor_index = 0;
    script_context->current_squad_index = 0;
    dialogue_team_index = 0;
    r9_base = (char *)g_team_dialogue_state;
    do {
        memset(&g_team_dialogue_state[dialogue_team_index], 0, sizeof(*g_team_dialogue_state));
        dialogue_team_index = (short)(dialogue_team_index + 1);
    } while (dialogue_team_index < 2);
    data_make_valid(vocalization_record_data);
    reset_team_index = 0;
    r9_base = (char *)g_team_dialogue_state;
    do {
        team_dialogue_state *record = &((team_dialogue_state *)r9_base)[reset_team_index];
        reset_team_index = (short)(reset_team_index + 1);
        record->first_record_index = -1;
        record->queued_records = 0;
        record->obsess_unit_index = -1;
    } while (reset_team_index < 2);
    data_make_valid(g_flocks_data);
    r31_globals = ai_globals;
    r31_globals->spatial_effects_last_index = 0;
    r31_globals->spatial_effects_first_index = 0;
    memset(r31_globals->spatial_effects, 0, sizeof(r31_globals->spatial_effects));
    r31_globals->ai_initialized_for_map = 1;
}

/* ---------------------------------------------------------------- squad task scan (0x4f9a68) */

static __forceinline equipment_definition *ai_9a68_unit_definition_get(long object_index)
{
    object_datum *equipment = (object_datum *)object_get_and_verify_type(object_index, _object_mask_equipment);
    return (equipment_definition *)tag_get(0, equipment->definition_index);
}
// @address 0x5138a8 ai_handle_noisemaker
extern "C" void ai_handle_noisemaker(long equipment_index)
{
    squad_datum *squad = 0;
    if (ai_globals->ai_initialized_for_map) {
        object_datum *equipment = (object_datum *)object_get_and_verify_type(equipment_index, _object_mask_equipment);
        s_damage_owner owner = equipment->damage_owner;
        signed char team = owner.damage_owner_team_index;
        equipment_definition *definition = ai_9a68_unit_definition_get(equipment_index);
        const s_equipment_type_motion_tracker_noise *orbit =
            (const s_equipment_type_motion_tracker_noise *)definition->equipment_types[_equipment_type_motion_tracker_noise].address;
        struct { real_point3d point; float w; } center;
        object_get_center_of_mass(equipment_index, &center.point);
        actor_iterator iterator;
        u_ai10_actor_iterator_new(&iterator, false);
        actor_datum *actor = actor_iterator_next(&iterator);
        if (actor != 0) {
            float center_z = center.point.z;
            float center_y = center.point.y;
            float center_x = center.point.x;
            do {
                if (actor->squad_index != -1) {
                    squad = datum_get<squad_datum>(squad_data, actor->squad_index);
                    if (::squad_valid_task((squad_datum *)squad)) {
                        bool invalid = false;
                        if (::squad_valid_task((squad_datum *)squad)) {
                            unsigned short objective_index = (unsigned short)squad->objective_index;
                            char *objective_ptr = (char *)g_objectives_data->data + objective_index * 10;
                            unsigned short first_task = ((s_objective_datum *)objective_ptr)->first_task_record_index;
                            short task_index = (short)(first_task + (unsigned short)squad->task_index);
                            s_task_record *task = (s_task_record *)((char *)g_tasks_records + task_index * 56);
                            invalid = (_rotl(task->flags.get_unsafe(), 32 - _task_record_broken_bit) & 1) != 0;
                        }
                        if (!invalid && game_team_is_enemy((e_game_team)actor->team_index, (e_game_team)team)) {
                            float dx = actor->position.body_position.x - center_x;
                            float dz = actor->position.body_position.z - center_z;
                            float dy = actor->position.body_position.y - center_y;
                            if (dy * dy + (dz * dz + dx * dx) < orbit->noise_radius) {
                                squad_datum *task_squad = datum_get<squad_datum>(squad_data, actor->squad_index);
                                objective_task_break(task_squad->objective_index, task_squad->task_index);
                            }
                        }
                    }
                }
                actor = actor_iterator_next(&iterator);
            } while (actor != 0);
        }
    }
}


static __forceinline effect_datum *ai_effect_get(long index)
{
    return datum_get<effect_datum>(effect_data, index);
}
static __forceinline event_datum *ai_effect_event_get(long index)
{
    return datum_get<event_datum>(g_event_data, index);
}
static __forceinline void ai_effect_message_initialize(s_effect_message *message, long effect_index, long event_index,
    unsigned char limit_type)
{
    const effect_datum *effect = ai_effect_get(effect_index);
    const event_datum *event = ai_effect_event_get(event_index);
    message->m_effect_datum_index = effect_index;
    message->m_effect_definition_index = effect->definition_index;
    message->m_event_datum_index = event_index;
    message->m_event_block_index = event->block_index;
    message->m_priority = limit_type;
    message->m_event_counter = event->counter;
    message->m_flags = 0;
}
// @address 0x2479b0 event_request_contrail_system_location
extern "C" void event_request_contrail_system_location(long effect_index, long event_index, const effect_part_definition *part,
    const real_matrix4x3 *matrix)
{
    const effect_datum *effect = ai_effect_get(effect_index);
    const event_datum *event = ai_effect_event_get(event_index);
    if (!event->flags.test(_event_running_already)) {
        real_vector3d velocity;
        real_vector3d direction;
        effect_random_translational_velocity("event-request-contrail-system", false, effect, &matrix->forward, &direction, &velocity,
            part->velocity_lower_bound, part->velocity_upper_bound, part->velocity_cone_angle, part->a_scales, part->b_scales);
        s_effect_message message;
        ai_effect_message_initialize(&message, effect_index, event_index, part->priority);
        message.m_type = s_effect_message::k_add_contrail_system_location;
        memcpy(&message.m_add_contrail_system_location.m_matrix, matrix, sizeof(real_matrix4x3));
        message.m_add_contrail_system_location.m_velocity = velocity;
        message.m_add_contrail_system_location.m_random_seed = (unsigned long)(effect_real_random_range("event-request-contrail-system", false,
            effect, 0.0f, 1.0f) * 4294967296.0f);
        message.m_flags = 0;
        effect_queue_message(&message);
    }
}


static __forceinline bool ai_damage_mission_critical(long unit_index)
{
    bool result = false;
    for (short index = 0; index < 8; ++index) {
        if (ai_globals->mission_critical_units[index].object_index == unit_index) {
            result = true;
            break;
        }
    }
    return result;
}
// @address 0x104e40 ?ai_adjust_damage@@YA_NJJPAUs_damage_data@@PAM@Z
bool ai_adjust_damage(long owner_object_index, long damaged_object_index, s_damage_data *damage_data, float *damage)
{
    actor_datum *actor = 0;
    bool adjusted = false;
    bool has_player_passenger = false;
    bool player_damage = false;
    if (owner_object_index != -1) {
        const s_model_damage_info *model = object_get_damage_info(damaged_object_index);
        biped_datum *damaging_unit = (biped_datum *)object_try_and_get_and_verify_type(owner_object_index, _object_mask_unit);
        if (damaging_unit) {
            if (damaging_unit->unit.actor_index != -1) {
                actor = datum_get<actor_datum>(actor_data, damaging_unit->unit.actor_index);
                if (actor->root_vehicle_index != -1) {
                    c_multi_unit_passenger_iterator iterator;
                    iterator.begin(actor->root_vehicle_index);
                    while (iterator.next()) {
                        biped_datum *passenger = ai_unit_get_and_verify_type(iterator.m_passenger_unit_index, _object_mask_unit);
                        if (passenger->unit.player_index != -1) {
                            has_player_passenger = true;
                            break;
                        }
                    }
                }
            } else if (damaging_unit->unit.player_index != -1) {
                player_damage = true;
            }
        }
        if (model && (model->flags & FLAG(_damage_info_no_ai_damage_bit)) && !has_player_passenger && !player_damage) {
            *damage = k_real_zero_storage;
            adjusted = true;
        } else if (actor && (damage_data->flags & FLAG(_damage_from_weapon_bit))) {
            do {
                s_object_header *header = datum_get<s_object_header>(object_header_data, damaged_object_index);
                if (((1 << header->object_type) & _object_mask_unit) != 0) {
                    biped_datum *damaged_unit = (biped_datum *)header->datum;
                    if (game_globals->options.game_mode == _game_mode_campaign && damaged_unit->unit.player_index != -1 &&
                        ai_damage_mission_critical(actor->unit_index) &&
                        ::game_team_is_traitor((e_game_team)actor->team_index, _campaign_team_player)) {
                        damage_data->flags |= FLAG(_damage_kill_instantly_bit);
                        adjusted = true;
                        break;
                    }
                    if (damaged_unit->unit.actor_index != -1 && global_game_globals) {
                        const s_game_globals *globals = global_game_globals;
                        if (globals->ai_globals.count() > 0) {
                            const s_ai_globals_definition *settings = (const s_ai_globals_definition *)globals->ai_globals.address;
                            if (ai_globals) {
                                float scale;
                                if (actor->root_vehicle_index == -1)
                                    scale = settings->global_infantry_ai_on_ai_damage_scale;
                                else if (has_player_passenger)
                                    scale = settings->global_player_vehicle_ai_on_ai_damage_scale;
                                else
                                    scale = settings->global_vehicle_ai_on_ai_damage_scale;
                                if (!(scale < k_real_zero_storage) && !(scale <= k_real_zero_storage)) {
                                    *damage *= scale;
                                    adjusted = true;
                                }
                            }
                        }
                    }
                }
                if (actor->burst_damage_modifier <= k_real_zero_storage)
                    break;
                *damage = actor->burst_damage_modifier * *damage;
                adjusted = true;
            } while (false);
        }
    }
    return adjusted;
}

static __forceinline squad_datum *ai_inactive_squad_next(clump_actor_cursor *iterator, const ai_globals_type *globals, long &squad_index)
{
    squad_datum *squad = 0;
    if (globals->ai_initialized_for_map) {
        iterator->datum = (squad_datum *)data_iterator_next(&iterator->iterator);
        if (iterator->datum)
            squad = (squad_datum *)iterator->datum;
        iterator->index = squad_index = (unsigned short)iterator->iterator.index;
    }
    return squad;
}
static __forceinline void ai_inactive_add(potentially_releasable_storage *storage, bool actor, const long &index, const long &release_index)
{
    storage->releasable[storage->releasable_count].squadless_actor = actor;
    storage->releasable[storage->releasable_count].squad_index = index;
    storage->releasable[storage->releasable_count].last_active_time = release_index;
    ++storage->releasable_count;
}
// @address 0x512148 ?ai_find_inactive_squads@@YAXJPAEJ@Z
void ai_find_inactive_squads(long garbage_collection_mode, unsigned char *working_memory, long working_memory_size)
{
    potentially_releasable_storage *storage = (potentially_releasable_storage *)working_memory;
    storage->releasable_count = 0;
    storage->next_release_index = 0;
    union {
        squad_actor_iterator actor;
        clump_actor_cursor squad;
    } iterator;
    const ai_globals_type *globals = ai_globals;
    if (globals->ai_initialized_for_map) {
        long next_index = globals->first_squadless_actor_index;
        iterator.actor.squad_index = -1;
        iterator.actor.index = -1;
        iterator.actor.next_index = next_index;
        iterator.actor.active_only = false;
    }
    actor_datum *actor = ::squad_actor_iterator_next(&iterator.actor);
    while (actor && (unsigned short)storage->releasable_count < 256) {
        if (!actor->active && actor->last_active_time != -1) {
            long actor_index = iterator.actor.index;
            ai_inactive_add(storage, true, actor_index, actor->last_active_time);
        }
        actor = ::squad_actor_iterator_next(&iterator.actor);
    }
    if (globals->ai_initialized_for_map) {
        iterator.squad.iterator.absolute_index = -1;
        iterator.squad.iterator.index = -1;
        iterator.squad.iterator.data = squad_data;
    }
    squad_datum *squad;
    long squad_index;
    while ((squad = ai_inactive_squad_next(&iterator.squad, globals, squad_index)) != 0 && (unsigned short)storage->releasable_count < 256) {
        if (!(squad->flags & FLAG(_squad_runtime_active_bit)) && squad->current_count > 0 && squad->last_active_time != -1)
            ai_inactive_add(storage, false, squad_index, squad->last_active_time);
    }
    if (storage->releasable_count > 0)
        qsort_elements(storage->releasable, storage->releasable_count, sizeof(potentially_releasable_squad),
            (bool (*)(const void *, const void *, const void *))compare_releasable_inactive_squads, 0);
}


static __forceinline actor_datum *ai_death_actor_get(long index)
{
    return datum_get<actor_datum>(actor_data, index);
}
static __forceinline s_vocalization_record *ai_death_record_get(long index)
{
    return datum_get<s_vocalization_record>(vocalization_record_data, index);
}

static __forceinline void ai_death_set_state(long actor_index)
{
    actor_datum *actor = ai_death_actor_get(actor_index);
    actor->combat_status = _actor_combat_status_active;
    actor->combat_status_timer = 0;
}
static __forceinline bool ai_death_is_mission_critical(long unit_index, actor_datum *actor, biped_datum *unit)
{
    bool result = false;
    if (ai_damage_mission_critical(unit_index)) {
        result = true;
    } else {
        clump_actor_cursor iterator;
        u_ai_clump_iterator_new(&iterator);
        clump_datum *clump;
        while ((clump = (clump_datum *)clump_iterator_next(&iterator)) != 0) {
            if (unit->unit.team_index == clump->team_index || !game_team_is_enemy(unit->unit.team_index, (e_game_team)clump->team_index)) {
                float radius = clump->membership_radius + 30.0f;
                if (u_ai_distance_squared(&clump->position, &actor->position.body_position) < radius * radius) {
                    result = true;
                    break;
                }
            }
        }
    }
    return result;
}
static __forceinline void ai_death_notify_clump(actor_datum *actor, long responsible)
{
    if (actor->clump_index != -1) {
        clump_datum *clump = datum_get<clump_datum>(clump_data, actor->clump_index);
        clump_actor_iterator iterator;
        clump_actor_iterator_new(&iterator, clump);
        actor_datum *member;
        while ((member = clump_actor_iterator_next(&iterator)) != 0) {
            if (member != actor && member->combat_status < _actor_combat_status_visible) {
                unsigned long random = random_seed_next(TLS_RANDOM_SEED);
                float random_real = (float)(random >> 16) * 1.5259022e-05f;
                float delay = random_real * 2.0f + 3.0f;
                if (member->glance_priority <= 2) {
                    short &ticks = member->glance_timer;
                    ticks = (short)(long)(delay * (float)game_time_globals->tick_rate + 0.5f);
                    member->glance_direction.direction_type = _ai_direction_object;
                    member->glance_direction.object_index = responsible;
                    member->glance_priority = _glance_priority_face;
                }
                if (member->combat_status < _actor_combat_status_active && member->first_command_script_index == -1)
                    ai_death_set_state(iterator.index);
            }
        }
    }
}
static __forceinline void ai_death_remove_dialogue(long unit_index)
{
    biped_datum *unit = ai_unit_get_and_verify_type(unit_index, -1);
    team_dialogue_state *team = team_dialogue_state_get((short)unit->unit.team_index);
    long index = team->first_record_index;
    while (index != -1) {
        s_vocalization_record *record = ai_death_record_get(index);
        long next = record->next_record_index;
        if (record->speaker_unit_index == unit_index && queue_remove_record(team, index))
            record_delete(index);
        index = next;
    }
}
static __forceinline void ai_death_obsess(long unit_index)
{
    unsigned char enabled = game_globals->game_lost;
    team_dialogue_state *teams = (team_dialogue_state *)g_team_dialogue_state;
    for (short team_index = 0; team_index < 2; ++team_index) {
        team_dialogue_state *team = &teams[team_index];
        long index = team->first_record_index;
        while (index != -1) {
            s_vocalization_record *record = ai_death_record_get(index);
            index = record->next_record_index;
            record->remove = true;
        }
        multi_deletion_remove_marked(team);
        if (enabled)
            team->obsess_unit_index = unit_index;
    }
}
// @address 0x512e08 ?ai_handle_death@@YAXJJFM@Z
void ai_handle_death(long unit_index, long damage_owner_object_index, short damage_category, float damage_fraction)
{
    biped_datum *unit = (biped_datum *)object_get(unit_index);
    long actor_index = unit->unit.actor_index;
    if (actor_index == -1 && unit->unit.player_index == -1)
        return;
    long responsible = ai_get_unit_responsible_for_damage(damage_owner_object_index, damage_category != _damage_category_vehicle);
    bool suppress_dialogue = false;
    if (actor_index != -1 && responsible != -1) {
        actor_datum *actor = ai_death_actor_get(actor_index);
        biped_datum *killer = (biped_datum *)object_get(responsible);
        if (damage_category == _damage_category_melee && game_team_is_enemy(unit->unit.team_index, killer->unit.team_index) && actor->combat_status < _actor_combat_status_certain)
            suppress_dialogue = true;
        if (killer->unit.actor_index != -1) {
            actor_datum *killer_actor = ai_death_actor_get(killer->unit.actor_index);
            if (killer_actor->clump_index != -1) {
                short type = ai_death_actor_get(unit->unit.actor_index)->type;
                clump_datum *clump = datum_get<clump_datum>(clump_data, killer_actor->clump_index);
                if (type == _actor_brute)
                    clump->fought_flags |= FLAG(_clump_fought_brutes);
                else if ((1 << type) & (FLAG(_actor_combat_form) | FLAG(_actor_infection_form) | FLAG(_actor_carrier_form) |
                        FLAG(_actor_juggernaut) | FLAG(_actor_pureform_stealth) | FLAG(_actor_pureform_tank) |
                        FLAG(_actor_pureform_ranged)))
                    clump->fought_flags |= FLAG(_clump_fought_flood);
            }
        }
        e_game_team team = unit->unit.team_index;
        if (team != killer->unit.team_index && game_team_is_ally(team, killer->unit.team_index) &&
            !((1 << actor->type) & 0x1782e00)) {
            unsigned char incident = false;
            unsigned char report = true;
            if (actor->clump_index != -1) {
                clump_datum *clump = datum_get<clump_datum>(clump_data, actor->clump_index);
                long close = clump->behavior_current_state < _group_state_attacking ? 1 : 0;
                incident = (unsigned char)close;
            }
            switch (damage_category) {
            case _damage_category_highexplosive: case _damage_category_vehicle:
                if (!incident) report = false;
                break;
            case _damage_category_grenade:
                if (!incident) report = false;
                incident = false;
                break;
            }
            if (report) {
                bool critical = ai_death_is_mission_critical(unit_index, actor, unit);
                if (critical) {
                    game_allegiance_incident(killer->unit.team_index, unit->unit.team_index, incident != 0);
                }
                if (critical)
                    ai_death_notify_clump(actor, responsible);
            }
        }
    }
    ai_death_remove_dialogue(unit_index);
    if (unit->unit.player_index != -1)
        ai_death_obsess(unit_index);
    if (!suppress_dialogue) {
        c_dialogue_event event(_dialogue_death, unit_index, responsible, -1, damage_category, 0);
        ai_dialogue_event(&event);
        if (unit->unit.actor_index != -1) {
            ai_information_data information = { 0 };
            long prop = prop_ref_get_by_object_index(unit->unit.actor_index, responsible, false, _clump_importance_ignore);
            if (prop != -1) {
                prop_ref_datum *reference = datum_get<prop_ref_datum>(prop_ref_data, prop);
                if ((long)(reference->visibility_and_line_of_sight & 15) == 4)
                    prop = -1;
                else if (damage_category >= _damage_category_grenade) {
                    if (damage_category <= _damage_category_highexplosive)
                        prop = -1;
                    else if (damage_category == _damage_category_vehicle)
                        prop = -1;
                }
            }
            information.information_type = _ai_information_death_scream;
            information.pref_index = prop;
            ai_sound_data sound;
            sound.type = _sound_type_speech;
            sound.volume = _ai_sound_volume_medium;
            sound.comm = information;
            handle_sound(unit->unit.actor_index, unit_index, _recipients_clump, true, &sound);
        }
    }
}
static __forceinline unit_datum *ai_effect_unit_get(long index)
{
    return (unit_datum *)datum_get<s_object_header>(object_header_data, index)->datum;
}

// @address 0x514078 ?ai_handle_unit_effect@@YAXJW4e_sound_type@@W4e_ai_sound_volume@@@Z
void ai_handle_unit_effect(long owner_unit_index, e_sound_type effect_type, e_ai_sound_volume volume)
{
    if (ai_globals->ai_initialized_for_map && owner_unit_index != -1 && volume > _ai_sound_volume_silent) {
        long time = game_time_globals->time;
        unit_datum *unit = ai_effect_unit_get(owner_unit_index);
        if (unit->unit.last_unit_effect_type >= 1 && time <= unit->unit.game_time_at_last_unit_effect + (long)((float)game_time_globals->tick_rate + 0.5f))
            return;
        ai_sound_data sound;
        sound.volume = (short)volume;
        sound.type = _sound_type_shooting;
        memset(&sound.comm, 0, sizeof(sound.comm));
        unit->unit.last_unit_effect_type = 1;
        unit->unit.game_time_at_last_unit_effect = time;
        if (unit->object.object_type == _object_type_vehicle) {
            long child_index = unit->object.first_child_object_index;
            while (child_index != -1) {
                unit_datum *child = ai_effect_unit_get(child_index);
                if (child->object.object_type == _object_type_biped)
                    handle_sound(child->unit.actor_index, child_index, _recipients_all, true, &sound);
                child_index = child->object.next_object_index;
            }
        } else if (unit->object.object_type == _object_type_biped) {
            handle_sound(unit->unit.actor_index, owner_unit_index, _recipients_all, true, &sound);
        }
    }
}


static __forceinline object_datum *ai_projectile_get(long projectile_index)
{
    return datum_get<s_object_header>(object_header_data, projectile_index)->datum;
}

static __forceinline projectile_definition *ai_projectile_definition_get(long projectile_index)
{
    object_datum *projectile = ai_projectile_get(projectile_index);
    return (projectile_definition *)tag_get(0, projectile->definition_index);
}

static __forceinline void ai_actor_handle_projectile_attach(long actor_index, long projectile_index)
{
    projectile_definition *definition = ai_projectile_definition_get(projectile_index);
    if (definition->danger_radius > 0.0f) {
        prop_perceive(actor_index, projectile_index, _perception_modality_bump, _prop_stimulus_bump, 1, -1, -1, -1);
        actor_dialogue_event(actor_index, _dialogue_panic_grenade_attached, projectile_index, NULL);
    }
    if (definition->targeting_flags_upper & 1)
        stimulus_register(actor_index, _stimulus_stuck_with_grenade, 30, _desire_important);
}

// @address 0x513f18 ?ai_handle_projectile_attach@@YAXJJ@Z
void ai_handle_projectile_attach(long unit_index, long projectile_index)
{
    if (ai_globals->ai_initialized_for_map) {
        projectile_definition *definition = ai_projectile_definition_get(projectile_index);
        biped_datum *unit = ai_unit_get_and_verify_type(unit_index, _object_mask_unit);
        if (unit->unit.actor_index != -1)
            ai_actor_handle_projectile_attach(unit->unit.actor_index, projectile_index);
        if (definition->danger_radius > 0.0f) {
            s_damage_owner owner = ai_projectile_get(projectile_index)->damage_owner;
            long owner_index = object_try_and_get_and_verify_type(owner.damage_owner_object_index, -1) ? owner.damage_owner_object_index : -1;
            c_dialogue_event event(_dialogue_stuck_grenade, unit_index, owner_index, -1, -1, 0);
            ai_dialogue_event(&event);
        }
    }
}

static __forceinline bool ai_scenario_squad_test_flag(const squad_definition *squad,
    long bit) { return (squad->flags & (1UL << bit)) != 0; }

static __forceinline squad_datum *u_ai7_squad_iterator_next(clump_actor_cursor *iterator)
{
    squad_datum *result = 0;
    if (ai_globals->ai_initialized_for_map) {
        squad_datum *squad = (squad_datum *)data_iterator_next(&iterator->iterator);
        iterator->datum = squad;
        if (squad)
            result = squad;
        iterator->index = (unsigned short)iterator->iterator.index;
    }
    return result;
}

// @address 0x564480 squads_create_for_new_map
extern "C" void squads_create_for_new_map()
{
    clump_actor_cursor iterator;
    u_ai7_squad_iterator_new(&iterator);
    while (u_ai7_squad_iterator_next(&iterator)) {
        long squad_index = iterator.index;
        struct scenario *scenario = global_scenario;
        if (ai_scenario_squad_test_flag(&((squad_definition *)scenario->ai_squads.address)[datum_index_to_absolute_index(squad_index)], _squad_initially_placed))
            squad_create(squad_index, -1, -1, -1, false, false, false);
    }
}
// match: ai.cpp owns C++ linkage; the shared collision constants header uses C linkage.


static __forceinline bool ai_los_bsp_active(long index)
{
 return (unsigned long)index <= 15 && (g_active_structure_bsp_mask & (1UL << index)) != 0;
}
// @address 0xbffd0 ?ai_test_line_of_sight@@YAFPBTreal_point3d@@Us_cluster_reference@@01F_NJJ22PAJPA_N@Z
short ai_test_line_of_sight(const real_point3d *start, s_cluster_reference p0_cluster_ref, const real_point3d *end,
    s_cluster_reference p1_cluster_ref, short mode, bool test_line_of_fire, long ignore_object_index, long ignore_object_index2, bool ignore_vehicles, bool allow_early_out,
    long *blocking_object_index_ref, bool *two_sided_obstruction_ref)
{
 bool passed_transparent = false;
 bool extra_clear = false;
 long object_index = -1;
 if (blocking_object_index_ref) *blocking_object_index_ref = -1;
 short result;
 bool clear;
 float fraction;
 if (p0_cluster_ref.bsp_index != -1 && p1_cluster_ref.bsp_index != -1) {
  if (!ai_los_bsp_active(p0_cluster_ref.bsp_index) || !ai_los_bsp_active(p1_cluster_ref.bsp_index) || !scenario_test_pvs(p0_cluster_ref,p1_cluster_ref)) {
   result = _ai_line_of_sight_obstructed;
   extra_clear = true;
   clear = false;
   fraction = 0.0f;
  }
 }
 if (!extra_clear) {
  collision_result collision;
  s_collision_test_flags flags = allow_early_out ? k_perception_early_out_collision_flags : k_perception_collision_flags;
  if (ignore_vehicles) flags.object_flags &= ~FLAG(_collision_test_objects_vehicles_bit);
  if (!collision_test_line(flags, start, end, ignore_object_index, ignore_object_index2, &collision)) clear = true;
  else { fraction = collision.fraction; object_index = collision.object_index; clear = false; }
  if (test_line_of_fire) passed_transparent = !clear && (collision.flags & FLAG(_collision_surface_two_sided_bit));
  else {
   flags.collision_flags |= FLAG(_collision_test_ignore_two_sided_surfaces_bit);
   if (!clear && (collision.flags & FLAG(_collision_surface_two_sided_bit))) {
    bool hit = collision_test_line(flags, start, end, ignore_object_index, ignore_object_index2, &collision);
    if (!hit) { clear=true; passed_transparent=true; }
    else { fraction=collision.fraction; object_index=collision.object_index; }
   }
  }
  if (mode) {
   real_vector3d side;
   ai_set_vector3d(&side, start->y-end->y, end->x-start->x, 0.0f);
   if (normalize3d(&side) == 0.0f) side = *global_forward3d;
   flags.collision_flags |= FLAG(_collision_test_allow_early_out_bit);
   if ((mode==_ai_line_of_sight_expand_source_on_primary_success && clear) || (mode==_ai_line_of_sight_expand_source_on_primary_failure && !clear)) {
    real_point3d left, right;
    u_ai_point_from_line(start, &side, 0.25f, &left);
    u_ai_point_from_line(start, &side, -0.25f, &right);
    if (clear) {
     extra_clear = collision_test_line(flags,&left,end,ignore_object_index,ignore_object_index2,&collision);
     if (!extra_clear) extra_clear = collision_test_line(flags,&right,end,ignore_object_index,ignore_object_index2,&collision);
     if (extra_clear) { object_index=collision.object_index; fraction=collision.fraction; }
    } else {
     extra_clear = !collision_test_line(flags,&left,end,ignore_object_index,ignore_object_index2,&collision);
     if (!extra_clear) extra_clear = !collision_test_line(flags,&right,end,ignore_object_index,ignore_object_index2,&collision);
    }
   } else if (mode==_ai_line_of_sight_expand_target && clear) {
    real_point3d left, right, down;
    u_ai_point_from_line(end, &side, 0.1f, &left);
    u_ai_point_from_line(end, &side, -0.1f, &right);
    u_ai_point_from_line(end, global_down3d, 0.1f, &down);
    extra_clear=collision_test_line(flags,&left,start,ignore_object_index,ignore_object_index2,&collision);
    if (!extra_clear) {
     extra_clear=collision_test_line(flags,&right,start,ignore_object_index,ignore_object_index2,&collision);
     if (!extra_clear) extra_clear=collision_test_line(flags,&down,start,ignore_object_index,ignore_object_index2,&collision);
    }
    if (extra_clear) { object_index=collision.object_index; fraction=collision.fraction; }
   }
  }
  if (extra_clear) result=_ai_line_of_sight_occluded;
  else if (clear) result=_ai_line_of_sight_clear;
  else {
   float length=u_ai_distance(start,end);
   if (length>=1.0f && length*fraction<1.0f) result=_ai_line_of_sight_from_cover;
   else if (length>=1.0f && !allow_early_out && (1.0f-fraction)*length<4.0f) result=_ai_line_of_sight_to_cover;
   else result=_ai_line_of_sight_obstructed;
  }
 }
 if (blocking_object_index_ref && !allow_early_out && result>=_ai_line_of_sight_occluded) {
  if (u_ai_distance(start,end)*(1.0f-fraction)<4.0f) *blocking_object_index_ref=object_index;
 }
 if (two_sided_obstruction_ref) *two_sided_obstruction_ref=passed_transparent;
 return result;
}
// @address 0x512878 ai_test_line_of_fire_geometry
extern "C" bool ai_test_line_of_fire_geometry(long actor_index, long ignore_object_index, const real_point3d *origin, const real_point3d *point)
{
    bool result = false;
    real_vector3d direction;
    direction.i = point->x - origin->x;
    direction.j = point->y - origin->y;
    direction.k = point->z - origin->z;
    float distance = normalize3d(&direction);
    if (distance > 0.25f) {
        float test_distance = distance - 0.25f;
        actor_datum *actor = u_ai_actor_get(actor_index);
        long parent_index = -1;
        if (test_distance > 3.0f)
            test_distance = 3.0f;
        real_point3d test_point;
        test_point.x = test_distance * direction.i + origin->x;
        test_point.y = test_distance * direction.j + origin->y;
        test_point.z = test_distance * direction.k + origin->z;
        s_cluster_reference start_cluster = ai_scenario_find_cluster_index(origin, global_up3d);
        s_cluster_reference test_cluster = ai_scenario_find_cluster_index(&test_point, global_up3d);
        if (actor->unit_index != -1)
            parent_index = u_ai_root_object(actor->unit_index);
        result = ai_test_line_of_sight(origin, start_cluster, &test_point, test_cluster, _ai_line_of_sight_normal, true, ignore_object_index,
            parent_index, false, false, 0, 0) == _ai_line_of_sight_clear;
    }
    return result;
}


// @rdata 0x820222ec
static const float k_ai_sense_ray_weight = 1.0f;
// @rdata 0x82022728
static const float k_ai_avoidance_ray_weight = 0.7f;

// @rdata 0x8202272c..0x82022460
static const float k_ai_sense_distances[9] = { 0.0f, 0.5f, 0.5f, 0.5f, 0.5f, 1.0f, 1.0f, 1.0f, 1.0f };
static const float k_ai_sense_elevations[9] = { 0.0f, 0.3f, 0.3f, 0.3f, 0.3f, 1.0f, 1.0f, 1.0f, 1.0f };
static const float k_ai_sense_angles[10] = { 0.0f, 0.0f, 1.57079637f, 3.14159274f, 4.71238899f, 0.0f, 1.57079637f,
    3.14159274f, 4.71238899f, 0.7f };
static const float k_ai_avoidance_angles[8] = { 0.0f, 0.785398185f, 1.57079637f, 2.3561945f, 3.14159274f, 3.926991f,
    4.71238899f, 5.49778748f };
static const float k_ai_avoidance_distances[4] = { 0.7f, 1.0f, 3.402823466e+38f, 1.57079637f };
// @rdata-end

// @address 0x7e5ec4 sense_ray_divergence
float sense_ray_divergence = 0.052359879f;
// @address 0x7e6a04 avoidance_ray_angles
float avoidance_ray_angles[2] = { 0.52359879f, 0.959931076f };
// @address 0x8c3bc0 avoidance_rays
vector_avoidance_ray avoidance_rays[8][2];
// @address 0x8c3d80 avoidance_directions
real_vector3d avoidance_directions[8];
// @address 0x8c3de0 sense_rays
vector_avoidance_ray sense_rays[9];

namespace {
static __forceinline float ai_avoidance_sine(float angle)
{
    return (float)sin((double)angle);
}

static __forceinline float ai_avoidance_cosine(float angle)
{
    return (float)cos((double)angle);
}

}

// @address 0x574ae8 actor_move_initialize
extern "C" void actor_move_initialize(void)
{
    for (short i = 0; i < 9; i++)
    {
        float angle_sine = ai_avoidance_sine(k_ai_sense_angles[i]);
        float angle_cosine = ai_avoidance_cosine(k_ai_sense_angles[i]);
        float elevation_sine = ai_avoidance_sine(k_ai_sense_elevations[i] * sense_ray_divergence);
        float elevation_cosine = ai_avoidance_cosine(k_ai_sense_elevations[i] * sense_ray_divergence);
        sense_rays[i].length = k_ai_sense_ray_weight;
        sense_rays[i].offset.i = 0.0f;
        sense_rays[i].offset.j = k_ai_avoidance_ray_weight * k_ai_sense_distances[i] * angle_cosine;
        sense_rays[i].offset.k = k_ai_avoidance_ray_weight * k_ai_sense_distances[i] * angle_sine;
        sense_rays[i].divergence.i = elevation_cosine;
        sense_rays[i].divergence.j = elevation_sine * angle_cosine;
        sense_rays[i].divergence.k = elevation_sine * angle_sine;
    }

    for (short i = 0; i < 2; i++)
    {
        float elevation_sine = ai_avoidance_sine(avoidance_ray_angles[i]);
        float elevation_cosine = ai_avoidance_cosine(avoidance_ray_angles[i]);
        for (short j = 0; j < 8; j++)
        {
            float angle_sine = ai_avoidance_sine(k_ai_avoidance_angles[j]);
            float angle_cosine = ai_avoidance_cosine(k_ai_avoidance_angles[j]);
            avoidance_directions[j].i = 0.0f;
            avoidance_directions[j].j = angle_cosine;
            avoidance_directions[j].k = angle_sine;
            avoidance_rays[j][i].length = k_ai_avoidance_ray_weight;
            scale_vector3d(&avoidance_directions[j], k_ai_avoidance_distances[i], &avoidance_rays[j][i].offset);
            scale_vector3d(&avoidance_directions[j], elevation_sine, &avoidance_rays[j][i].divergence);
            avoidance_rays[j][i].divergence.i = elevation_cosine;
        }
    }
}

static __forceinline void ai_sound_discard_head(short tail,
    unsigned short *head) { long index = (short)*head; if (tail == index) *head = (index + 1) & 31; }
static __forceinline real_vector3d *ai_sound_vector_from_points(const real_point3d *a, const real_point3d *b, real_vector3d *result)
{ result->i = b->x - a->x; result->j = b->y - a->y; result->k = b->z - a->z; return result; }
static __forceinline float ai_sound_square(const real_vector3d *value)
{
    float xx = value->i * value->i;
    return xx + value->k * value->k + value->j * value->j;
}

// @address 0x10ab00 ai_handle_spatial_effect
extern "C" void ai_handle_spatial_effect(long object_index, const real_point3d *position, short sound_type, short volume)
{
    long time = game_time_globals->time;
    if (volume <= _ai_sound_volume_silent)
        return;
    ai_globals_type *ring = ai_globals;
    unsigned char notify = true;
    short reusable_index = -1;
    ai_sound_data *slot = 0;
    unsigned short raw_index = ring->spatial_effects_first_index;
    long current_index = (short)raw_index;
    float tick_rate = (float)game_time_globals->tick_rate;
    long notify_cutoff = time - (long)(tick_rate + 0.5f);
    float rounded_ticks = tick_rate;
    rounded_ticks += 0.5f;
    long average_cutoff = time - (long)rounded_ticks;
    long expire_cutoff = average_cutoff - (long)(tick_rate * 3.0f + 0.5f);
    if (current_index != (short)ring->spatial_effects_last_index)
    {
        do {
            ai_sound_data *entry = &ring->spatial_effects[current_index];
            bool matches = false;
            if (sound_type == ring->spatial_effects[current_index].type)
            {
                real_vector3d displacement;
                if (ai_sound_square(ai_sound_vector_from_points(&entry->spatial.position, position, &displacement)) < 1.0f)
                    matches = true;
            }
            if (ring->spatial_effects[current_index].spatial.last_tick <= expire_cutoff)
            {
                ring->spatial_effects[current_index].type = -1;
                if (current_index == (short)ring->spatial_effects_first_index)
                    ring->spatial_effects_first_index = (current_index + 1) & 31;
                else
                    reusable_index = (short)raw_index;
            }
            else if (matches)
            {
                slot = &ring->spatial_effects[(short)raw_index];
                short count = slot->spatial.count + 1;
                slot->spatial.count = count;
                long emit = notify;
                if (slot->spatial.last_tick >= notify_cutoff) emit = 0;
                notify = (unsigned char)emit;
                if (slot->spatial.last_tick < average_cutoff)
                    slot->spatial.position = *position;
                else
                {
                    float previous_x = slot->spatial.position.x;
                    float previous_y = slot->spatial.position.y;
                    float previous_z = slot->spatial.position.z;
                    float contribution = 1.0f / (float)count;
                    const float &previous_contribution = 1.0f - contribution;
                    slot->spatial.position.x = position->x * contribution + previous_x * previous_contribution;
                    slot->spatial.position.y = position->y * contribution + previous_y * previous_contribution;
                    slot->spatial.position.z = position->z * contribution + previous_z * previous_contribution;

                }
                break;
            }
            raw_index = (current_index + 1) & 31;
            current_index = (short)raw_index;
        } while ((short)raw_index != (short)ring->spatial_effects_last_index);
    }
    if (!slot)
    {
        short new_index;
        if (reusable_index == -1)
        {
            new_index = (short)ring->spatial_effects_last_index;
            short tail = (new_index + 1) & 31;
            ring->spatial_effects_last_index = tail;
            ai_sound_discard_head(tail, &ring->spatial_effects_first_index);
        }
        else
            new_index = reusable_index;
        slot = &ring->spatial_effects[new_index];
        slot->type = sound_type;
        slot->volume = volume;
        slot->spatial.count = notify;
        slot->spatial.position = *position;
        slot->spatial.last_tick = time;
    }
    if ((unsigned char)notify)
        handle_sound(-1, object_index, _recipients_all, true, slot);
}


static __forceinline bool u_ai_game_is_predicted()
{
    unsigned char simulation = game_globals->options.game_simulation;
    bool result = false;
    if (simulation == _game_simulation_distributed_client)
        result = true;
    return result;
}


static __forceinline void u_ai_joint_iterator_new(clump_actor_cursor *iterator)
{
    iterator->iterator.absolute_index = -1;
    iterator->iterator.index = -1;
    iterator->iterator.data = joint_state_data();
}
static __forceinline void *u_ai_joint_iterator_next(clump_actor_cursor *iterator)
{
    void *result = 0;
    iterator->datum = data_iterator_next(&iterator->iterator);
    if (iterator->datum != 0)
        result = iterator->datum;
    iterator->index = iterator->iterator.index;
    return result;
}

static __forceinline void u_ai_freeze_iterator_new(actor_iterator *iterator)
{
    if (ai_globals->ai_initialized_for_map) {
        iterator->active_only = true;
        iterator->m_iterator.absolute_index = -1;
        iterator->m_iterator.index = -1;
        iterator->m_iterator.data = actor_data;
    }
}

// @address 0xb8840 ?ai_update@@YAXXZ
void ai_update(void)
{
    u_ai_update_iterators storage;
    bool update = ai_globals->ai_initialized_for_map && !u_ai_game_is_predicted();
    if (update) {
        if (ai_globals->ai_active) {
            ai_player_state_update();
            ai_globals_update();
            squads_update();
            objectives_update();
            clumps_update();
            u_ai_joint_iterator_new(&storage.joint);
            while (u_ai_joint_iterator_next(&storage.joint) != 0)
                joint_state_update(storage.joint.index);
            swarm_spawners_update();
            actors_update();
            ai_dialogue_queue_update();
            flocks_update();
            ai_globals->ai_has_control_data = true;
        } else if (ai_globals->ai_has_control_data) {
            u_ai_freeze_iterator_new(&storage.freeze);
            if (actor_iterator_next(&storage.freeze) != 0) {
                do {
                    actor_freeze(storage.freeze.index);
                } while (actor_iterator_next(&storage.freeze) != 0);
            }
            ai_globals->ai_has_control_data = false;
        }
    } else {
        bool predicted = u_ai_game_is_predicted();
        if (predicted)
            flocks_update();
    }
}

static __forceinline real_vector3d *ai_pill_cross_product3d(const real_vector3d *a, const real_vector3d *b, real_vector3d *result)
{
    float k = a->i * b->j - a->j * b->i;
    float j = a->k * b->i - a->i * b->k;
    result->i = a->j * b->k - a->k * b->j;
    result->j = j;
    result->k = k;
    return result;
}


// @address 0xd88f8 ?vector_intersects_pill3d@@YA_NPBTreal_point3d@@PBTreal_vector3d@@01M@Z
inline bool vector_intersects_pill3d(
    const real_point3d *point0, const real_vector3d *vector0, const real_point3d *point1, const real_vector3d *height, float width)
{
    real_vector3d difference;
    real_vector3d cross;
    real_point3d closest0, closest1;
    vector_from_points3d(point0, point1, &difference);
    ai_pill_cross_product3d(vector0, height, &cross);
    float cross_squared = magnitude_squared3d(&cross);
    float t0, t1;
    if (!(fabs(cross_squared) < 0.0001f))
    {
        scale_vector3d(&cross, 1.0f / cross_squared, &cross);
        t0 = triple_product3d(&difference, height, &cross);
        t1 = triple_product3d(&difference, vector0, &cross);
        bool outside0 = t0 < 0.0f || t0 > 1.0f;
        bool outside1 = t1 < 0.0f || t1 > 1.0f;
        if (outside0 || outside1)
        {
            if (outside0)
                point_from_line3d(point0, vector0, t0 < 0.0f ? 0.0f : 1.0f, &closest0);
            if (outside1)
                point_from_line3d(point1, height, t1 < 0.0f ? 0.0f : 1.0f, &closest1);
            return (outside0 && fast_vector_intersects_sphere(point1, height, &closest0, width))
                || (outside1 && fast_vector_intersects_sphere(point0, vector0, &closest1, width));
        }
    }
    else
    {
        float dot = dot_product3d(vector0, height);
        float length_squared = magnitude_squared3d(vector0);
        if (length_squared > 0.0001f)
        {
            float inverse = 1.0f / length_squared;
            float start = dot_product3d(&difference, vector0) * inverse;
            float end = inverse * dot + start;
            t0 = (PIN(start, 0.0f, 1.0f) + PIN(end, 0.0f, 1.0f)) * 0.5f;
        }
        else
            t0 = 0.0f;
        length_squared = magnitude_squared3d(height);
        if (length_squared > 0.0001f)
        {
            float inverse = 1.0f / length_squared;
            float start = -(dot_product3d(&difference, height) * inverse);
            float end = inverse * dot + start;
            t1 = (PIN(start, 0.0f, 1.0f) + PIN(end, 0.0f, 1.0f)) * 0.5f;
        }
        else
            t1 = 0.0f;
    }
    point_from_line3d(point0, vector0, t0, &closest0);
    point_from_line3d(point1, height, t1, &closest1);
    return distance_squared3d(&closest0, &closest1) <= width * width;
}


static __forceinline bool ai_ballistic_collision_test_line(s_collision_test_flags flags, const real_point3d *point0,
    const real_point3d *point1, long first_ignore_object_index, long second_ignore_object_index, collision_result *collision)
{
    real_vector3d vector;
    vector_from_points3d(point0, point1, &vector);
    return collision_test_vector(flags, false, point0, &vector, first_ignore_object_index, second_ignore_object_index, -1, collision);
}

// @address 0x512a18 ?ai_test_ballistic_line_of_fire@@YA_NJPBTreal_point3d@@MPBTreal_vector3d@@MJ_N@Z
bool ai_test_ballistic_line_of_fire(long actor_index, const real_point3d *origin, float arc_time, const real_vector3d *arc_initial_velocity, float arc_acceleration,
    long ignore_object_index, bool ignore_vehicles)
{
    bool clear = true;
    line_of_fire_pill pills[32];
    short pill_count = ai_find_line_of_fire_friend_pills(actor_index, 32, pills);
    s_collision_test_flags flags = k_perception_early_out_collision_flags;
    if (ignore_vehicles)
        flags.object_flags &= ~FLAG(_collision_test_objects_vehicles_bit);
    arc_time *= 0.9f;
    float start_time = 0.0f;
    real_point3d current_point = *origin;
    real_point3d next_point;
    real_vector3d current_velocity = *arc_initial_velocity;
    float end_time = (arc_time < 0.2f) ? arc_time : 0.2f;
    do
    {
        point_from_line3d(&current_point, &current_velocity, end_time - start_time, &next_point);
        next_point.z += ((end_time - start_time) * (end_time - start_time)) * arc_acceleration * 0.5f;
        collision_result collision;
        clear = !ai_ballistic_collision_test_line(flags, &current_point, &next_point, ignore_object_index, -1, &collision);
        if (clear)
        {
            real_vector3d segment;
            vector_from_points3d(&current_point, &next_point, &segment);
            for (short pill_index = 0; pill_index < pill_count; pill_index++)
            {
                if (vector_intersects_pill3d(&current_point, &segment, &pills[pill_index].base, &pills[pill_index].directed_height,
                    pills[pill_index].width))
                {
                    clear = false;
                    break;
                }
            }
            if (clear)
            {
                current_velocity.k += arc_acceleration * (end_time - start_time);
                start_time = end_time;
                current_point = next_point;
                end_time += 0.2f;
                end_time = (end_time > arc_time) ? arc_time : end_time;
            }
        }
    } while (clear && start_time < arc_time);
    return clear;
}

// ---- 0x111030 ai_handle_deleted_object ----


// @address 0x120ef8 ?ai_handle_deleted_object@@YAXJ@Z
void ai_handle_deleted_object(long deleted_object_index)
{
    ai_globals_type *globals = ai_globals;
    if (!globals->ai_initialized_for_map)
        return;
    vehicle_datum *unit = (vehicle_datum *)ai_unit_get_and_verify_type(deleted_object_index, -1);
    short object_type = unit->object.object_type;
    for (short i = 0; i < 8; ++i) {
        if (ai_globals->mission_critical_units[i].object_index == deleted_object_index) {
            ai_globals->mission_critical_units[i].object_index = -1;
            ai_globals->mission_critical_units[i].character_definition_index = -1;
            ai_globals->mission_critical_units[i].teleport_range = 0.0f;
            ai_globals->mission_critical_units[i].teleport_ticks = 0;
            ai_globals->mission_critical_units[i].flags = 0;
            break;
        }
    }
    long type_mask = 1 << object_type;
    if (((type_mask & _object_mask_mover) != 0) || ((unit->object.ai_flags & FLAG(_object_ai_perceived_bit)) != 0)) {
        clump_handle_deleted_object(deleted_object_index);
        if ((type_mask & _object_mask_unit) != 0) {
            vehicle_datum *unit_object = (vehicle_datum *)ai_unit_get_and_verify_type(deleted_object_index, _object_mask_unit);
            if (unit_object->unit.simulation_actor_index != -1)
                simulation_action_actor_died(deleted_object_index);
            if (unit_object->unit.actor_index != -1)
                actor_delete(unit_object->unit.actor_index, false);
            if (unit_object->object.object_type == _object_type_vehicle) {
                long vehicle_index = unit_object->vehicle.squad_index;
                struct scenario *scenario = global_scenario;
                if (((vehicle_index & 0xffff) >= 0) && ((vehicle_index & 0xffff) < scenario->ai_squads.count))
                    squad_remove_vehicle(vehicle_index, deleted_object_index);
            }
            u_ai_data_iterator<tracking_datum> prop_iterator;
            prop_iterator.begin(tracking_data);
            while (prop_iterator.next()) {
                tracking_datum *prop = prop_iterator.get_datum();
                if (prop->state.vehicle_index == deleted_object_index) {
                    prop->state.vehicle_index = -1;
                    prop->state.dangerous_vehicle_driver = 0;
                    prop->state.vehicle_gunner = 0;
                }
            }
            ai_globals_type *deletion = ai_globals;
            if (deletion->mounted_weapon_unit_count > 0) {
                short i = 0;
                do {
                    if (deletion->mounted_weapon_unit_indices[i] == deleted_object_index) {
                        deletion->mounted_weapon_unit_count--;
                        if (deletion->mounted_weapon_unit_count > 0)
                            deletion->mounted_weapon_unit_indices[i] = deletion->mounted_weapon_unit_indices[deletion->mounted_weapon_unit_count];
                    }
                    i++;
                } while (i < deletion->mounted_weapon_unit_count);
            }
            clump_actor_cursor squad_iterator;
            ai_globals_type *loop_gate = (ai_globals_type *)deletion;
            if (ai_globals->ai_initialized_for_map) {
                squad_iterator.iterator.absolute_index = -1;
                squad_iterator.iterator.index = -1;
                squad_iterator.iterator.data = squad_data;
            }
            squad_datum *squad = 0;
            do {
                squad = 0;
                if (!loop_gate->ai_initialized_for_map)
                    break;
                squad_iterator.datum = data_iterator_next(&squad_iterator.iterator);
                if (squad_iterator.datum != 0)
                    squad = (squad_datum *)squad_iterator.datum;
                squad_iterator.index = (unsigned short)squad_iterator.iterator.index;
                if (squad == 0)
                    break;
                if (squad->follow_target_unit_index != deleted_object_index)
                    continue;
                squad->follow_target_unit_index = -1;
            } while (squad != 0);
        } else if (object_type == _object_type_creature) {
            ai_handle_creature_delete(deleted_object_index);
        }
        ai_dialogue_queue_handle_object_deleted(deleted_object_index);
    }
    if ((type_mask & (_object_mask_unit | _object_mask_scenery | _object_mask_machine | _object_mask_crate)) != 0) {
        if (object_is_mobile(deleted_object_index)) {
            ai_reference_frame *sets = (ai_reference_frame *)g_ai_reference_frame_data;
            for (short i = 0; i < 150; ++i) {
                if (sets[i].object_index == deleted_object_index) {
                    sets[i].object_index = -1;
                    sets[i].runtime_flags = 0;
                }
            }
        }
        clump_actor_cursor track_iterator;
        track_iterator.iterator.absolute_index = -1;
        track_iterator.iterator.index = -1;
        track_iterator.iterator.data = (s_data_array *)dynamic_firing_set_data;
        dynamic_firing_set_datum *track = 0;
        do {
            track = 0;
            track_iterator.datum = data_iterator_next(&track_iterator.iterator);
            if (track_iterator.datum != 0)
                track = (dynamic_firing_set_datum *)track_iterator.datum;
            track_iterator.index = track_iterator.iterator.index;
            if (track == 0)
                break;
            if (track->support_object_index != deleted_object_index)
                continue;
            track->support_object_index = -1;
        } while (true);
    }
    if (object_type != _object_type_projectile || ((unit->object.ai_flags & FLAG(_object_ai_perceived_bit)) != 0)) {
        actor_iterator actor_it;
        if (ai_globals->ai_initialized_for_map) {
            actor_it.m_iterator.absolute_index = -1;
            actor_it.m_iterator.index = -1;
            actor_it.active_only = false;
            actor_it.m_iterator.data = actor_data;
        }
        if (actor_iterator_next(&actor_it) != 0) {
            do {
                actor_handle_deleted_object(actor_it.index, deleted_object_index);
            } while (actor_iterator_next(&actor_it) != 0);
        }
        swarm_spawners_handle_deleted_object(deleted_object_index);
    }
    {
        ai_player_state *states = tls_ai_players();
        for (short i = 0; i < 4; ++i) {
            if (states[i].recent_vehicle_index == deleted_object_index) {
                states[i].recent_vehicle_index = -1;
                states[i].recent_seat_index = -1;
                states[i].recent_vehicle_ticks = 0;
            }
        }
    }
}

namespace {
static __forceinline long ai_globals_object_get_ultimate_parent(long object_index)
{
    long ultimate;
    do {
        ultimate = object_index;
        object_index = ai_unit_get_and_verify_type(object_index, -1)->object.parent_object_index;
    } while (object_index != -1);
    return ultimate;
}
static __forceinline biped_datum *ai_globals_unit_get(unsigned long unit_index)
{
    return (biped_datum *)datum_get<s_object_header>(object_header_data, unit_index)->datum;
}
static __forceinline void ai_globals_unit_get_head_position(long unit_index, real_point3d *position)
{
    object_marker marker;
    internal_object_get_markers_by_string_id(unit_index, _string_id_global__head, &marker, 1, false);
    *position = marker.matrix.position;
}
}
// @address 0x511af0 ?ai_globals_update@@YAXXZ
void ai_globals_update()
{
    object_marker marker;
    if (ai_globals->dialogue_suppression_ticks > 0)
        ai_globals->dialogue_suppression_ticks--;
    for (short index = 0; index < 8; index++) {
        long unit_index = ai_globals->mission_critical_units[index].object_index;
        if (unit_index == -1)
            continue;
        bool forced = false;
        long character_definition_index = ai_globals->mission_critical_units[index].character_definition_index;
        biped_datum *unit = ai_unit_get_and_verify_type(unit_index, _object_mask_biped);
        s_object_header *header = datum_get<s_object_header>(object_header_data, ai_globals_object_get_ultimate_parent(unit_index));
        if (!TEST_BIT(header->flags, _object_header_active_bit)) {
            bool deactivated = true;
            if (unit->unit.actor_index != -1 && u_ai_actor_get(unit->unit.actor_index)->last_active_time == -1)
                deactivated = false;
            if (deactivated) {
                forced = true;
                SET_BIT(ai_globals->mission_critical_units[index].flags, _mission_critical_resurrect_bit, true);
                SET_BIT(ai_globals->mission_critical_units[index].flags, _mission_critical_teleport_bit, true);
                ai_globals->mission_critical_units[index].teleport_ticks = -1;
                ai_globals->mission_critical_units[index].teleport_range = 0.0f;
            }
        }
        if ((bool)((unit->object.damage_flags >> _object_dead_bit) & 1)) {
            bool resurrect = false;
            character_vitality_properties *vitality = character_definition_vitality_properties_get(character_definition_index);
            if (TEST_BIT(ai_globals->mission_critical_units[index].flags, _mission_critical_resurrect_bit))
                resurrect = true;
            else if (vitality && TEST_BIT(vitality->flags, _character_vitality_auto_resurrect_bit) && actor_resurrection_biped_safe(unit_index))
                resurrect = true;
            if (resurrect) {
                short resurrect_type = _resurrect_type_back;
                if (internal_object_get_markers_by_string_id(unit_index, _string_id_global__body, &marker, 1, false) > 0) {
                    real_vector3d up = { 0.0f, 0.0f, 1.0f };
                    if (u_ai_dot(&marker.matrix.forward, &up) > 0.0f)
                        resurrect_type = _resurrect_type_front;
                }
                if (actor_resurrect(unit_index, (short)unit->unit.team_index, resurrect_type, unit->biped.death_squad_index) != -1)
                    SET_BIT(ai_globals->mission_critical_units[index].flags, _mission_critical_resurrect_bit, false);
            }
        } else {
            SET_BIT(ai_globals->mission_critical_units[index].flags, _mission_critical_resurrect_bit, false);
        }
        if (TEST_BIT(ai_globals->mission_critical_units[index].flags, _mission_critical_teleport_bit) && unit->unit.actor_index != -1) {
            bool bring_forward = true;
            if (!forced) {
                float minimum_distance = ai_globals->mission_critical_units[index].teleport_range;
                c_data_iterator<player_datum> iterator;
                iterator.begin(player_data);
                while (iterator.next()) {
                    player_datum *player = iterator.get_datum();
                    if (player->unit_index != -1) {
                        biped_datum *player_unit =
                            (biped_datum *)((s_object_header *)object_header_data->data)[DATUM_INDEX_TO_ABSOLUTE_INDEX(player->unit_index)].datum;
                        real_point3d head_position;
                        ai_globals_unit_get_head_position(player->unit_index, &head_position);
                        real_vector3d direction;
                        u_ai_vector_from_points(&head_position, &unit->object.bounding_sphere_center, &direction);
                        float distance = normalize3d(&direction);
                        if (distance < minimum_distance) {
                            SET_BIT(ai_globals->mission_critical_units[index].flags, _mission_critical_teleport_bit, false);
                            ai_globals->mission_critical_units[index].teleport_ticks = 0;
                            bring_forward = false;
                            break;
                        }
                        if (u_ai_dot(&player_unit->unit.desired_aiming_vector,
                            &direction) > (float)cos((float)atan2(unit->object.bounding_sphere_radius, distance) + 0.7853982f)) {
                            bring_forward = false;
                            break;
                        }
                    }
                }
            }
            if (bring_forward && actor_bring_forward(unit->unit.actor_index)) {
                SET_BIT(ai_globals->mission_critical_units[index].flags, _mission_critical_teleport_bit, false);
                ai_globals->mission_critical_units[index].teleport_ticks = 0;
            }
            if (ai_globals->mission_critical_units[index].teleport_ticks > 0) {
                ai_globals->mission_critical_units[index].teleport_ticks--;
                if (ai_globals->mission_critical_units[index].teleport_ticks == 0)
                    SET_BIT(ai_globals->mission_critical_units[index].flags, _mission_critical_teleport_bit, false);
            }
        }
    }
}




static inline s_collision_test_flags collisions_test_flags_new(unsigned long collision_flags, unsigned long object_flags)
{
    s_collision_test_flags result = { collision_flags, object_flags };
    return result;
}

// @address 0x71eb78 ??__Ek_ai_alternate_collision_flags@@YAXXZ
s_collision_test_flags k_perception_early_out_collision_flags = collisions_test_flags_new(
    k_perception_collision_flags.collision_flags | 0x10000,
    k_perception_collision_flags.object_flags);
#if defined(_XBOX) && !defined(__clang__)
s_ai_debug_throttled_global g_ai_debug_throttled_global = { 5, &tls_actor_globals()->fast_and_dumb_ai };
#else
s_ai_debug_throttled_global g_ai_debug_throttled_global{ &tls_actor_globals()->fast_and_dumb_ai };
#endif

t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_ai_globals_allocator> g_ai_globals_layout_allocation;
ai_player_allocation_manager g_ai_players_allocator;

