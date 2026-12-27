// ailibxbox/ai_flocks.obj: from the records 0xd30c8 0xd3218 0xd3370 0xd3430 0xd35e0 0xd36e0 0xd3998 0x55aec0 0x55afe8 0x55b108 0x55b280 0x55b5e0 0x55bae8 0x55bb98 0x55bd38 0x55be80 0x55c048 0x55c398 0x55c4c8 0x55c5b8 0x55cd08 0x55dd08 0x55de38 0x55df98 0x55e0e8 0x55e1b8 0x55e2f8 0x55e398
// @address 0x1201f34 g_flocks_data
#include "tag_files/string_ids.h"
#include "math/real_math_constants.h"
#include "units/biped_globals.h"
#include "ai/ai_tls_data.h"
// @address 0x22578 k_real_zero_storage
// @flags /TP /O2 /Oc
#include "objects/object_reference_types.h"
#include "memory/tls_globals.h"
#include "multithreading/thread_tls.h"
#include "tag_files/tag_groups.h"
#include "objects/object_header.h"
#include <stdlib.h>
#include "math/matrix_math_types.h"
#include "math/real_math_types.h"
#include "math/real_math.h"
#include "math/point_math.h"
#include "memory/data_types.h"
#include "game/game_time_types.h"
#include "objects/object_datum.h"
#include "ai/actor_globals.h"
#include <float.h>
#include <math.h>
#include "cache/restricted_memory_regions.h"
#include "game/game.h"
#include "game/player_types.h"
#include "objects/objects.h"
#include "ai/ai.h"
#include "ai/ai_flocks.h"
#include "math/real_constant_pool.h"
#include "ai/ai_globals.h"
#include "ai/props.h"
#include "ai/flock_runtime_types.h"
#include "creatures/creatures.h"
#include "creatures/creature_definitions.h"
#include "objects/widgets/widgets.h"
#include "scenario/scenario_trigger_volumes.h"
#include "memory/data.h"
#include "math/random_math_range.h"
#include "cache/restricted_memory_registration.h"
#include "physics/collision_types.h"
#include "scenario/scenario_trigger_volume.h"
#include "scenario/scenario.h"
#include "physics/collision_test_vector.h"
#include "memory/tls_data_arrays.h"
#include "scenario/scenario_tag.h"


typedef char boid_state_size[(sizeof(boid_state) == 0x44) ? 1 : -1];
typedef char boid_state_want_to_move_ticks_offset[(offsetof(boid_state, want_to_move_ticks) == 0x12) ? 1 : -1];
typedef char boid_state_target_offset[(offsetof(boid_state, target_object_index) == 0x20) ? 1 : -1];
typedef char boid_state_perlin_offset[(offsetof(boid_state, perlin) == 0x28) ? 1 : -1];
#include "creatures/creature_datum.h"
// one flock (0x4c bytes): the boid list head and the bounds of its root boids






struct boid_perch_entry_b;

#include "ai/flock_instance_types.h"






#include "objects/object_lifecycle.h"
#include <string.h>
#include "tag_files/tag_types.h"
#include "scenario/scenario_light_types.h"
#include "objects/object_placement.h"
#include "physics/collision_test_flags.h"
#include "cseries/cseries.h"

__declspec(thread) s_data_array *g_flocks_data;

namespace {
struct flock_iterator {
  flock_datum *datum;
  s_data_iterator iterator;
  long index;
};
}

struct boid_perch_entry_b {
  float x;
  float y;
  float z;
  float radius;
};

static __forceinline boid_state *flock_boid_link_block(creature_datum *creature)
{
  boid_state *result = 0;
  if (creature->creature.ai_state_type == _ai_creature_state_flock)
    result = (boid_state *)((char *)creature + creature->creature.ai_state_storage.offset);
  return result;
}
static __forceinline creature_datum *flock_boid_iterator_advance(flock_boid_iterator *iterator)
{
  creature_datum *creature = 0;
  iterator->boid_index = iterator->next_boid_index;
  if (iterator->next_boid_index != -1) {
    creature = (creature_datum *)object_get_and_verify_type(iterator->next_boid_index, NONE);
    boid_state *link = flock_boid_link_block(creature);
    iterator->next_boid_index = link ? link->next_boid_index : -1;
  }
  return creature;
}

// @address 0xe33b0 ?flock_boid_iterator_next@@YAPAUcreature_datum@@PAUflock_boid_iterator@@@Z
creature_datum *flock_boid_iterator_next(flock_boid_iterator *iterator)
{
  creature_datum *creature = 0;
  iterator->boid_index = iterator->next_boid_index;
  if (iterator->boid_index != -1) {
    creature = (creature_datum *)object_get_and_verify_type(iterator->boid_index, NONE);
    boid_state *link = flock_boid_link_block(creature);
    iterator->next_boid_index = link ? link->next_boid_index : -1;
  }
  return creature;
}

static __forceinline long ai_flocks_seconds_to_ticks_round(float seconds)
{
  return (long)(seconds * (float)tls_game_time_globals()->tick_rate + 0.5f);
}
template<class T> static __forceinline const T &ai_flocks_max(const T &a, const T &b)
{
  return a > b ? a : b;
}
static __forceinline float flock_cosine(float angle)
{
  return (float)cos((double)angle);
}
// @address 0xe34b0 ?perlin_state_update@@YAXPAUs_perlin_state@@MMM_NPATreal_point3d@@@Z
void perlin_state_update(s_perlin_state *perlin, float offset_scale, float offset_period_min, float offset_period_max, bool ground_based, real_point3d *offset_ref)
{
  ++perlin->random_offset_ticks;
  if (perlin->random_offset_ticks > perlin->random_offset_total_ticks) {
    perlin->previous_random_offset = perlin->random_offset;
    perlin->random_offset.x = _real_random_range(tls_random_seed(), -offset_scale, offset_scale);
    perlin->random_offset.y = _real_random_range(tls_random_seed(), -offset_scale, offset_scale);
    if (ground_based)
      perlin->random_offset.z = 0.0f;
    else
      perlin->random_offset.z = _real_random_range(tls_random_seed(), -offset_scale, offset_scale);
    float period = _real_random_range(tls_random_seed(), offset_period_min, offset_period_max);
    perlin->random_offset_total_ticks = (short)ai_flocks_max(1L, ai_flocks_seconds_to_ticks_round(period));
    perlin->random_offset_ticks = 0;
  }
  float blend;
  if (perlin->random_offset_total_ticks > 0) {
    blend = flock_cosine(3.1415927f * ((float)perlin->random_offset_ticks / (float)perlin->random_offset_total_ticks));
    blend *= 0.5f;
    blend += 0.5f;
  } else
    blend = 0.0f;
  float delta_x = perlin->random_offset.x - perlin->previous_random_offset.x;
  float delta_y = perlin->random_offset.y - perlin->previous_random_offset.y;
  offset_ref->x = perlin->previous_random_offset.x + delta_x * (1.0f - blend);
  offset_ref->y = perlin->previous_random_offset.y + delta_y * (1.0f - blend);
  if (ground_based)
    offset_ref->z = 0.0f;
  else {
    float delta_z = perlin->random_offset.z - perlin->previous_random_offset.z;
    offset_ref->z = perlin->previous_random_offset.z + delta_z * (1.0f - blend);
  }
}

// @address 0x575950 ?flock_remove_creature@@YA_NJJ@Z
bool flock_remove_creature(long flock_index, long creature_index)
{
  flock_datum *owner = datum_get<flock_datum>(g_flocks_data, flock_index);
  long *reference = &owner->first_boid_index;
  bool removed = false;
  while (*reference != -1) {
    long current_index = *reference;
    creature_datum *object = (creature_datum *)((object_header_datum *)tls_object_header_data()->data)[(unsigned short)current_index].datum;
    boid_state *link;
    if (object->creature.ai_state_type == _ai_creature_state_flock)
      link = (boid_state *)((char *)object + object->creature.ai_state_storage.offset);
    else
      link = 0;
    if (current_index == creature_index) {
      *reference = link->next_boid_index;
      link->flock_index = -1;
      owner->boid_count--;
      removed = true;
      break;
    }
    reference = &link->next_boid_index;
  }
  return removed;
}

