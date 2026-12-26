// ailibxbox/actor_firing_position.obj: from the records 0xb8238 0xc5078 0xcb690 0xcb988 0xcc190 0x11ac08 0x11ad78 0x11ae50 0x11bbc8 0x11bde8 0x11bf10 0x11c130 0x11c330 0x11c3c0 0x11c3d0 0x11c3e0 0x11d998 0x11e740 0x5160a8 0x54fe00 0x55e3b8 0x55ecb8 0x55f030 0x55f160 0x55f1b8 0x55f288 0x55f5f8 0x55f7e0 0x55f920 0x55fc38 0x55fcb0 0x55fe30 0x5603f0 0x560940 0x560ea0 0x560fd0 0x5611c0 0x561330 0x5613e8 0x561490 0x561548 0x561630 0x5616c0 0x561748 0x561800 0x5618e8 0x561b00 0x561bb8 0x561cd0 0x5621a0 0x5622d8 0x562330 0x562410 0x562508 0x562630 0x5626b0
// @compiler xdk6130
// @flags /TP /O2 /Oc
// @address 0xc8020 ?actor_check_firing_position@@YAXJ@Z
// @tu0-address 0x5611c0 ?post_evaluator_hide@@YA_NJPAUfiring_position_evaluation_context@@PAUfiring_position@@@Z
// @address 0xd4e98 firing_position_ref_get_definition
// @address 0x12c288 firing_position_ref_hash_function
// @address 0x57c4c0 firing_position_get_owner


#include "ai/squad_data.h"
#include "cseries/long_sort.h"
#include "ai/path_state_types.h"
#include "ai/character_behavior_properties.h"
#include "ai/character_weapon_properties.h"
#include "ai/actor_type_flood_types.h"
#include "objects/object_reference_types.h"
#include "ai/actor_firing_position.h"
#include "memory/data_types.h"
#include "objects/object_placement.h"
#include "memory/data.h"
#include "memory/datum_index.h"
#include "math/real_math_types.h"
#include "math/real_math.h"
#include "math/matrix_math_types.h"
#include "math/random_math_range.h"
#include "ai/sector_ref.h"
#include "objects/object_datum.h"
#include "ai/ai_point3d.h"
#include "game/game_time_types.h"
#include <float.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "ai/actor_datum.h"
#include "ai/actors.h"
#include "motor/motor_animation.h"
#include "objects/objects.h"
#include "ai/actor_dynamic_firing_position.h"
#include "ai/actor_perception.h"
#include "ai/ai.h"
#include "ai/behavior.h"
#include "ai/objectives.h"
#include "ai/path.h"
#include "ai/path_obstacles.h"
#include "ai/props.h"
#include "ai/sector.h"
#include "tag_files/tag_types.h"
#include "ai/firing_position_definition.h"
#include "ai/sector_analysis.h"
#include "ai/squads.h"
#include "memory/hashtable.h"
#include "memory/hashtable_types.h"
#include "memory/tls_data_arrays.h"
#include "memory/tls_globals.h"
#include "ai/actor_globals.h"
#include "ai/Zone.h"
#include "ai/squad_leader.h"
#include "ai/path_state.h"
#include "ai/path_obstacle_types.h"
#include "ai/pathfinding_collision.h"
#include "ai/prop_datum.h"
#include "ai/clump_datum.h"
#include "game/player_types.h"
#include "ai/actor_type_pureform.h"
#include "ai/character_definitions.h"
#include "ai/pathfinding_utilities.h"
#include "ai/combat_range.h"
#include "ai/pathfinding_geometry.h"
#include "ai/firing_position_ref.h"
#include "ai/squad_types.h"
#include "ai/ai_player.h"
#include "ai/task_actor_iterator_types.h"
#include "ai/pathfinding_mode_types.h"
#include "ai/pathfinding_sector_types.h"
#include "game/game_types.h"
#include "ai/ai_scenario_definitions.h"
#include "cache/cache_files.h"
#include "game/game_allegiance.h"
#include "ai/special_movement_types.h"
#include "ai/ai_reference_frame.h"
#include "scenario/scenario_tag.h"
#include "scenario/scenario.h"
#include "ai/pureform_types.h"
#include "ai/prop_ref_datum.h"
#include "ai/prop_state.h"
#include "ai/pathfinding_data.h"
#include "ai/objective_definitions.h"
#include "scenario/scenario_structure_bsp_reference.h"
#include "ai/actor_firing_position_hash.h"
#include "ai/actor_firing_position_queries.h"
#include "ai/firing_position_ref_inline.h"
#include "ai/character_properties_types.h"
#include "ai/path_result.h"
#include "ai/actor_destination.h"
#include "math/real_math_constants.h"
#include "math/real_math_inline_normalize.h"
#include "ai/actor_firing_position_evaluation_inline.h"
#include "ai/squad_area_iterator.h"
#include "units/unit_types.h"
#include "structures/structure_bsp_tag.h"
#include "ai/path_types.h"
#include "objects/object_velocity_queries.h"
#include "tag_files/string_ids.h"
#include "units/bipeds.h"
#include "units/motor_request.h"

struct pre_evaluator_table_entry {
 short evaluation_mode_mask;
 void (*evaluation_function)(long actor_index, firing_position_evaluation_context *context, short count, firing_position *positions);
};
struct post_evaluator_table_entry {
 short evaluation_mode_mask;
 bool (*evaluation_function)(long actor_index, firing_position_evaluation_context *context, firing_position *position);
};
struct relocate_unit_index { unsigned long value; };

// Complete 0x584-byte dynamic firing set, shared by both lookup paths.
typedef char dynamic_firing_set_size[(sizeof(dynamic_firing_set_datum) == 0x584) ? 1 : -1];
typedef char dynamic_firing_set_firing_positions_offset[(offsetof(dynamic_firing_set_datum, firing_positions) == 0x44) ? 1 : -1];

firing_position_ref FP_REF_NONE = { -1, -1 };
firing_position_ref FP_REF_CURRENT = { -2, -1 };
// @address 0x8e69b1 global_current_firing_position_definition_valid
bool global_current_firing_position_definition_valid;
// @address 0x8c3edc ?global_current_firing_position_definition@@3Ufiring_position_definition@@A
firing_position_definition global_current_firing_position_definition;
// @address 0x8e69b8 ?global_temporary_sort_firing_position_count@@3FA
short global_temporary_sort_firing_position_count;
// @address 0x8e69bc ?global_temporary_sort_firing_position_array@@3PBUfiring_position@@B
const firing_position *global_temporary_sort_firing_position_array;
/* Takes a two-short handle by value and returns its first short's low byte scaled by 4. */
struct s_firing_position_hash_search_result { int *ptr; };

static __forceinline actor_datum *actor_firing_position_check_get(long actor_index)
{
 return &((actor_datum *)actor_data->data)[datum_index_to_absolute_index(actor_index)];
}
static __forceinline bool actor_firing_position_path_executing(long actor_index)
{
 actor_datum *actor = actor_firing_position_check_get(actor_index);
 bool result = false;
 if (actor->path.valid && actor->path_status == _path_status_executing) result = true;
 return result;
}
static __forceinline bool actor_firing_position_path_is_current(long actor_index)
{
 actor_datum *actor = actor_firing_position_check_get(actor_index);
 bool result = false;
 if (actor->destination_orders.m_destination_type == _destination_firing_position)
  result = actor->destination_orders.m_firing_position.value == actor->current_position_index_value;
 return result;
}
void actor_check_firing_position(long actor_index)
{
 actor_datum *actor = actor_firing_position_check_get(actor_index);
 if (!fp_ref_equals(actor->current_position_index, FP_REF_NONE) && !actor_at_firing_position(actor_index) &&
     (!actor_firing_position_path_executing(actor_index) || !actor_firing_position_path_is_current(actor_index))) {
  actor_discard_firing_position(actor_index, actor->current_position_index, false);
  actor_set_current_firing_position(actor_index, FP_REF_NONE.value);
 }
}

firing_position_definition *firing_position_ref_get_definition(firing_position_ref ref)
{
  firing_position_definition *result = 0;
  if (!fp_ref_equals(ref, FP_REF_NONE)) {
    if ((ref.source_index & 0x8000) && !fp_ref_equals(ref, FP_REF_CURRENT)) {
      s_data_array *data = dynamic_firing_set_data;
      long block_index = ref.source_index & 0x7fff;
      long index = ref.firing_position_index;
      if (block_index != -1 && block_index >= 0 && block_index < data->count) {
        dynamic_firing_set_datum *block = (dynamic_firing_set_datum *)(data->data + data->size * block_index);
        if (block->identifier != 0 && index >= 0 && index < block->position_count &&
            ((1 << (index & 31)) & block->initialized.get_bits_direct()[index >> 5]))
          result = &block->firing_positions[index];
      }
    } else if (fp_ref_equals(ref, FP_REF_CURRENT)) {
      if (global_current_firing_position_definition_valid)
        result = &global_current_firing_position_definition;
    } else {
      long index = ref.firing_position_index;
      zone_definition *block = &((zone_definition *)global_scenario->ai_zones.address)[(unsigned short)ref.source_index];
      if (index >= 0 && index < block->firing_points.count)
        result = &((firing_position_definition *)block->firing_points.address)[index];
    }
  }
  return result;
}

bool area_valid_firing_positions(short zone_index, short area_index, firing_position_ref firing_position_index) {
 bool result = false;
 if ((firing_position_index.source_index & 0x8000) == 0 && !fp_ref_equals(firing_position_index, FP_REF_CURRENT) &&
     zone_index != -1 && area_index != -1 && zone_index == firing_position_index.source_index) {
  zone_definition *zone = &((zone_definition *)global_scenario->ai_zones.address)[(unsigned short)zone_index];
  area_definition *area = &((area_definition *)zone->areas.address)[area_index];
  result = firing_position_index.firing_position_index >= area->starting_index &&
           firing_position_index.firing_position_index < area->starting_index + area->count;
 }
 return result;
}
// @address 0x12c1f8 hash_table_insert
// takes a node off the free list, stores its key, hash and value, and links it at the head of its bucket


// @address 0x12bff8 consider_firing_position
extern "C" bool consider_firing_position(long actor_index, actor_datum *actor, firing_position_ref fp_ref, firing_position_evaluation_context
    *evaluation_context)
{
    bool tr30;
    tr30 = 1;
    firing_position_definition *definition;
    definition = firing_position_ref_get_definition(fp_ref);
    if (definition != 0 && (short)definition->cluster_index != -1) {
        if (evaluation_context != 0) {
            if (evaluation_context->flying == 0 && evaluation_context->allow_flying == 0 &&
                (definition->sector_ref == NONE ||
                 ((definition->flags & FLAG(_firing_position_ground_bit)) == 0 && (definition->flags & FLAG(_firing_position_perch_bit)) == 0))) {
                tr30 = 0;
            } else {
                tr30 = _rotl((unsigned short)definition->flags, 32 - _firing_position_perch_bit) & 1;
                if (evaluation_context->perch_only == 0) {
                    if (evaluation_context->allow_perch != 0) {
                        tr30 = 1;
                    } else {
                        tr30 = tr30 == 0;
                    }
                }
            }
            if ((unsigned int)tr30 != 0 && actor->pathfinding_location_valid != 0) {
                tr30 = (unsigned char)ai_reference_frames_isolated(actor->pathfinding_point.m_reference_frame, (unsigned
                    short)definition->position.m_reference_frame) == 0;
            }
            if ((unsigned int)tr30 != 0) {
                int tr3;
                tr3 = firing_position_get_owner(fp_ref.value);
                if (tr3 != actor_index && tr3 != -1) {
                    actor_datum *owner;
                    owner = &((actor_datum *)actor_data->data)[datum_index_to_absolute_index(tr3)];
                    if (owner->team_index == actor->team_index) {
                        real_point3d point;
                        ::ai_point_get_position(&definition->position, &point);
                        float tf0;
                        tf0 = point.x - owner->position.body_position.x;
                        float tf13;
                        tf13 = point.z - owner->position.body_position.z;
                        float tf12;
                        tf12 = point.y - owner->position.body_position.y;
                        float tf11;
                        tf11 = point.x - actor->position.body_position.x;
                        float tf9;
                        tf9 = point.y - actor->position.body_position.y;
                        float tf10;
                        tf10 = point.z - actor->position.body_position.z;
                        tf0 = sqrt(tf12 * tf12 + (tf13 * tf13 + tf0 * tf0));
                        if (tf0 < 1.0f) {
                            tr30 = 0;
                        } else if (tf0 < sqrt(tf9 * tf9 + (tf10 * tf10 + tf11 * tf11)) * 2.0f) {
                            tr30 = 0;
                        }
                    } else {
                        tr30 = 0;
                    }
                }
            }
        }
    } else {
        tr30 = 0;
    }
    return tr30;
}
extern "C" bool hash_table_insert(s_hash_table *table, void *key, void *value)
{
  bool result = false;
  if (table->free_list != 0) {
    unsigned long hash = table->hash_function(key);
    s_hash_table_bucket *node = table->free_list;
    unsigned long index = hash % table->number_of_buckets;
    table->free_list = node->next;
    node->key = key;
    node->hash = hash;
    memcpy(node + 1, value, table->user_data_size);
    node->next = table->buckets[index];
    table->buckets[index] = node;
    result = true;
  }
  return result;
}
// @address 0x12c298 ?firing_position_ref_hash_compare@@YA_NPBX0@Z
bool firing_position_ref_hash_compare(const void *key1, const void *key2)
{
  return key1 == key2;
}
extern "C" int firing_position_ref_hash_function(firing_position_ref ref)
{
  return ((unsigned short)ref.firing_position_index << 2) & 0x3fc;
}

bool actor_firing_position_discarded(long actor_index, firing_position_ref firing_position_index) {
 actor_datum *actor = actor_firing_position_check_get(actor_index);
 bool result = false;
 if (!fp_ref_equals(firing_position_index, FP_REF_NONE) && !fp_ref_equals(firing_position_index, FP_REF_CURRENT)) {
  for (short index = 0; index < 4; index++) {
   if (fp_ref_equals(firing_position_index, actor->firing_positions[index].index)) { result = true; break; }
  }
 }
 return result;
}
void actor_clear_discarded_firing_positions(long actor_index, bool clear_temporary_only) {
 actor_datum *actor = actor_firing_position_check_get(actor_index);
 actor->current_discarded_firing_positions_entry = 3;
 for (short index = 0; index < 4; index++) {
  actor->firing_positions[index].index = FP_REF_NONE;
 }
}
void actor_discard_firing_position(long actor_index, firing_position_ref firing_position_index, bool temporary) {
 if (!fp_ref_equals(firing_position_index, FP_REF_NONE)) {
  actor_datum *actor = actor_firing_position_check_get(actor_index);
  actor_discarded_firing_position *discarded = actor->firing_positions;
  bool add = true;
  for (short index = 0; index < 4; index++) {
   if (fp_ref_equals(firing_position_index, discarded[index].index)) {
    add = false;
    if (!temporary) discarded[index].temporary = false;
   }
  }
  if (add) {
   actor->current_discarded_firing_positions_entry = (short)((actor->current_discarded_firing_positions_entry + 1) % 4);
   discarded[actor->current_discarded_firing_positions_entry].temporary = temporary;
   discarded[actor->current_discarded_firing_positions_entry].index = firing_position_index;
  }
 }
}
static __forceinline actor_datum *firing_position_current_actor_get(long actor_index)
{
    return (actor_datum *)(actor_data->data + (datum_index_to_absolute_index(actor_index)) * sizeof(actor_datum));
}
// @address 0x57c398 actor_set_current_firing_position
extern "C" void actor_set_current_firing_position(int actor_index, int fpindex)
{
    actor_datum *actor = firing_position_current_actor_get(actor_index);
    if (!fp_ref_equals(actor->current_position_index, FP_REF_NONE))
        ::hash_table_remove((s_hash_table *)g_actor_firing_position_hash, (const void *)(uintptr_t)actor->current_position_index_value);
    if (fpindex != FP_REF_NONE.value) {
        int prev_owner_index[2];
        prev_owner_index[0] = -1;
        s_firing_position_hash_search_result out;
        out.ptr = &prev_owner_index[1];
        s_hash_table *table = g_actor_firing_position_hash;
        char *entry = (char *)((s_hash_table_bucket *)::hash_table_find_internal((s_hash_table *)table, (const void *)(uintptr_t)fpindex));
        if (entry && out.ptr - 1 != 0)
            memcpy(out.ptr - 1, entry + 12, table->user_data_size);
        if (prev_owner_index[0] != -1) {
            actor_datum *prev_owner = firing_position_current_actor_get(prev_owner_index[0]);
            prev_owner->current_position_index = FP_REF_NONE;
            table = g_actor_firing_position_hash;
            entry = (char *)((s_hash_table_bucket *)::hash_table_find_internal((s_hash_table *)table, (const void *)(uintptr_t)fpindex));
            if (entry)
                memcpy(entry + 12, &actor_index, table->user_data_size);
        } else {
            hash_table_insert(g_actor_firing_position_hash, (void *)(uintptr_t)fpindex, (void *)&actor_index);
        }
    }
    actor->current_position_index_value = fpindex;
    actor->proxy_valid = 0;
}
int firing_position_get_owner(int fp_ref)
{
  s_hash_table *state = g_actor_firing_position_hash;
  int local[2];
  local[0] = -1;
  int result = -1;
  s_firing_position_hash_search_result out;
  out.ptr = &local[1];
  char *entry = (char *)((s_hash_table_bucket *)::hash_table_find_internal((s_hash_table *)state, (const void *)(uintptr_t)fp_ref));
  if (entry != 0 && out.ptr - 1 != 0) {
    memcpy(out.ptr - 1, entry + 12, state->user_data_size);
    result = local[0];
  }
  return result;
}


struct path_state;
static __forceinline void actor_firing_position_direction_construct(c_ai_direction *direction)
{
 memset(direction, 0, sizeof(*direction));
}
static __forceinline void actor_firing_position_action_construct(c_ai_action *action)
{
 actor_firing_position_direction_construct(&action->m_alignment);
 memset(action, 0, sizeof(*action));
}
static __forceinline void actor_firing_position_orders_construct(c_destination_orders *orders)
{
 actor_firing_position_action_construct(&orders->m_destination_action);
 memset(orders, 0, sizeof(*orders));
}
static __forceinline bool actor_firing_position_perch(c_destination_orders *orders, long actor_index, real_vector3d *anchor_alignment)
{
 bool result = false;
 if (orders->m_destination_type != _destination_none) {
  orders->m_destination_action.m_ai_action = _ai_action_none;
  c_path_destination destination;
  if (orders->to_raw(actor_index, &destination, 0)) {
   orders->m_destination_action.m_ai_action = _ai_action_perch;
   orders->m_destination_action.m_point_valid = true;
   orders->m_destination_action.m_point = destination.m_point;
   orders->m_destination_action.m_alignment.m_type = _ai_direction_vector;
   orders->m_destination_action.m_alignment.m_vector = *anchor_alignment;
   orders->m_flags.m_storage |= FLAG(_destination_action_valid_bit);
  }
 }
 return result;
}
// @address 0x12e610 ?actor_change_firing_position@@YA?AUfiring_position_ref@@JU1@PAUfiring_position@@JPAUpath_state@@_N@Z
firing_position_ref actor_change_firing_position(
    long actor_index, firing_position_ref firing_position_index, firing_position *runtime_firing_position, long previous_owner, path_state *cached_path_state, bool pathfind)
{
 actor_datum *actor = &((actor_datum *)actor_data->data)[datum_index_to_absolute_index(actor_index)];
 if (fp_ref_equals(firing_position_index, FP_REF_NONE)) {
  actor_move_halt(actor_index);
  actor_set_current_firing_position(actor_index, FP_REF_NONE.value);
 } else {
  if (!fp_ref_equals(actor->current_position_index, FP_REF_NONE) && !fp_ref_equals(actor->current_position_index, firing_position_index))
      actor_discard_firing_position(actor_index, actor->current_position_index, true);
  if (previous_owner != -1 && datum_try_and_get(actor_data, previous_owner)) {
   actor_move_halt(previous_owner);
   actor_set_current_firing_position(previous_owner, FP_REF_NONE.value);
  }
  if (!fp_ref_equals(actor->current_position_index, firing_position_index)) {
   actor_set_current_firing_position(actor_index, firing_position_index.value);
   actor->current_position_found_outside_range = cached_path_state == 0;
  }
  if (pathfind) {
   firing_position_definition *definition = firing_position_ref_get_definition(firing_position_index);
   bool result = false;
   if (definition) {
    c_destination_orders orders;
    actor_firing_position_orders_construct(&orders);
    result = orders.to_firing_position(firing_position_index);
    firing_position *corner = runtime_firing_position;
    if (result && runtime_firing_position && corner->cornering_type != _action_corner_none) {
     if (orders.corner(actor_index, &corner->marker_point, &corner->marker_alignment, corner->cornering_type, corner->cornering_open)) {
      actor->proxy_point = corner->marker_point;
      actor->proxy_valid = true;
     }
    } else if (definition->flags & FLAG(_firing_position_perch_bit)) {
     character_movement_properties *movement = character_definition_movement_properties_get(actor->character_definition_index);
     if (movement && movement->flags & FLAG(_character_movement_has_flying_mode)) {
      real_vector3d normal;
      if (firing_position_get_normal(definition, &normal)) actor_firing_position_perch(&orders, actor_index, &normal);
     }
    }
    if (result) result = actor_move(actor_index, &orders, cached_path_state);
   }
   if (!result) actor_set_current_firing_position(actor_index, FP_REF_NONE.value);
  }
 }
 return actor->current_position_index;
}