// @address 0x575ba0 ?flock_update_bounding_box@@YAXJ@Z
void flock_update_bounding_box(long flock_index)
{
  flock_datum *f = datum_get<flock_datum>(g_flocks_data, flock_index);
  real_rectangle3d bounds = {FLT_MAX, -FLT_MAX, FLT_MAX, -FLT_MAX, FLT_MAX, -FLT_MAX};
  flock_boid_iterator it;
  it.boid_index = -1;
  it.next_boid_index = f->first_boid_index;
  creature_datum *c;
  while ((c = flock_boid_iterator_advance(&it)) != 0) {
    object_datum *boid = (object_datum *)c;
    if (boid->parent_object_index == -1) {
      real_point3d *p = &boid->relative_position;
      bounds.x0 = bounds.x0 > p->x ? p->x : bounds.x0;
      bounds.x1 = bounds.x1 > p->x ? bounds.x1 : p->x;
      bounds.y0 = bounds.y0 > p->y ? p->y : bounds.y0;
      bounds.y1 = bounds.y1 > p->y ? bounds.y1 : p->y;
      bounds.z0 = bounds.z0 > p->z ? p->z : bounds.z0;
      bounds.z1 = bounds.z1 > p->z ? bounds.z1 : p->z;
    }
  }
  f->bounding_box = bounds;
}



// @address 0x94740 ?data_iterator_next@@YAPAXPAUs_data_iterator@@@Z

namespace {
static __forceinline void flock_iterator_new(flock_iterator *iterator)
{
  if (tls_actor_globals()->ai_initialized_for_map) {
    iterator->iterator.absolute_index = -1;
    iterator->iterator.index = -1;
    iterator->iterator.data = (s_data_array *)g_flocks_data;
  }
}
static __forceinline flock_datum *flock_iterator_next(flock_iterator *iterator)
{
  flock_datum *result = 0;
  if (tls_actor_globals()->ai_initialized_for_map) {
    iterator->datum = (flock_datum *)data_iterator_next(&iterator->iterator);
    if (iterator->datum)
      result = iterator->datum;
    iterator->index = iterator->iterator.index;
  }
  return result;
}
}

// @address 0xa9e58 ?object_get_origin@@YAPATreal_point3d@@JPAT1@@Z
// @address 0x10c428 ?object_delete@@YAXJ@Z
static __forceinline void ai_flocks_data_make_invalid(s_data_array *data)
{
  data->valid = 0;
}


// @address 0xe3140 flocks_dispose_from_old_structure_bsp
extern "C" void flocks_dispose_from_old_structure_bsp(long deactivating_structure_bsp_mask)
{
  flock_boid_iterator boids;
  boids.boid_index = -1;
  boids.next_boid_index = datum_get<flock_datum>(g_flocks_data, deactivating_structure_bsp_mask)->first_boid_index;
  creature_datum *creature;
  while ((creature = flock_boid_iterator_advance(&boids)) != 0) {
    boid_state *link = flock_boid_link_block(creature);
    if (link)
      link->flock_index = -1;
    object_delete(boids.boid_index);
  }
  ::datum_delete(g_flocks_data, deactivating_structure_bsp_mask);
}

// @address 0xe3200 flocks_dispose_from_bsp_mask
extern "C" void flocks_dispose_from_bsp_mask(unsigned long mask)
{
  scenario *globals = (scenario *)global_scenario;
  flock_iterator iterator;
  flock_iterator_new(&iterator);
  flock_datum *flock;
  while ((flock = flock_iterator_next(&iterator)) != 0) {
    bool dispose = false;
    short bsp_index = flock->instance_index;
    if (bsp_index >= 0 && bsp_index < globals->ai_flock_instances.count) {
      short value = ((s_flock_instance *)globals->ai_flock_instances.address)[bsp_index].bsp_index;
      if (value >= 0 && value < globals->structure_bsp_references.count) {
        if ((mask & (1 << value)) != 0)
          dispose = true;
      } else
        dispose = true;
    } else
      dispose = true;
    if (!dispose)
      continue;
    flock_boid_iterator boids;
    boids.boid_index = -1;
    boids.next_boid_index = datum_get<flock_datum>(g_flocks_data, iterator.index)->first_boid_index;
    creature_datum *creature;
    while ((creature = flock_boid_iterator_advance(&boids)) != 0) {
      boid_state *link = flock_boid_link_block(creature);
      if (link) {
        flock->first_boid_index = link->next_boid_index;
        link->flock_index = -1;
      }
      object_delete_immediately(boids.boid_index);
    }
    ::datum_delete(g_flocks_data, iterator.index);
  }
}

namespace { const float k_flocks_danger = 3.0f; const float k_flocks_zero = 0.0f; const float k_flocks_offset = 0.2f; }
static __forceinline float ai_flocks_axis_distance(float value, const float *bounds, float zero)
{
  float distance;
  if (!(value > bounds[1])) {
    if (!(value >= bounds[0]))
      distance = bounds[0] - value;
    else
      distance = zero;
  } else {
    distance = value - bounds[1];
  }
  return distance;
}

// @address 0xe2fe8 ?flocks_handle_weapon_detonation@@YAXPATreal_point3d@@@Z
void flocks_handle_weapon_detonation(real_point3d *position)
{
  flock_iterator iterator;
  flock_iterator_new(&iterator);
  flock_datum *flock;
  while ((flock = flock_iterator_next(&iterator)) != 0) {
    if (flock->active) {
      float danger_radius = 3.0f;
      float tag_radius = ((flock_definition *)tag_get(NONE, flock->definition_index))->danger_radius;
      if (tag_radius > 0.0f)
        danger_radius = tag_radius;
      if (flock_volume_test_point(iterator.index, position, danger_radius + 1.0f)) {
        flock->danger_ticks = (short)ai_flocks_seconds_to_ticks_round(3.0f);
        flock->danger_point = *position;
        flock->danger_scale = 2.0f;
      }
    }
  }
}

// @address 0x575ce8 ?flock_update_danger@@YAXJ@Z
void flock_update_danger(long flock_index)
{
  short index = 0;
  flock_datum *flock = datum_get<flock_datum>(g_flocks_data, flock_index);
  float danger_radius = k_flocks_danger;
  float zero = k_flocks_zero;
  float tag_radius = ((flock_definition *)tag_get(NONE, flock->definition_index))->danger_radius;
  if (!(tag_radius <= zero))
    danger_radius = tag_radius + k_flocks_offset;
  c_data_iterator<player_datum> players;
  players.m_iterator.absolute_index = -1;
  flock->threatening_players = 0;
  players.m_iterator.index = -1;
  players.m_iterator.data = tls_player_data();
  while (players.next()) {
    player_datum *player = players.get_datum();
    if (player->unit_index != -1) {
      real_point3d position;
      object_get_origin(player->unit_index, &position);
      float dx = ai_flocks_axis_distance(position.x, &flock->bounding_box.x0, zero);
      float dy = ai_flocks_axis_distance(position.y, &flock->bounding_box.y0, zero);
      float dz = ai_flocks_axis_distance(position.z, &flock->bounding_box.z0, zero);
      bool inside = true;
      if (!(dx * dx + (dz * dz + dy * dy) < danger_radius * danger_radius))
        inside = false;
      if (inside)
        flock->threatening_players |= 1 << index;
    }
    index = (short)(index + 1);
  }
  short timer = flock->danger_ticks;
  if (timer > 0)
    flock->danger_ticks = timer - 1;
}

// @address 0x577b70 flock_handle_creature_death
extern "C" void flock_handle_creature_death(long creature_index)
{
  creature_datum *creature = (creature_datum *)object_get_and_verify_type(creature_index, NONE);
  boid_state *link = flock_boid_link_block(creature);
  if (link && link->flock_index != -1) {
    long flock_index = link->flock_index;
    real_point3d position;
    object_get_origin(creature_index, &position);
    if (flock_remove_creature(flock_index, creature_index)) {
      flock_datum *flock = datum_get<flock_datum>(g_flocks_data, flock_index);
      if (flock->danger_ticks <= 0) {
        flock->danger_ticks = (short)ai_flocks_seconds_to_ticks_round(3.0f);
        flock->danger_point = position;
        flock->danger_scale = 1.0f;
      }
    }
  }
}

// @address 0x577ca0 ?flock_handle_creature_delete@@YAXJ@Z
void flock_handle_creature_delete(long creature_index)
{
  creature_datum *creature = (creature_datum *)object_get_and_verify_type(creature_index, NONE);
  boid_state *link = flock_boid_link_block(creature);
  if (link && link->flock_index != -1)
    flock_remove_creature(link->flock_index, creature_index);
  flock_iterator iterator;
  flock_iterator_new(&iterator);
  flock_datum *flock;
  while ((flock = flock_iterator_next(&iterator)) != 0) {
    flock_boid_iterator boids;
    boids.boid_index = -1;
    boids.next_boid_index = datum_get<flock_datum>(g_flocks_data, iterator.index)->first_boid_index;
    creature_datum *boid;
    while ((boid = flock_boid_iterator_advance(&boids)) != 0) {
      boid_state *boid_link = flock_boid_link_block(boid);
      if (boid_link && boid_link->target_object_index == creature_index)
        boid_link->target_object_index = -1;
    }
  }
}

// @address 0x574d28 flocks_dispose_from_old_map
extern "C" void flocks_dispose_from_old_map()
{
  flock_iterator iterator;
  flock_iterator_new(&iterator);
  flock_datum *flock;
  while ((flock = flock_iterator_next(&iterator)) != 0) {
    flock_boid_iterator boids;
    boids.boid_index = -1;
    boids.next_boid_index = datum_get<flock_datum>(g_flocks_data, iterator.index)->first_boid_index;
    creature_datum *creature;
    while ((creature = flock_boid_iterator_advance(&boids)) != 0) {
      boid_state *link = flock_boid_link_block(creature);
      if (link)
        link->flock_index = -1;
      object_delete(boids.boid_index);
    }
  }
  ai_flocks_data_make_invalid(g_flocks_data);
}


// @address 0xbc0c8 ?trigger_volume_get_matrix@@YA_NPBUscenario_trigger_volume@@PAUreal_matrix4x3@@@Z
namespace {
}

// @address 0x577e00 ?flock_volume_test_point@@YA_NJPATreal_point3d@@M@Z
bool flock_volume_test_point(long flock_index, real_point3d *position, float radius)
{
  flock_datum *flock = datum_get<flock_datum>(g_flocks_data, flock_index);
  scenario *scenario = global_scenario;
  s_flock_instance *definition = &((s_flock_instance *)scenario->ai_flock_instances.address)[flock->instance_index];
  bool result = false;
  real_matrix4x3 matrix;
  if (definition->bounding_volume_index >= 0 && definition->bounding_volume_index < scenario->trigger_volumes.count &&
      trigger_volume_get_matrix(&((scenario_trigger_volume *)scenario->trigger_volumes.address)[definition->bounding_volume_index], &matrix)) {
    const real_point3d *extents = &((scenario_trigger_volume *)scenario->trigger_volumes.address)[definition->bounding_volume_index].extents;
    real_vector3d offset;
    vector_from_points3d(&matrix.position, position, &offset);
    result = true;
    for (short axis = 0; axis < 3; ++axis) {
      float distance = dot_product3d(&matrix.matrix3x3.basis[axis], &offset);
      if (distance < -radius || distance > extents->n[axis] + radius) {
        result = false;
        break;
      }
    }
  }
  return result;
}

// @address 0x577f50 ?flock_get_by_name@@YAJJ@Z
long flock_get_by_name(long flock_name)
{
  scenario *scenario = (struct scenario *)global_scenario;
  long result = -1;
  flock_iterator iterator;
  flock_iterator_new(&iterator);
  flock_datum *flock;
  while ((flock = flock_iterator_next(&iterator)) != 0) {
    if (flock->instance_index >= 0 && flock->instance_index < scenario->ai_flock_instances.count) {
      s_flock_instance *definition = &((s_flock_instance *)scenario->ai_flock_instances.address)[flock->instance_index];
      if (definition->name == flock_name) {
        result = iterator.index;
        break;
      }
    }
  }
  return result;
}

// @address 0xd1338 ?game_test_cluster_activation@@YA_NPBUs_cluster_reference@@@Z
// @address 0x575a00 ?flock_update_activation_status@@YA_NJ@Z
bool flock_update_activation_status(long flock_index)
{
  flock_datum *f = datum_get<flock_datum>(g_flocks_data, flock_index);
  scenario *s = (scenario *)global_scenario;
  bool result = false;
  flock_boid_iterator it;
  it.boid_index = -1;
  it.next_boid_index = datum_get<flock_datum>(g_flocks_data, flock_index)->first_boid_index;
  creature_datum *boid;
  while ((boid = flock_boid_iterator_advance(&it)) != 0) {
    object_header_datum *h = object_header_get(it.boid_index);
    boid_state *ai = boid->creature.ai_state_type == _ai_creature_state_flock ? (boid_state *)((char *)boid + boid->creature.ai_state_storage.offset) : 0;
    bool active = (bool)(h->flags & FLAG(_object_header_active_bit));
    result |= active;
    if (ai) ai->active = active;
  }
  if (f->emitting) {
    f->active_sources = 0;
    if (f->instance_index >= 0 && f->instance_index < s->ai_flock_instances.count) {
      s_flock_instance *def = &((s_flock_instance *)s->ai_flock_instances.address)[f->instance_index];
      for (short source_index = 0; source_index < def->source_count; ++source_index) {
        flock_source *src = &def->sources[source_index];
        if (game_test_cluster_activation(&src->cluster_ref)) {
          f->active_sources |= 1 << source_index;
          result = true;
        }
      }
    }
  }
  f->active = result;
  return result;
}

// @address 0x578020 flock_unperch
extern "C" void flock_unperch(long flock_index)
{
  flock_boid_iterator iterator;
  iterator.boid_index = -1;
  iterator.next_boid_index = datum_get<flock_datum>(g_flocks_data, flock_index)->first_boid_index;
  creature_datum *creature;
  while ((creature = flock_boid_iterator_advance(&iterator)) != 0) {
    boid_state *link = creature->creature.ai_state_type == _ai_creature_state_flock ? (boid_state *)((char *)creature + creature->creature.ai_state_storage.offset) : 0;
    if (link->perched && link->want_to_move_ticks == 0) {
      link->want_to_move_ticks = (short)ai_flocks_seconds_to_ticks_round(
          _real_random_range(tls_random_seed(), 0.0f, 1.0f));
    }
  }
}

// @address 0x1e6a08 ?restricted_region_free_member@@YAXJJ@Z
// @address 0x1fccf8 ?data_set_new_base_address@@YAXPAPAUs_data_array@@PAU1@@Z
// @address 0x574d10 ?__tls_set_g_flocks_data_allocator@@YAXPAX@Z

typedef t_restricted_allocation_manager<k_game_state_update_region, static_cast<void (*)(void *)>(0),
    static_cast<void (*)(void *)>(0), &__tls_set_g_flocks_data_allocator> t_ai_flocks_allocation_manager;

// @address 0x578160 ?allocate@?$t_restricted_allocation_manager@$00$0A@$0A@$1?__tls_set_g_flocks_data_allocator@@YAXPAX@Z@@UAAPAXIPBD@Z
template <>
void *t_ai_flocks_allocation_manager::allocate(unsigned int size, const char *name)
{
  long member_index = restricted_memory_register_member(&g_restricted_regions[k_game_state_update_region], name, "", size, 0, __tls_set_g_flocks_data_allocator, 0, 0);
  unsigned int offset = restricted_region_get_member_offset(k_game_state_update_region, member_index);
  data_set_new_base_address(&g_flocks_data, (s_data_array *)(restricted_region_get_base_address(k_game_state_update_region) + offset));
  m_member_index = member_index;
  m_thread_id = get_current_thread_index();
  return restricted_region_get_base_address(k_game_state_update_region) + restricted_region_get_member_offset(k_game_state_update_region, member_index);
}

// @address 0x578200 ?deallocate@?$t_restricted_allocation_manager@$00$0A@$0A@$1?__tls_set_g_flocks_data_allocator@@YAXPAX@Z@@UAAXPAX@Z
template <>
void t_ai_flocks_allocation_manager::deallocate(void *memory)
{
    g_flocks_data = 0;
    restricted_region_free_member(k_game_state_update_region, m_member_index);
}

// @address 0x3b08c k_real_math_origin3d

static __forceinline unsigned long ai_flocks_random_next(unsigned long *seed)
{
  random_seed_next(seed);
  return *seed >> 16;
}
static __forceinline short ai_flocks_short_random_range(short minimum, short maximum)
{
  return minimum + (short)((ai_flocks_random_next(tls_random_seed()) * (maximum - minimum)) >> 16);
}