// @rdata 0x82032ef4
static const float actor_firing_position_leader_score = 20.0f;
static __forceinline actor_datum *actor_firing_position_leader_datum_get(s_data_array *array, long index)
{
    return (actor_datum *)(array->data + (datum_index_to_absolute_index(index)) * sizeof(actor_datum));
}
static __forceinline real_vector2d *actor_firing_position_leader_vector_from_points(
    const real_point3d *a, const real_point3d *b, real_vector2d *v)
{
    v->i = b->x - a->x;
    v->j = b->y - a->y;
    return v;
}
static __forceinline float actor_firing_position_leader_magnitude_squared(const real_vector2d *v) { return v->i * v->i + v->j * v->j; }
static __forceinline float actor_firing_position_leader_distance(const real_point3d *a, const real_point3d *b)
{
    real_vector2d v;
    actor_firing_position_leader_vector_from_points(a, b, &v);
    return sqrtf(actor_firing_position_leader_magnitude_squared(&v));
}
enum
{
    _evaluation_type_preference = 0,
    _evaluation_type_avoidance,
    _evaluation_type_sum,
    k_evaluation_type_count
};

static __forceinline void actor_firing_position_leader_evaluate(firing_position *position, float value, short type)
{
    if (type == _evaluation_type_preference)
        position->preference += value;
    else if (type == _evaluation_type_avoidance)
        position->avoidance -= value;
}
// @address 0x578e98 ?pre_evaluator_leader_dist@@YAXJPAUfiring_position_evaluation_context@@FPAUfiring_position@@@Z
void pre_evaluator_leader_dist(long actor_index, firing_position_evaluation_context *evaluation_context, short firing_position_count, firing_position *firing_positions)
{
 actor_datum *actor = actor_firing_position_leader_datum_get(actor_data, actor_index);
 character_general_properties *properties =
     (character_general_properties *)character_definition_general_properties_get(actor->character_definition_index);
 if (actor->root_vehicle_index == -1 && (!properties || !(properties->flags & FLAG(_character_general_leader_independent_bit))) &&
     (evaluation_context->standing == _actor_standing_follower || evaluation_context->standing == _actor_standing_peer)) {
#if defined(_XBOX) && !defined(__clang__)
  // match: 0x578e98: the 8.0f default and the k_real_zero_storage compare share one r31 base (+0x3f64 and +0); a literal takes its own lis and frees r31
  float leader_distance = (&k_real_zero_storage)[4057];
#else
  float leader_distance = 8.0f;
#endif
  long leader_index = squad_get_leader((short)actor->squad_index);
  if (properties && properties->absolute_max_dist_from_leader > k_real_zero_storage) leader_distance = properties->absolute_max_dist_from_leader;
  real_point3d destination;
  actor_get_destination(leader_index, &destination);
  short index = 0;
  firing_position *position;
  float distance;
  for (position = firing_positions; index < firing_position_count; index++, position++) {
   if (position->valid) {
    distance = actor_firing_position_leader_distance(&position->world_position, &destination);
    if (distance > leader_distance) actor_firing_position_leader_evaluate(position, actor_firing_position_leader_score, _evaluation_type_avoidance);
   }
  }
 }
}
// @address 0x578fc8 ?pre_evaluator_cornering@@YAXJPAUfiring_position_evaluation_context@@FPAUfiring_position@@@Z
void pre_evaluator_cornering(long actor_index, firing_position_evaluation_context *evaluation_context, short firing_position_count, firing_position *firing_positions)
{
  if (evaluation_context->allow_cornering == 0) return;
  if (firing_position_count <= 0) return;
  for (short index = 0; index < firing_position_count; index++, firing_positions++) {
    if (firing_positions->cornering_type != _action_corner_none) firing_positions->preference += 2.5f;
  }
}
static __forceinline void actor_firing_position_add_evaluation(
    firing_position_evaluation_context *context, firing_position *position, float evaluation, short type, bool negative)
{
 if(!negative) position->preference+=evaluation;
}
static __forceinline void actor_firing_position_uncover_add_evaluation(
    firing_position_evaluation_context *context, firing_position *position, float evaluation, short type, bool negative)
{
 if (!negative) {
  float &score = position->preference;
  score = evaluation + score;
 }
}
// @address 0x579020 ?pre_evaluator_uncover@@YAXJPAUfiring_position_evaluation_context@@FPAUfiring_position@@@Z
void pre_evaluator_uncover(long actor_index, firing_position_evaluation_context *evaluation_context, short firing_position_count, firing_position *firing_positions)
{
  firing_position *position = firing_positions;
  for (short index = 0; index < firing_position_count; index++, position++) {
    if (position->valid) {
      if (position->path_distance_to_target < (float)evaluation_context->target_distance_min || position->path_closest_approach_to_target < (float)evaluation_context->target_distance_min) continue;
      float evaluation = 0.0f;
      if ((float)evaluation_context->target_distance_max <= 0.0f || position->path_distance_to_target < (float)evaluation_context->target_distance_max) {
        evaluation = 20.0f;
      } else {
        float distance = (float)evaluation_context->target_distance_max + 20.0f - position->path_distance_to_target;
        if (distance > 0.0f) evaluation = distance;
      }
      actor_firing_position_uncover_add_evaluation(evaluation_context, position, evaluation, 4, false);
    }
  }
}
// @address 0x579460 ?pre_evaluator_hint_plane@@YAXJPAUfiring_position_evaluation_context@@FPAUfiring_position@@@Z
// match: noalias declaration preserves caller live registers
static __forceinline float actor_firing_position_hint_dot(const real_vector3d *a, const real_vector3d *b) {
 return a->i * b->i + a->j * b->j + a->k * b->k;
}
void pre_evaluator_hint_plane(long actor_index, firing_position_evaluation_context *evaluation_context, short firing_position_count, firing_position *firing_positions)
{
 firing_position_evaluation_context *hint_context = evaluation_context;
 if (hint_context->has_target && hint_context->target_has_hint_vector) {
  firing_position *position = firing_positions;
  for (short index = 0; index < firing_position_count; index++, position++) {
   if (position->valid) {
    bool negative = hint_context->target_vector_avoid;
    real_vector3d direction;
    if (!negative && hint_context->find_path_direction_from_target) direction = position->path_direction_from_target;
    else direction = position->direction_from_target;
    direction.k = 0.0f;
    normalize3d(&direction);
    float alignment = actor_firing_position_hint_dot(&hint_context->target_hint_vector, &direction);
    alignment = MIN(MAX(alignment, 0.0f), 1.0f);
    float threshold = negative ? 0.5f : 0.8660254f;
    float fraction = alignment / threshold;
    fraction = MIN(MAX(fraction, 0.0f), 1.0f);
    float score = fraction * 2.0f;
    if (alignment > threshold) score += MIN(MAX((alignment - threshold) / (1.0f - threshold), 0.0f), 1.0f) * 8.0f;
    if (negative) position->avoidance -= score * 2.0f;
    else position->preference += score;
   }
  }
 }
}
// Each iteration evaluates one complete firing_position candidate.
// @address 0x579648 ?pre_evaluator_panic@@YAXJPAUfiring_position_evaluation_context@@FPAUfiring_position@@@Z
void pre_evaluator_panic(long actor_index, firing_position_evaluation_context *evaluation_context, short firing_position_count, firing_position *firing_positions)
{
    firing_position *position = firing_positions;
    for (short i = 0; i < firing_position_count; i++, position++) {
        if (position->valid) {
            float panic_score = 0.0f;
            // match: 0x579648: the zero branch keeps the bge-then-b pair and loads target_distance before the fmr of 0.0f
            if (position->path_distance_from_actor < evaluation_context->panic_minimum_distance) {
                panic_score = 0.0f;
            } else {
                float double_panic_distance = evaluation_context->panic_minimum_distance * 2.0f;
                if (position->path_distance_from_actor < double_panic_distance) {
                    panic_score = (position->path_distance_from_actor - evaluation_context->panic_minimum_distance) / evaluation_context->panic_minimum_distance * 8.0f;
                } else if (position->path_distance_from_actor < evaluation_context->maximum_allowable_range) {
                    panic_score = (evaluation_context->maximum_allowable_range - position->path_distance_from_actor) * 8.0f /
                        (evaluation_context->maximum_allowable_range - double_panic_distance);
                }
            }
            position->preference += panic_score;
            if (position->leader_area && evaluation_context->standing == _actor_standing_follower) {
                position->preference += 8.0f;
            }
            if (evaluation_context->has_target) {
                float danger_distance_squared = position->linear_distance_squared_to_target;
                float danger_score;
                if (danger_distance_squared < evaluation_context->panic_minimum_target_distance * evaluation_context->panic_minimum_target_distance) {
                    danger_score = 0.0f;
                } else if (danger_distance_squared < evaluation_context->panic_ideal_target_distance * evaluation_context->panic_ideal_target_distance) {
                    danger_score = (sqrt(danger_distance_squared) - evaluation_context->panic_minimum_target_distance) * 10.0f /
                        (evaluation_context->panic_ideal_target_distance - evaluation_context->panic_minimum_target_distance);
                } else {
                    danger_score = 10.0f;
                }
                position->preference += danger_score;
            }
        }
    }
}

// @rdata 0x820266e0
static const float actor_firing_position_guard_near_score = 8.0f;
// @rdata 0x8202b658
static const float actor_firing_position_guard_plane_score = 12.0f;
// @rdata 0x820242c0
static const float actor_firing_position_guard_concealment_score = 5.0f;
// @rdata 0x82021784
static const float actor_firing_position_guard_maximum = 3.402823466e+38F;
// @rdata 0x82022080
static const float actor_firing_position_guard_minimum = -3.402823466e+38F;
static __forceinline float actor_firing_position_guard_sine(float angle)
{
 return (float)sin((double)angle);
}
static __forceinline float actor_firing_position_guard_cosine(float angle)
{
 return (float)cos((double)angle);
}
static __forceinline float actor_firing_position_guard_dot(const real_point3d *a, const real_vector3d *b)
{
 return (a->k * b->k + a->i * b->i) + a->j * b->j;
}
static __forceinline real_vector3d *actor_firing_position_guard_direction(real_vector3d *vector, float angle)
{
 float j = actor_firing_position_guard_sine(angle);
 float i = actor_firing_position_guard_cosine(angle);
 vector->j = j;
 vector->k = 0.0f;
 vector->i = i;
 return vector;
}
enum
{
    _evaluator_pathfinding = 0,
    _evaluator_preferred_group,
    _evaluator_pursuit_walkdistance,
    _evaluator_pursuit_targetdistance,
    _evaluator_pursuit_targethint,
    _evaluator_pursuit_visible,
    _evaluator_pursuit_examined_us,
    _evaluator_pursuit_examined_total,
    _evaluator_pursuit_available,
    _evaluator_panic_walkdistance,
    _evaluator_panic_targetdistance,
    _evaluator_panic_closetotarget,
    _evaluator_guard_walkdistance,
    _evaluator_attack_weaponrange,
    _evaluator_attack_idealrange,
    _evaluator_attack_visible,
    _evaluator_attack_dangerousenemy,
    _evaluator_combatmove_walkdistance,
    _evaluator_combatmove_lineoffire,
    _evaluator_hide_cover,
    _evaluator_hide_exposed,
    _evaluator_uncover_pre_evaluate,
    _evaluator_uncover_visible,
    _evaluator_uncover_blocked,
    _evaluator_previously_discarded,
    _evaluator_danger_zone,
    _evaluator_move_into_danger_zone,
    _evaluator_3d_path_available,
    _evaluator_point_avoidance,
    _evaluator_point_preference,
    _evaluator_directional_driving,
    _evaluator_favor_former_firing_position,
    _evaluator_hide_pre_evaluation,
    _evaluator_pursuit,
    _evaluator_pursuit_area_discarded,
    _evaluator_flag_preferences,
    _evaluator_perch_preferences,
    _evaluator_combatmove_lineoffire_occluded,
    _evaluator_attack_same_frame_of_reference,
    _evaluator_wall_leanable,
    _evaluator_cover_near_friends,
    _evaluator_combat_move_near_follow_unit,
    _evaluator_goal_preferences,
    _evaluator_hint_plane,
    _evaluator_postsearch_prefer_original,
    _evaluator_leadership,
    _evaluator_flee_to_leader,
    _evaluator_goal_points_only,
    _evaluator_attack_leader_distance,
    _evaluator_too_far_from_leader,
    _evaluator_guard_preference,
    _evaluator_guard_wall_preference,
    _evaluator_obstacle,
    _evaluator_facing,
    _evaluator_hide_equipment,
    k_evaluator_count
};

// @address 0x579788 ?pre_evaluator_guard@@YAXJPAUfiring_position_evaluation_context@@FPAUfiring_position@@@Z
void pre_evaluator_guard(long actor_index, firing_position_evaluation_context *evaluation_context, short firing_position_count, firing_position *firing_positions)
{
 short index;
 firing_position *position;
 if (evaluation_context->maximum_allowable_range > 0.0f) {
  for (index = 0, position = firing_positions; index < firing_position_count; index++, position++) {
   if (position->valid) {
    float evaluation = actor_firing_position_guard_near_score * (1.0f - position->path_distance_from_actor / evaluation_context->maximum_allowable_range);
    evaluation = MAX(evaluation, 0.0f);
    actor_firing_position_add_evaluation(evaluation_context, position, evaluation, _evaluator_guard_walkdistance, false);
   }
  }
 }
 if (evaluation_context->facing_preference_valid) {
  for (index = 0, position = firing_positions; index < firing_position_count; index++, position++) {
   if (position->valid) {
    real_vector3d direction;
    actor_firing_position_guard_direction(&direction, position->definition->yaw);
    float facing_x = position->direction_from_target.i;
    float facing_y = position->direction_from_target.j;
    float facing_z = position->direction_from_target.k;
    if (facing_x * direction.i + facing_y * direction.j + facing_z * direction.k > evaluation_context->facing_preference_dot) {
     position->rejected = true;
     if (!evaluation_context->allow_rejected_positions) position->valid = false;
    }
   }
  }
 }
 if (evaluation_context->direction_preference_valid) {
  bool found = false;
  float minimum = actor_firing_position_guard_maximum;
  float maximum = actor_firing_position_guard_minimum;
  for (index = 0, position = firing_positions; index < firing_position_count; index++, position++) {
   if (position->valid) {
    float distance = actor_firing_position_guard_dot(&position->world_position, &evaluation_context->direction_preference_vector);
    if (distance < minimum) minimum = distance;
    if (distance > maximum) maximum = distance;
    found = true;
   }
  }
  if (found) {
   float range = maximum - minimum;
   if (range > 0.2f && range < actor_firing_position_guard_maximum) {
    for (index = 0, position = firing_positions; index < firing_position_count; index++, position++) {
     if (position->valid) {
      float distance = actor_firing_position_guard_dot(&position->world_position, &evaluation_context->direction_preference_vector);
      float evaluation = (distance - minimum) / range;
      evaluation = MIN(MAX(evaluation, 0.0f), 1.0f);
      if (!evaluation_context->direction_preference_maximize) evaluation = 1.0f - evaluation;
      evaluation *= actor_firing_position_guard_plane_score;
      actor_firing_position_add_evaluation(evaluation_context, position, evaluation, _evaluator_guard_preference, false);
     }
    }
   }
  }
 }
 if (evaluation_context->prefer_perch) {
  for (index = 0, position = firing_positions; index < firing_position_count; index++, position++) {
   if (position->valid && !position->perch_point) position->avoidance -= actor_firing_position_guard_concealment_score;
  }
 }
}

// @address 0x579aa0 ?pre_evaluator_postsearch@@YAXJPAUfiring_position_evaluation_context@@FPAUfiring_position@@@Z
void pre_evaluator_postsearch(long actor_index,firing_position_evaluation_context *evaluation_context,short firing_position_count,firing_position *firing_positions) {
 firing_position *position=firing_positions;
 for(short i=0;i<firing_position_count;i++,position++) {
  if(position->valid) {
   float evaluation=8.0f * (1.0f-position->path_distance_to_target/20.0f);
   evaluation=evaluation>0.0f ? evaluation:0.0f;
   actor_firing_position_add_evaluation(evaluation_context,position,evaluation,_evaluator_guard_walkdistance,false);
  }
 }
}
static __forceinline float actor_firing_position_hide_evaluate(const firing_position *position,float hide_distance) {
 float score=0.0f;
 if(position->path_closest_approach_to_target<3.402823466e+38F) {
  float fraction=position->path_closest_approach_to_target/(0.8f*hide_distance);
  score=-8.0f*MIN(MAX(1.0f-fraction,0.0f),1.0f);
 }
 return score;
}
// @address 0x579b18 ?pre_evaluator_hide@@YAXJPAUfiring_position_evaluation_context@@FPAUfiring_position@@@Z
void pre_evaluator_hide(long actor_index,firing_position_evaluation_context *evaluation_context,short firing_position_count,firing_position *firing_positions) {
 actor_datum *actor=&((actor_datum *)actor_data->data)[datum_index_to_absolute_index(actor_index)];
 if(evaluation_context->has_target && evaluation_context->target_current_distance>0.0f) {
  firing_position *position=firing_positions;
  for(short i=0;i<firing_position_count;i++,position++) {
   if(position->valid) {
    float score=actor_firing_position_hide_evaluate(position,evaluation_context->target_current_distance);
    position->avoidance=score+position->avoidance;
   }
  }
 }
 if(actor->dynamic_firing_set_support_object_index!=-1 && ((object_header_datum
     *)object_header_data->data)[datum_index_to_absolute_index(actor->dynamic_firing_set_support_object_index)].type==_object_type_equipment) {
  firing_position *position=firing_positions;
  for(short i=0;i<firing_position_count;i++,position++) {
   if(position->valid && (position->source_index&0x8000) && !fp_ref_equals(position->original_index, FP_REF_CURRENT)) position->preference+=10.0f;
  }
 }
}
// @address 0x57ad10 ?post_evaluator_flying@@YA_NJPAUfiring_position_evaluation_context@@PAUfiring_position@@@Z
bool post_evaluator_flying(long actor_index, firing_position_evaluation_context *evaluation_context, firing_position *position)
{
 actor_datum *actor = &((actor_datum *)actor_data->data)[datum_index_to_absolute_index(actor_index)];
 if (evaluation_context->flying ||
     (evaluation_context->allow_fly_to_perch && (!position || position->perch_point)) ||
     (evaluation_context->allow_flying && (!position || position->flight_point))) {
  if (!position) {
   evaluation_context->post_evaluation_bound += 15.0f;
  } else if (position->valid) {
   if (path_3d_available(&evaluation_context->center_of_mass, (const c_ai_point3d *)position->definition,
                         actor->root_vehicle_index, position->original_index,
                         &evaluation_context->flight_cache)) {
    float evaluation = 15.0f;
    actor_firing_position_add_evaluation(evaluation_context, position, evaluation, _evaluator_3d_path_available, false);
   } else if (actor_firing_position_reject(evaluation_context, position)) {
    position->valid = false;
   }
  }
 }
 if (!position) return true;
 return position->valid;
}