// @address 0x574e50 ?boid_state_initialize@@YAXJPAUboid_state@@FM@Z
void boid_state_initialize(long flock_index, boid_state *state, short source_index, float scale)
{
  state->source_index = source_index;
  state->scale = scale;
  const real_point3d *zero = &k_real_math_origin3d;
  state->flock_index = -1;
  state->sink_index = -1;
  state->erase = 0;
  state->moving = 0;
  state->inactive_ticks = 0;
  state->perched = 0;
  state->want_to_move_ticks = 0;
  state->danger_ticks = -1;
  state->danger_object = -1;
  state->target_object_index = -1;
  state->active = 1;
  s_perlin_state *tail = &state->perlin;
  tail->random_offset_ticks = 0;
  tail->random_offset_total_ticks = -1;
  tail->previous_random_offset = *zero;
  long definition_index = datum_get<flock_datum>(g_flocks_data, flock_index)->instance_index;
  s_flock_instance *definition = (s_flock_instance *)&((s_flock_instance *)global_scenario->ai_flock_instances.address)[definition_index];
  if (definition->sink_count > 0) {
    state->sink_index = ai_flocks_short_random_range(0, (short)definition->sink_count);
  }
  unsigned short mflags = definition->flags;
  if ((((unsigned short)mflags >> _flock_initially_perched) & 1) != 0)
    state->perched = 1;
}


// The guard goto keeps the inner source-count check before accumulating weights.
// The weighted-pick goto keeps the 1 used by (1 << i) hoisted above the flag dispatch.
// @address 0x5750e8 flock_choose_source
extern "C" short flock_choose_source(flock_datum *flock, s_flock_instance *flock_instance)
{
  short result = -1;
  long count = flock_instance->source_count;
  if (0 >= count) goto return_result;
  if ((short)flock->active_sources > 0) {
    if (((unsigned short)flock_instance->flags & (1 << _flock_one_creature_per_source_bit)) != 0) {
      for (short round = 0; round < 2; round = (short)(round + 1)) {
        short fresh = 0;
        for (short i = 0; i < flock_instance->source_count; i = (short)(i + 1)) {
          if (((1 << i) & flock->active_sources) != 0 && (flock->used_sources & (1 << i)) == 0)
            fresh = (short)(fresh + 1);
        }
        if (fresh > 0) {
          unsigned long *seed = tls_random_seed();
          random_seed_next(seed);
          short pick = (unsigned short)(((unsigned)(*seed >> 16) * fresh) >> 16);
          short seen = 0;
          for (short i = 0; i < flock_instance->source_count; i = (short)(i + 1)) {
            if (((1 << i) & flock->active_sources) != 0 && (flock->used_sources & (1 << i)) == 0) {
              if (pick == seen) {
                result = i;
                break;
              }
              seen = (short)(seen + 1);
            }
          }
        }
        if (result != -1)
          break;
        flock->used_sources = 0;
      }
    } else {
      short distinct = 0;
      float zero = k_real_zero_storage;
      float sum = zero;
      if (flock_instance->source_count > 0) {
        short i = 0;
        do {
          if (((1 << i) & flock->active_sources) != 0) {
            distinct = (short)(distinct + 1);
            sum = flock_instance->sources[i].weight + sum;
          }
          i = (short)(i + 1);
        } while (i < flock_instance->source_count);
        if (!(sum <= zero)) {
          unsigned long *seed = tls_random_seed();
          random_seed_next(seed);
          float worked = (float)(*seed >> 16);
          float fraction = worked * 1.5259022e-05f;
          float pick = fraction * sum;
          float acc = zero;
          for (short i = 0; i < flock_instance->source_count; i = (short)(i + 1)) {
            if (((1 << i) & flock->active_sources) != 0) {
              acc = flock_instance->sources[i].weight + acc;
              if (pick <= acc) {
                result = i;
                break;
              }
            }
          }
          goto return_result;
        }
      }
      if (distinct > 0) {
        unsigned long *seed = tls_random_seed();
        random_seed_next(seed);
        short pick = (unsigned short)(((unsigned)(*seed >> 16) * distinct) >> 16);
        short seen = 0;
        for (short i = 0; i < flock_instance->source_count; i = (short)(i + 1)) {
          if (((1 << i) & flock->active_sources) != 0) {
            if (pick == seen) {
              result = i;
              break;
            }
            seen = (short)(seen + 1);
          }
        }
      }
    }
  }
return_result:
  return result;
}



// @address 0x576330 flock_set_spewing
extern "C" void flock_set_spewing(flock_datum *flock, const s_flock_instance *flock_instance, bool spew)
{
  if (spew) {
    if (flock_instance->flags & (1 << _flock_one_creature_per_source_bit))
      flock->spew_source_index = -1;
    else
      flock->spew_source_index = flock_choose_source((flock_datum *)flock, (s_flock_instance *)flock_instance);
    flock->spew_threshold = -1;
    flock->spewing = spew;
  } else {
    const short &minimum = flock_instance->boid_count_min;
    if (minimum > 0)
      flock->spew_threshold = ai_flocks_short_random_range(minimum,
          (short)((flock_instance->boid_count_max + minimum) / 2));
    else
      flock->spew_threshold = 0;
    flock->spewing = spew;
    flock->spew_source_index = -1;
  }
}

// @address 0x8c3f24 ?g_active_structure_bsp_mask@@3KA

static __forceinline bool ai_flocks_creature_planar(const _creature_definition *definition)
{
  return (definition->physics.flags & (1 << s_character_physics_definition::_flying_bit)) != 0;
}
extern "C" {
}


static __forceinline float ai_flocks_spawn_random_range(unsigned long *seed, float minimum, float maximum)
{
  random_seed_next(seed);
  float value = minimum + (maximum - minimum) * (1.5259022e-5f * (float)(*seed >> 16));
  return value;
}

static __forceinline bool ai_flocks_spawn_add_creature(long flock_index, long object_index)
{
  bool result = false;
  flock_datum *flock = datum_get<flock_datum>(g_flocks_data, flock_index);
  creature_datum *creature = (creature_datum *)object_get_and_verify_type(object_index, NONE);
  boid_state *link = flock_boid_link_block(creature);
  if (link) {
    link->next_boid_index = flock->first_boid_index;
    link->flock_index = flock_index;
    flock->first_boid_index = object_index;
    flock->boid_count++;
    result = true;
  }
  return result;
}

// @address 0x575448 flock_create_creature
extern "C" long flock_create_creature(long flock_index, unsigned short source_index)
{
  scenario *scenario = global_scenario;
  flock_datum *flock = datum_get<flock_datum>(g_flocks_data, flock_index);
  long object_index = -1;
  if (flock->instance_index >= 0 && flock->instance_index < scenario->ai_flock_instances.count) {
    s_flock_instance *instance = (s_flock_instance *)&((s_flock_instance *)scenario->ai_flock_instances.address)[flock->instance_index];
    object_placement_data placement;
    if (instance->creature_index >= 0 && instance->creature_index < scenario->creature_palette.count) {
      if ((short)source_index == -1)
        source_index = flock_choose_source((flock_datum *)flock, (s_flock_instance *)instance);
      if ((short)source_index >= 0 && (short)source_index < instance->source_count) {
        scenario_object_palette_entry *creature = &((scenario_object_palette_entry *)scenario->creature_palette.address)[instance->creature_index];
        if (creature->reference.index != -1) {
          _creature_definition *definition =
              (_creature_definition *)tag_get(NONE, creature->reference.index);
          flock_source *source = &instance->sources[(short)source_index];
          // match: 0x575448: identity rotate keeps the source +0x0c/+0x18 float loads in fr13/fr0 order for placement.position.y
          bool planar = ai_flocks_creature_planar(definition) || ((long)_rotl(_rotl(source->flags, 0), 0) & 1) != 0;
          object_placement_data_new(&placement, creature->reference.index, -1, 0);
          placement.ai_state_type = _ai_creature_state_flock;
          placement.ai_state_size = 68;
          placement.ai_state_alignment_bits = 2;
          if (instance->scale_min > 0.0f && instance->scale_max > 0.0f)
            placement.scale = ai_flocks_spawn_random_range(tls_random_seed(), instance->scale_min, instance->scale_max);
          placement.position.x = source->position.x + ai_flocks_spawn_random_range(tls_random_seed(), -source->radius, source->radius);
          placement.position.y = source->position.y + ai_flocks_spawn_random_range(tls_random_seed(), -source->radius, source->radius);
          if (planar) {
            collision_result collision;
            placement.position.z = source->position.z + source->radius;
            real_vector3d vector;
            scale_vector3d(global_down3d, 2.0f * source->radius, &vector);
            if (collision_test_vector(k_movement_collision_flags, false, &placement.position, &vector, -1, -1, -1, &collision))
              placement.position = collision.point;
            else
              placement.position.z = source->position.z;
          } else {
            placement.position.z = source->position.z + ai_flocks_spawn_random_range(tls_random_seed(), -source->radius, source->radius);
          }
          float orientation = source->yaw == 0.0f
              ? ai_flocks_spawn_random_range(tls_random_seed(), 0.0f, 6.2831855f)
              : source->yaw;
          placement.forward = *global_forward3d;
          rotate_vector_about_axis(&placement.forward, global_up3d, (float)sin((double)orientation), flock_cosine(orientation));
          object_index = object_new(&placement);
          if (object_index != -1) {
            creature_datum *object = (creature_datum *)object_get_and_verify_type(object_index, NONE);
            boid_state *state = (boid_state *)flock_boid_link_block(object);
            if (state) {
              boid_state_initialize(flock_index, state, (short)source_index, placement.scale);
              ai_flocks_spawn_add_creature(flock_index, object_index);
              flock->used_sources |= (short)(1 << (short)source_index);
            } else {
              object_delete(object_index);
              object_index = -1;
            }
          }
        }
      }
    }
  }
  return object_index;
}