static __forceinline long actor_firing_position_seconds_to_ticks_round(float seconds)
{
 return (long)(seconds * (float)game_time_globals->tick_rate + 0.5f);
}
// @address 0x57ae40
bool post_evaluator_pursuit(long actor_index, firing_position_evaluation_context *evaluation_context, firing_position *position)
{
 if (position) {
  if (evaluation_context->pursue_friendly_pursuit) {
   float evaluation;
   switch (position->line_of_sight) {
   case _ai_line_of_sight_clear: evaluation = 10.0f; break;
   case _ai_line_of_sight_occluded: evaluation = 5.0f; break;
   default: evaluation = 0.0f; break;
   }
   actor_firing_position_add_evaluation(evaluation_context, position, evaluation, _evaluator_pursuit_available, false);
  } else {
   long time = game_time_globals->time;
   long examined_time = -1;
   short examined_count = 0;
   bool unexamined = true;
   if (position->line_of_sight == _ai_line_of_sight_clear && position->path_distance_from_actor < 6.0f) {
    examined_time = time;
    examined_count = 7;
    unexamined = false;
   }
   if (evaluation_context->pursue_tenacious) {
    if (unexamined) {
     float evaluation = 15.0f;
     actor_firing_position_add_evaluation(evaluation_context, position, evaluation, _evaluator_pursuit_available, false);
    }
   } else if (!unexamined) {
    if (actor_firing_position_reject(evaluation_context, position)) position->valid = false;
   }
   if (position->valid) {
    float evaluation = 0.0f;
    if (examined_time == -1 || examined_time + actor_firing_position_seconds_to_ticks_round(10.0f) < time) {
     evaluation = 10.0f;
    } else if (examined_time < time) {
     evaluation = 10.0f * ((float)(time - examined_time) * game_time_globals->tick_length) / 10.0f;
    }
    actor_firing_position_add_evaluation(evaluation_context, position, evaluation, _evaluator_pursuit_examined_us, false);
    float count_evaluation = 0.0f;
    if (examined_count < 4) count_evaluation = (float)(4 - examined_count) * 5.0f;
    actor_firing_position_add_evaluation(evaluation_context, position, count_evaluation, _evaluator_pursuit_examined_total, false);
   }
  }
 }
 if (!position) return false;
 return position->valid;
}
bool post_evaluator_hide(long actor_index, firing_position_evaluation_context *evaluation_context, firing_position *position)
{
 bool result = true;
 if (evaluation_context->has_target) {
  if (!position) {
   evaluation_context->post_evaluation_bound += 15.0f;
  } else if (position->perch_point && evaluation_context->allow_flying) {
   float evaluation = 0.0f;
   switch (position->line_of_sight) {
   case _ai_line_of_sight_from_cover: evaluation = 15.0f; break;
   case _ai_line_of_sight_obstructed: evaluation = 12.0f; break;
   case _ai_line_of_sight_to_cover: evaluation = 8.0f; break;
   case _ai_line_of_sight_clear: case _ai_line_of_sight_occluded: evaluation = 6.0f; break;
   }
   actor_firing_position_add_evaluation(evaluation_context, position, evaluation, _evaluator_hide_cover, false);
  } else {
   float evaluation = 0.0f;
   switch (position->line_of_sight) {
   case _ai_line_of_sight_from_cover: evaluation = 12.0f; break;
   case _ai_line_of_sight_obstructed: evaluation = 10.0f; break;
   case _ai_line_of_sight_to_cover: evaluation = 4.0f; break;
   case _ai_line_of_sight_occluded:
    if (position->definition->flags & FLAG(_firing_position_wall_lean_bit)) break;
    // fall through
   case _ai_line_of_sight_clear:
    if (evaluation_context->dont_reject_visible_points) evaluation = -10.0f;
    else if (actor_firing_position_reject(evaluation_context, position)) position->valid = false;
    break;
   }
   actor_firing_position_add_evaluation(evaluation_context, position, evaluation, _evaluator_hide_cover, false);
  }
 }
 if (position) result = position->valid;
 return result;
}

// @address 0x57b1c0 ?post_evaluator_guard@@YA_NJPAUfiring_position_evaluation_context@@PAUfiring_position@@@Z
bool post_evaluator_guard(long actor_index, firing_position_evaluation_context *evaluation_context, firing_position *position)
{
  if (evaluation_context->direction_preference_valid && evaluation_context->direction_preference_cover) {
    if (!position) {
      evaluation_context->post_evaluation_bound += 6.0f;
    } else {
      float evaluation = 0.0f;
      switch (position->line_of_sight) {
      case _ai_line_of_sight_clear: case _ai_line_of_sight_occluded: evaluation = 0.0f; break;
      case _ai_line_of_sight_from_cover: case _ai_line_of_sight_obstructed: evaluation = 6.0f; break;
      case _ai_line_of_sight_to_cover: evaluation = 3.0f; break;
      default: break;
      }
      actor_firing_position_add_evaluation(evaluation_context, position, evaluation, _evaluator_pursuit_examined_us, false);
    }
  }
  if (!position) return true;
  return position->valid;
}
// @address 0x57b278 ?post_evaluator_vehicle_cover@@YA_NJPAUfiring_position_evaluation_context@@PAUfiring_position@@@Z
bool post_evaluator_vehicle_cover(long actor_index,firing_position_evaluation_context *evaluation_context,firing_position *position) {
 if (evaluation_context->has_target) {
  if (!position) {
   evaluation_context->post_evaluation_bound+=10.0f;
  } else {
   float evaluation=0.0f;
   long type=position->line_of_sight;
   switch(type) {
   case _ai_line_of_sight_occluded: case _ai_line_of_sight_obstructed: evaluation=2.0f; break;
   case _ai_line_of_sight_clear: evaluation=10.0f; break;
   case _ai_line_of_sight_from_cover: case _ai_line_of_sight_to_cover: { float unused=0.0f; break; }
   default: break;
   }
   actor_firing_position_add_evaluation(evaluation_context,position,evaluation,_evaluator_hide_cover,false);
  }
 }
 if (!position) return true;
 return position->valid;
}

// @address 0x57b320 ?post_evaluator_uncover@@YA_NJPAUfiring_position_evaluation_context@@PAUfiring_position@@@Z
bool post_evaluator_uncover(long actor_index, firing_position_evaluation_context *evaluation_context, firing_position *position)
{
  bool result = true;
  if (evaluation_context->has_target) {
    if (!position) {
      evaluation_context->post_evaluation_bound += 20.0f;
    } else {
      float evaluation = 0.0f;
      switch (position->line_of_sight) {
      case _ai_line_of_sight_clear: evaluation = 20.0f; break;
      case _ai_line_of_sight_occluded: evaluation = 10.0f; break;
      default: {
        float distance = evaluation_context->target_current_distance - 7.5f;
        if (distance < 0.0f || position->linear_distance_squared_to_target > distance * distance) {
          if (actor_firing_position_reject(evaluation_context, position)) position->valid = false;
        }
        break;
      }
      }
      actor_firing_position_add_evaluation(evaluation_context, position, evaluation, _evaluator_hide_exposed, false);
    }
  }
  if (position) result = position->valid;
  return result;
}
// @address 0x57b3d8 ?post_evaluator_attack@@YA_NJPAUfiring_position_evaluation_context@@PAUfiring_position@@@Z
bool post_evaluator_attack(long actor_index, firing_position_evaluation_context *evaluation_context, firing_position *position)
{
  bool result = true;
  if (evaluation_context->has_target) {
    if (!position) {
      evaluation_context->post_evaluation_bound += evaluation_context->target_line_of_sight_optional ? 6.0f : 15.0f;
    } else {
      float evaluation = 0.0f;
      switch (position->line_of_sight) {
      case _ai_line_of_sight_clear: evaluation = evaluation_context->target_line_of_sight_optional ? 6.0f : 15.0f; break;
      case _ai_line_of_sight_occluded: evaluation = evaluation_context->target_line_of_sight_optional ? 2.5f : 5.0f; break;
      default:
        if (!evaluation_context->target_line_of_sight_optional && actor_firing_position_reject(evaluation_context, position)) position->valid = false;
        break;
      }
      actor_firing_position_add_evaluation(evaluation_context, position, evaluation, _evaluator_attack_visible, false);
    }
  }
  if (position) result = position->valid;
  return result;
}
// @rdata 0x82022648..0x820226fc
static const pre_evaluator_table_entry global_pre_evaluator_table[] = {
 { -1, pre_evaluator_global },
 { -1, pre_evaluator_obstacles },
 { FLAG(_firing_point_evaluation_mode_fight), pre_evaluator_attack },
 { FLAG(_firing_point_evaluation_mode_fight) | FLAG(_firing_point_evaluation_mode_cover) | FLAG(_firing_point_evaluation_mode_uncover) | FLAG(_firing_point_evaluation_mode_avoid), pre_evaluator_combatmove },
 { FLAG(_firing_point_evaluation_mode_guard), pre_evaluator_guard },
 { FLAG(_firing_point_evaluation_mode_postsearch), pre_evaluator_postsearch },
 { FLAG(_firing_point_evaluation_mode_panic) | FLAG(_firing_point_evaluation_mode_vehicle_cover), pre_evaluator_panic },
 { FLAG(_firing_point_evaluation_mode_pursue), pre_evaluator_pursuit },
 { FLAG(_firing_point_evaluation_mode_uncover), pre_evaluator_uncover },
 { FLAG(_firing_point_evaluation_mode_panic) | FLAG(_firing_point_evaluation_mode_cover), pre_evaluator_hide },
 { FLAG(_firing_point_evaluation_mode_fight) | FLAG(_firing_point_evaluation_mode_cover) | FLAG(_firing_point_evaluation_mode_uncover) | FLAG(_firing_point_evaluation_mode_guard), pre_evaluator_cornering },
 { FLAG(_firing_point_evaluation_mode_fight), pre_evaluator_hint_plane },
 { FLAG(_firing_point_evaluation_mode_fight) | FLAG(_firing_point_evaluation_mode_uncover) | FLAG(_firing_point_evaluation_mode_guard) | FLAG(_firing_point_evaluation_mode_postsearch), pre_evaluator_leader_dist },
 { 0, 0 }
};
static const post_evaluator_table_entry g_firing_position_post_evaluators[] = {
 { FLAG(_firing_point_evaluation_mode_fight) | FLAG(_firing_point_evaluation_mode_avoid), post_evaluator_attack },
 { FLAG(_firing_point_evaluation_mode_uncover), post_evaluator_uncover },
 { FLAG(_firing_point_evaluation_mode_panic) | FLAG(_firing_point_evaluation_mode_cover), post_evaluator_hide },
 { FLAG(_firing_point_evaluation_mode_guard), post_evaluator_guard },
 { FLAG(_firing_point_evaluation_mode_pursue), post_evaluator_pursuit },
 { FLAG(_firing_point_evaluation_mode_vehicle_cover), post_evaluator_vehicle_cover },
 { -1, post_evaluator_flying },
 { 0, 0 }
};
// @rdata-end
// @address 0x57b4c0 ?firing_position_pre_evaluate@@YAXJPAUfiring_position_evaluation_context@@FPAUfiring_position@@@Z
void firing_position_pre_evaluate(long actor_index, firing_position_evaluation_context *evaluation_context, short firing_position_count, firing_position *firing_positions)
{
  for (const pre_evaluator_table_entry *evaluator = global_pre_evaluator_table; evaluator->evaluation_function; evaluator++) {
    if ((1 << evaluation_context->evaluation_mode) & evaluator->evaluation_mode_mask) evaluator->evaluation_function(actor_index, evaluation_context, firing_position_count, firing_positions);
  }
}
// @address 0x57b550 ?firing_position_post_evaluate@@YA_NJPAUfiring_position_evaluation_context@@PAUfiring_position@@@Z
bool firing_position_post_evaluate(long actor_index, firing_position_evaluation_context *evaluation_context, firing_position *position)
{
  bool result = true;
  const post_evaluator_table_entry *evaluator = g_firing_position_post_evaluators;
  do {
    if (!evaluator->evaluation_function) break;
    if ((1 << evaluation_context->evaluation_mode) & evaluator->evaluation_mode_mask) result = evaluator->evaluation_function(actor_index, evaluation_context, position);
    evaluator++;
  } while (result);
  return result;
}

bool firing_position_forced_evaluation(long actor_index, firing_position_evaluation_context *evaluation_context, firing_position *position)
{
 position->preference = 0.0f;
 position->rejected = false;
 position->avoidance = 0.0f;
 position->valid = true;
 position->pre_preference = 0.0f;
 position->avoided = false;
 position->pre_avoidance = 0.0f;
 if (!evaluation_context->flying && !position->definition->sector_ref.valid()) {
  position->rejected = true;
  position->valid = false;
 }
 if (position->valid) {
  firing_position_pre_evaluate(actor_index, evaluation_context, 1, position);
  if (position->valid) {
   if (evaluation_context->has_target)
    firing_position_compute_line_of_sight(actor_index, evaluation_context, position);
   position->pre_preference = position->preference;
   position->pre_avoidance = position->avoidance;
   position->valid = firing_position_post_evaluate(actor_index, evaluation_context, position);
  }
 }
 return position->valid;
}
// @address 0x57b5d8 ?firing_position_compare@@YA_NJJPAX@Z
bool firing_position_compare(long index1,long index2,void *ignored) {
 const firing_position *position1=&global_temporary_sort_firing_position_array[index1];
 const firing_position *position2=&global_temporary_sort_firing_position_array[index2];
 if(position1->valid != position2->valid)
  return (position1->valid ? -1 : 1)>0;
 if(position1->rejected != position2->rejected)
  return (position1->rejected ? 1 : -1)>0;
 float score1=position1->preference+position1->avoidance;
 float score2=position2->preference+position2->avoidance;
 if(score1>score2) return false;
 else if(score1<score2) return true;
 return false;
}

static __forceinline real_vector3d *actor_firing_position_vector_from_points(const real_point3d *from, const real_point3d *to, real_vector3d
    *vector) {
 vector->i = to->x - from->x;
 vector->j = to->y - from->y;
 vector->k = to->z - from->z;
 return vector;
}
static __forceinline float actor_firing_position_magnitude_squared(const real_vector3d *vector) {
 return vector->i * vector->i + vector->j * vector->j + vector->k * vector->k;
}
// @address 0x57b778 ?actor_nearby_firing_positions@@YA_NJPAVc_ai_point3d@@Vc_sector_ref@@MM@Z
static __forceinline bool firing_flight_path_3d_available(const real_point3d *start, const c_ai_point3d *end, long unit)
{
 real_point3d position;
 bool result = false;
 ::ai_point_get_position(end, &position);
 if (flight_test_points(start, &position, unit, -1)) result = true;
 return result;
}
bool actor_nearby_firing_positions(long actor_index, c_ai_point3d *test_point, c_sector_ref test_sector_ref, float desired_distance, float desired_path_distance)
{
 c_sector_ref *home_sector = &test_sector_ref;
 actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
 bool found = false;
 if (actor->squad_index != NONE) {
  c_path_state path;
  squad_area_iterator iterator;
  long form = actor_pureform_get_firing_point_selection_form((int)actor_index);
  bool mode = actor->goal_status == _actor_goal_achieved;
  short area_type = actor_get_desired_area_type(actor_index);
  squad_area_iterator_new(&iterator, (short)actor->squad_index, actor_get_area_flags(actor_index), area_type, mode, (e_pureform)form);
  const float lift = 0.1f;
  while (!found && squad_area_iterator_next(&iterator) != -1) {
   zone_definition *zone = &((zone_definition *)global_scenario->ai_zones.address)[(unsigned short)iterator.zone_index];
   area_definition *area = &((area_definition *)zone->areas.address)[iterator.area_index];
   for (short index = area->starting_index; index < area->starting_index + area->count; index++) {
    if (index >= 0 && index < zone->firing_points.count) {
     firing_position_definition *position = &((firing_position_definition *)zone->firing_points.address)[index];
     if (::ai_distance_squared3d(test_point, &position->position) < desired_distance * desired_distance) {
      if (actor->flying) {
       real_point3d start;
       ::ai_point_get_position(test_point, &start);
       start.z += lift;
       if (firing_flight_path_3d_available(&start, &position->position, actor->unit_index)) {
        found = true;
        break;
       }
      } else {
       found = true;
       break;
      }
     }
    }
   }
  }

 }
 return found;
}
// @address 0x57b990 ?path_distance_to_target_flying_point@@YAXPAUfiring_position@@PAUfiring_position_evaluation_context@@@Z
void path_distance_to_target_flying_point(firing_position *position, firing_position_evaluation_context *evaluation_context)
{
 real_vector3d vector;
 actor_firing_position_vector_from_points(&evaluation_context->target_point, &position->world_position, &vector);
 if (!(actor_firing_position_magnitude_squared(&vector) >= 400.0f)) {
  position->path_distance_to_target = normalize3d(&vector);
  if (evaluation_context->find_path_direction_from_target != 0) position->path_direction_from_target = vector;
 }
}
// @address 0xdb4b0 actor_get_area_flags
extern "C" short actor_get_area_flags(long actor_index)
{
 actor_datum *actor=&((actor_datum *)actor_data->data)[datum_index_to_absolute_index(actor_index)];
 short standing=::actor_get_standing(actor_index);
 short flags=0;
 flags|=4;
 switch(standing) {
 case _actor_standing_none: case _actor_standing_follower: {
   unsigned char flying=actor->search_areas_available;
   if(!flying) {
     character_movement_properties *movement=character_definition_movement_properties_get(actor->character_definition_index);
     if(movement && (movement->flags & FLAG(_character_movement_always_use_search_points))) flying=1;
   }
   flags|=1;
   if(flying) flags|=2; else flags&=~2;
   break;
 }
 }
 return flags;
}


// @address 0xdb7a8 actor_get_desired_area_type
extern "C" short actor_get_desired_area_type(long actor_index)
{
 actor_datum *actor = &((actor_datum *)actor_data->data)[datum_index_to_absolute_index(actor_index)];
 if (actor->root_vehicle_index != -1) return _squad_area_vehicle;
 if (actor->carrying_turret != 0 && actor_executing_layer(actor_index, _deploy_turret_behavior) != -1) return _squad_area_turret;
 return _squad_area_infantry;
}
// @address 0x57c2a0 actor_at_firing_position
extern "C" bool actor_at_firing_position(long actor_index)
{
 bool at_position = false;
 actor_datum *actor = &((actor_datum *)actor_data->data)[datum_index_to_absolute_index(actor_index)];
 if (!fp_ref_equals(actor->current_position_index, FP_REF_NONE)) {
  firing_position_definition *definition = firing_position_ref_get_definition(actor->current_position_index);
  if (definition) {
   float tolerance = ::actor_destination_tolerance(actor_index) + 0.25f;
   const c_ai_point3d *point = actor->proxy_valid ? &actor->proxy_point : (c_ai_point3d *)definition;
   real_point3d origin;
   real_point3d position;
   object_get_origin(actor->unit_index, &origin);
   ::ai_point_get_position(point, &position);
   at_position = distance_squared2d(&origin.xy, &position.xy) < tolerance * tolerance;
  }
 }
 return at_position;
}


// @address 0x8c3f24 ?g_active_structure_bsp_mask@@3KA
// @address 0x12bdd8 ?area_get_available_firing_positions@@YAFJJJPAUfiring_position@@PAFJPAUfiring_position_evaluation_context@@FF@Z
short area_get_available_firing_positions(long actor_index, long zone_index, long area_index, firing_position *fp_array,
    short *total_count, long max_firing_positions, firing_position_evaluation_context *evaluation_context, short area_type, short area_flags)
{
 actor_datum *actor = &((actor_datum *)actor_data->data)[datum_index_to_absolute_index(actor_index)];
 if (zone_index != -1 && area_index != -1) {
  zone_definition *zone = &((zone_definition *)global_scenario->ai_zones.address)[datum_index_to_absolute_index(zone_index)];
  if (((short)g_active_structure_bsp_mask & (1 << zone->runtime_structure_bsp_reference_index)) != 0) {
   area_definition *area = &((area_definition *)zone->areas.address)[area_index];
   if ((actor->root_vehicle_index != -1) == ((area->flags & FLAG(_area_flags_vehicle_bit)) != 0)) {
    // every caller passes max_firing_positions = 512
    for (short index = area->starting_index; *total_count < 512 && index < area->starting_index + area->count;
        index++) {
     firing_position_ref reference;
     reference.firing_position_index = index;
     reference.source_index = (short)zone_index;
     if (consider_firing_position(actor_index, actor, reference, evaluation_context) &&
         new_firing_position(actor_index, reference, &fp_array[*total_count], evaluation_context))
     {
      switch (area_type) {
      case 1:
       fp_array[*total_count].search_area = true;
       break;
      case 2:
       fp_array[*total_count].leader_area = true;
       break;
      }
      short index = (*total_count)++;
      firing_position *position = &fp_array[index];
      fp_array[index].goal_area = (area_flags & 1) != 0;
      fp_array[index].perch_point = (position->definition->flags & FLAG(_firing_position_perch_bit)) != 0;
      fp_array[index].flight_point = (position->definition->flags & FLAG(_firing_position_ground_bit)) == 0;
     }
    }
    if (evaluation_context && evaluation_context->allow_flying)
     flight_evaluation_cache_add_area(&evaluation_context->flight_cache, (short)zone_index, (short)area_index);
   }
  }
 }
 return *total_count;
}
// @address 0x57ba48 ?actor_get_dynamic_firing_positions@@YA_NJPAUfiring_position@@PAFJPAUfiring_position_evaluation_context@@@Z
bool actor_get_dynamic_firing_positions(
    long actor_index, firing_position *fp_array, short *total_count, long max_firing_positions, firing_position_evaluation_context *evaluation_context)
{
 bool result = false;
 actor_datum *actor = &((actor_datum *)actor_data->data)[datum_index_to_absolute_index(actor_index)];
 long dynamic_set_index = actor->dynamic_firing_set_index;
 dynamic_firing_set_datum *set = &((dynamic_firing_set_datum *)dynamic_firing_set_data->data)[datum_index_to_absolute_index(dynamic_set_index)];
 for (short index = 0; index < set->position_count && *total_count < 512; index++) {
  firing_position_ref reference;
  reference.firing_position_index = index;
  reference.source_index = (short)(dynamic_set_index | 0x8000);
  if (consider_firing_position(actor_index, actor, reference, evaluation_context) &&
      new_firing_position(actor_index, reference, &fp_array[*total_count], evaluation_context))
  {
   *total_count = (short)(*total_count + 1);
   result = true;
  }
 }
 return result;
}

static __forceinline bool actor_firing_position_location_valid(const s_cluster_reference *location)
{
 return (unsigned char)location->bsp_index != 255;
}
// @address 0x57c540 ?firing_position_setup_current_definition@@YA_NJ@Z
bool firing_position_setup_current_definition(long actor_index)
{
 bool result = false;
 actor_datum *actor = &((actor_datum *)actor_data->data)[datum_index_to_absolute_index(actor_index)];
 s_cluster_reference *location = &actor->position.body_location.cluster_reference;
 firing_position_definition *definition = &global_current_firing_position_definition;
 if (actor_firing_position_location_valid(&actor->position.body_location.cluster_reference)) {
  actor_find_pathfinding_location(actor_index);
  if (actor->sector_ref.valid()) {
   definition->area_index = -1;
   definition->sector_ref = actor->sector_ref;
   definition->position = actor->pathfinding_point;
   definition->normal.yaw = 0.0f;
   definition->normal.pitch = 0.0f;
   definition->cluster_index = location->bsp_index == definition->sector_ref.m_bsp_index ? location->cluster_index : -1;
   definition->yaw = 0.0f;
   definition->flags = 0;
   definition->posture_flags_signed = 0;
   definition->flags |= FLAG(_firing_position_ground_bit);
   global_current_firing_position_definition_valid = true;
   result = true;
  }
 }
 return result;
}

static __forceinline actor_datum *firing_position_valid_actor_get(long actor_index)
{
    return (actor_datum *)(actor_data->data + (datum_index_to_absolute_index(actor_index)) * 2700);
}
// @address 0x52fee8 actor_move_to_firing_position_update_status
extern "C" void actor_move_to_firing_position_update_status(long actor_index, firing_position_ref firing_position_index)
{
 actor_datum *actor = firing_position_valid_actor_get(actor_index);
 long squad = actor->squad_index;
 if (squad != -1) {
  bool pending = actor->search_areas_available && !actor->searching;
  bool special = actor->goal_status == _actor_goal_en_route;
  if (special || pending) {
   bool valid = false;
   bool flag = false;
   short mode = actor_get_desired_area_type(actor_index);
   squad_area_iterator iterator;
   squad_area_iterator_new(&iterator, (short)squad, actor_get_area_flags(actor_index), mode, false, _pureform_none);
   while (squad_area_iterator_next(&iterator) != -1) {
    if (area_valid_firing_positions(iterator.zone_index, iterator.area_index, firing_position_index)) {
     if (iterator.iterator_type == _squad_area_iterator_zone_set) {
      s_area_reference *entry = &((s_area_reference *)iterator.zone_set->address)[iterator.area_ref_index];
      flag = (entry->flags & 1) != 0;
      valid = entry->type == 1;
     }
     break;
    }
   }
   if (pending && !valid) actor->search_areas_available = false;
   if (special) actor->current_position_is_goal = flag;
  }
 }
}

// ---- 0x11bde8 squad_get_available_firing_positions ----

static __forceinline real_vector3d *actor_firing_position_combat_vector_from_points3d(const real_point3d *a, const real_point3d *b,
    real_vector3d *result)
{
 result->i = b->x - a->x;
 result->j = b->y - a->y;
 result->k = b->z - a->z;
 return result;
}
static __forceinline float actor_firing_position_combat_magnitude_squared3d(const real_vector3d *vector)
{
 return vector->i * vector->i + vector->j * vector->j + vector->k * vector->k;
}
static __forceinline float actor_firing_position_combat_distance_squared3d(const real_point3d *a, const real_point3d *b)
{
 real_vector3d vector;
 actor_firing_position_combat_vector_from_points3d(a, b, &vector);
 return actor_firing_position_combat_magnitude_squared3d(&vector);
}
// @address 0x57a260 ?pre_evaluator_combatmove@@YAXJPAUfiring_position_evaluation_context@@FPAUfiring_position@@@Z
void pre_evaluator_combatmove(long actor_index, firing_position_evaluation_context *evaluation_context, short firing_position_count, firing_position *firing_positions)
{
 actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
 bool following = false;
 if (evaluation_context->directional_driving) return;
 float proximity_weight = 12.0f;
 if (evaluation_context->has_target) {
  character_weapon_properties *weapon = actor_weapon_properties_get(actor_index);
  if (weapon) {
   if (evaluation_context->target_current_distance > 1.5f * weapon->maximum_firing_range) proximity_weight = 0.0f;
   else if (evaluation_context->target_current_distance > weapon->maximum_firing_range)
    proximity_weight *= 1.0f - (evaluation_context->target_current_distance - weapon->maximum_firing_range) / 0.5f * weapon->maximum_firing_range;
  }
  proximity_weight = MAX(proximity_weight, 4.0f);
 }
 if (proximity_weight > 0.0f) {
  firing_position *position = firing_positions;
  for (short index = 0; index < firing_position_count; index++, position++) {
   if (position->valid && position->path_distance_from_actor < evaluation_context->maximum_allowable_range) {
    float fraction = position->path_distance_from_actor / evaluation_context->maximum_allowable_range;
    float normalized = 1.0f - fraction;
    if (normalized < 0.0f) normalized = 0.0f;
    float evaluation = proximity_weight * normalized;
    actor_firing_position_add_evaluation(evaluation_context, position, evaluation, _evaluator_combatmove_walkdistance, false);
   }
  }
 }
 if (actor->squad_index != -1) {
  squad_datum *squad = datum_get<squad_datum>(squad_data, actor->squad_index);
  if (::squad_valid_task(squad) &&
      ((s_task *)((s_objective *)global_scenario->ai_objectives.address)[squad->objective_index].tasks.address)[squad->task_index].follow_type !=
          _task_follow_none &&
      squad->follow_target_unit_index != -1)
  {
   unit_datum *object = (unit_datum *)datum_get<object_header_datum>(object_header_data, squad->follow_target_unit_index)->datum;
   if (!game_team_is_enemy((e_game_team)actor->team_index, (e_game_team)object->unit.team_index)) {
    float minimum_squared, maximum_squared;
    actor_get_desired_follow_range(actor_index, squad->follow_target_unit_index, &minimum_squared, &maximum_squared);
    float minimum = square_root(minimum_squared);
    float maximum = square_root(maximum_squared);
    real_point3d origin;
    object_get_origin(squad->follow_target_unit_index, &origin);
    firing_position *position = firing_positions;
    for (short index = 0; index < firing_position_count; index++, position++) {
     if (position->valid) {
      float evaluation = 0.0f;
      float distance = distance3d(&origin, &position->world_position);
      if (distance < maximum) {
       evaluation = 12.0f;
       if (distance > minimum) evaluation *= 1.0f - (distance - minimum) / (maximum - minimum);
      }
      actor_firing_position_add_evaluation(evaluation_context, position, evaluation, _evaluator_combat_move_near_follow_unit, false);
     }
    }
    following = true;
   }
  }
 }
 if (evaluation_context->friend_attack_vector_count > 0) {
  firing_position *position = firing_positions;
  for (short index = 0; index < firing_position_count; index++, position++) {
   short primary_blockage = _actor_aiming_clear;
   short secondary_blockage = _actor_aiming_clear;
   short reverse_blockage = _actor_aiming_clear;
   if (position->valid) {
    float minimum_distance = 3.402823466e+38f;
    for (short test_index = 0; test_index < evaluation_context->attack_vector_count; test_index++) {
     float distance = 0.0f;
     if (evaluation_context->attack_vectors[test_index].type == _firing_position_attack_vector_friend || evaluation_context->attack_vectors[test_index].type == _firing_position_attack_vector_friend_player) {
      short blockage = actor_perception_aiming_vector_test_blockage(&evaluation_context->attack_vectors[test_index].point,
          &evaluation_context->attack_vectors[test_index].vector, &position->world_position, actor->unit_index, 0, &distance);
      if (distance < minimum_distance) minimum_distance = distance;
      if (evaluation_context->attack_vectors[test_index].type == _firing_position_attack_vector_friend) secondary_blockage = MAX(secondary_blockage, blockage);
      else if (evaluation_context->attack_vectors[test_index].type == _firing_position_attack_vector_friend_player) primary_blockage = MAX(primary_blockage, blockage);
      if (blockage == _actor_aiming_clear && evaluation_context->find_direction_from_target) {
       short reverse = actor_perception_aiming_vector_test_blockage(&evaluation_context->attack_vectors[test_index].point, &position->direction_from_target,
           &position->world_position, evaluation_context->attack_vectors[test_index].object_index, 0, 0);
       reverse_blockage = MAX(reverse_blockage, reverse);
      }
     }
    }
    float evaluation;
    if (primary_blockage >= _actor_aiming_blocked) evaluation = 0.0f;
    else if (primary_blockage >= _actor_aiming_occluded) evaluation = 1.5f;
    else if (secondary_blockage >= _actor_aiming_blocked) evaluation = 4.0f;
    else if (secondary_blockage >= _actor_aiming_occluded) evaluation = 6.5f;
    else evaluation = 10.0f;
    actor_firing_position_add_evaluation(evaluation_context, position, evaluation, _evaluator_combatmove_lineoffire, false);
    float reverse_evaluation;
    if (reverse_blockage >= _actor_aiming_blocked) reverse_evaluation = 0.0f;
    else if (reverse_blockage >= _actor_aiming_occluded) reverse_evaluation = 3.0f;
    else reverse_evaluation = 6.0f;
    actor_firing_position_add_evaluation(evaluation_context, position, reverse_evaluation, _evaluator_combatmove_lineoffire_occluded, false);
    if (!following) {
     character_movement_properties *movement = character_definition_movement_properties_get(actor->character_definition_index);
     if (movement && (movement->flags & FLAG(_character_movement_combat_near_friends)) && minimum_distance < 15.0f) {
      float proximity = 10.0f;
      if (minimum_distance > 3.0f) proximity *= 1.0f - (minimum_distance - 3.0f) / 12.0f;
      actor_firing_position_add_evaluation(evaluation_context, position, proximity, _evaluator_cover_near_friends, false);
     }
    }
   }
  }
 }
}

// @address 0x12bcb0 ?squad_get_available_firing_positions@@YA_NJJPAUfiring_position@@PAFJPAUfiring_position_evaluation_context@@@Z
bool squad_get_available_firing_positions(long actor_index, long squad_index, firing_position *fp_array, short *total_count,
    long max_firing_positions, firing_position_evaluation_context *evaluation_context)
{
 squad_area_iterator iterator;
 short flags = actor_get_area_flags(actor_index);
 bool enabled_only = evaluation_context ? evaluation_context->goal_points_only : false;
 bool result = squad_area_iterator_new(&iterator, (short)squad_index, flags, actor_get_desired_area_type(actor_index), enabled_only,
     (e_pureform)actor_pureform_get_firing_point_selection_form((int)actor_index));
 if (iterator.iterator_type == _squad_area_iterator_zone_set && evaluation_context)
  evaluation_context->area_type_flags = iterator.area_type_flags;
 while (squad_area_iterator_next(&iterator) != -1) {
  short area_type = 0;
  short area_flags = 0;
  if (iterator.iterator_type == _squad_area_iterator_zone_set) {
   s_area_reference *area = &((s_area_reference *)iterator.zone_set->address)[iterator.area_ref_index];
   area_type = area->type;
   area_flags = area->flags;
  }
  area_get_available_firing_positions(actor_index, iterator.zone_index, iterator.area_index, fp_array, total_count, 512, evaluation_context, area_type,
      area_flags);
 }
 return result;
}


static __forceinline bool test_flag_inline(unsigned long flags, long bit)
{
 return (flags & (1UL << bit)) != 0;
}
static __forceinline real_point3d *actor_firing_position_sight_point_from_line(
    const real_point3d *point, const real_vector3d *direction, float scale, real_point3d *result)
{
 result->x = point->x + direction->i * scale;
 result->y = point->y + direction->j * scale;
 result->z = point->z + direction->k * scale;
 return result;
}
static __forceinline long actor_firing_position_root(long index)
{
 if (index != -1) {
  object_header_datum *headers = ((object_header_datum *)object_header_data->data);
  do {
   object_datum *object = (object_datum *)headers[datum_index_to_absolute_index(index)].datum;
   if (!test_flag_inline(object->flags, _object_created_with_parent_bit)) break;
   index = object->parent_object_index;
  } while (index != -1);
 }
 return index;
}
static __forceinline s_cluster_reference actor_firing_position_invalid_cluster()
{
 s_cluster_reference cluster;
 cluster.value() = -1;
 return cluster;
}
static __forceinline void actor_firing_position_set_cluster(s_cluster_reference *cluster, long bsp, long index)
{
 cluster->bsp_index = (signed char)bsp;
 cluster->cluster_index = (unsigned char)index;
}
static __forceinline bool actor_firing_position_bsp_active(long bsp)
{
 return (unsigned long)bsp <= 15 && (g_active_structure_bsp_mask & (1 << bsp)) != 0;
}
// @address 0x57a7b0 ?firing_position_compute_line_of_sight@@YAXJPAUfiring_position_evaluation_context@@PAUfiring_position@@@Z
void firing_position_compute_line_of_sight(long actor_index, firing_position_evaluation_context *evaluation_context, firing_position *position)
{
 actor_datum *actor = &((actor_datum *)actor_data->data)[datum_index_to_absolute_index(actor_index)];
 real_vector3d normal;
 if (position->perch_point)
  firing_position_get_normal(firing_position_ref_get_definition(position->original_index), &normal);
 short type = evaluation_context->evaluation_mode;
 if (type == _firing_point_evaluation_mode_pursue && !evaluation_context->pursue_friendly_pursuit) {
  if (position->path_distance_from_actor < 6.0f) {
   real_point3d estimated_position;
   actor_estimate_position(actor->unit_index, _unit_estimate_head_standing, &position->world_position, position->perch_point ? &normal : 0, 0, 0, &estimated_position);
   s_cluster_reference cluster;
   if (position->definition->flags & FLAG(_firing_position_mobile_bit))
    cluster = ai_scenario_find_cluster_index(&position->world_position, global_zero_vector3d);
   else if (position->definition->cluster_index != -1)
    actor_firing_position_set_cluster(&cluster, position->definition->sector_ref.m_bsp_index, position->definition->cluster_index);
   else
    cluster = actor_firing_position_invalid_cluster();
   position->line_of_sight = ai_test_line_of_sight(&actor->position.head_position,
       (unsigned char)actor->position.body_location.cluster_reference.bsp_index != 255 ? actor->position.body_location.cluster_reference :
           actor_firing_position_invalid_cluster(), &estimated_position,
       cluster, _ai_line_of_sight_normal, true, -1, actor_firing_position_root(actor->unit_index), actor->root_vehicle_index != -1, true, 0, 0);
  } else {
   position->line_of_sight = _ai_line_of_sight_obstructed;
  }
 } else {
  real_point3d estimated_position;
  short estimate_type;
  short mode;
  {
  character_weapon_properties *weapon = actor_weapon_properties_get(actor_index);
  const real_vector3d *estimate_direction = 0;
  const real_vector3d *forward = 0;
  estimate_type = _unit_estimate_aiming_standing;
  mode = _ai_line_of_sight_normal;
  real_vector3d direction;
  if (weapon && evaluation_context->allow_crouching && (weapon->flags & FLAG(_character_weapon_crouch_to_shoot_bit))) {
   estimate_type = _unit_estimate_aiming_crouching;
  } else if (type == _firing_point_evaluation_mode_panic || type == _firing_point_evaluation_mode_cover) {
   estimate_type = evaluation_context->allow_crouching ? _unit_estimate_head_crouching : _unit_estimate_head_standing;
  } else if (evaluation_context->has_gun_offset_stand) {
   estimate_type = _unit_estimate_gun_position;
   estimate_direction = &evaluation_context->gun_offset_stand;
   actor_firing_position_vector_from_points(&position->world_position, &evaluation_context->target_head_position, &direction);
   if (normalize2d(&direction.xy) > 0.0f) {
    direction.k = 0.0f;
    forward = &direction;
   } else {
    forward = &actor->facing_vector;
   }
  }
  actor_estimate_position(actor->unit_index, estimate_type, &position->world_position, position->perch_point ? &normal : 0, forward,
      estimate_direction, &estimated_position);
  }
  {
  if (position->cornering_type == _action_bunker) {
   switch (estimate_type) {
   case _unit_estimate_head_crouching: case _unit_estimate_aiming_crouching: estimated_position.z -= 0.1f; break;
   }
  }
  switch (evaluation_context->evaluation_mode) {
  case _firing_point_evaluation_mode_panic: mode = _ai_line_of_sight_expand_source_on_primary_failure; break;
  case _firing_point_evaluation_mode_cover: mode = (short)(((unsigned long)~position->definition->flags >> 3) & 2); break;
  case _firing_point_evaluation_mode_uncover: mode = _ai_line_of_sight_expand_source_on_primary_success; break;
  }
  bool alternate;
  if (evaluation_context->evaluation_mode == _firing_point_evaluation_mode_cover || evaluation_context->evaluation_mode == _firing_point_evaluation_mode_panic) alternate = false;
  else alternate = true;
  s_cluster_reference cluster;
  if (position->definition->flags & FLAG(_firing_position_mobile_bit)) {
   cluster = ai_scenario_find_cluster_index(&estimated_position, global_zero_vector3d);
  } else {
   short cluster_index = position->definition->cluster_index;
   if (cluster_index != -1) {
    actor_firing_position_set_cluster(&cluster, position->definition->sector_ref.m_bsp_index, cluster_index);
    if (!(position->definition->sector_ref.m_bsp_index >= 0 &&
            position->definition->sector_ref.m_bsp_index < global_scenario->structure_bsp_references.count &&
            actor_firing_position_bsp_active(position->definition->sector_ref.m_bsp_index) && cluster_index >= 0 &&
            cluster_index < ((structure_bsp *)global_tag_instances[datum_index_to_absolute_index(
                ((scenario_structure_bsp_reference *)global_scenario->structure_bsp_references.address)
                    [position->definition->sector_ref.m_bsp_index].structure_bsp.index)].definition)->clusters.count))
     cluster = actor_firing_position_invalid_cluster();
   } else {
    cluster = actor_firing_position_invalid_cluster();
   }
  }
  real_point3d target;
  s_cluster_reference target_cluster;
  long target_object;
  if (evaluation_context->has_target) {
   target = evaluation_context->target_line_of_sight_position;
   target_cluster = evaluation_context->target_cluster_ref;
   target_object = evaluation_context->target_ignore_object_index;
  } else if (evaluation_context->direction_preference_valid && evaluation_context->direction_preference_cover) {
   actor_firing_position_sight_point_from_line(&estimated_position, &evaluation_context->direction_preference_vector, 1.5f, &target);
   target_cluster = actor_firing_position_invalid_cluster();
   target_object = -1;
  }
  position->line_of_sight = ai_test_line_of_sight(&estimated_position, cluster, &target, target_cluster, mode, true, target_object,
      actor_firing_position_root(actor->unit_index), actor->root_vehicle_index != -1, alternate, 0, &position->two_sided_obstruction);
  }
 }
}