// @address 0x576420 ?flock_update@@YAXJ@Z
void flock_update(long flock_index)
{
    flock_datum *flock = datum_get<flock_datum>(g_flocks_data, flock_index);
    scenario *s = global_scenario;
    short definition = flock->instance_index;
    if (definition < 0 || definition >= s->ai_flock_instances.count)
        return;
    s_flock_instance *instance = &((s_flock_instance *)s->ai_flock_instances.address)[definition];
    if (((1 << instance->bsp_index) & (short)g_active_structure_bsp_mask) != 0) {
    if (flock_update_activation_status(flock_index)) {
        if (flock->boid_creation_delay_ticks > 0)
            flock->boid_creation_delay_ticks--;
        if ((short)flock->active_sources > 0 && flock->boid_creation_delay_ticks <= 0 && flock->emitting) {
            if (flock->boid_count < instance->boid_count_max) {
                if (!flock->spewing && (flock->spew_threshold == -1 || flock->boid_count < flock->spew_threshold))
                    flock_set_spewing((flock_datum *)flock, (const s_flock_instance *)instance, true);
            } else if (flock->spewing) {
                flock_set_spewing((flock_datum *)flock, (const s_flock_instance *)instance, false);
            }
            if (flock->spewing && flock_create_creature(flock_index, flock->spew_source_index) != -1) {
                float minimum_period = 1.0f;
                float maximum_period = 1.0f;
                if (instance->production_frequency_min > 0.0f)
                    minimum_period = instance->production_frequency_min;
                if (instance->production_frequency_max > 0.0f)
                    maximum_period = instance->production_frequency_max;
                if (minimum_period > maximum_period) {
                    float temp = maximum_period;
                    maximum_period = minimum_period;
                    minimum_period = temp;
                }
                long minimum_ticks = (long)((float)tls_game_time_globals()->tick_rate / maximum_period + 0.5f);
                long maximum_ticks = (long)((float)tls_game_time_globals()->tick_rate / minimum_period + 0.5f);
                flock->boid_creation_delay_ticks = ai_flocks_short_random_range((short)minimum_ticks, (short)maximum_ticks);
            }
        }
    }
    if (flock->boid_count <= 0)
        return;
    flock_update_bounding_box(flock_index);
    flock_update_danger(flock_index);
    flock_update_targets(flock_index);
    flock_boid_iterator iterator;
    iterator.boid_index = -1;
    iterator.next_boid_index = datum_get<flock_datum>(g_flocks_data, flock_index)->first_boid_index;
    creature_datum *creature = flock_boid_iterator_next(&iterator);
    if (creature == 0)
        return;
    do {
        if (creature->creature.ai_state_type == _ai_creature_state_flock) {
            boid_state *link = (boid_state *)((char *)creature + creature->creature.ai_state_storage.offset);
            if (link != 0) {
                if (link->erase) {
                    object_delete(iterator.boid_index);
                } else if (link->active) {
                    boid_update(flock_index, iterator.boid_index);
                    link->inactive_ticks = 0;
                } else {
                    short count = (short)(link->inactive_ticks + 1);
                    link->inactive_ticks = count;
                    if (count > (long)((float)tls_game_time_globals()->tick_rate * 3.0f + 0.5f))
                        link->erase = 1;
                }
            }
        }
        creature = flock_boid_iterator_next(&iterator);
    } while (creature != 0);
    return;
    }
    flock->active = false;
}
static __forceinline long ai_flocks_record_new(short scenario_index,long definition) {
 long i=datum_new(g_flocks_data);
 if(i!=-1) {
  flock_datum *f=datum_get<flock_datum>(g_flocks_data,i);
  f->boid_count=0;
  f->first_boid_index=-1;
  f->boid_creation_delay_ticks=-1;
  f->instance_index=scenario_index;
  f->definition_index=definition;
  f->danger_ticks=0;
  f->active=false;
  f->emitting=true;
  f->used_sources=0;
  flock_set_spewing((flock_datum *)f,
      (const s_flock_instance *)tag_block_get_element_with_size(&global_scenario->ai_flock_instances, scenario_index, sizeof(s_flock_instance)), true);
  memset(&f->bounding_box,0,sizeof(f->bounding_box));
 }
 return i;
}
// @address 0x574f70 flock_place
bool flock_place(long flock_instance_index) {
 scenario *s=global_scenario;
 s_flock_instance *instance=(s_flock_instance *)tag_block_get_element_with_size(&s->ai_flock_instances,flock_instance_index, sizeof(s_flock_instance));
 bool result=false;
 if(instance->creature_index>=0 && instance->creature_index<s->creature_palette.count) {
  scenario_object_palette_entry *creature=(scenario_object_palette_entry *)tag_block_get_element_with_size(
      &s->creature_palette, instance->creature_index, sizeof(scenario_object_palette_entry));
  if(creature->reference.index!=-1) {
   if(instance->flock_palette_index>=0 && instance->flock_palette_index<s->ai_flock_palette.count) {
    s_tag_reference *definition=(s_tag_reference *)tag_block_get_element_with_size(&s->ai_flock_palette,instance->flock_palette_index,sizeof(s_tag_reference));
    if(definition->index!=-1) {
     long i=ai_flocks_record_new((short)flock_instance_index,definition->index);
     if(i!=-1) {
      if(instance->flags&FLAG(_flock_initially_stopped)) { flock_datum *f=datum_get<flock_datum>(g_flocks_data,i); f->emitting=false; }
      result=true;
     }
    }
   }
  }
 }
 return result;
}

// @address 0x576200 flock_update_targets
extern "C" void flock_update_targets(long flock_index)
{
  long selected = -1;
  long longest_wait = 0;
  flock_boid_iterator iterator;
  iterator.boid_index = -1;
  iterator.next_boid_index = datum_get<flock_datum>(g_flocks_data, flock_index)->first_boid_index;
  creature_datum *creature;
  while ((creature = flock_boid_iterator_advance(&iterator)) != 0) {
    boid_state *link = flock_boid_link_block(creature);
    if (link) {
      if (++link->target_update_ticks > (short)longest_wait) {
        longest_wait = (unsigned short)link->target_update_ticks;
        selected = iterator.boid_index;
      }
    }
  }
  if (selected != -1) {
    creature = (creature_datum *)object_get_and_verify_type(selected, NONE);
    boid_state *link;
    if (creature->creature.ai_state_type == _ai_creature_state_flock)
      link = (boid_state *)((char *)creature + creature->creature.ai_state_storage.offset);
    else
      link = 0;
    link->target_update_ticks = 0;
    boid_update_target(flock_index, selected);
  }
}

// @address 0xe2e98 flocks_update
extern "C" void flocks_update(void)
{
  scenario *scenario = global_scenario;
  flock_iterator iterator;
  flock_iterator_new(&iterator);
  flock_datum *flock;
  while ((flock = flock_iterator_next(&iterator)) != 0) {
    if (flock->spewing == 0 && flock->boid_count == 0) {
      short definition = flock->instance_index;
      if (definition >= 0 && definition < scenario->ai_flock_instances.count && ((s_flock_instance *)scenario->ai_flock_instances.address)[definition].boid_count_min == 0)
        flocks_dispose_from_old_structure_bsp(iterator.index);
    }
  }
  flock_iterator_new(&iterator);
  while ((flock = flock_iterator_next(&iterator)) != 0)
    flock_update(iterator.index);
}