// @rdata 0x82021874
static const float actor_firing_position_relocate_maximum_distance_squared = 3.402823466e+38F;
// @rdata 0x8202496c
static const float actor_firing_position_relocate_epsilon = 0.0001f;
// @rdata 0x8202a6fc pooled
static const float actor_firing_position_relocate_camo_transition_time = 4.0f;
static __forceinline float actor_firing_position_relocate_normalize3d(real_vector3d *vector)
{
 float length = sqrtf(vector->i * vector->i + vector->j * vector->j + vector->k * vector->k);
 if (fabsf(length) >= actor_firing_position_relocate_epsilon) {
  float inverse = 1.0f / length;
  vector->i *= inverse;
  vector->j *= inverse;
  vector->k *= inverse;
  return length;
 }
 return 0.0f;
}
static __forceinline relocate_unit_index actor_firing_position_relocate_player_unit_index_get(
    player_datum *player)
{
 return *(relocate_unit_index *)&player->unit_index;
}
static __forceinline actor_datum *actor_firing_position_relocate_actor_get(long actor_index)
{
 return &((actor_datum *)actor_data->data)[datum_index_to_absolute_index(actor_index)];
}
static __forceinline unit_datum *actor_firing_position_relocate_object_get(long object_index)
{
 return (unit_datum *)((object_header_datum *)object_header_data->data)[datum_index_to_absolute_index(object_index)].datum;
}
static __forceinline bool actor_firing_position_relocate_camo_active(long actor_index)
{
 actor_datum *actor = actor_firing_position_relocate_actor_get(actor_index);
 bool result = false;
 if (actor->unit_index != -1)
  result = (_rotl(actor_firing_position_relocate_object_get(actor->unit_index)->unit.unit_flags, 32 - _unit_active_camouflaged_bit) & 1) != 0;
 return result;
}
static __forceinline bool actor_firing_position_relocate_set_active_camo(long actor_index, bool camo, float transition_time)
{
 return ((bool (*)(long, bool, float))actor_set_active_camo)(actor_index, camo, transition_time);
}

// @address 0x569c60 actor_bring_forward
extern "C" bool actor_bring_forward(long actor_index)
{
 actor_datum *actor = actor_firing_position_relocate_actor_get(actor_index);
 bool result = false;
 float best_distance_squared = actor_firing_position_relocate_maximum_distance_squared;
 short best_index = -1;
 unit_datum *unit = actor_firing_position_relocate_object_get(actor->unit_index);
 float radius = unit->object.bounding_sphere_radius;
 actor_dynamic_firing_set_support_object(actor_index, -1);
 firing_position positions[512];
 short position_count = 0;
 actor_datum *positions_actor = actor_firing_position_relocate_actor_get(actor_index);
 bool get_dynamic = false;
 do
 {
  if (positions_actor->dynamic_firing_set_index != NONE)
  {
   if (positions_actor->attached_vehicle_index != NONE)
   {
    actor_get_dynamic_firing_positions(actor_index, positions, &position_count, 512, 0);
    break;
   }
   get_dynamic = true;
  }
  if (positions_actor->squad_index != NONE)
   squad_get_available_firing_positions(actor_index, positions_actor->squad_index, positions, &position_count, 512, 0);
  if (get_dynamic)
   actor_get_dynamic_firing_positions(actor_index, positions, &position_count, 512, 0);
 } while (false);
 firing_position *position = positions;
 for (short position_index = 0; position_index < position_count; position_index++, position++)
 {
  bool visible = false;
  struct { void *datum; s_data_iterator iterator; } player_iterator;
  player_iterator.iterator.absolute_index = -1;
  player_iterator.iterator.index = -1;
  player_iterator.iterator.data = player_data;
  while ((player_iterator.datum = data_iterator_next(&player_iterator.iterator)) != 0)
  {
   player_datum *player = (player_datum *)player_iterator.datum;
   if (player->unit_index != -1)
   {
    long unit_index = actor_firing_position_relocate_player_unit_index_get(player).value;
    unit_datum *player_unit = actor_firing_position_relocate_object_get(unit_index);
    object_marker marker;
    internal_object_get_markers_by_string_id(unit_index, _string_id_global__head, &marker, 1, false);
    real_vector3d direction;
    actor_firing_position_vector_from_points(&marker.matrix.position, &position->world_position, &direction);
    float distance = actor_firing_position_relocate_normalize3d(&direction);
    if (distance < 2.0f)
    {
     visible = true;
     break;
    }
    const real_vector3d *aiming_vector = &player_unit->unit.desired_aiming_vector;
    float dot = actor_firing_position_hint_dot(&direction, aiming_vector);
    if (dot > (float)cos((float)atan2(radius, distance) + 0.7853982f))
    {
     visible = true;
     break;
    }
   }
  }
  if (!visible)
  {
   real_vector3d offset;
   float distance_squared = actor_firing_position_magnitude_squared(actor_firing_position_vector_from_points(&position->world_position,
       &actor->position.body_position, &offset));
   if (distance_squared < best_distance_squared)
   {
    best_distance_squared = distance_squared;
    best_index = position_index;
   }
  }
 }

 if (best_index != -1)
 {
  firing_position *position = &positions[best_index];
  long object_index = -1;
  for (long parent_index = actor->unit_index; parent_index != -1; parent_index =
      actor_firing_position_relocate_object_get(parent_index)->object.parent_object_index)
   object_index = parent_index;
  object_set_position_direct(object_index, &position->world_position, 0, 0, 0, false);
  object_reset(object_index);
  actor_datum *relocated_actor = actor_firing_position_relocate_actor_get(actor_index);
  relocated_actor->path.valid = false;
  relocated_actor->path.ignorable_object_index = -1;
  relocated_actor->path.ignorable_object_flags.clear();
  relocated_actor->path_error_stage = _path_error_stage_none;
  relocated_actor->path_error_num_thresholds = 0;
  relocated_actor->path_status = _path_status_undefined;
  relocated_actor->destination_orders.clear();
  character_general_properties *properties =
      (character_general_properties *)character_definition_general_properties_get(actor->character_definition_index);
  if (properties->flags & FLAG(_character_general_has_active_camo))
  {
   if (!actor_firing_position_relocate_camo_active(actor_index))
   {
    unit->unit.active_camouflage = 1.0f;
    actor_firing_position_relocate_set_active_camo(actor_index, false, actor_firing_position_relocate_camo_transition_time);
   }
  }
  result = true;
 }
 return result;
}
// @address 0x12aad0 ?actor_active_select_firing_position@@YA?AUfiring_position_ref@@JPAUfiring_position_evaluation_context@@PAUfiring_position@@PAJPAUpath_state@@PA_N@Z
struct firing_position_ref actor_active_select_firing_position(
    long actor_index, struct firing_position_evaluation_context *evaluation_context, struct firing_position *best_firing_position, long *current_owner, struct
        path_state *area_path_state, bool *area_path_state_valid)
{
    actor_datum *actor = &((actor_datum *)actor_data->data)[datum_index_to_absolute_index(actor_index)];
    firing_position_ref result;
    firing_position_ref current_reference;
    if (!fp_ref_equals(actor->current_position_index, FP_REF_NONE) && actor->current_position_found_outside_range)
        evaluation_context->allow_outside_range = 0;
    else
        evaluation_context->allow_outside_range = 1;
    result = actor_select_firing_position(actor_index, evaluation_context, best_firing_position, current_owner, area_path_state, area_path_state_valid);
    if (fp_ref_equals(result, FP_REF_NONE))
    {
        if (!fp_ref_equals(actor->current_position_index, FP_REF_NONE) && actor->current_position_found_outside_range)
        {
            current_reference = actor->current_position_index;
            if (best_firing_position != 0 && firing_position_ref_get_definition(actor->current_position_index) != 0 && new_firing_position(actor_index,
                actor->current_position_index, best_firing_position, evaluation_context))
            {
                if (evaluation_context->has_target)
                {
                    best_firing_position->linear_distance_squared_to_target = actor_firing_position_combat_distance_squared3d(&evaluation_context->target_point,
                        &best_firing_position->world_position);
                }
                else
                {
                    best_firing_position->linear_distance_squared_to_target = 0.0f;
                }
                if (!firing_position_forced_evaluation(actor_index, evaluation_context, best_firing_position))
                    current_reference = FP_REF_NONE;
            }
            *area_path_state_valid = 0;
            result = current_reference;
            *current_owner = -1;
        }
    }
    return result;
}

// @address 0x12ba90 actor_get_available_firing_positions
extern "C" short actor_get_available_firing_positions(
    long actor_index, firing_position *fp_array, long max_firing_positions, firing_position_evaluation_context *evaluation_context)
{
 short count = 0;
 bool check_dynamic = false;
 actor_datum *actor = &((actor_datum *)actor_data->data)[datum_index_to_absolute_index(actor_index)];
 if (evaluation_context != 0 && evaluation_context->consider_current_position && new_firing_position(actor_index, FP_REF_CURRENT, fp_array, evaluation_context)) {
  fp_array->goal_area = (actor->goal_status == _actor_goal_achieved);
  fp_array->search_area = actor->search_areas_available;
  bool special = (evaluation_context->standing == _actor_standing_peer || evaluation_context->standing == _actor_standing_leader);
  count = 1;
  fp_array->leader_area = special;
 }
 if (actor->dynamic_firing_set_index != -1) {
  if (actor->attached_vehicle_index != -1) {
   actor_get_dynamic_firing_positions(actor_index, fp_array, &count, 512, evaluation_context);
   return count;
  }
  check_dynamic = (evaluation_context == 0 || !evaluation_context->disallow_dynamic_positions);
 }
 if (actor->squad_index != -1) {
  squad_get_available_firing_positions(actor_index, actor->squad_index, fp_array, &count, 512, evaluation_context);
 }
 if (check_dynamic) {
  if (evaluation_context != 0 && evaluation_context->evaluation_mode == _firing_point_evaluation_mode_guard && actor->squad_index != -1 && count > 0) {
   squad_datum *squad = &((squad_datum *)squad_data->data)[datum_index_to_absolute_index(actor->squad_index)];
   if (::squad_valid_task((::squad_datum *)squad) &&
       ((s_task *)((s_objective *)global_scenario->ai_objectives.address)[squad->objective_index].tasks.address)[squad->task_index].follow_type !=
           _task_follow_none &&
       squad->follow_target_unit_index != -1 && !actor->squad_limbo)
    check_dynamic = false;
  }
  if (check_dynamic) {
   actor_get_dynamic_firing_positions(actor_index, fp_array, &count, 512, evaluation_context);
   return count;
  }
 }
 return count;
}
// ---- 0x11ae50 actor_setup_evaluation_context support ----
// match: noalias declaration preserves caller live registers

static __forceinline long setup_object_get_ultimate_parent(long object_index)
{
 long ultimate_index = -1;
 long parent_index = object_index;
 while (parent_index != -1) {
  ultimate_index = parent_index;
  parent_index = ((object_datum *)((object_header_datum
      *)object_header_data->data)[datum_index_to_absolute_index(parent_index)].datum)->parent_object_index;
 }
 return ultimate_index;
}
static __forceinline float actor_setup_distance3d(const real_point3d *a, const real_point3d *b)
{
 float dy = b->y - a->y;
 float dz = b->z - a->z;
 float dx = b->x - a->x;
 return sqrtf(dx * dx + (dz * dz + dy * dy));
}
static __forceinline float actor_setup_magnitude_squared3d(const real_vector3d *vector)
{
 float j = vector->j;
 float i = vector->i;
 float k = vector->k;
 return k * k + (i * i + j * j);
}
// @address 0x12ad18 ?actor_setup_evaluation_context@@YAXJPAUfiring_position_evaluation_context@@@Z
void actor_setup_evaluation_context(long actor_index, firing_position_evaluation_context *evaluation_context)
{
 actor_datum *actor = &((actor_datum *)actor_data->data)[datum_index_to_absolute_index(actor_index)];
 if (actor_is_giant(actor))
  evaluation_context->maximum_allowable_range = 200.0f;
 else if (actor->vehicle_driver_type > _actor_vehicle_driver_none)
  evaluation_context->maximum_allowable_range = 40.0f;
 else if (actor->flying)
  evaluation_context->maximum_allowable_range = 40.0f;
 else
  evaluation_context->maximum_allowable_range = 20.0f;
 if (evaluation_context->maximum_search_range == 0.0f)
  evaluation_context->maximum_search_range = evaluation_context->maximum_allowable_range;
 if (actor->root_vehicle_index != -1)
  ai_get_center_of_mass(actor->root_vehicle_index, &evaluation_context->center_of_mass);
 else
  ai_get_center_of_mass(actor->unit_index, &evaluation_context->center_of_mass);
 short saved_type = evaluation_context->evaluation_mode;
 evaluation_context->find_path_distance_to_target = (saved_type == _firing_point_evaluation_mode_pursue || saved_type == _firing_point_evaluation_mode_postsearch || saved_type == _firing_point_evaluation_mode_uncover);
 evaluation_context->standing = actor_get_standing(actor_index);
 evaluation_context->has_target = false;
 if (saved_type == _firing_point_evaluation_mode_guard && evaluation_context->find_direction_from_target == 0) {
  evaluation_context->has_target = false;
 } else if (evaluation_context->specific_target_enable) {
  evaluation_context->has_target = true;
  evaluation_context->target_point = evaluation_context->specific_target_point;
  evaluation_context->target_pathfinding_point = evaluation_context->specific_target_pathfinding_point;
  evaluation_context->target_pathfinding_sector_ref = evaluation_context->specific_target_sector_ref;
  evaluation_context->target_cluster_ref = evaluation_context->specific_target_cluster_ref;
  evaluation_context->target_current_distance = actor_setup_distance3d(&actor->position.body_position, &evaluation_context->target_point);
  evaluation_context->target_prop_index = -1;
  evaluation_context->target_ignore_object_index = -1;
  evaluation_context->target_danger_radius = 0.0f;
  actor_estimate_position(actor->unit_index, _unit_estimate_head_standing, &evaluation_context->target_point, 0, 0, 0, &evaluation_context->target_head_position);
  evaluation_context->target_line_of_sight_position = evaluation_context->target_head_position;
 } else {
  long prop_choice;
  if (saved_type == _firing_point_evaluation_mode_panic)
   prop_choice = actor->retreat_target_prop_index_unsigned;
  else
   prop_choice = actor->target_prop_index;
  if (prop_choice != -1) {
   prop_ref_datum *ref = &((prop_ref_datum *)tls_prop_ref_data()->data)[datum_index_to_absolute_index(prop_choice)];
   prop_state *state = prop_state_get(ref);
   long owner = ref->tracking_index;
   prop_view *view2 = 0;
   if (owner != -1) {
    tracking_datum *addr = &((tracking_datum *)tls_prop_data()->data)[datum_index_to_absolute_index(owner)];
    if (addr != 0)
     view2 = &addr->view;
   }
   object_datum *obj = (object_datum *)((object_header_datum *)object_header_data->data)[datum_index_to_absolute_index(ref->object_index)].datum;
   prop_find_pathfinding_location(actor_index, prop_choice);
   evaluation_context->has_target = true;
   evaluation_context->target_point = state->body_position;
   evaluation_context->target_pathfinding_point = state->pathfinding_point;
   evaluation_context->target_pathfinding_sector_ref = state->pathfinding_sector_ref;
   evaluation_context->target_current_distance = ref->distance;
   evaluation_context->target_prop_index = prop_choice;
   evaluation_context->target_head_position = state->head_position;
   evaluation_context->target_ignore_object_index = -1;
   if ((unsigned char)state->body_location.cluster_reference.bsp_index != 255)
    evaluation_context->target_cluster_ref = state->body_location.cluster_reference;
   else
    evaluation_context->target_cluster_ref.value() = -1;
   if (obj->object_identifier.get_type() == _object_type_biped && obj->parent_object_index != -1)
    evaluation_context->target_ignore_object_index = setup_object_get_ultimate_parent(obj->parent_object_index);
   else
    evaluation_context->target_ignore_object_index = setup_object_get_ultimate_parent(ref->object_index);
   if (evaluation_context->evaluation_mode == _firing_point_evaluation_mode_cover && ((_object_mask_unit & (1 << obj->object_identifier.get_type())) != 0) && ref->line_of_sight < _ai_line_of_sight_occluded &&
       (view2 != 0 && view2->last_visible_time >= 0))
   {
    real_point3d tmp;
    ai_point_get_position(&view2->last_visible_position, &tmp);
    actor_estimate_position(ref->object_index, _unit_estimate_head_standing, &tmp, 0, 0, 0, &evaluation_context->target_line_of_sight_position);
    {
     s_cluster_reference cluster = scenario_cluster_reference_from_point(&evaluation_context->target_line_of_sight_position);
     evaluation_context->target_cluster_ref = cluster;
    }
   } else {
    evaluation_context->target_line_of_sight_position = state->center_of_mass;
   }
   {
    character_vitality_properties *vit = character_definition_vitality_properties_get(actor->character_definition_index);
    evaluation_context->target_danger_radius = 0.0f;
    if (vit != 0)
     evaluation_context->target_danger_radius = vit->suicide_radius;
   }
   if (view2 != 0 && ref->status >= _prop_status_orphan && evaluation_context->target_has_hint_vector == 0) {
    evaluation_context->target_has_hint_vector = true;
    evaluation_context->target_hint_vector = view2->orphan_hint_vector;
   }
   {
    short t = evaluation_context->evaluation_mode;
    evaluation_context->target_line_of_sight_optional = evaluation_context->target_line_of_sight_optional | (t == _firing_point_evaluation_mode_guard || t == _firing_point_evaluation_mode_avoid);
   }
  }
 }
 if (evaluation_context->has_target != 0) {
  short t = evaluation_context->evaluation_mode;
  if (t == _firing_point_evaluation_mode_fight || t == _firing_point_evaluation_mode_uncover || t == _firing_point_evaluation_mode_cover || t == _firing_point_evaluation_mode_avoid)
   evaluation_context->find_direction_from_target = true;
 }
 if (evaluation_context->target_has_hint_vector) {
  evaluation_context->target_hint_vector.k = 0.0f;
  evaluation_context->target_has_hint_vector = normalize3d(&evaluation_context->target_hint_vector) > 0.0f;
 }
 {
  character_weapon_properties *weapon = actor_weapon_properties_get(actor_index);
  if (weapon != 0 && actor_setup_magnitude_squared3d(&weapon->gun_offset_stand) > 0.0001f) {
   evaluation_context->has_gun_offset_stand = true;
   evaluation_context->gun_offset_stand = weapon->gun_offset_stand;
  } else {
   evaluation_context->has_gun_offset_stand = false;
  }
 }
 if (actor->unit_index != -1)
  evaluation_context->allow_crouching = motor_animation_test_mode(actor->unit_index, _string_id_global__crouch);
 if (actor->danger_zone.danger_type > _actor_danger_zone_none) {
  long pref = actor->danger_zone.pref_index;
  if ((pref == -1 || ((prop_ref_datum *)tls_prop_ref_data()->data)[datum_index_to_absolute_index(pref)].status >= _prop_status_acknowledged) &&
      !(actor->danger_zone.current_distance_from_actor >= actor->danger_zone.bounding_sphere_radius + 3.0f)) {
   evaluation_context->find_path_direction_from_actor = 1;
   evaluation_context->avoid_danger_zones = 1;
  }
 }
 if (actor->vehicle_driver_type == _actor_vehicle_driver_directional_flying) {
  evaluation_context->directional_driving = true;
  evaluation_context->directional_driving_cannot_stop = true;
 }
 // Unreachable positions remain eligible when combat permits them.
 evaluation_context->flying |= actor->flying;
 {
  character_movement_properties *move = character_definition_movement_properties_get(actor->character_definition_index);
  if (move != 0) {
   if (evaluation_context->disallow_perch) {
    evaluation_context->prefer_perch = false;
    evaluation_context->allow_perch = false;
   } else {
    evaluation_context->prefer_perch |= ((move->flags & FLAG(_character_movement_prefer_wall_movement)) != 0);
    evaluation_context->allow_perch |= evaluation_context->prefer_perch;
    evaluation_context->allow_perch &= ((move->flags & FLAG(_character_movement_perch)) || (move->flags & FLAG(_character_movement_climb)));
   }
   if (move->flags & FLAG(_character_movement_has_flying_mode)) {
    if (evaluation_context->allow_perch)
     evaluation_context->allow_fly_to_perch = true;
    evaluation_context->allow_flying = true;
   }
   object_datum *unit = (object_datum *)((object_header_datum *)object_header_data->data)[datum_index_to_absolute_index(actor->unit_index)].datum;
   if (*(long *)((char *)unit + ((unit_datum *)unit)->unit.motor_state_offset) == 5) {
    character_general_properties *gen = character_definition_general_properties_get(actor->character_definition_index);
    if (gen != 0 && !(gen->flags & FLAG(_character_general_flying_bit)) && (move->flags & FLAG(_character_movement_has_flying_mode)))
     evaluation_context->flying = true;
   }
  } else {
   evaluation_context->allow_perch = false;
   evaluation_context->allow_flying = false;
   evaluation_context->allow_fly_to_perch = false;
  }
 }
 evaluation_context->attack_vector_count = 0;
 evaluation_context->friend_attack_vector_count = 0;
 evaluation_context->dangerous_enemy_attack_vector_count = 0;
 evaluation_context->allow_flying |= evaluation_context->flying;
 bool docombat = false;
 if (actor->combat_status >= _actor_combat_status_definite) {
  long clump = actor->clump_index;
  if (clump != -1 && ((clump_datum *)tls_clump_data()->data)[datum_index_to_absolute_index(clump)].num_members > 1)
   docombat = true;
 }
 switch (evaluation_context->evaluation_mode) {
 case _firing_point_evaluation_mode_fight:
 case _firing_point_evaluation_mode_cover:
 case _firing_point_evaluation_mode_uncover:
 case _firing_point_evaluation_mode_avoid:
  break;
 default:
  docombat = false;
  break;
 }
 if (docombat) {
  long prop_ref_index = ((actor_datum *)actor_data->data)[datum_index_to_absolute_index(actor_index)].first_prop_ref_index;
  while (evaluation_context->attack_vector_count < 32 && prop_ref_index != -1) {
   prop_ref_datum *pr = &((prop_ref_datum *)tls_prop_ref_data()->data)[datum_index_to_absolute_index(prop_ref_index)];
   long own = pr->tracking_index;
   prop_ref_index = pr->actor_next_prop_ref_index;
   prop_state *sv;
   if (own != -1)
    sv = &((tracking_datum *)tls_prop_data()->data)[datum_index_to_absolute_index(own)].state;
   else
    sv = &((prop_datum *)tls_ai_prop_data()->data)[datum_index_to_absolute_index(pr->prop_index)].state;
   prop_datum *pd = &((prop_datum *)tls_ai_prop_data()->data)[datum_index_to_absolute_index(pr->prop_index)];
   real_vector3d aiming;
   if (pr->status >= _prop_status_acknowledged && sv->vehicle_index == -1 && sv->dead == 0 && pd->enemy == 0 && pd->player != 0 &&
       actor_player_is_attacking(pd->object_index, &aiming) != 0)
   {
    evaluation_context->attack_vectors[evaluation_context->attack_vector_count].type = _firing_position_attack_vector_friend_player;
    evaluation_context->attack_vectors[evaluation_context->attack_vector_count].point = sv->body_position;
    evaluation_context->attack_vectors[evaluation_context->attack_vector_count].vector = aiming;
    evaluation_context->attack_vectors[evaluation_context->attack_vector_count].object_index = pd->object_index;
    evaluation_context->attack_vector_count++;
    evaluation_context->friend_attack_vector_count++;
   }
  }
  long clump = actor->clump_index;
  if (clump != -1) {
   long cur = ((clump_datum *)tls_clump_data()->data)[datum_index_to_absolute_index(clump)].first_actor_index;
   while (evaluation_context->attack_vector_count < 32 && cur != -1) {
    long idx = cur;
    actor_datum *other = &((actor_datum *)actor_data->data)[datum_index_to_absolute_index(cur)];
    cur = other->clump_next_actor_index;
    real_vector3d aiming;
    if (other != actor && other->root_vehicle_index == -1 && actor_attacking_target(idx, &aiming)) {
     evaluation_context->attack_vectors[evaluation_context->attack_vector_count].type = _firing_position_attack_vector_friend;
     evaluation_context->attack_vectors[evaluation_context->attack_vector_count].point = other->position.body_position;
     evaluation_context->attack_vectors[evaluation_context->attack_vector_count].vector = aiming;
     evaluation_context->attack_vectors[evaluation_context->attack_vector_count].object_index = other->unit_index;
     evaluation_context->attack_vector_count++;
     evaluation_context->friend_attack_vector_count++;
    }
   }
  }
 }
 if (actor->arrived == 0 || (actor->attached_vehicle_index != -1 && actor->attachment_status >= _vehicle_attachment_recent))
  evaluation_context->disallow_dynamic_positions = true;
 if (evaluation_context->allow_cornering) {
  if (actor->squad_limbo) {
   evaluation_context->allow_cornering = false;
  } else {
   long unit = actor->unit_index;
   if (unit == -1 || !motor_animation_test_mode(unit, _string_id_global__corner_cover_left) || !motor_animation_test_mode(unit, _string_id_global__corner_cover_right))
    evaluation_context->allow_cornering = false;
  }
 }
 if (!evaluation_context->disallow_dynamic_positions && (evaluation_context->allow_cornering || evaluation_context->evaluation_mode == _firing_point_evaluation_mode_cover))
  evaluation_context->dynamic_markers_valid = dynamic_firing_positions_find(actor_index, evaluation_context, evaluation_context->allow_cornering, evaluation_context->evaluation_mode == _firing_point_evaluation_mode_cover);
 evaluation_context->flight_cache.point_count = 0;
}
// @address 0x12ac40 ?actor_select_firing_position@@YA?AUfiring_position_ref@@JPAUfiring_position_evaluation_context@@PAUfiring_position@@PAJPAUpath_state@@PA_N@Z
struct firing_position_ref actor_select_firing_position(long actor_index, struct firing_position_evaluation_context *evaluation_context, struct firing_position *best_firing_position,
    // match: 0x12ac40: pointer __restrict qualifier prevents alias reload
    long *current_owner, struct path_state *area_path_state, bool *__restrict area_path_state_valid)
{
    actor_datum *actor;
    firing_position positions[0x200];
    short count;
    *area_path_state_valid = 0;
    actor = &((actor_datum *)actor_data->data)[datum_index_to_absolute_index(actor_index)];
    if (actor->swarm != 0)
        return FP_REF_NONE;
    actor_find_pathfinding_location(actor_index);
    actor_setup_evaluation_context(actor_index, evaluation_context);
    if (actor->searching)
        actor->search_areas_available = 1;
    count = actor_get_available_firing_positions(actor_index, positions, 0x200, evaluation_context);
    return actor_select_firing_position_internal(actor_index, evaluation_context, positions, count, best_firing_position, current_owner, area_path_state, area_path_state_valid);
}

struct path_error_info;
struct path_debug_storage;
struct path_input;


static __forceinline actor_datum *actor_firing_position_select_actor_get(long actor_index)
{
    return &((actor_datum *)actor_data->data)[datum_index_to_absolute_index(actor_index)];
}
static __forceinline prop_ref_datum *actor_firing_position_select_prop_ref_get(long prop_ref_index)
{
    return &((prop_ref_datum *)tls_prop_ref_data()->data)[datum_index_to_absolute_index(prop_ref_index)];
}

static __forceinline void actor_firing_position_select_path_input_new(
    path_input *input, float radius, bool pathfinding_type, long unit_index, float danger_cost)
{
    memset(input, 0, sizeof(*input));
    input->pathfinding_radius = radius;
    input->ignore_broken_surfaces = pathfinding_type;
    input->ignore_source_object_index = unit_index;
    input->ignore_target_object_index = -1;
    input->hint_link_penalty = danger_cost;
}
static __forceinline void actor_firing_position_select_path_input_set_start(path_input *input, const c_ai_point3d *point, c_sector_ref sector)
{
    input->start_valid = true;
    input->start_point = *point;
    input->start_sector_ref = sector;
}
static __forceinline void actor_firing_position_select_path_input_set_search_bounds(path_input *input, float radius)
{
    input->search_bounded = true;
    input->search_maximum_distance = radius;
}
// @rdata 0x82022e1c
static const float k_actor_select_attractor_inner_radius_scale = 0.5f;

static __forceinline void actor_firing_position_select_path_input_set_attractor(
    path_input *input, const real_point3d *point, float radius, float inner_radius, long object_index, float weight, bool blocking)
{
    input->attractor_valid = true;
    input->attractor_point = *point;
    input->attractor_radius = radius;
    input->attractor_obstacle_radius = inner_radius;
    input->attractor_object_index = object_index;
    input->attractor_weight = weight;
    input->obstacle_avoid_attractor = blocking;
}
// @rdata 0x8202496c
static const float k_actor_select_epsilon = 0.0001f;

static __forceinline float actor_firing_position_select_distance_limit(const float *limit)
{
    return *limit;
}

static __forceinline void actor_firing_position_select_set_reference(firing_position_ref *result, const firing_position *position)
{
    *result = position->original_index;
}

static __forceinline float actor_firing_position_select_normalize3d(real_vector3d *vector)
{
    float length = sqrtf(magnitude_squared3d(vector));
    if (fabsf(length) >= k_actor_select_epsilon) {
        float inverse = 1.0f / length;
        vector->i *= inverse;
        vector->j *= inverse;
        vector->k *= inverse;
        return length;
    }
    return 0.0f;
}

static __forceinline bool actor_firing_position_select_post_evaluate(long actor_index, firing_position_evaluation_context *context)
{
    const post_evaluator_table_entry *evaluator = g_firing_position_post_evaluators;
    bool result = true;
    context->post_evaluation_bound = 0.0f;
    while (result && evaluator->evaluation_function) {
        if (evaluator->evaluation_mode_mask & (long)(1ULL << context->evaluation_mode))
            result = evaluator->evaluation_function(actor_index, context, 0);
        evaluator++;
    }
    return result;
}
static const void *actor_firing_position_select_hash_table_find(s_hash_table *table, const void *key, s_firing_position_hash_search_result output)
{
    const void *result = 0;
    s_hash_table_bucket *node = (s_hash_table_bucket *)hash_table_find_internal((s_hash_table *)table, key);
    if (node) {
        if (output.ptr - 1)
            memcpy(output.ptr - 1, node + 1, table->user_data_size);
        result = node->key;
    }
    return result;
}
static long actor_firing_position_select_firing_position_owner(firing_position_ref reference)
{
    long owner = -1;
    s_firing_position_hash_search_result output;
    output.ptr = (int *)&owner + 1;
    actor_firing_position_select_hash_table_find(g_actor_firing_position_hash, (const void *)(uintptr_t)reference.value, output);
    return owner;
}

static __forceinline void actor_firing_position_select_copy_selected_position(
    long actor_index, const firing_position *best, firing_position *current_position, firing_position_ref *result, long *owner_actor_index)
{
    if (current_position)
        *current_position = *best;
    *(long *)result = best->reference;
    if (owner_actor_index) {
        if (!fp_ref_equals(*result, FP_REF_CURRENT)) {
            long owner = actor_firing_position_select_firing_position_owner(*result);
            if (owner != actor_index)
                *owner_actor_index = owner;
            else
                *owner_actor_index = -1;
        }
        else {
            *owner_actor_index = -1;
        }
    }
}

// @address 0x12c2a8 ?actor_select_firing_position_internal@@YA?AUfiring_position_ref@@JPAUfiring_position_evaluation_context@@PAUfiring_position@@F1PAJPAUpath_state@@PA_N@Z
firing_position_ref actor_select_firing_position_internal(long actor_index, firing_position_evaluation_context *evaluation_context,
    firing_position *fp_array, short num_firing_positions, firing_position *best_firing_position, long *current_owner,
    // match: 0x12c2a8: pointer __restrict qualifier prevents alias reload
    path_state *area_path_state, bool *__restrict area_path_state_valid)
{
    actor_datum *actor = actor_firing_position_select_actor_get(actor_index);
    float best_score = 0.0f;
    float maximum_distance = actor_firing_position_select_distance_limit(&actor_firing_position_guard_maximum);
    firing_position_ref result = FP_REF_NONE;
    long count = num_firing_positions;
    bool any_within_radius = false;
    bool any_outside_radius = false;
    bool danger_close = false;
    short best_index = -1;
    *area_path_state_valid = false;
    tls_actor_globals()->selected_firing_position_this_tick = true;
    if (count == 0) {
        actor_clear_discarded_firing_positions(actor_index, false);
        result = FP_REF_NONE;
    }
    else {
        bool path_distances_computed = false;
        if (evaluation_context->has_target && evaluation_context->find_path_distance_to_target) {
            if (evaluation_context->flying) {
                for (short index = 0; index < count; index++)
                    path_distance_to_target_flying_point(&fp_array[index], evaluation_context);
            }
            else if (evaluation_context->target_pathfinding_sector_ref.valid()) {
                character_movement_properties *movement = character_definition_movement_properties_get(actor->character_definition_index);
                c_path_state path;
                path_input input;
                special_movement special;
                actor_firing_position_select_path_input_new(&input, movement->pathfinding_radius, actor->ignorant_of_broken_surfaces, -1, 0.0f);
                actor_firing_position_select_path_input_set_start(&input, &evaluation_context->target_pathfinding_point, evaluation_context->target_pathfinding_sector_ref);
                actor_firing_position_select_path_input_set_search_bounds(&input, 20.0f);
                actor_special_movement_new(actor_index, &special);
                path_state_new(&input, (path_state *)path.m_path_state, 0, 0, &special, 0);
                path_state_find((path_state *)path.m_path_state);
                for (short index = 0; index < count; index++) {
                    firing_position *position = &fp_array[index];
                    if ((position->perch_point && evaluation_context->allow_fly_to_perch) || (position->flight_point && evaluation_context->allow_flying)) {
                        path_distance_to_target_flying_point(position, evaluation_context);
                    }
                    else {
                        path_state_estimated_distance((path_state *)path.m_path_state, (const c_ai_point3d *)position->definition,
                            position->definition->sector_ref,
                            &position->path_distance_to_target, 0, evaluation_context->find_path_direction_from_target ? &position->path_direction_from_target : 0);
                        path_distances_computed = true;
                    }
                }
            }
            else if (actor_is_giant(actor_firing_position_select_actor_get(actor_index))) {
                if (count > 0) {
                    const real_point3d *target = &evaluation_context->target_point;
                    short index = 0;
                    do {
                        firing_position *position = &fp_array[index];
                        float x = position->world_position.x - target->x;
                        float y = position->world_position.y - target->y;
                        float z = position->world_position.z - target->z;
                        position->path_distance_to_target = sqrtf(x * x + (z * z + y * y));
                        index++;
                    } while (index < count);
                }
            }
        }
        if (!path_distances_computed && evaluation_context->find_path_direction_from_target) {
            for (short index = 0; index < count; index++) {
                firing_position *position = &fp_array[index];
                vector_from_points3d(&evaluation_context->target_point, &position->world_position, &position->path_direction_from_target);
                normalize3d(&position->path_direction_from_target);
            }
        }
        if (evaluation_context->has_target && evaluation_context->find_direction_from_target) {
            for (short index = 0; index < count; index++) {
                firing_position *position = &fp_array[index];
                vector_from_points3d(&evaluation_context->target_point, &position->world_position, &position->direction_from_target);
                actor_firing_position_select_normalize3d(&position->direction_from_target);
            }
        }
        bool use_area_path = true;
        if (evaluation_context->flying || evaluation_context->use_straight_line_distance_to_fp)
            use_area_path = false;
        if (use_area_path) {
            path_input input;
            special_movement special;
            s_hint_penalty_cache hints;
            actor_path_input_new(actor_index, &input);
            actor_firing_position_select_path_input_set_search_bounds(&input, evaluation_context->maximum_search_range);
            if (evaluation_context->attractor_enable && evaluation_context->has_target) {
                long object_index = -1;
                if (evaluation_context->target_prop_index != -1)
                    object_index = actor_firing_position_select_prop_ref_get(evaluation_context->target_prop_index)->object_index;
                actor_firing_position_select_path_input_set_attractor(&input, &evaluation_context->target_point, evaluation_context->attractor_radius,
                    evaluation_context->attractor_radius *k_actor_select_attractor_inner_radius_scale, object_index, evaluation_context->attractor_weight,
                    !evaluation_context->attractor_no_avoid);
            }
            else if (actor->danger_zone.danger_type > _actor_danger_zone_none) {
                actor_firing_position_select_path_input_set_attractor(&input, &actor->danger_zone.position, actor->danger_zone.danger_radius,
                    actor->danger_zone.danger_radius, actor->danger_zone.object_index, 10.0f, true);
            }
            actor_special_movement_new(actor_index, &special);
            actor_penalty_cache_new(actor_index, &hints);
            path_state_new(&input, area_path_state, 0, 0, &special, &hints);
            if (path_state_find(area_path_state))
                *area_path_state_valid = true;
        }
        float danger_distance = 0.0f;
        combat_range_get_actor_weapon_bounds(actor_index, 0, 0, &danger_distance);
        for (short index = 0; index < count; index++) {
            firing_position *position = &fp_array[index];
            if (evaluation_context->has_target) {
                float distance_squared = distance_squared3d(&evaluation_context->target_point, &position->world_position);
                position->linear_distance_squared_to_target = distance_squared;
                if (!danger_close && distance_squared < danger_distance * danger_distance)
                    danger_close = true;
            }
            real_vector3d direction;
            vector_from_points3d(&actor->position.body_position, &position->world_position, &direction);
            float distance_squared = magnitude_squared3d(&direction);
            if (distance_squared < evaluation_context->maximum_search_range * evaluation_context->maximum_search_range) {
                if (use_area_path && !(position->perch_point && evaluation_context->allow_fly_to_perch) && !(position->flight_point && evaluation_context->allow_flying)) {
                    path_state_estimated_distance(area_path_state, (const c_ai_point3d *)position->definition, position->definition->sector_ref,
                        &position->path_distance_from_actor, &position->path_closest_approach_to_target, evaluation_context->find_path_direction_from_actor ? &position->path_direction_from_actor : 0);
                }
                else {
                    position->path_closest_approach_to_target = sqrtf(point_to_line_distance_squared3d(&evaluation_context->target_point, &actor->position.body_position, &direction));
                    position->path_distance_from_actor = actor_firing_position_select_normalize3d(&direction);
                    if (evaluation_context->find_path_direction_from_actor)
                        position->path_direction_from_actor = direction;
                }
            }
            if (position->path_distance_from_actor < evaluation_context->maximum_search_range) {
                any_within_radius = true;
            }
            else {
                position->rejected = true;
                position->valid = false;
                if (position->path_distance_from_actor < maximum_distance)
                    any_outside_radius = true;
            }
        }
        if (!any_within_radius && !any_outside_radius && !evaluation_context->flying && !actor->in_midair &&
            (!actor->sector_ref.valid() || (*area_path_state_valid && count > 0 && area_path_state->node_count < 30)))
            actor->isolation_count++;
        else
            actor->isolation_count = 0;
        if (evaluation_context->allow_outside_range && !any_within_radius) {
            *area_path_state_valid = false;
            unsigned long *seed = tls_random_seed();
            random_seed_next(seed);
            best_index = (short)(((*seed >> 16) * count) >> 16);
            actor_clear_discarded_firing_positions(actor_index, false);
            if (!firing_position_forced_evaluation(actor_index, evaluation_context, &fp_array[best_index]))
                best_index = -1;
        }
        else {
            short line_of_sight_count = 0;
            firing_position_pre_evaluate(actor_index, evaluation_context, num_firing_positions, fp_array);
            long sorted_indices[2048];
            for (short index = 0; index < count; index++)
                sorted_indices[index] = index;
            global_temporary_sort_firing_position_count = num_firing_positions;
            global_temporary_sort_firing_position_array = fp_array;
            if ((unsigned long)count >= 2)
                templated_sort<long>::qsort(sorted_indices, count, (bool (*)(long, long, const void *))firing_position_compare, 0);
            evaluation_context->post_evaluation_bounded = actor_firing_position_select_post_evaluate(actor_index, evaluation_context);
            bool out_of_evaluations = false;
            bool done = false;
            while (!done && !out_of_evaluations) {
                float best_hide_score = actor_firing_position_guard_minimum;
                short best_hide_count = 0;
                firing_position *position = fp_array;
                for (short index = 0; index < count; index++, position++) {
                    if (position->valid) {
                        if (position->avoidance > best_hide_score) {
                            best_hide_score = position->avoidance;
                            best_hide_count = 1;
                        }
                        else if (position->avoidance == best_hide_score) {
                            best_hide_count++;
                        }
                    }
                }
                short remaining = best_hide_count;
                if (remaining == 0)
                    break;
                if (best_index == -1)
                    best_score = best_hide_score;
                done = false;
                bool cannot_improve = false;
                for (short sorted_index = 0; sorted_index < count; sorted_index++) {
                    if (cannot_improve && done && best_index != -1)
                        break;
                    short index = (short)sorted_indices[sorted_index];
                    firing_position *position = &fp_array[index];
                    bool valid = position->valid;
                    if (!valid && !position->post_evaluated) {
                        out_of_evaluations = true;
                        break;
                    }
                    float hide_score = position->avoidance;
                    bool forced = hide_score < best_hide_score - actor_firing_position_guard_concealment_score;
                    position->avoided = forced;
                    if (evaluation_context->post_evaluation_bounded && !cannot_improve) {
                        float evaluation = position->preference + position->avoidance;
                        float upper_bound = evaluation + evaluation_context->post_evaluation_bound;
                        cannot_improve = upper_bound <= best_score;
                    }
                    if (!valid || forced)
                        continue;
                    bool evaluated = position->post_evaluated;
                    if (cannot_improve && hide_score != best_hide_score)
                        continue;
                    if (!position->post_evaluated) {
                        position->pre_preference = position->preference;
                        position->pre_avoidance = hide_score;
                        position->post_evaluated = true;
                        if (evaluation_context->has_target || (evaluation_context->direction_preference_valid && evaluation_context->direction_preference_cover)) {
                            short maximum_line_of_sight_count = 40;
                            if (tls_actor_globals()->fast_and_dumb_ai)
                                maximum_line_of_sight_count = 10;
                            if (line_of_sight_count >= maximum_line_of_sight_count) {
                                out_of_evaluations = true;
                                break;
                            }
                            firing_position_compute_line_of_sight(actor_index, evaluation_context, position);
                            line_of_sight_count++;
                        }
                        evaluated = firing_position_post_evaluate(actor_index, evaluation_context, position);
                    }
                    if (position->avoidance == best_hide_score) {
                        done = done || evaluated;
                        if (--remaining == 0 && !done)
                            break;
                    }
                    if (evaluated) {
                        float score = position->preference + position->avoidance;
                        if (best_index == -1 || score > best_score) {
                            best_index = index;
                            best_score = score;
                        }
                    }
                }
            }
        }
    }
    if (best_index != -1) {
        firing_position *best = &fp_array[best_index];
        if (best_firing_position)
            *best_firing_position = *best;
        result = best->original_index;
        if (current_owner) {
            if (!fp_ref_equals(result, FP_REF_CURRENT)) {
                long owner = actor_firing_position_select_firing_position_owner(result);
                if (owner != actor_index)
                    *current_owner = owner;
                else
                    *current_owner = -1;
            }
            else {
                *current_owner = -1;
            }
        }
        if ((best->perch_point && evaluation_context->allow_fly_to_perch) || best->flight_point) {
            if (!*area_path_state_valid) {
                path_input input;
                actor_path_input_new(actor_index, &input);
                path_state_new(&input, area_path_state, 0, 0, 0, 0);
                *area_path_state_valid = true;
            }
            area_path_state->flight_cache = evaluation_context->flight_cache;
        }
    }
    if (evaluation_context->has_target && evaluation_context->target_prop_index != -1) {
        if ((!danger_close && !evaluation_context->ignore_combat_range_unassailable &&
            actor_firing_position_select_prop_ref_get(evaluation_context->target_prop_index)->visibility <= _actor_perception_partial) ||
            (evaluation_context->evaluation_mode == _firing_point_evaluation_mode_fight && best_index == -1))
            actor_perception_unassailable(actor_index, evaluation_context->target_prop_index, true, true);
    }
    return result;
}
static const float actor_firing_position_attack_default_radius = 4.0f;
static const float actor_firing_position_attack_exposed_scale = 1.0f;
static const float actor_firing_position_attack_leader_scale = 5.0f;
__forceinline c_combat_range::c_combat_range()
{
  m_leader_index = -1;
  m_weapon_range_valid = false;
  m_target_danger_valid = false;
  m_constraints_valid = false;
  m_leader_constraints_valid = false;
  m_target_valid = false;
  m_follower_count = 0;
  m_max_leader_dist = 0.0f;
  m_follower_min_range = actor_firing_position_guard_maximum;
  m_follower_max_range = 0.0f;
  m_constraints_min = 0.0f;
  m_constraints_max = actor_firing_position_guard_maximum;
  m_leader_constraints_min = 0.0f;
  m_leader_constraints_max = actor_firing_position_guard_maximum;
 }