static const float ai_flocks_boundary_force_scale = 3.0f;
static __forceinline real_vector3d *ai_flocks_vector_from_line3d(const real_vector3d *p, const real_vector3d *v, float t, real_vector3d *result)
{
  result->i = p->i + v->i * t;
  result->j = p->j + v->j * t;
  result->k = p->k + v->k * t;
  return result;
}
// @address 0xe3768 ?boundary_force_bounding_volume@@YAXPAUs_flock_instance@@PATreal_point3d@@PAMPATreal_vector3d@@_NPA_N@Z
// match: 0xe3768: strength restrict keeps the 1.0f load and fmr fr31 below the flags test
void boundary_force_bounding_volume(s_flock_instance *flock_instance, real_point3d * position, float *__restrict environment_total_ref,
    // match: 0xe3768: moved restrict keeps the flags halfword load below the pool loads and zero-vector load in r11
    real_vector3d *normal_ref, bool ground_based, bool *__restrict modified_position)
{
  scenario *scenario = global_scenario;
  float range = 1.0f;
  bool clamp = (flock_instance->flags & FLAG(_flock_volume_solid_bit)) != 0;
  *environment_total_ref = 0.0f;
  *modified_position = false;
  *normal_ref = *global_zero_vector3d;
  if (flock_instance->ecology_margin > 0.0f)
    range = flock_instance->ecology_margin;
  real_matrix4x3 matrix;
  if (flock_instance->bounding_volume_index >= 0 && flock_instance->bounding_volume_index < scenario->trigger_volumes.count &&
      trigger_volume_get_matrix(&((scenario_trigger_volume *)scenario->trigger_volumes.address)[flock_instance->bounding_volume_index], &matrix)) {
    real_vector3d offset;
    vector_from_points3d(&matrix.position, position, &offset);
    float maximum = 0.0f;
    long axis_count = ground_based ? 2 : 3;
    const real_point3d *extents = &((scenario_trigger_volume *)scenario->trigger_volumes.address)[flock_instance->bounding_volume_index].extents;
    for (short axis = 0; axis < axis_count; ++axis) {
      float distance = dot_product3d(&offset, &matrix.matrix3x3.basis[axis]);
      if (distance <= range) {
        float amount = range - distance;
        amount = PIN(amount, 0.0f, range);
        float weight = amount / range * ai_flocks_boundary_force_scale;
        ai_flocks_vector_from_line3d(normal_ref, &matrix.matrix3x3.basis[axis], weight, normal_ref);
        if (weight > maximum)
          maximum = weight;
        if (clamp && distance < 0.0f) {
          point_from_line3d(position, &matrix.matrix3x3.basis[axis], -distance, position);
          *modified_position = true;
        }
      }
      if (distance >= extents->n[axis] - range) {
        float weight = (1.0f - PIN(extents->n[axis] - distance, 0.0f, range) / range) * ai_flocks_boundary_force_scale;
        ai_flocks_vector_from_line3d(normal_ref, &matrix.matrix3x3.basis[axis], -weight, normal_ref);
        if (weight > maximum)
          maximum = weight;
        if (clamp && distance > extents->n[axis]) {
          point_from_line3d(position, &matrix.matrix3x3.basis[axis], extents->n[axis] - distance, position);
          *modified_position = true;
        }
      }
    }
    normalize3d(normal_ref);
    *environment_total_ref = maximum;
  }
}
static __forceinline float ai_flocks_target_hysteresis_scale()
{
    return global_lean_pivot_offset;
}

// @rdata 0x82022578
static const float k_flock_zero = 0.0f;
// @rdata 0x820222ec
static const float k_flock_one = 1.0f;
// @rdata 0x8202496c
static const float k_flock_epsilon = 0.0001f;
static __forceinline float ai_flocks_target_magnitude_yz_squared(const real_vector3d *v) { return v->k*v->k + v->j*v->j; }
// @address 0x575eb0 boid_update_target
extern "C" void boid_update_target(long flock_index, long creature_index)
{
    flock_datum *flock = datum_get<flock_datum>(g_flocks_data, flock_index);
    creature_datum *object = (creature_datum *)object_get_and_verify_type(creature_index, NONE);
    flock_definition *definition = (flock_definition *)tag_get(NONE, flock->definition_index);
    boid_state *link = object->creature.ai_state_type == _ai_creature_state_flock ? (boid_state *)((char *)object + object->creature.ai_state_storage.offset) : 0;
    scenario *scenario = global_scenario;
    s_flock_instance *instance = (s_flock_instance *)&((s_flock_instance *)scenario->ai_flock_instances.address)[flock->instance_index];
    if (instance->enemy_flock == -1) return;
    real_point3d origin;
    real_vector3d forward;
    object_get_origin(creature_index, &origin);
    object_get_orientation(creature_index, &forward, 0);
    if (link->target_object_index != -1) {
        creature_datum *target = (creature_datum *)object_get_and_verify_type(link->target_object_index, NONE);
        bool dead = (target->object.damage_flags & FLAG(_object_dead_bit)) != 0;
        if (dead) link->target_object_index = -1;
    }
    flock_iterator iterator;
    flock_iterator_new(&iterator);
    flock_datum *other;
    while ((other = flock_iterator_next(&iterator)) != 0) {
        if (!other->active || other->instance_index != instance->enemy_flock) continue;
        flock_boid_iterator boids;
        boids.boid_index = -1;
        boids.next_boid_index = datum_get<flock_datum>(g_flocks_data, iterator.index)->first_boid_index;
        long selected = -1;
        float best = k_flock_zero;
        while (flock_boid_iterator_next(&boids)) {
            long candidate = boids.boid_index;
            bool previous = candidate == link->target_object_index;
            real_point3d target;
            object_get_origin(candidate, &target);
            real_vector3d direction; vector_from_points3d(&origin, &target, &direction);
            float distance = sqrtf(direction.i*direction.i + ai_flocks_target_magnitude_yz_squared(&direction));
            if (fabsf(distance) >= k_flock_epsilon) {
                float inverse = k_flock_one / distance;
                direction.i *= inverse; direction.j *= inverse; direction.k *= inverse;
            } else distance = k_flock_zero;
            float dot = forward.i*direction.i + (forward.k*direction.k + forward.j*direction.j);
            float weight = k_flock_zero;
            float limit = definition->target_distance_max;
            float inner = limit * k_real_third;
            if (distance < limit || (previous && distance < limit * ai_flocks_target_hysteresis_scale())) {
                if (distance > limit) weight = k_flock_zero;
                else if (distance < inner) weight = k_flock_one;
                else { weight = (limit-distance) / (limit-inner); weight = PIN(weight, k_flock_zero, k_flock_one); }
            }
            float score = weight * 2.0f + fabsf(dot);
            if (previous) score *= 1.2f;
            if (score > best) { best = score; selected = candidate; }
        }
        if (link->target_object_index != selected) link->target_shooting_ticks = 0;
        link->target_object_index = selected;
        break;
    }
}

// ---- 0x55cd08 boid_update views ----
static __forceinline void boid_state_clamp_perlin(boid_state *state, const real_vector3d *direction)
{
  if (state->perlin.random_offset.x * direction->i +
          (state->perlin.random_offset.z * direction->k + state->perlin.random_offset.y * direction->j) < 0.0f) {
    state->perlin.random_offset = *global_origin3d;
  }
  if (state->perlin.previous_random_offset.x * direction->i +
          (state->perlin.previous_random_offset.z * direction->k + state->perlin.previous_random_offset.y * direction->j) < 0.0f) {
    state->perlin.previous_random_offset = *global_origin3d;
  }
}