__forceinline void c_combat_range::add_actors_from_task(short objective_index, short task_index)
{
  task_actor_iterator iterator;
  task_actor_iterator_new(objective_index, task_index, &iterator);
  while (task_actor_iterator_next(&iterator))
   add_actor(iterator.actor_index);
 }

__forceinline void c_combat_range::add_actors_from_squad_task(long squad_index)
{
  if (squad_index != -1) {
   squad_datum *squad = &((squad_datum *)squad_data->data)[datum_index_to_absolute_index(squad_index)];
   if (squad_valid_task((squad_datum *)squad))
    add_actors_from_task(squad->objective_index, squad->task_index);
  }
 }

__forceinline void c_combat_range::set_custom_weapon_range(float minimum, float maximum, float firing_max)
{
  m_weapon_range_min = minimum;
  m_weapon_range_max = maximum;
  m_firing_range_max = firing_max;
  m_weapon_range_valid = true;
 }

__forceinline void c_combat_range::set_target_danger_radius(float radius)
{
  m_target_danger_radius = radius;
  m_target_danger_valid = true;
 }

__forceinline void c_combat_range::set_target(real_point3d *target_point)
{
  m_target_point = *target_point;
  m_target_valid = true;
 }

__forceinline void c_combat_range::set_target(real_point3d *target_point, float danger_radius)
{
  set_target(target_point);
  set_target_danger_radius(danger_radius);
 }
static __forceinline void actor_firing_position_attack_add_evaluation(
    firing_position_evaluation_context *context, firing_position *position, float evaluation, short type, short mode)
{
 if (mode == _evaluation_type_preference)
  position->preference += evaluation;
 else if (mode == _evaluation_type_avoidance)
  position->avoidance += evaluation;
}
static __forceinline short actor_firing_position_reference_frame(const c_ai_point3d *point) { return point->m_reference_frame; }

static __forceinline float actor_firing_position_attack_dot(const real_vector3d *a, const real_vector3d *b)
{
 return a->i * b->i + a->j * b->j + a->k * b->k;
}
static __forceinline real_vector3d *actor_firing_position_attack_point_from_line(
    const real_vector3d *point, const real_vector3d *vector, float t, real_vector3d *result)
{
 result->i = point->i + vector->i * t;
 result->j = point->j + vector->j * t;
 result->k = point->k + vector->k * t;
 return result;
}
// @address 0x579c98 ?pre_evaluator_attack@@YAXJPAUfiring_position_evaluation_context@@FPAUfiring_position@@@Z
void pre_evaluator_attack(long actor_index, firing_position_evaluation_context *evaluation_context, short firing_position_count, firing_position *firing_positions)
{
 actor_datum *actor = &((actor_datum *)actor_data->data)[datum_index_to_absolute_index(actor_index)];
 if (evaluation_context->has_target) {
  c_combat_range combat_range;
  if (actor->squad_index != -1 && squad_get_leader((short)actor->squad_index) != -1)
   combat_range.add_actors_from_squad_task(actor->squad_index);
  if (evaluation_context->manual_combat_range_min > 0.0f && evaluation_context->manual_combat_range_max > 0.0f && evaluation_context->manual_firing_range_max > 0.0f)
   combat_range.set_custom_weapon_range(evaluation_context->manual_combat_range_min, evaluation_context->manual_combat_range_max, evaluation_context->manual_firing_range_max);
  combat_range.set_target(&evaluation_context->target_point, evaluation_context->target_danger_radius);
  if (combat_range.place_actor(actor_index)) {
   short index;
   firing_position *position;
   for (index = 0, position = firing_positions; index < firing_position_count; index++, position++) {
    if (position->valid) {
     float distance = square_root(position->linear_distance_squared_to_target);
     if (combat_range.m_range_max_firing > 0.0f && distance > 0.8f * combat_range.m_range_max_firing) {
      float penalty = -1.0f * actor_firing_position_attack_exposed_scale * (distance - 0.8f * combat_range.m_range_max_firing);
      penalty = PIN(penalty, -500.0f, 0.0f);
      actor_firing_position_attack_add_evaluation(evaluation_context, position, penalty, _evaluator_attack_weaponrange, _evaluation_type_avoidance);
     }
     float bonus = 0.0f;
     float penalty = 0.0f;
     if (distance > combat_range.m_range_max_inner) {
      penalty = -10.0f * MIN((distance - combat_range.m_range_max_inner) / (combat_range.m_range_max_outer - combat_range.m_range_max_inner), 1.0f);
     } else if (distance > combat_range.m_range_ideal) {
      bonus = (10.0f * (combat_range.m_range_max_inner - distance)) / (combat_range.m_range_max_inner - combat_range.m_range_ideal);
     } else if (evaluation_context->ignore_lower_bound) {
      bonus = 10.0f;
     } else if (distance > combat_range.m_range_min_inner) {
      bonus = (10.0f * (distance - combat_range.m_range_min_inner)) / (combat_range.m_range_ideal - combat_range.m_range_min_inner);
     } else {
      penalty = -10.0f * MIN((combat_range.m_range_min_inner - distance) / (combat_range.m_range_min_inner - combat_range.m_range_min_outer), 1.0f);
     }
     penalty = PIN(penalty, -500.0f, 0.0f);
     actor_firing_position_attack_add_evaluation(evaluation_context, position, bonus, _evaluator_attack_idealrange, _evaluation_type_preference);
     actor_firing_position_attack_add_evaluation(evaluation_context, position, penalty, _evaluator_attack_idealrange, _evaluation_type_avoidance);
     if (actor_firing_position_reference_frame((const c_ai_point3d *)position->definition) !=
         actor_firing_position_reference_frame(&evaluation_context->target_pathfinding_point))
     {
      float penalty = -20.0f;
      actor_firing_position_attack_add_evaluation(evaluation_context, position, penalty, _evaluator_attack_same_frame_of_reference, _evaluation_type_avoidance);
     }
    }
   }
  }
 }
 if (actor->squad_index != -1 && actor->root_vehicle_index == -1 && actor_get_standing(actor_index) != _actor_standing_leader) {
  character_general_properties *properties =
      (character_general_properties *)character_definition_general_properties_get(actor->character_definition_index);
  if (!properties || !(properties->flags & FLAG(_character_general_leader_independent_bit))) {
   long leader_index = squad_get_leader((short)actor->squad_index);
   if (leader_index != -1) {
    float radius = actor_firing_position_attack_default_radius;
    real_point3d destination;
    actor_get_destination(leader_index, &destination);
    if (properties && properties->combat_max_dist_from_leader > 0.0f)
     radius = properties->combat_max_dist_from_leader;
    short index;
    firing_position *position;
    for (index = 0, position = firing_positions; index < firing_position_count; index++, position++) {
     if (position->valid) {
      float distance_squared = distance_squared2d(&destination.xy, &position->world_position.xy);
      if (distance_squared > (1.1f * radius) * (1.1f * radius)) {
       float penalty = -actor_firing_position_attack_leader_scale * (square_root(distance_squared) - 1.1f * radius);
       penalty = PIN(penalty, -500.0f, 0.0f);
       actor_firing_position_attack_add_evaluation(evaluation_context, position, penalty, _evaluator_attack_leader_distance, _evaluation_type_avoidance);
      }
     }
    }
   }
  }
 }
 short index;
 firing_position *position;
 for (index = 0, position = firing_positions; index < firing_position_count; index++, position++) {
  if (position->valid && evaluation_context->dangerous_enemy_attack_vector_count > 0) {
   float minimum_distance_squared = actor_firing_position_guard_maximum;
   for (short vector_index = 0; vector_index < evaluation_context->attack_vector_count; vector_index++) {
    if (evaluation_context->attack_vectors[vector_index].type == _firing_position_attack_vector_dangerous_enemy) {
     real_vector3d vector;
     actor_firing_position_combat_vector_from_points3d(&evaluation_context->attack_vectors[vector_index].point, &position->world_position, &vector);
     float dot = actor_firing_position_attack_dot(&vector, &evaluation_context->attack_vectors[vector_index].vector);
     if (dot > 0.0f) {
      actor_firing_position_attack_point_from_line(&vector, &evaluation_context->attack_vectors[vector_index].vector, -dot, &vector);
      float distance_squared = actor_firing_position_combat_magnitude_squared3d(&vector);
      if (distance_squared < minimum_distance_squared)
       minimum_distance_squared = distance_squared;
     }
    }
   }
   float evaluation = 6.0f;
   if (minimum_distance_squared < 12.25f)
   {
    float distance = square_root(minimum_distance_squared);
    evaluation = distance / 4.0f;
   }
   actor_firing_position_attack_add_evaluation(evaluation_context, position, evaluation, _evaluator_attack_dangerousenemy, _evaluation_type_preference);
  }
 }
}
// @address 0x57c030 ?new_firing_position@@YA_NJUfiring_position_ref@@PAUfiring_position@@PAUfiring_position_evaluation_context@@@Z
bool new_firing_position(long actor_index, firing_position_ref fp_index, firing_position *new_fp, firing_position_evaluation_context *evaluation_context)
{
 bool result = false;
 firing_position_definition *definition = firing_position_ref_get_definition(fp_index);
 if (definition != 0) {
  new_fp->definition = definition;
  new_fp->original_index = fp_index;
  new_fp->line_of_sight = _ai_line_of_sight_clear;
  new_fp->path_distance_from_actor = 3.402823466e+38F;
  new_fp->path_direction_from_actor = *global_zero_vector3d;
  new_fp->path_distance_to_target = 3.402823466e+38F;
  new_fp->direction_from_target = *global_zero_vector3d;
  new_fp->path_closest_approach_to_target = 3.402823466e+38F;
  new_fp->path_direction_from_target = *global_zero_vector3d;
  new_fp->linear_distance_squared_to_target = 0.0f;
  new_fp->preference = 0.0f;
  new_fp->avoidance = 0.0f;
  new_fp->pre_preference = 0.0f;
  new_fp->pre_avoidance = 0.0f;
  new_fp->valid = true;
  new_fp->rejected = false;
  new_fp->post_evaluated = 0;
  new_fp->avoided = false;
  new_fp->search_area = false;
  new_fp->goal_area = false;
  new_fp->leader_area = false;
  new_fp->two_sided_obstruction = false;
  new_fp->perch_point = false;
  new_fp->flight_point = false;
  new_fp->cornering_type = _action_corner_none;
  ai_point_get_position((c_ai_point3d const *)definition, &new_fp->world_position);
  if (evaluation_context != 0)
   runtime_firing_position_setup_cornering_info(actor_index, new_fp, evaluation_context);
  result = true;
 }
 return result;
}
// ---- 0x55e3b8 pre_evaluator_global ----
// @rdata 0x820242c0
static const float actor_firing_position_global_influence_scale = 5.0f;
// @rdata 0x8202496c
static const float actor_firing_position_global_epsilon = 0.0001f;
static const float actor_firing_position_global_danger_penalty = -20.0f;
static const float actor_firing_position_global_influence_reject = -10.0f;
// @rdata 0x820228ac
static const float actor_firing_position_global_influence_bonus = 10.0f;
static const float actor_firing_position_global_former_strong_bonus = 100.0f;
static const float actor_firing_position_global_moving_threshold = 0.1f;
// match: noalias declaration preserves caller live registers
static __forceinline real_vector3d *actor_firing_position_global_scale_vector3d(const real_vector3d *vector, float scale, real_vector3d *result)
{
 result->i = vector->i * scale;
 result->j = vector->j * scale;
 result->k = vector->k * scale;
 return result;
}
static __forceinline void actor_firing_position_global_add_score(
    firing_position_evaluation_context *context, firing_position *position, float evaluation, short type, short mode)
{
    position->preference += evaluation;
}
static __forceinline void actor_firing_position_global_add_hide_score(
    firing_position_evaluation_context *context, firing_position *position, float evaluation, short type, short mode)
{
    position->avoidance += evaluation;
}
static __forceinline bool actor_firing_position_global_reject(firing_position_evaluation_context *context, firing_position *position, short reason)
{
 position->rejected = true;
 return !context->allow_rejected_positions;
}
static __forceinline float actor_firing_position_global_magnitude3d(const real_vector3d *vector)
{
 return sqrtf(actor_firing_position_combat_magnitude_squared3d(vector));
}
static __forceinline float actor_firing_position_global_distance_squared3d(const real_point3d *a, const real_point3d *b)
{
 real_vector3d vector;
 return actor_firing_position_combat_magnitude_squared3d(actor_firing_position_combat_vector_from_points3d(a, b, &vector));
}
// @address 0x578220 ?pre_evaluator_global@@YAXJPAUfiring_position_evaluation_context@@FPAUfiring_position@@@Z
void pre_evaluator_global(long actor_index, firing_position_evaluation_context *evaluation_context, short firing_position_count, firing_position *firing_positions)
{
 firing_position *position;
 actor_datum *actor = &((actor_datum *)actor_data->data)[datum_index_to_absolute_index(actor_index)];
 short index;
 real_vector3d danger_vector;
 bool moving_away = false;
 if (evaluation_context->avoid_danger_zones) {
  actor_firing_position_combat_vector_from_points3d(&actor->danger_zone.position, &actor->danger_zone.predict_danger_position, &danger_vector);
  if (actor_firing_position_combat_magnitude_squared3d(&danger_vector) > actor_firing_position_global_moving_threshold) {
   real_vector3d direction;
   actor_firing_position_combat_vector_from_points3d(&actor->position.body_position, &actor->danger_zone.position, &direction);
   normalize3d(&direction);
   moving_away = actor_firing_position_attack_dot(&direction, &danger_vector) > actor_firing_position_global_moving_threshold;
  }
 }
 for (index = 0, position = firing_positions; index < firing_position_count; index++, position++) {
  if (!position->valid) continue;
  if (actor_firing_position_discarded(actor_index, position->original_index)) {
   if (actor_firing_position_global_reject(evaluation_context, position, 0)) {
    position->valid = false;
    continue;
   }
  }
  if (!position->goal_area && actor->goal_status == _actor_goal_achieved && actor->situation.highest_prop_class <= _prop_class_disregarded_orphan) {
   if (actor_firing_position_global_reject(evaluation_context, position, 0)) {
    position->valid = false;
    continue;
   }
  }
  if (evaluation_context->avoid_danger_zones) {
   float penalty = 0.0f;
   bool behind = false;
   if (moving_away) {
    real_vector3d direction;
    actor_firing_position_combat_vector_from_points3d(&position->world_position, &actor->danger_zone.position, &direction);
    normalize3d(&direction);
    if (actor_firing_position_attack_dot(&direction, &danger_vector) > actor_firing_position_global_moving_threshold) behind = true;
   }
   if (!behind) {
    if (actor_firing_position_global_distance_squared3d(&actor->danger_zone.bounding_sphere_center, &position->world_position) <
        (actor->danger_zone.bounding_sphere_radius + 2.5f) * (actor->danger_zone.bounding_sphere_radius + 2.5f))
    {
     float distance_squared;
     if (actor_firing_position_global_magnitude3d(&danger_vector) > 0.0f)
      distance_squared = point_to_line_distance_squared3d(&position->world_position, &actor->danger_zone.position, &danger_vector);
     else
     {
      real_vector3d vector;
      actor_firing_position_combat_vector_from_points3d(&position->world_position, &actor->danger_zone.position, &vector);
      distance_squared = actor_firing_position_combat_magnitude_squared3d(&vector);
     }
     if (distance_squared < actor->danger_zone.danger_radius * actor->danger_zone.danger_radius) {
      if (actor_firing_position_global_reject(evaluation_context, position, 0)) {
       position->valid = false;
       continue;
      }
      penalty = actor_firing_position_global_danger_penalty;
     }
     else if (distance_squared < (actor->danger_zone.danger_radius + 2.5f) * (actor->danger_zone.danger_radius + 2.5f)) {
      float distance = sqrtf(distance_squared);
      penalty = actor_firing_position_global_danger_penalty * (1.0f - (distance - actor->danger_zone.danger_radius) / 2.5f);
     }
    }
    actor_firing_position_global_add_hide_score(evaluation_context, position, penalty, 0, 1);
    if (actor->danger_zone.current_distance_from_center < (actor->danger_zone.bounding_sphere_radius + 3.0f) * (actor->danger_zone.bounding_sphere_radius + 3.0f) &&
        actor->danger_zone.current_distance_from_actor > actor->danger_zone.danger_radius)
    {
     float line_distance_squared = point_to_line_distance_squared3d(&actor->position.body_position, &actor->danger_zone.position, &danger_vector);
     if (line_distance_squared > actor->danger_zone.danger_radius * actor->danger_zone.danger_radius) {
      real_vector3d movement;
      actor_firing_position_global_scale_vector3d(&position->path_direction_from_actor, 3.0f, &movement);
      if (actor_firing_position_combat_magnitude_squared3d(&movement) > 0.0001f &&
          vector_to_line_distance_squared3d(&actor->position.body_position, &movement, &actor->danger_zone.position, &danger_vector) <
              actor->danger_zone.danger_radius * actor->danger_zone.danger_radius)
          {
       if (actor_firing_position_global_reject(evaluation_context, position, 0)) {
        position->valid = false;
        continue;
       }
      }
     }
    }
   }
  }
  if (evaluation_context->influence_point_count > 0) {
   float positive_distance = 1.0f;
   float negative_distance = 1.0f;
   float positive = 0.0f;
   float negative = 0.0f;
   bool reject = false;
   for (short influence_index = 0; influence_index < evaluation_context->influence_point_count; ++influence_index) {
    if (evaluation_context->influence_point[influence_index].radius > 0.0f) {
     float distance_squared = actor_firing_position_global_distance_squared3d(&position->world_position, &evaluation_context->influence_point[influence_index].point);
     float scaled_distance = distance_squared / (evaluation_context->influence_point[influence_index].radius * evaluation_context->influence_point[influence_index].radius);
     if (scaled_distance < 1.0f && evaluation_context->influence_point[influence_index].reject) {
      reject = true;
     }
     else {
      float *minimum = evaluation_context->influence_point[influence_index].attract ? &positive_distance : &negative_distance;
      if (scaled_distance < *minimum) *minimum = scaled_distance;
     }
    }
   }
   if (reject) {
    if (actor_firing_position_global_reject(evaluation_context, position, 0)) {
     position->valid = false;
     continue;
    }
    negative = actor_firing_position_global_influence_reject;
   }
   else {
    if (negative_distance < 1.0f) {
     negative = -actor_firing_position_global_influence_scale;
     negative += sqrtf(1.0f - negative_distance) * (actor_firing_position_global_influence_reject + actor_firing_position_global_influence_scale);
    }
    if (positive_distance < 1.0f) {
     positive = sqrtf(1.0f - positive_distance) * actor_firing_position_global_influence_bonus;
    }
   }
   actor_firing_position_global_add_hide_score(evaluation_context, position, negative, 0, 1);
   actor_firing_position_global_add_score(evaluation_context, position, positive, 0, 0);
  }
 }
 for (index = 0, position = firing_positions; index < firing_position_count; index++, position++) {
  if (!position->valid) continue;
  if (evaluation_context->flag_prefs_valid && (evaluation_context->flag_prefs & position->definition->flags) == position->definition->flags) {
   float evaluation = 4.0f;
   actor_firing_position_global_add_score(evaluation_context, position, evaluation, 0, 0);
  }
  if (position->leader_area && (evaluation_context->standing == _actor_standing_leader || evaluation_context->standing == _actor_standing_peer)) {
   float evaluation = 4.0f;
   actor_firing_position_global_add_score(evaluation_context, position, evaluation, 0, 0);
  }
  if (position->perch_point && evaluation_context->prefer_perch) {
   float evaluation = 4.0f;
   actor_firing_position_global_add_score(evaluation_context, position, evaluation, 0, 0);
  }
  if (actor->goal_status != _actor_goal_achieved && position->goal_area && actor->root_vehicle_index == -1) {
   float evaluation = 4.0f;
   actor_firing_position_global_add_score(evaluation_context, position, evaluation, 0, 0);
  }
  if (actor->search_areas_available && !position->search_area && !actor->searching) {
   float evaluation = 4.0f;
   actor_firing_position_global_add_score(evaluation_context, position, evaluation, 0, 0);
  }
 }
 if (evaluation_context->directional_driving) {
  long object_index = actor->root_vehicle_index != -1 ? actor->root_vehicle_index : actor->unit_index;
  object_datum *object = (object_datum *)((object_header_datum *)object_header_data->data)[datum_index_to_absolute_index(object_index)].datum;
  bool moving;
  real_point3d origin;
  if (evaluation_context->directional_driving_cannot_stop) {
   moving = true;
  }
  else {
   real_vector3d velocity;
   object_get_velocities(object_index, &velocity, 0);
   moving = actor_firing_position_combat_magnitude_squared3d(&velocity) > 6.25f;
  }
  object_get_origin(actor->unit_index, &origin);
  for (index = 0, position = firing_positions; index < firing_position_count; index++, position++) {
   if (position->valid) {
    real_vector3d direction;
    actor_firing_position_combat_vector_from_points3d(&origin, &position->world_position, &direction);
    float distance_squared = actor_firing_position_combat_magnitude_squared3d(&direction);
    if (!(fabsf(distance_squared - 0.0f) < actor_firing_position_global_epsilon) && distance_squared < 900.0f) {
     float cosine = actor_firing_position_attack_dot(&direction, &object->forward) / sqrtf(distance_squared);
     if (moving && distance_squared < 64.0f && cosine < 0.70710677f) {
      if (actor_firing_position_global_reject(evaluation_context, position, 0)) {
       position->valid = false;
       continue;
      }
     }
     float weight = evaluation_context->directional_weight > 0.0f ? evaluation_context->directional_weight / 2.0f : 5.0f;
     float evaluation = weight;
     if (cosine < 0.0f) evaluation -= weight * (cosine - 0.0f) / -1.0f;
     else if (cosine > 0.8660254f) evaluation += weight * (cosine - 0.8660254f) / 0.13397461f;
     actor_firing_position_global_add_score(evaluation_context, position, evaluation, 0, 0);
    }
   }
  }
 }
 if (evaluation_context->former_position_valid) {
  short former_index;
  firing_position *former_position;
  for (former_index = 0, former_position = firing_positions; former_index < firing_position_count; former_index++, former_position++) {
   if (former_position->valid && fp_ref_equals(evaluation_context->former_position_index, former_position->original_index)) {
    actor_firing_position_global_add_score(evaluation_context, former_position, evaluation_context->former_position_prefer_strongly ? actor_firing_position_global_former_strong_bonus
        : 10.0f, 0, 0);
   }
  }
 }
}

static __forceinline bool actor_firing_position_obstacles_is_giant(long index)
{
 return actor_is_giant(actor_firing_position_leader_datum_get(actor_data, index));
}
static __forceinline bool actor_firing_position_obstacles_sign(const real_vector3d *normal, short axis)
{
 return normal->n[axis] > 0.0f;
}
static __forceinline float actor_firing_position_obstacles_magnitude_squared2d(const real_vector2d *vector)
{
    return vector->i * vector->i + vector->j * vector->j;
}
static __forceinline float actor_firing_position_obstacles_distance2d(const real_point2d *a, const real_point2d *b)
{
 real_vector2d vector;
 vector.i = b->x - a->x;
 vector.j = b->y - a->y;
 return sqrtf(actor_firing_position_obstacles_magnitude_squared2d(&vector));
}
// @address 0x578b20 ?pre_evaluator_obstacles@@YAXJPAUfiring_position_evaluation_context@@FPAUfiring_position@@@Z
void pre_evaluator_obstacles(long actor_index, firing_position_evaluation_context *evaluation_context, short firing_position_count, firing_position *firing_positions)
{
 real_vector3d normal;
 special_movement movement_data;
 obstacles obstacle_list;
 actor_datum *actor = actor_firing_position_leader_datum_get(actor_data, actor_index);
 short projection_axis = 2;
 bool projection_sign = true;
 long obstacle_flags = FLAG(_obstacle_ignore_bit) | FLAG(_obstacle_decelerate_bit) | FLAG(_obstacle_ignore_actors_bit);
 long ignored_object_index = actor->unit_index;
 if (actor->root_vehicle_index == -1) obstacle_flags = FLAG(_obstacle_ignore_bit) | FLAG(_obstacle_leapable_bit) | FLAG(_obstacle_smashable_bit) |
     FLAG(_obstacle_decelerate_bit) | FLAG(_obstacle_ignore_actors_bit);
 actor_find_pathfinding_location(actor_index);
 c_sector_ref *sector_ptr = &actor->sector_ref;
 if (sector_ptr->valid()) {
  get_sector_normal(pathfinding_get_sector(*sector_ptr), &normal, true);
  float x = fabsf(normal.i);
  float y = fabsf(normal.j);
  float z = fabsf(normal.k);
  if (!(z < y) && !(z < x)) projection_axis = 2;
  else { if (y >= x) projection_axis = 1; else projection_axis = 0; }
  projection_sign = actor_firing_position_obstacles_sign(&normal, projection_axis);
 }
 if (!actor_firing_position_obstacles_is_giant(actor_index) && actor->driver != 0) ignored_object_index = actor->root_vehicle_index;
 float speed = 0.0f;
 if (actor->driver == 0 && !actor_firing_position_obstacles_is_giant(actor_index)) {
  character_movement_properties *props = character_definition_movement_properties_get(actor->character_definition_index);
  if (props != 0) speed = props->pathfinding_radius;
 } else {
  character_vehicle_properties *vprops = character_vehicle_properties_get(actor_index, *(long *)((object_header_datum
      *)object_header_data->data)[datum_index_to_absolute_index(ignored_object_index)].datum);
  if (vprops != 0) speed = vprops->ai_pathfinding_radius;
 }
 speed = speed > 0.2f ? speed : 0.2f;
 obstacle_list.obstacle_count = 0;
 obstacle_list.disc_count = 0;
 obstacle_list.disc_optional_count = 0;
 obstacle_list.high_threshold_disc_count = 0;
 obstacle_list.medium_threshold_disc_count = 0;
 actor_special_movement_new(actor_index, &movement_data);
 float limit;
 if (actor->root_vehicle_index == -1) limit = 10.0f;
 else limit = 20.0f;
 obstacles_get_discs_in_sphere(actor_index, obstacle_flags, projection_axis, projection_sign, &movement_data, &obstacle_list, 0,
     &actor->position.body_position, 0, limit, global_zero_vector3d, 0, ignored_object_index, -1);
 obstacles_recompute(&obstacle_list, speed);
 short obstacle_count = obstacle_list.disc_count;
 if (obstacle_count > 0 && firing_position_count > 0) {
  short index = 0;
  firing_position *position = firing_positions;
  for (; index < firing_position_count; index++, position++) {
   bool blocked = false;
   if (!position->valid) continue;
   if (obstacle_count > 0) {
    short disc_index = 0;
    for (; disc_index < obstacle_count; disc_index++) {
     const disc *disc = &obstacle_list.discs[disc_index];
     if (disc->radius + speed - actor_firing_position_obstacles_distance2d(&position->world_position.xy, &disc->center) > speed) {
      blocked = true;
      break;
     }
    }
   }
   if (blocked) {
    position->rejected = true;
    if (evaluation_context->allow_rejected_positions == 0) position->valid = false;
   }
  }
 }
}

static inline long actor_firing_position_pursuit_is_static(firing_position *position)
{
 return (position->source_index & 0x8000) == 0 || fp_ref_equals(position->original_index, FP_REF_CURRENT);
}
// @address 0x5790f0 ?pre_evaluator_pursuit@@YAXJPAUfiring_position_evaluation_context@@FPAUfiring_position@@@Z
void pre_evaluator_pursuit(long actor_index, firing_position_evaluation_context *evaluation_context, short firing_position_count, firing_position *firing_positions)
{
 long prop_index = -1;
 short last_block = -1;
 short last_area = -1;
 bool discarded = false;
 bool second_direction = false;
 bool first_direction = false;
 if (evaluation_context->target_has_hint_vector && magnitude_squared3d(&evaluation_context->target_hint_vector) > 0.0f) {
  second_direction = evaluation_context->find_direction_from_target;
  first_direction = evaluation_context->find_path_direction_from_target;
 }
 if (evaluation_context->panic) prop_index = evaluation_context->pursue_orphan_prop_index;
 for (short index = 0; index < firing_position_count; index++, firing_positions++) {
  if (prop_index != -1) {
   if (actor_firing_position_pursuit_is_static(firing_positions) &&
       !fp_ref_equals(firing_positions->original_index, FP_REF_CURRENT)) {
    unsigned short flags = firing_positions->source_index;
    short area = -1;
    firing_position_definition *element = firing_position_ref_get_definition(firing_positions->original_index);
    if (element) area = element->area_index;
    if ((short)flags != last_block || area != last_area) {
     prop_ref_datum *prop = &((prop_ref_datum *)tls_prop_ref_data()->data)[datum_index_to_absolute_index(prop_index)];
     discarded = pursuit_area_discarded(prop->prop_index, flags, area);
     last_block = flags;
     last_area = area;
    }
    if (discarded) {
     if (actor_firing_position_reject(evaluation_context, firing_positions)) { firing_positions->valid = false; continue; }
    }
   } else {
    if (actor_firing_position_reject(evaluation_context, firing_positions)) { firing_positions->valid = false; continue; }
   }
  }
  if (!firing_positions->valid) continue;
  float evaluation = 5.0f;
  if (evaluation_context->pursue_friendly_pursuit) evaluation = 1.0f;
  if (!(firing_positions->path_distance_from_actor < evaluation_context->maximum_allowable_range / 2.0f)) {
   if (!(firing_positions->path_distance_from_actor >= evaluation_context->maximum_allowable_range))
    evaluation *= (evaluation_context->maximum_allowable_range - firing_positions->path_distance_from_actor) * (1.0f / (evaluation_context->maximum_allowable_range / 2.0f));
   else
    evaluation = 0.0f;
  }
  float score = evaluation + firing_positions->preference;
  firing_positions->preference = score;
  if (evaluation_context->has_target) {
   actor_datum *actor = actor_firing_position_leader_datum_get(actor_data, actor_index);
   float limit = actor_is_giant(actor) ? 50.0f : 20.0f;
   if (!(firing_positions->path_distance_to_target >= limit)) {
    firing_positions->preference = (limit - firing_positions->path_distance_to_target) / limit * 5.0f + score;
   } else if (!evaluation_context->pursue_friendly_pursuit) {
    if (actor_firing_position_reject(evaluation_context, firing_positions)) { firing_positions->valid = false; continue; }
   }
   if (first_direction) {
    float current;
    float dot = dot_product3d(&firing_positions->path_direction_from_target, &evaluation_context->target_hint_vector);
    float value = 0.0f;
    if (!(dot >= 0.0f)) {
     if (actor_firing_position_reject(evaluation_context, firing_positions)) { firing_positions->valid = false; continue; }
    } else {
     float scaled = dot * 1.4142135f;
     if (!(scaled >= 0.0f)) scaled = 0.0f;
     value = scaled * 15.0f;
    }
    current = firing_positions->preference;
    firing_positions->preference = value + current;
   }
   if (second_direction) {
    float dot = dot_product3d(&firing_positions->direction_from_target, &evaluation_context->target_hint_vector);
    if (!(dot >= 0.0f)) {
     if (actor_firing_position_reject(evaluation_context, firing_positions)) firing_positions->valid = false;
     continue;
    }
    float scaled = dot * 1.4142135f;
    if (!(scaled >= 0.0f)) scaled = 0.0f;
    actor_firing_position_uncover_add_evaluation(evaluation_context, firing_positions, scaled * 15.0f, 4, false);
   }
  }
 }
}

struct path_error_info;
// @rdata 0x82027624
static const float actor_firing_position_cornering_ray_length = 0.35f;
// @rdata 0x8202b664
static const float actor_firing_position_cornering_back_distance = 0.15f;
// @rdata 0x820341bc
static const float actor_firing_position_cornering_side_distance = 0.25f;
// @rdata 0x82022578
static const float actor_firing_position_cornering_zero = 0.0f;
static __forceinline float actor_firing_position_cornering_dot(const real_vector3d *a, const real_vector3d *b)
{
 return a->i * b->i + (a->j * b->j + a->k * b->k);
}
static __forceinline float actor_firing_position_manual_cornering_dot(const real_vector3d *a, const real_vector3d *b)
{
 return a->i * b->i + (a->k * b->k + a->j * b->j);
}
static __forceinline bool actor_firing_position_cornering_world_frame(short frame)
{
 // match: 0x57bb60: temporary keeps the zero-extended word compare; direct short compare emits different bytes
 const unsigned long &index = (unsigned short)frame;
 return index == 0xffff;
}
static __forceinline bool actor_firing_position_cornering_info(pathfinding_data *data, long link_index, const c_ai_point3d *point,
    real_vector3d *direction, real_point3d *corner, real_vector3d *normal, char *type)
{
 return link_index >= 0 ? runtime_cornering_get_info(data, link_index, point, direction, corner, normal, type) : false;
}
static __forceinline void actor_firing_position_cornering_test_point(
    const real_point3d *point, const real_vector3d *normal, short type, bool left, real_point3d *result)
{
 real_vector3d side;
 if (left) {
  side.i = -normal->j;
  side.j = normal->i;
 } else {
  side.i = normal->j;
  side.j = -normal->i;
 }
 side.k = 0.0f;
 point_from_line3d(point, normal, -actor_firing_position_cornering_back_distance, result);
 switch (type) {
 case _action_corner_left: point_from_line3d(result, &side, -actor_firing_position_cornering_side_distance, result); break;
 case _action_corner_right: point_from_line3d(result, &side, actor_firing_position_cornering_side_distance, result); break;
 }
}
// @address 0x57bb60
void runtime_firing_position_setup_cornering_info(long actor_index, firing_position *position, firing_position_evaluation_context *evaluation_context)
{
 if (!evaluation_context->allow_cornering) return;
 firing_position_definition *definition = position->definition;
 short reference_frame = definition->position.m_reference_frame;
 if (actor_firing_position_cornering_world_frame(reference_frame) &&
     ((definition->flags & FLAG(_firing_position_wall_lean_bit)) || definition->posture_flags_signed) &&
     !fp_ref_equals(position->original_index, FP_REF_CURRENT)) {
  c_ai_point3d corner;
  bool found = false;
  char type;
  real_vector3d normal;
  bool direction_valid = false;
  real_vector3d direction;
  bool evaluate_danger = evaluation_context->has_target;
  if (evaluate_danger) {
   ai_vector_from_points3d(&evaluation_context->target_point, (const c_ai_point3d *)definition, &direction);
   scale_vector3d(&direction, -1.0f, &direction);
   direction_valid = true;
  } else if (evaluation_context->direction_preference_valid) {
   direction = evaluation_context->direction_preference_vector;
   direction_valid = true;
  } else {
   direction_valid = false;
  }
  if (direction_valid && normalize3d(&direction) > actor_firing_position_cornering_zero) {
   if ((position->source_index & 0x8000) == 0) {
    if (definition->posture_flags_signed) {
     if (runtime_manual_cornering_get_info(actor_index, position->original_index, &corner, &normal, &type) &&
         actor_firing_position_manual_cornering_dot(&direction, &normal) > 0.70710677f)
      found = true;
    } else {
     path_collision_result collision;
     if (pathfinding_test_vector(&definition->position.m_point, definition->sector_ref, g_sector_none, &direction,
         actor_firing_position_cornering_ray_length, 0, &collision) &&
         collision.collision && collision.link_index != -1 && collision.link_index != 0xffff) {
      pathfinding_data *data = pathfinding_data_get(collision.sector_ref.m_bsp_index);
      sector_link *link = &((sector_link *)data->sector_links.address)[collision.link_index];
      if (link->flags & (1 << _sector_link_leanable_wall)) {
       real_point3d point;
       if (actor_firing_position_cornering_info(data, collision.link_index, (const c_ai_point3d *)position->definition, &direction, &point,
           &normal, &type)) {
        corner.set(&point, position->definition->position.m_reference_frame);
        found = true;
       }
      }
     }
    }
   } else if (evaluation_context->dynamic_markers_valid) {
    real_vector3d marker_normal;
    short marker_index = position->firing_position_index;
    scale_vector3d(&evaluation_context->corner_markers[marker_index].matrix.up, -1.0f, &marker_normal);
    marker_normal.k = 0.0f;
    if (normalize3d(&marker_normal) > actor_firing_position_cornering_zero &&
        (!evaluate_danger || actor_firing_position_cornering_dot(&marker_normal, &direction) > 0.70710677f)) {
     real_point3d point;
     if (ai_reference_frame_inverse_transform_point(reference_frame, &evaluation_context->corner_markers[marker_index].matrix.position, &point) &&
         ai_reference_frame_inverse_transform_vector(reference_frame, &marker_normal, &normal)) {
      type = (char)evaluation_context->corner_types[marker_index];
      corner.set(&point, reference_frame);
      found = true;
     }
    } else {
     position->cornering_type = _action_corner_none;
    }
   }
   if (found && type != _action_corner_none) {
    bool left = evaluation_context->evaluation_mode == _firing_point_evaluation_mode_fight || evaluation_context->evaluation_mode == _firing_point_evaluation_mode_uncover;
    position->cornering_type = type;
    position->cornering_open = left;
    position->marker_point = corner;
    position->marker_alignment = normal;
    if (type == _action_corner_left || type == _action_corner_right) {
     real_point3d point;
     actor_firing_position_cornering_test_point(corner.point(), &normal, type, left, &point);
     ai_reference_frame_transform_point(position->definition->position.m_reference_frame, &point, &position->world_position);
    }
   }
  }
 }
}