static __forceinline void ai_flocks_boid_set_control(
    unsigned char perched, const real_vector3d *desired, const real_vector3d *forward, s_creature_control_data *control)
{
  control->throttle = *desired;
  control->forward = *forward;
  if (perched)
    control->animation_state = _string_id_global__perch;
}
// @rdata 0x82024330
static const float ai_flocks_boid_force_limit = 3.0f;
// @rdata 0x82021784
static const float ai_flocks_boid_infinite_distance = FLT_MAX;
// @rdata 0x82032f30
static const float ai_flocks_boid_reverse = -1.0f;
// @rdata 0x82033aa4
static const float ai_flocks_boid_scale_threshold = 0.01f;
// @rdata 0x82033e58
static const float ai_flocks_boid_target_minimum = 0.2f;
// @rdata 0x8203b074
static const float ai_flocks_boid_radius_epsilon = 0.001f;
static __forceinline void ai_flocks_boid_add_yz(real_point3d *sum, const real_point3d *point)
{
  sum->y += point->y;
  sum->z += point->z;
}
static __forceinline float ai_flocks_boid_dot(const real_vector3d *a, const real_vector3d *b)
{
  return a->i * b->i + (a->k * b->k + a->j * b->j);
}
static __forceinline float ai_flocks_boid_dot(const real_point3d *a, const real_vector3d *b)
{
  return a->i * b->i + (a->k * b->k + a->j * b->j);
}
// @address 0x576b70 ?boid_update@@YAXJJ@Z
void boid_update(long flock_index, long creature_index)
{
  flock_datum *flock = datum_get<flock_datum>(g_flocks_data, flock_index);
  creature_datum *object = (creature_datum *)object_get_and_verify_type(creature_index, NONE);
  flock_definition *definition = (flock_definition *)tag_get(NONE, flock->definition_index);
  s_flock_instance *instance = (s_flock_instance *)&((s_flock_instance *)global_scenario->ai_flock_instances.address)[flock->instance_index];
  if (object->creature.ai_state_type != _ai_creature_state_flock)
    return;
  boid_state *state = (boid_state *)((char *)object + object->creature.ai_state_storage.offset);
  if (!state)
    return;
  if (object->object.parent_object_index != -1)
    return;
  float closest_distance = ai_flocks_boid_infinite_distance;
  float total_weight = 0.0f;
  float danger_weight = 0.0f;
  s_creature_control_data control;
  creature_control_clear(&control);
  real_point3d position;
  object_get_origin(creature_index, &position);
  float perch_scale_a = instance->scale_to_zero_source_radius;
  float scale = 1.0f;
  float perch_scale_b = instance->scale_to_zero_sink_radius;
  real_vector3d throttle = *global_zero_vector3d;
  _creature_definition *object_definition = (_creature_definition *)tag_get(NONE, object->object.definition_index);
  bool planar = (((~object_definition->physics.flags) >> s_character_physics_definition::_flying_bit) & 1) != 0;
  if (perch_scale_a > ai_flocks_boid_scale_threshold) {
    short perch = state->source_index;
    if (perch >= 0 && perch < instance->source_count) {
      flock_source *entry = &instance->sources[perch];
      float dx = position.x - entry->position.x;
      float dy = position.y - entry->position.y;
      float dz = position.z - entry->position.z;
      float distance = sqrtf(dx * dx + dz * dz + dy * dy);
      if (distance < perch_scale_a) {
        float t = distance / perch_scale_a;
        if (scale > t)
          scale = t;
      }
    }
  }
  if (perch_scale_b > ai_flocks_boid_scale_threshold) {
    short perch = state->sink_index;
    if (perch >= 0 && perch < instance->sink_count) {
      boid_perch_entry_b *entry = &instance->sinks[perch];
      float dx = position.x - entry->x;
      float dy = position.y - entry->y;
      float dz = position.z - entry->z;
      float distance = sqrtf(dx * dx + dz * dz + dy * dy);
      if (distance < perch_scale_b) {
        float t = distance / perch_scale_b;
        if (scale > t)
          scale = t;
      }
    }
  }
  if (scale < 0.9999f) {
    if (scale <= 0.005f)
      scale = 0.005f;
    object_set_scale(creature_index, state->scale * scale, 0.0f, false);
  }
  float steering = definition->ave_throttle;
  float neighbor_radius = definition->neighborhood_radius;
  float half_radius = neighbor_radius * 0.5f;
  short neighbor_count = 0;
  real_vector3d velocity;
  const real_vector3d *forward = &object->object.forward;
  velocity.i = forward->i * definition->forward_scale;
  velocity.j = forward->j * definition->forward_scale;
  velocity.k = forward->k * definition->forward_scale;
  real_point3d average = *global_origin3d;
  real_vector3d alignment = *global_zero_vector3d;
  real_vector3d separation = *global_zero_vector3d;
  float alignment_weight = 0.0f;
  float separation_weight = 0.0f;
  float min_throttle = 0.0f;
  real_point3d closest_position;
  throttle.j = 0.0f;
  throttle.k = 0.0f;
  if (neighbor_radius > 0.0f) {
    flock_boid_iterator boids;
    boids.next_boid_index = datum_get<flock_datum>(g_flocks_data, flock_index)->first_boid_index;
    boids.boid_index = -1;
    for (creature_datum *other = flock_boid_iterator_next(&boids); other; other = flock_boid_iterator_next(&boids)) {
      if ((creature_datum *)other == object)
        continue;
      boid_state *other_state = other->creature.ai_state_type == _ai_creature_state_flock ? (boid_state *)((char *)other + other->creature.ai_state_storage.offset) : 0;
      if (other_state->perched != 0)
        continue;
      real_point3d other_position;
      object_get_origin(boids.boid_index, &other_position);
      real_vector3d to_neighbor;
      vector_from_points3d(&position, &other_position, &to_neighbor);
      float distance = normalize3d(&to_neighbor);
      float neighbor_i = to_neighbor.i;
      bool visible;
      if (state->perched != 0) {
        visible = true;
      } else {
        float facing = ai_flocks_boid_dot(&to_neighbor, &object->object.forward);
        visible = facing > flock_cosine(definition->perception_angle);
      }
      if (!visible)
        continue;
      if (distance < neighbor_radius && distance > 0.0f) {
        float distance_squared = distance * distance;
        float weight = definition->alignment_scale / distance_squared;
        creature_datum *neighbor = (creature_datum *)other;
        alignment_weight += weight;
        alignment.i += neighbor->object.forward.i * weight;
        alignment.j += neighbor->object.forward.j * weight;
        alignment.k += neighbor->object.forward.k * weight;
        if (distance_squared < definition->avoidance_radius * definition->avoidance_radius) {
          float push = 1.0f - distance_squared / (definition->avoidance_radius * definition->avoidance_radius);
          push = PIN(push, 0.0f, 1.0f);
          float push_weight = definition->avoidance_scale * push;
          separation_weight += push_weight;
          float repel = -push_weight;
          separation.i += repel * neighbor_i;
          separation.j += repel * to_neighbor.j;
          separation.k += repel * to_neighbor.k;
        }
        neighbor_count++;
        average.x += other_position.x;
        ai_flocks_boid_add_yz(&average, &other_position);
      }
      if (distance < closest_distance) {
        closest_distance = distance;
        closest_position = other_position;
      }
    }
  }

  if (state->perched == 0) {
    union {
      real_point3d perlin_point;
      real_vector3d perlin_offset;
    };
    perlin_state_update(&state->perlin, definition->random_offset_scale, definition->random_offset_period_min,
        definition->random_offset_period_max, planar, &perlin_point);
    if (planar) {
      float magnitude = normalize3d(&perlin_offset);
      if (magnitude > 0.0f) {
        if (magnitude > ai_flocks_boid_force_limit)
          magnitude = ai_flocks_boid_force_limit;
        normalize3d(&perlin_offset);
        total_weight = magnitude;
        ai_flocks_vector_from_line3d(&velocity, &perlin_offset, magnitude, &velocity);
      }
    } else {
      ai_flocks_vector_from_line3d(&velocity, &perlin_offset, 1.0f, &velocity);
    }
  }
  if (state->perched == 0) {
    float boundary_weight;
    real_vector3d direction;
    bool pushed = false;
    boundary_force_bounding_volume(instance, &position, &boundary_weight, &direction, planar, &pushed);
    ai_flocks_vector_from_line3d(&velocity, &direction, boundary_weight, &velocity);
    total_weight += boundary_weight;
    if (pushed)
      object_set_position_direct(creature_index, &position, 0, 0, 0, false);
    if (boundary_weight > 0.0f) {
      boid_state_clamp_perlin(state, &direction);
    } else if (!planar) {
      velocity.k -= object->object.forward.k * definition->leveling_force_scale;
    }
  }
  real_vector3d direction;
  accumulate_danger_vector(flock, instance, definition, state, &position, &danger_weight, &direction, planar, &min_throttle);
  if (danger_weight > 0.0f) {
    total_weight += danger_weight;
    ai_flocks_vector_from_line3d(&velocity, &direction, danger_weight, &velocity);
    real_point3d *target = &state->perlin.random_offset;
    if (ai_flocks_boid_dot(target, &direction) < 0.0f)
      *target = *global_origin3d;
    real_point3d *previous = &state->perlin.previous_random_offset;
    if (ai_flocks_boid_dot(previous, &direction) < 0.0f)
      *previous = *global_origin3d;
  }
  if (neighbor_count > 0 && state->perched == 0 && total_weight < ai_flocks_boid_force_limit) {
    if (separation_weight + total_weight > ai_flocks_boid_force_limit)
      separation_weight = ai_flocks_boid_force_limit - total_weight;
    normalize3d(&separation);
    ai_flocks_vector_from_line3d(&velocity, &separation, separation_weight, &velocity);
    total_weight += separation_weight;
  }
  float reverse = -1.0f;
  bool attacking = false;
  if (state->target_object_index != -1 && state->perched == 0) {
    float attraction = 0.0f;
    real_point3d target_position;
    object_get_origin(state->target_object_index, &target_position);
    real_vector3d to_target;
    vector_from_points3d(&position, &target_position, &to_target);
    float distance = normalize3d(&to_target);
    float facing = ai_flocks_boid_dot(&object->object.forward, &to_target);
    if (facing < 0.0f || distance < 5.0f) {
      to_target.i *= reverse;
      to_target.j *= reverse;
      to_target.k *= reverse;
    }
    float range = definition->target_distance_max;
    float closeness;
    float inner = range * k_real_third;
    if (distance > inner)
    {
      closeness = (range - distance) / (range - inner);
      closeness = ((closeness <= 0.0f ? 0.0f : closeness) < 1.0f)
          ? MAX(closeness, 0.0f) : 1.0f;
    } else {
      closeness = 1.0f;
    }
    attraction = (definition->target_scale - ai_flocks_boid_target_minimum) * closeness + ai_flocks_boid_target_minimum;
    if (total_weight < ai_flocks_boid_force_limit) {
      if (attraction + total_weight > ai_flocks_boid_force_limit)
        attraction = ai_flocks_boid_force_limit - total_weight;
      normalize3d(&to_target);
      ai_flocks_vector_from_line3d(&velocity, &to_target, attraction, &velocity);
      total_weight += attraction;
    }
    if (facing > 0.96f) {
      float duration = definition->target_delay_time;
      float chance = definition->target_kill_chance;
      control.control_flags |= FLAG(_creature_control_shooting_bit);
      if (chance <= 0.0f)
        chance = 0.25f;
      if (duration <= 0.0f)
        duration = 0.5f;
      short attack_ticks = state->target_shooting_ticks + 1;
      attacking = true;
      state->target_shooting_ticks = attack_ticks;
      if (attack_ticks > ai_flocks_seconds_to_ticks_round(duration)) {
        float threshold = ai_chance_this_tick(chance);
        if ((float)ai_flocks_random_next(tls_random_seed()) * 1.5259022e-05f < threshold) {
          long target_index = state->target_object_index;
          if (target_index != -1) {
            creature_datum *target_object =
                (creature_datum *)object_get_and_verify_type(target_index, NONE);
            target_object->object.damage_flags |= FLAG(_object_die_act_of_god_bit);
            object_wake(target_index);
          }
        }
      }
    }
  }
  if (!attacking)
    state->target_shooting_ticks = 0;
  if (state->perched == 0) {
    if (neighbor_count > 0) {
      if (total_weight < ai_flocks_boid_force_limit) {
        if (alignment_weight + total_weight > ai_flocks_boid_force_limit)
          alignment_weight = ai_flocks_boid_force_limit - total_weight;
        normalize3d(&alignment);
        total_weight += alignment_weight;
        ai_flocks_vector_from_line3d(&velocity, &alignment, alignment_weight, &velocity);
        if (total_weight < ai_flocks_boid_force_limit) {
          float inverse = 1.0f / (float)neighbor_count;
          scale_point3d(&average, inverse, &average);
          real_vector3d to_center;
          vector_from_points3d(&position, &average, &to_center);
          float cohesion = definition->position_scale;
          float centroid_distance = normalize3d(&to_center);
          float cohesion_minimum = definition->position_min_radius;
          if (centroid_distance > cohesion_minimum) {
            if (centroid_distance < definition->position_max_radius)
              cohesion = (centroid_distance - cohesion_minimum) /
                  (definition->position_max_radius - cohesion_minimum) * cohesion;
            if (cohesion + total_weight > ai_flocks_boid_force_limit)
              cohesion = ai_flocks_boid_force_limit - total_weight;
            normalize3d(&to_center);
            ai_flocks_vector_from_line3d(&velocity, &to_center, cohesion, &velocity);
            total_weight += cohesion;
          }
          if (centroid_distance > definition->neighborhood_radius) {
            steering = definition->max_throttle;
          } else if (centroid_distance > half_radius) {
            steering = (definition->max_throttle - steering) * (centroid_distance - half_radius) /
                    (definition->neighborhood_radius - half_radius) + steering;
          }
        }
      }
    } else if (closest_distance < ai_flocks_boid_infinite_distance) {
      float cohesion = 0.0f;
      real_vector3d direction;
      direction.i = closest_position.x - position.x;
      direction.j = closest_position.y - position.y;
      direction.k = closest_position.z - position.z;
      normalize3d(&direction);
      cohesion = definition->position_scale;
      ai_flocks_vector_from_line3d(&velocity, &direction, cohesion, &velocity);
      steering = definition->max_throttle;
    } else {
      steering = definition->ave_throttle;
    }
  }
  short perch_target = state->sink_index;
  if (perch_target >= 0 && perch_target < instance->sink_count && state->perched == 0) {
    float pull = 0.0f;
    boid_perch_entry_b *target_entry = &instance->sinks[perch_target];
    real_vector3d to_perch;
    to_perch.i = target_entry->x - position.x;
    to_perch.j = target_entry->y - position.y;
    to_perch.k = target_entry->z - position.z;
    float perch_distance = normalize3d(&to_perch);
    if (perch_distance > 0.0f) {
      float radius = 1.0f;
      if (target_entry->radius > 0.0f)
        radius = target_entry->radius;
      if (perch_distance < radius) {
        state->erase = 1;
      } else {
        pull = definition->sink_scale;
        if (total_weight < ai_flocks_boid_force_limit) {
          if (pull + total_weight > ai_flocks_boid_force_limit)
            pull = ai_flocks_boid_force_limit - total_weight;
          normalize3d(&to_perch);
          ai_flocks_vector_from_line3d(&velocity, &to_perch, pull, &velocity);
          total_weight += pull;
        }
      }
    }
  }
  steering = MAX(steering, min_throttle);
  throttle.i = PIN(steering, reverse, 1.0f);
  if (planar) {
    throttle.k = 0.0f;
    velocity.k = 0.0f;
  }
  float maximum_speed = definition->weight_movement_threshold;
  bool moving;
  if (state->moving != 0)
    moving = total_weight >= maximum_speed * 0.7f;
  else
    moving = total_weight > maximum_speed;
  if (moving) {
    if (normalize3d(&velocity) == 0.0f)
      object_get_orientation(creature_index, &velocity, 0);
    state->moving = 1;
    state->perched = 0;
  } else {
    throttle = *global_zero_vector3d;
    object_get_orientation(creature_index, &velocity, 0);
    state->moving = 0;
    if (state->want_to_move_ticks > 0) {
      state->want_to_move_ticks--;
      if (state->want_to_move_ticks == 0)
        state->perched = 0;
    } else if (state->perched != 0 && closest_distance < ai_flocks_boid_infinite_distance) {
      float radius = definition->neighborhood_radius;
      state->want_to_move_ticks++;
      if (radius < ai_flocks_boid_radius_epsilon)
        radius = 10.0f;
      float delay = closest_distance / radius;
      if (delay <= 0.0f)
        delay = 0.0f;
      state->want_to_move_ticks = (short)ai_flocks_seconds_to_ticks_round(delay);
    }
  }
  ai_flocks_boid_set_control(state->perched, &throttle, &velocity, &control);
  generate_up_vector3d(&velocity, &control.up);
  creature_set_actively_controlled(creature_index, true);
  ((creature_datum *)object_get_and_verify_type(creature_index, NONE))->creature.control_data = control;
}

extern "C" {
t_ai_flocks_allocation_manager g_ai_flocks_allocator;
}

