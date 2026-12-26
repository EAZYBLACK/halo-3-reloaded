// ailibxbox/path.obj: from the records 0xcd5f0 0xcd758 0xcd968 0xce180 0x11d450 0x5508c8 0x550a78 0x5510c0 0x551310 0x551f78 0x552058 0x552180 0x552c50
// @compiler xdk6130
// @flags /TP /O2 /Oc
#include "ai/pathfinding_collision.h"
#include "ai/path_state_types.h"
#include "ai/behavior_stimulus_types.h"
#include "memory/data.h"
#include "memory/tls_globals.h"
#include <stdlib.h>
#include "math/real_math_types.h"
#include "math/real_math.h"
#include "ai/ai_point3d.h"
#include "ai/sector_ref.h"
#include "ai/special_movement_types.h"
// @address 0xdd578 ?path_state_find@@YA_NPAUpath_state@@@Z
// @address 0xddfa0 ?path_node_from_hash_table@@YAFPAUpath_state@@Vc_sector_ref@@@Z
// @address 0x56bde0 ?path_heap_bubble_up@@YAXPAUpath_state@@F@Z
// @address 0x56bec0 ?path_heap_bubble_down@@YAXPAUpath_state@@F@Z
// @address 0x56cab8 ?closest_point_to_attractor@@YAXPBTreal_point3d@@00PAT1@@Z

#include "cseries/cseries.h"
#include "tag_files/tag_groups.h"
#include <math.h>
#include <string.h>
#include "ai/actors.h"
#include "ai/ai_hint_definitions.h"
#include "ai/path.h"
#include "ai/path_flying.h"
#include "ai/path_smoothing.h"
#include "ai/sector.h"
struct path_state;
struct path_debug_storage;
struct path_state;


#include "ai/path_types.h"
#include "ai/actor_datum.h"
#include "ai/pathfinding_geometry.h"
#include "ai/pathfinding_data.h"
#include "ai/hint_ref.h"
#include "ai/ai_reference_frame.h"
#include "ai/actor_stimulus.h"
struct path_debug_storage;
#include "ai/pathfinding_sector_types.h"


#include "ai/path_result.h"


// @address 0xdd410 ?path_state_new@@YAXPBUpath_input@@PAUpath_state@@PAUpath_error_info@@PAUpath_debug_storage@@PAUspecial_movement@@PBUs_hint_penalty_cache@@@Z
#include "ai/ai_hint_jump.h"
#include "ai/path_obstacles.h"
#include "ai/behavior.h"

void path_state_new(struct path_input const *input, struct path_state *state, struct path_error_info *error_info,
    struct path_debug_storage *debug, struct special_movement *movement, struct s_hint_penalty_cache const *penalty_cache)
{
 state->destination_valid=false; state->closest_node_index=-1; state->node_count=0; state->heap_count=0;
 if(error_info) state->error_info=*error_info;
 else { state->error_info.error_stage=_path_error_stage_none; state->error_info.num_thresholds=0; memset(state->error_info.failed_threshold_values,0,sizeof(state->error_info.failed_threshold_values)); }
 memcpy(&state->input,input,sizeof(*input));
 state->debug=0; state->force_destructible=false;
 if(movement) state->movement=*movement;
 else memset(&state->movement,0,sizeof(state->movement));
 if(penalty_cache) state->penalty_cache=*penalty_cache;
 else memset(&state->penalty_cache,0,sizeof(state->penalty_cache));
 state->flight_cache.point_count=0;
}

static __forceinline void path_state_reset_for_find(path_state *state)
{
    state->node_count = 0;
    state->heap_count = 1;
    memset(state->hash_table, -1, sizeof(state->hash_table));
    state->closest_distance = 3.4028234663852886e+38f;
    state->closest_node_index = -1;
    state->closest_cost_estimate = 3.4028234663852886e+38f;
}

static __forceinline void path_error_stage_advance_for_find(path_error_info *error)
{
    error->error_stage++;
    if (error->error_stage > 32)
        error->error_stage = _path_error_stage_none;
}


bool path_state_find(path_state *state)
{
    bool result = false;
    path_state_reset_for_find(state);
    if (path_state_begin(state))
        result = path_state_traverse(state);
    if (!result)
    {
        if ((unsigned short)state->error_info.error_stage == _path_error_stage_none)
            state->error_info.error_stage = 32;
        else
            path_error_stage_advance_for_find(&state->error_info);
    }
    return result;
}

short path_node_from_hash_table(path_state *table, c_sector_ref sector_ref)
{
    short a = sector_ref.m_bsp_index;
    unsigned short b = sector_ref.sector_index;
    short slot = (b << 3) & 0x1ff8;
    bool mismatch;
    unsigned short index;
    do {
        short current = slot;
        slot = (current + 1) & 0x1fff;
        index = table->hash_table[current];
        if ((short)index == -1)
            return index;
        mismatch = !(table->node_list[(short)index].sector_ref.m_bsp_index == a && table->node_list[(short)index].sector_ref.sector_index == b);
    } while (mismatch);
    return index;
}

static __forceinline path_node *path_state_get_node(path_state *state, short node_index)
{
    path_node *nodes = state->node_list;
    return &nodes[node_index];
}

// @address 0x56a730 ?path_state_approach_point@@YA_NPAUpath_state@@PBVc_ai_point3d@@Vc_sector_ref@@PA_NPAV2@@Z
// Walks the parent chain from sector_ref's node toward the start while each segment to the parent is unobstructed.
// Reports the start point (*p3 = true) when the chain reaches the root.
bool path_state_approach_point(path_state *state, const c_ai_point3d *end_point, c_sector_ref end_sector_ref, bool *straight_line_reference, c_ai_point3d *approach_point_reference)
{
    short node_index = path_node_from_hash_table(state, end_sector_ref);
    bool found = false;
    if (node_index != -1)
    {
        path_node *node = &state->node_list[node_index];
        for (short parent_index = node->parent_node_index; parent_index != -1;
            node = &state->node_list[node->parent_node_index], parent_index = node->parent_node_index)
        {
            path_node *parent = &state->node_list[parent_index];
            if ((unsigned short)end_point->m_reference_frame != (unsigned short)parent->entry_point.m_reference_frame)
                break;

            real_vector3d direction;
            vector_from_points3d(&end_point->m_point, &parent->entry_point.m_point, &direction);
            float length = sqrtf((direction.k * direction.k + direction.i * direction.i) + direction.j * direction.j);
            if (!(fabs(length) < 0.0001f))
            {
                float inverse = 1.0f / length;
                direction.i = inverse * direction.i;
                direction.j = inverse * direction.j;
                direction.k = inverse * direction.k;
            }
            else
            {
                length = 0.0f;
            }
            path_collision_result collision;
            if (pathfinding_test_vector(&end_point->m_point, end_sector_ref, parent->sector_ref, &direction, length, 0, &collision))
                break;
        }

        if ((unsigned short)node->parent_node_index == 0xffff)
        {
            *straight_line_reference = true;
            *approach_point_reference = state->input.start_point;
        }
        else
        {
            *straight_line_reference = false;
            *approach_point_reference = node->entry_point;
        }
        found = true;
    }
    return found;
}

static __forceinline bool path_traverse_sector_matches(const c_sector_ref &reference, short structure_bsp_index, unsigned short sector_index)
{
    return reference.m_bsp_index == structure_bsp_index && reference.sector_index == sector_index;
}

static __forceinline bool path_traverse_source_equal(const path_step_source *link, const path_step_source *source)
{
    return link->type == source->type
        && link->structure_index == source->structure_index
        && link->sector_link_index == source->sector_link_index;
}

static __forceinline short path_traverse_heap_remove(path_state *state)
{
    short node_index = NONE;
    if (state->heap_count > 1)
    {
        node_index = state->heap[1].node_index;
        state->node_list[node_index].heap_location = NONE;
        state->heap_count--;
        if (state->heap_count > 1)
        {
            state->heap[1] = state->heap[state->heap_count];
            path_heap_bubble_down(state, 1);
        }
    }
    return node_index;
}

static __forceinline float path_traverse_distance(const c_ai_point3d *a, const c_ai_point3d *b)
{
    return sqrtf(ai_distance_squared3d(a, b));
}

// @rdata 0x82024334 path_traverse_two
static const float path_traverse_two = 2.0f;
// @rdata 0x82021784 path_begin_max_cost
static const float path_begin_max_cost = 3.402823466e+38f;

static __forceinline float path_traverse_constant(const float *value)
{
    return *value;
}

static __forceinline float path_traverse_minimum_width_squared(float radius, float width_scale)
{
    float diameter = width_scale * radius;
    return diameter * diameter;
}

static __forceinline float path_traverse_infinite_distance()
{
    return path_traverse_constant(&path_begin_max_cost);
}

static inline float path_traverse_attractor_weight(
    const path_state *state, const c_ai_point3d *start, const c_ai_point3d *end, float *distance, float maximum_distance)
{
    float weight = 0.0f;
    float nearest_distance = maximum_distance;
    real_point3d local_end;
    ai_reference_frame_inverse_transform_point(start->reference_frame(), end->point(), &local_end);
    real_point3d local_attractor;
    ai_reference_frame_inverse_transform_point(start->reference_frame(), &state->input.attractor_point, &local_attractor);
    real_point3d closest;
    closest_point_to_attractor(start->point(), &local_end, &local_attractor, &closest);
    real_vector3d delta;
    vector_from_points3d(&local_attractor, &closest, &delta);
    float distance_squared = magnitude_squared3d(&delta);
    if (distance_squared < state->input.attractor_radius * state->input.attractor_radius)
    {
        nearest_distance = sqrtf(distance_squared);
        weight = (1.0f - nearest_distance / state->input.attractor_radius) * state->input.attractor_weight;
    }
    *distance = nearest_distance;
    return weight;
}

// @address 0x56b178 ?path_state_traverse@@YA_NPAUpath_state@@@Z
bool path_state_traverse(path_state *state)
{
    float radius = state->input.pathfinding_radius < 0.2f ? 0.2f : state->input.pathfinding_radius;
    bool result = true;
    float hint_cost = state->input.hint_link_penalty;
    float goal_distance;
    float width_scale = path_traverse_constant(&path_traverse_two);
    float maximum_distance = path_traverse_infinite_distance();
    for (;;)
    {
        short cheapest_node_index = path_traverse_heap_remove(state);
        if (cheapest_node_index == NONE)
            break;
        path_node *cheapest_node = path_state_get_node(state, cheapest_node_index);
        if (state->destination_valid)
        {
            if (cheapest_node->sector_ref == state->destination.m_sector_ref)
            {
                state->closest_node_index = cheapest_node_index;
                state->closest_distance = 0.0f;
                state->closest_point = state->destination.m_point;
                break;
            }
            if (cheapest_node->total_cost_estimate > state->closest_cost_estimate + 10.0f * (state->closest_distance < 5.0f ? 5.0f : state->closest_distance))
                break;
        }
        path_link links[100];
        short link_count = build_path_links_for_sector(cheapest_node, links, state);
        for (short link_index = 0; link_index < link_count; link_index++)
        {
            path_link *link = &links[link_index];
            short structure_bsp_index = link->adjacent_sector_ref.m_bsp_index;
            if (link->adjacent_sector_ref == cheapest_node->parent_node_sector_ref)
                continue;
            short sector_flags = link->adjacent_pathfinding_sector_flags;
            if (!(sector_flags & FLAG(_sector_walkable)))
                continue;
            if (cheapest_node->step_sector && (sector_flags & FLAG(_sector_step)))
                continue;
            if (state->error_info.error_stage > _path_error_stage_none)
            {
                bool failed = false;
                path_error_info *error = &state->error_info;
                for (short index = 0; index < error->num_thresholds; index++)
                {
                    if ((error->error_stage & (1 << index)) && path_traverse_source_equal(&link->source, &error->failed_threshold[index]))
                    {
                        failed = true;
                        break;
                    }
                }
                if (failed)
                    continue;
            }
            if (!state->input.ignore_broken_surfaces && (sector_flags & FLAG(_sector_breakable)))
            {
                c_sector_ref reference = link->adjacent_sector_ref;
                pathfinding_data *data = pathfinding_data_get(reference.m_bsp_index);
                if (sector_broken(reference.m_bsp_index, data,
                        &((struct pathfinding_sector *)data->sectors.address)[(short)reference.sector_index]))
                    continue;
            }
            float length_squared = magnitude_squared3d(&link->link_vector);
            if (link->threshold && !link->non_blocking_threshold && !state->input.giant
                && length_squared < path_traverse_minimum_width_squared(radius, width_scale))
                continue;
            short node_index = NONE;
            long reference_frame = link->base_point.reference_frame();
            real_point3d midpoint;
            c_ai_point3d point;
            point_from_line3d(link->base_point.point(), &link->link_vector, 0.5f, &midpoint);
            point.set(&midpoint, reference_frame);
            unsigned long has_goal = state->destination_valid;
            if (has_goal && length_squared > 16.0f && length_squared > path_traverse_minimum_width_squared(radius, width_scale))
            {
                float length = sqrtf(length_squared);
                real_vector3d direction;
                ai_vector_from_points3d(&link->base_point, &state->destination.m_point, &direction);
                const real_vector3d *projection_vector = &link->link_vector;
                float fraction = dot_product3d(&direction, projection_vector) / magnitude_squared3d(&link->link_vector);
                fraction = MIN(MAX(fraction, radius / length), 1.0f - radius / length);
                point_from_line3d(link->base_point.point(), &link->link_vector, fraction, &point.m_point);
            }
            float distance;
            switch (link->source_type)
            {
            case _hint_type_jump:
            {
                pathfinding_data *data = pathfinding_data_get(cheapest_node->sector_ref.m_bsp_index);
                pathfinding_hint *hint = TAG_BLOCK_GET_ELEMENT(&data->hints, link->index, pathfinding_hint);
                if (!(hint->fields.flags & FLAG(_climb_hint_hoist_crouch_bit)))
                {
                    long start_index = hint->jump.jump[0] & 0xffff;
                    const real_point3d *start = TAG_BLOCK_GET_ELEMENT(&data->sector_vertices, start_index, real_point3d);
                    const real_point3d *end = TAG_BLOCK_GET_ELEMENT(&data->sector_vertices, hint->fields.index0, real_point3d);
                    real_vector3d edge;
                    vector_from_points3d(start, end, &edge);
                    float length = normalize3d(&edge);
                    real_vector3d relative;
                    vector_from_points3d(start, cheapest_node->entry_point.point(), &relative);
                    float fraction = dot_product3d(&relative, &edge);
                    fraction = MIN(MAX(fraction, 0.0f), length);
                    real_point3d closest;
                    point_from_line3d(start, &edge, fraction, &closest);
                    c_ai_point3d source_point;
                    source_point.set(&closest, (short)hint->fields.reference_frame);
                    distance = distance3d(cheapest_node->entry_point.point(), source_point.point()) + path_traverse_distance(&source_point, &point);
                    break;
                }
            }
            case _hint_type_wall_jump:
            {
                pathfinding_data *data = pathfinding_data_get(cheapest_node->sector_ref.m_bsp_index);
                pathfinding_hint *hint = TAG_BLOCK_GET_ELEMENT(&data->hints, link->index, pathfinding_hint);
                long reference_frame = hint->fields.reference_frame;
                const real_point3d *start = TAG_BLOCK_GET_ELEMENT(&data->sector_vertices, hint->jump.jump[0] & 0xffff, real_point3d);
                c_ai_point3d source_point;
                source_point.set(start, reference_frame);
                distance = distance3d(cheapest_node->entry_point.point(), source_point.point()) + path_traverse_distance(&source_point, &point);
                break;
            }
            default:
                distance = path_traverse_distance(&cheapest_node->entry_point, &point);
                break;
            }
            float total_distance = cheapest_node->path_distance_from_origin + distance;
            float attractor_distance;
            float cost;
            if (state->input.attractor_valid)
            {
                cost = (1.0f + path_traverse_attractor_weight(state, &cheapest_node->entry_point, &point, &attractor_distance, maximum_distance)) * distance;
                attractor_distance = cheapest_node->closest_approach_to_attractor > attractor_distance ? attractor_distance : cheapest_node->closest_approach_to_attractor;
            }
            else
            {
                attractor_distance = 0.0f;
                cost = distance;
            }
            if ((state->movement.flags & FLAG(_obstacle_smashable_bit)) && !((unsigned short)sector_flags & FLAG(_sector_user)))
                cost *= width_scale;
            if (hint_cost > 0.0f && link->source_type != NONE)
            {
                switch (link->source_type)
                {
                case _hint_type_jump:
                case _hint_type_hoist:
                case _hint_type_wall_jump:
                    cost += hint_cost;
                    break;
                }
            }
            if (link->source_type == _hint_type_hoist && state->penalty_cache.count > 0)
            {
                for (short index = 0; index < 4; index++)
                {
                    const s_hint_penalty *entry = &state->penalty_cache.penalties[index];
                    if (entry->structure_index == link->structure_bsp_index && entry->hint_index == link->index)
                    {
                        if (entry->usage_count > 0)
                            cost += (float)entry->usage_count * 3.0f;
                        else if (entry->usage_count < 0)
                            cost -= hint_cost;
                        break;
                    }
                }
            }
            float total_cost = cheapest_node->cumulative_cost + cost;
            float total_cost_estimate = total_cost;
            if (has_goal)
            {
                goal_distance = path_traverse_distance(&point, &state->destination.m_point);
                total_cost_estimate += goal_distance;
            }
            long quantized_cost = (long)(total_cost_estimate * 10.0f);
            if (quantized_cost < 32767)
            {
                if (!(state->input.search_bounded && total_distance > state->input.search_maximum_distance))
                {
                    short bucket = (link->adjacent_sector_ref.sector_index << 3) & 0x1ff8;
                    for (;; bucket = (bucket + 1) & 0x1fff)
                    {
                        short existing_index = state->hash_table[bucket];
                        if (existing_index != NONE)
                        {
                            path_node *existing = path_state_get_node(state, existing_index);
                            if (path_traverse_sector_matches(existing->sector_ref, structure_bsp_index, link->adjacent_sector_ref.sector_index))
                            {
                                if (quantized_cost < existing->quantized_cost_estimate && existing->heap_location != NONE)
                                    node_index = existing_index;
                                break;
                            }
                        }
                        else
                        {
                            if (state->node_count < 2048)
                            {
                                node_index = state->node_count++;
                                state->hash_table[bucket] = node_index;
                                state->node_list[node_index].heap_location = NONE;
                            }
                            break;
                        }
                    }
                }
            }
            if (node_index != NONE)
            {
                path_node *node = path_state_get_node(state, node_index);
                node->parent_node_index = cheapest_node_index;
                node->parent_node_sector_ref = cheapest_node->sector_ref;
                node->sector_ref = link->adjacent_sector_ref;
                node->entry_point = point;
                node->linear_distance_to_entry_point = distance;
                node->closest_approach_to_attractor = attractor_distance;
                node->path_distance_from_origin = total_distance;
                node->cumulative_cost = total_cost;
                node->total_cost_estimate = total_cost_estimate;
                node->quantized_cost_estimate = (short)quantized_cost;
                node->step_sector = (sector_flags & FLAG(_sector_step)) != 0;
                node->perch_sector = false;
                node->source = link->source;
                switch ((short)node->source.type)
                {
                case _hint_type_jump:
                case _hint_type_hoist:
                case _hint_type_wall_jump:
                    node->depth = cheapest_node->depth + 2;
                    break;
                default:
                    node->depth = cheapest_node->depth + 1;
                    break;
                }
                if (node->heap_location == NONE)
                {
                    if (state->heap_count < 2048)
                    {
                        short heap_location = state->heap_count++;
                        state->heap[heap_location].node_index = node_index;
                        state->heap[heap_location].quantized_cost_estimate = (short)quantized_cost;
                        path_heap_bubble_up(state, heap_location);
                    }
                }
                else
                {
                    state->heap[node->heap_location].quantized_cost_estimate = (short)quantized_cost;
                    path_heap_bubble_up(state, node->heap_location);
                }
                if (state->destination_valid)
                {
                    c_ai_point3d best_point = node->entry_point;
                    if (state->destination.m_target_radius > 0.0f && goal_distance < state->closest_distance)
                    {
                        state->closest_node_index = node_index;
                        state->closest_distance = goal_distance;
                        state->closest_point = best_point;
                        state->closest_cost_estimate = total_cost_estimate;
                    }
                }
            }
        }
    }
    if (state->destination_valid)
        result = state->closest_distance <= state->destination.m_target_radius;
    return result;
}

void path_heap_bubble_up(struct path_state * _sym_p0, short heap_location)
{
    short node_index = _sym_p0->heap[heap_location].node_index;
    short node_cost = _sym_p0->heap[heap_location].quantized_cost_estimate;

    while (heap_location > 1)
    {
        short parent_location = heap_location >> 1;
        short parent_node_index = _sym_p0->heap[parent_location].node_index;
        short parent_cost_estimate = _sym_p0->heap[parent_location].quantized_cost_estimate;

        if (node_cost < parent_cost_estimate)
        {
            _sym_p0->heap[heap_location].node_index = parent_node_index;
            _sym_p0->heap[heap_location].quantized_cost_estimate = parent_cost_estimate;
            _sym_p0->node_list[parent_node_index].heap_location = heap_location;
            heap_location = parent_location;
        }
        else
        {
            break;
        }
    }

    _sym_p0->heap[heap_location].node_index = node_index;
    _sym_p0->heap[heap_location].quantized_cost_estimate = node_cost;
    _sym_p0->node_list[node_index].heap_location = heap_location;
}

void path_heap_bubble_down(struct path_state * _sym_p0, short heap_location) {
 heap_location=1;
 short node_index=_sym_p0->heap[heap_location].node_index;
 short node_cost=_sym_p0->heap[heap_location].quantized_cost_estimate;
 while(true) {
  short best_location=heap_location;
  short best_node=node_index;
  short best_cost=node_cost;
  for(short child=0;child<2;child++) {
   short child_location=heap_location*2+child;
   if(child_location>=_sym_p0->heap_count) break;
   short child_node=_sym_p0->heap[child_location].node_index;
   short child_cost=_sym_p0->heap[child_location].quantized_cost_estimate;
   if(child_cost<best_cost) { best_location=child_location; best_node=child_node; best_cost=child_cost; }
  }
  if(best_location==heap_location) break;
  _sym_p0->heap[heap_location].node_index=best_node;
  _sym_p0->heap[heap_location].quantized_cost_estimate=best_cost;
  _sym_p0->node_list[best_node].heap_location=heap_location;
  heap_location=best_location;
 }
 _sym_p0->heap[heap_location].node_index=node_index;
 _sym_p0->heap[heap_location].quantized_cost_estimate=node_cost;
 _sym_p0->node_list[node_index].heap_location=heap_location;
}

void closest_point_to_attractor(const real_point3d *start, const real_point3d *end, const real_point3d *attractor_point, real_point3d *result)
{
    real_vector3d direction;
    vector_from_points3d(start, end, &direction);
    float magnitude_squared = magnitude_squared3d(&direction);
    if (magnitude_squared > 0.0f)
    {
        real_vector3d to_start;
        vector_from_points3d(attractor_point, start, &to_start);
        float fraction = dot_product3d(&direction, &to_start) / magnitude_squared;
        if (fraction < 0.0f || fraction > 1.0f)
        {
            *result = *end;
        }
        else
        {
            point_from_line3d(start, &direction, fraction, result);
        }
    }
    else
    {
        *result = *start;
    }
}





static __forceinline pathfinding_sector *path_start_sector(c_sector_ref reference)
{
    pathfinding_data *data = pathfinding_data_get(reference.m_bsp_index);
    return &((struct pathfinding_sector *)data->sectors.address)[(short)reference.sector_index];
}

static __forceinline void path_begin_heap_insert(path_state *state, short node_index, short cost)
{
    if (state->heap_count < 2048)
    {
        short location = state->heap_count++;
        state->heap[location].node_index = node_index;
        state->heap[location].quantized_cost_estimate = cost;
        ::path_heap_bubble_up(state, location);
    }
}

// @rdata 0x82022578 path_begin_zero
static const float path_begin_zero = 0.0f;
// @rdata 0x820228ac path_begin_cost_scale
static const float path_begin_cost_scale = 10.0f;

static __forceinline float path_begin_get_zero()
{
    return path_begin_zero;
}

// @address 0x12d318 ?path_state_estimated_distance@@YA_NPAUpath_state@@PBVc_ai_point3d@@Vc_sector_ref@@PAM3PATreal_vector3d@@@Z
bool path_state_estimated_distance(
    path_state *state, const c_ai_point3d *end_point, c_sector_ref end_sector_ref, float *distance_reference, float *closest_approach_to_attractor_reference, real_vector3d *estimated_direction_reference)
{
    bool success;
    short node_index = path_node_from_hash_table(state, end_sector_ref);
    if (node_index != -1)
    {
        path_node *node = &state->node_list[node_index];
        float total_distance = 0.0f;
        bool estimated = false;
        path_collision_result collision;
        pathfinding_test_line(&state->input.start_point.m_point, state->input.start_sector_ref, &end_point->m_point, end_sector_ref, 0, &collision);
        if (!collision.collision)
        {
            estimated = true;
            total_distance = distance3d(&state->input.start_point.m_point, &end_point->m_point);
        }
        if (!estimated)
        {
            short index = node_index;
            c_ai_point3d current = *end_point;
            float margin = state->input.pathfinding_radius * 1.2f;
            while (index != -1)
            {
                bool handled = false;
                estimated = true;
                path_node *step = &state->node_list[index];
                if (index == 0)
                {
                    total_distance += ai_distance3d(&current, &state->input.start_point);
                    handled = true;
                }
                else if ((short)step->source.type == -1 && step->source.sector_link_index != -1 &&
                    step->source.sector_link_index != 0xffff && (short)step->source.structure_index != -1)
                {
                    pathfinding_data *data = pathfinding_data_get((short)step->source.structure_index);
                    sector_link *link = &((sector_link *)data->sector_links.address)[step->source.sector_link_index];
                    const real_point3d *vertex0 = TAG_BLOCK_GET_ELEMENT(&data->sector_vertices, link->start_vertex, real_point3d);
                    const real_point3d *vertex1 = TAG_BLOCK_GET_ELEMENT(&data->sector_vertices, link->end_vertex, real_point3d);
                    real_point3d position;
                    ai_point_get_position(&current, &position);
                    real_vector3d edge;
                    vector_from_points3d(vertex0, vertex1, &edge);
                    real_vector3d offset;
                    vector_from_points3d(vertex0, &position, &offset);
                    float edge_length = normalize3d(&edge);
                    float t = dot_product3d(&edge, &offset);
                    t = PIN(t, margin, edge_length - margin);
                    real_point3d closest;
                    point_from_line3d(vertex0, &edge, t, &closest);
                    total_distance += distance3d(&position, &closest);
                    current.m_point = closest;
                    handled = true;
                }
                if (!handled)
                {
                    total_distance += ai_distance3d(&current, &step->entry_point);
                    current = step->entry_point;
                }
                index = step->parent_node_index;
            }
        }
        if (!estimated)
            total_distance = ai_distance3d(&node->entry_point, end_point) + node->path_distance_from_origin;
        *distance_reference = total_distance;
        if (closest_approach_to_attractor_reference)
        {
            float attractor_distance = 0.0f;
            if (state->input.attractor_valid)
            {
                real_point3d start;
                ai_point_get_position(&node->entry_point, &start);
                real_point3d end;
                ai_point_get_position(end_point, &end);
                real_point3d closest;
                closest_point_to_attractor(&start, &end, &state->input.attractor_point, &closest);
                attractor_distance = distance3d(&state->input.attractor_point, &closest);
                if (attractor_distance > node->closest_approach_to_attractor)
                    attractor_distance = node->closest_approach_to_attractor;
            }
            *closest_approach_to_attractor_reference = attractor_distance;
        }
        if (estimated_direction_reference)
        {
            short index = node_index;
            float accumulated = 0.0f;
            short previous = -1;
            path_node *step;
            do
            {
                step = &state->node_list[index];
                short parent = step->parent_node_index;
                step->child_node_index = previous;
                previous = index;
                index = parent;
            } while (index != -1);
            index = previous;
            while (index != -1 && accumulated < 0.8f)
            {
                step = &state->node_list[index];
                index = step->child_node_index;
                accumulated += step->linear_distance_to_entry_point;
            }
            const c_ai_point3d *end = end_point;
            if (index != -1)
                end = &step->entry_point;
            ai_vector_from_points3d(&state->input.start_point, end, estimated_direction_reference);
            normalize3d(estimated_direction_reference);
        }
        success = true;
    }
    else
    {
        if (closest_approach_to_attractor_reference)
            *closest_approach_to_attractor_reference = path_begin_max_cost;
        if (estimated_direction_reference)
            *estimated_direction_reference = *global_zero_vector3d;
        *distance_reference = path_begin_max_cost;
        success = false;
    }
    return success;
}

// @address 0x56af28 ?path_state_begin@@YA_NPAUpath_state@@@Z
bool path_state_begin(path_state *state)
{
    bool result = false;
    if (state->input.start_sector_ref.valid() && state->input.start_point.m_point.z > -1000.0f)
    {
        float distance;
        long cost;
        switch (0)
        {
        case 0:
            if (state->destination_valid)
            {
                distance = sqrtf(ai_distance_squared3d(&state->input.start_point, &state->destination.m_point));
                cost = (long)(distance * path_begin_cost_scale);
                if (cost >= 32767 || ai_reference_frames_isolated(state->input.start_point.m_reference_frame, state->destination.m_point.m_reference_frame))
                    break;
            }
            else
            {
                distance = path_begin_get_zero();
                cost = 0;
            }
            pathfinding_sector *start_sector = path_start_sector(state->input.start_sector_ref);
            short node_index = state->node_count++;
            path_node *node = &state->node_list[node_index];
            node->parent_node_index = -1;
            node->parent_node_sector_ref.clear();
            node->sector_ref = state->input.start_sector_ref;
            node->entry_point = state->input.start_point;
            node->linear_distance_to_entry_point = path_begin_get_zero();
            node->path_distance_from_origin = path_begin_get_zero();
            node->closest_approach_to_attractor = path_begin_max_cost;
            node->cumulative_cost = path_begin_get_zero();
            node->total_cost_estimate = distance;
            node->quantized_cost_estimate = (short)cost;
            node->depth = 0;
            node->step_sector = (start_sector->flags & FLAG(_sector_step)) != 0;
            node->perch_sector = (start_sector->flags & k_sector_wall_mask) || (start_sector->flags & FLAG(_sector_ceiling));
            node->source.type = NONE;
            node->source.sector_link_index = -1;
            if (state->destination_valid)
            {
                state->closest_node_index = node_index;
                state->closest_distance = distance;
                state->closest_point = state->input.start_point;
                state->closest_cost_estimate = distance;
            }
            state->hash_table[(node->sector_ref.sector_index & 0x3ff) << 3] = node_index;
            path_begin_heap_insert(state, node_index, (short)cost);
            result = true;
            break;
        }
    }
    return result;
}


static __forceinline pathfinding_sector *path_sector_get(const pathfinding_data *data, short index)
{
    return &((struct pathfinding_sector *)data->sectors.address)[index];
}

static __forceinline bool path_sector_walkable(short flags)
{
    return (flags & FLAG(_sector_floor)) == 0 && (flags & FLAG(_sector_step)) == 0;
}

static __forceinline void path_link_set_segment(path_link *link, const real_point3d *start, const real_point3d *end, short reference_frame)
{
    link->base_point.m_point = *start;
    link->base_point.m_reference_frame = reference_frame;
    link->base_point.m_bsp_index = NONE;
    vector_from_points3d(start, end, &link->link_vector);
}

static __forceinline void path_link_set_stationary(path_link *link, short &link_count)
{
    link->link_vector = *global_zero_vector3d;
    link->threshold = true;
    link->non_blocking_threshold = true;
    link_count++;
}
// @address 0x56bfe8 ?build_path_links_for_sector@@YAFPBUpath_node@@PAUpath_link@@PAUpath_state@@@Z
short build_path_links_for_sector(const path_node *node, path_link *path_links, path_state *state)
{
    short structure_bsp_index = node->sector_ref.m_bsp_index;
    pathfinding_data *data = pathfinding_data_get(structure_bsp_index);
    pathfinding_sector *sectors = (struct pathfinding_sector *)data->sectors.address;
    c_sector_ref sector_ref = node->sector_ref;
    short reference_frame = node->entry_point.m_reference_frame;
    short link_count = 0;
    pathfinding_sector *current_sector = path_start_sector(sector_ref);
    bool walkable = path_sector_walkable(current_sector->flags);

    short hint_index = current_sector->hint_data;
    if (data->hints.count > 0)
    {
        while (hint_index != NONE && link_count < 100)
        {
            pathfinding_hint *hint = &((pathfinding_hint *)data->hints.address)[hint_index];
            if ((state->movement.flags & (1 << hint->type)) != 0)
            {
                switch (hint->type)
                {
                case _hint_type_intersection:
                {
                    long link_index = hint->jump.jump[0];
                    sector_link *link = &((sector_link *)data->sector_links.address)[link_index];
                    bool right_side = sector_ref.sector_index == link->sectors[1];
                    unsigned short adjacent_sector_index = link->sectors[!right_side];
                    long sector_index = adjacent_sector_index;
                    if (sector_index != NONE && sector_index != 0xffff)
                    {
                        path_link *plink = &path_links[link_count];
                        plink->index = link_index;
                        plink->adjacent_sector_ref.sector_index = adjacent_sector_index;
                        plink->source_type = NONE;
                        plink->structure_bsp_index = sector_ref.m_bsp_index;
                        plink->adjacent_sector_ref.m_bsp_index = sector_ref.m_bsp_index;
                        plink->adjacent_pathfinding_sector_flags = sectors[sector_index].flags;
                        const real_point3d *start = TAG_BLOCK_GET_ELEMENT(&data->sector_vertices, link->start_vertex, real_point3d);
                        const real_point3d *end = TAG_BLOCK_GET_ELEMENT(&data->sector_vertices, link->end_vertex, real_point3d);
                        plink->base_point.set(start, reference_frame);
                        vector_from_points3d(start, end, &plink->link_vector);
                        plink->threshold = TEST_BIT(link->flags, _sector_link_threshold);
                        plink->non_blocking_threshold = true;
                        link_count++;
                    }
                    break;
                }
                case _hint_type_seam:
                {
                    short marker_structure_bsp_index = NONE;
                    long element_index = NONE;
                    long marker_sector_index = NONE;
                    if (pathfinding_find_seam_link(structure_bsp_index, hint_index, &marker_structure_bsp_index, &element_index, &marker_sector_index)
                        && marker_structure_bsp_index != NONE
                        && element_index != NONE && element_index != 0xffff
                        && marker_sector_index != NONE && marker_sector_index != 0xffff)
                    {
                        pathfinding_data *marker_data = pathfinding_data_get(marker_structure_bsp_index);
                        sector_link *link = &((sector_link *)marker_data->sector_links.address)[element_index];
                        path_link *plink = &path_links[link_count];
                        plink->source_type = NONE;
                        plink->index = element_index;
                        plink->structure_bsp_index = marker_structure_bsp_index;
                        unsigned short sector_index = (unsigned short)marker_sector_index;
                        plink->adjacent_sector_ref.set(marker_structure_bsp_index, sector_index);
                        plink->adjacent_pathfinding_sector_flags = path_sector_get(marker_data, (short)marker_sector_index)->flags;
                        const real_point3d *start = TAG_BLOCK_GET_ELEMENT(&marker_data->sector_vertices, link->start_vertex, real_point3d);
                        const real_point3d *end = TAG_BLOCK_GET_ELEMENT(&marker_data->sector_vertices, link->end_vertex, real_point3d);
                        plink->base_point.set(start, reference_frame);
                        vector_from_points3d(start, end, &plink->link_vector);
                        plink->threshold = false;
                        plink->non_blocking_threshold = false;
                        link_count++;
                    }
                    break;
                }
                case _hint_type_jump:
                case _hint_type_wall_jump:
                {
                    hint_jump_data *jump_data = &hint->jump;
                    long vertex_index = hint->fields.index1;
                    if (vertex_index != NONE
                        && (state->movement.jump_infinite || (hint->fields.heights & state->movement.jump_height_flags) > 0)
                        && hint->fields.index4 != NONE && hint->fields.index4 != 0xffff)
                    {
                        long flags = hint->fields.flags;
                        if ((!(flags & 0x20) || (state->movement.flags & FLAG(_obstacle_vaultable_bit)) != 0)
                            && (state->input.vehicle || !(flags & 8)))
                        {
                            bool valid = true;
                            real_point3d start;
                            real_point3d end;
                            c_sector_ref destination_sector_ref;
                            short hint_reference_frame;
                            short destination_reference_frame;
                            if (!ai_hint_get_jump_destination_rail(structure_bsp_index, jump_data, &node->entry_point.m_point, &start, &end,
                                    &destination_sector_ref, &hint_reference_frame))
                            {
                                destination_reference_frame = hint_reference_frame;
                                valid = false;
                            }
                            else
                            {
                                destination_reference_frame = hint_reference_frame;
                                if (!(flags & 1) && (short)hint->fields.reference_frame != destination_reference_frame)
                                {
                                    real_point3d source_point;
                                    real_point3d destination_point;
                                    ai_reference_frame_transform_point((short)hint->fields.reference_frame,
                                        TAG_BLOCK_GET_ELEMENT(&data->sector_vertices, vertex_index, real_point3d), &source_point);
                                    ai_reference_frame_transform_point(destination_reference_frame, &start, &destination_point);
                                    valid = false;
                                    for (short height = 0; height < 6; height++)
                                    {
                                        if ((state->movement.jump_height_flags & (1 << height)) != 0 &&
                                            ai_hint_test_jump(&source_point, 0, &destination_point, 0, height))
                                        {
                                            valid = true;
                                            break;
                                        }
                                        if ((hint->fields.heights & (1 << height)) != 0)
                                            break;
                                    }
                                }
                            }
                            if (valid)
                            {
                                path_link *plink = &path_links[link_count];
                                pathfinding_sector *destination_sector = path_start_sector(destination_sector_ref);
                                plink->source_type = hint->type;
                                plink->index = hint_index;
                                plink->structure_bsp_index = structure_bsp_index;
                                plink->adjacent_sector_ref = destination_sector_ref;
                                plink->adjacent_pathfinding_sector_flags = destination_sector->flags;
                                plink->adjacent_pathfinding_sector_flags |= FLAG(_sector_walkable);
                                plink->threshold = true;
                                plink->non_blocking_threshold = true;
                                plink->base_point.set(&start, destination_reference_frame);
                                if (!(hint->fields.flags & FLAG(_climb_hint_hoist_crouch_bit)))
                                    vector_from_points3d(&start, &end, &plink->link_vector);
                                else
                                    plink->link_vector = *global_zero_vector3d;
                                link_count++;
                            }
                        }
                    }
                    break;
                }
                case _hint_type_hoist:
                {
                    if (hint->fields.index0 != NONE && hint->fields.index3 != NONE && hint->fields.index2 != NONE
                        && hint->fields.index1 != NONE && hint->fields.index1 != 0xffff
                        && (((state->movement.hint_type_flags & FLAG(_movement_hint_hoist_step_bit)) && (hint->fields.flags & FLAG(_climb_hint_hoist_step_bit)))
                            || ((state->movement.hint_type_flags & FLAG(_movement_hint_hoist_crouch_bit)) && (hint->fields.flags & FLAG(_climb_hint_hoist_crouch_bit)))
                            || ((state->movement.hint_type_flags & FLAG(_movement_hint_hoist_stand_bit)) && (hint->fields.flags & FLAG(_climb_hint_hoist_stand_bit)))))
                    {
                        const real_point3d *point = TAG_BLOCK_GET_ELEMENT(&data->sector_vertices, hint->fields.index3, real_point3d);
                        path_link *plink = &path_links[link_count];
                        plink->source_type = _hint_type_hoist;
                        plink->index = hint_index;
                        plink->structure_bsp_index = sector_ref.m_bsp_index;
                        plink->adjacent_sector_ref.set(sector_ref.m_bsp_index, (unsigned short)hint->jump.jump[0]);
                        plink->adjacent_pathfinding_sector_flags = sectors[(unsigned short)hint->jump.jump[0]].flags;
                        plink->base_point.set(point, reference_frame);
                        path_link_set_stationary(plink, link_count);
                    }
                    break;
                }
                case _hint_type_rail:
                {
                    if (hint->fields.index1 != NONE && hint->fields.index1 != 0xffff && (unsigned short)((unsigned long)hint->jump.jump[0] >> 16) != 0xffff)
                    {
                        const real_point3d *point = TAG_BLOCK_GET_ELEMENT(&data->sector_vertices, hint->fields.index0, real_point3d);
                        path_link *plink = &path_links[link_count];
                        plink->source_type = _hint_type_rail;
                        plink->index = hint_index;
                        plink->structure_bsp_index = sector_ref.m_bsp_index;
                        plink->adjacent_sector_ref.set(sector_ref.m_bsp_index, (unsigned short)hint->jump.jump[0]);
                        plink->adjacent_pathfinding_sector_flags = sectors[(unsigned short)hint->jump.jump[0]].flags;
                        plink->base_point.set(point);
                        path_link_set_stationary(plink, link_count);
                    }
                    break;
                }
                }
            }
            hint_index = hint->next_hint;
        }
    }

    if (link_count < 100
        && ((current_sector->flags & FLAG(_sector_walkable)) || (current_sector->flags & FLAG(_sector_user)) || (link_count == 0 && node->parent_node_index == NONE)))
    {
        long link_index = current_sector->first_link_index;
        if (link_index != NONE)
        {
            do
            {
                sector_link *link = &((sector_link *)data->sector_links.address)[link_index];
                bool right_side = sector_ref.sector_index == link->sectors[1];
                long adjacent_sector_index = link->sectors[!right_side];
                if (adjacent_sector_index != NONE && adjacent_sector_index != 0xffff
                    && ((unsigned short)link->hint_index == 0xffff || ai_link_hint_traversable(data, link_index)))
                {
                    path_link *plink = &path_links[link_count];
                    pathfinding_sector *adjacent_sector = &sectors[adjacent_sector_index];
                    plink->source_type = NONE;
                    plink->index = link_index;
                    plink->structure_bsp_index = sector_ref.m_bsp_index;
                    plink->adjacent_sector_ref.set(sector_ref.m_bsp_index, adjacent_sector_index);
                    plink->adjacent_pathfinding_sector_flags = adjacent_sector->flags;
                    if (state->movement.flags & FLAG(_obstacle_smashable_bit))
                    {
                        bool adjacent_walkable = (plink->adjacent_pathfinding_sector_flags & FLAG(_sector_user)) &&
                            (adjacent_sector->flags & FLAG(_sector_floor)) == 0 && (plink->adjacent_pathfinding_sector_flags & FLAG(_sector_step)) == 0;
                        if (adjacent_walkable == walkable)
                            plink->adjacent_pathfinding_sector_flags |= FLAG(_sector_walkable);
                        else
                            plink->adjacent_pathfinding_sector_flags &= ~FLAG(_sector_walkable);
                    }
                    plink->threshold = TEST_BIT(link->flags, _sector_link_threshold);
                    plink->non_blocking_threshold = false;
                    const real_point3d *start = TAG_BLOCK_GET_ELEMENT(&data->sector_vertices, link->start_vertex, real_point3d);
                    const real_point3d *end = TAG_BLOCK_GET_ELEMENT(&data->sector_vertices, link->end_vertex, real_point3d);
                    plink->base_point.set(start, reference_frame);
                    vector_from_points3d(start, end, &plink->link_vector);
                    link_count++;
                }
                if (link_count == 100)
                    break;
                link_index = link->links[right_side];
            } while (link_index != current_sector->first_link_index);
        }
    }
    return link_count;
}

// @address 0x56a8e0 ?build_raw_path@@YAFJPAUpath_state@@PAUpath_result@@FFPAUpath_step@@PA_NPAFPAUpath_step_source@@F@Z
short build_raw_path(long actor_index, path_state *state, path_result *path, short node_index, short max_raw_path_steps, path_step *raw_steps,
    // match: 0x56a8e0: pointer __restrict qualifier prevents alias reload
    bool *steps_finish_path_ref, short *threshold_count_ref, path_step_source *__restrict thresholds_crossed, short max_threshold_count)
{
    (void)max_raw_path_steps;
    (void)max_threshold_count;
    c_sector_ref sector;
    real_vector3d diff;
    real_vector3d edge;
    short link_indices[40];
    long link_values[40];
    short prev_type = -1;
    path_node *prev = 0;
    short count = 0;
    bool finished = true;
    short source_count = 0;
    long depth = (long)state->node_list[node_index].depth + 1;
    if (depth > 40)
        depth = 40;
    short step_count = (short)depth;
    if (step_count > 0)
    {
        short i = 0;
        do
        {
            raw_steps[i].type = -1;
            raw_steps[i].hint_ref.clear();
            raw_steps[i].flags = 0;
            link_values[i] = -1;
            link_indices[i] = -1;
            i++;
        } while (i < step_count);
    }
    count = 0;
    if (node_index != -1)
    {
        path_node *node;
        do
        {
            node = &state->node_list[node_index];
            if (source_count < 10)
            {
                if (node->sector_ref != NONE)
                {
                    long link_index = NONE;
                    pathfinding_data *data = pathfinding_data_get(node->sector_ref.m_bsp_index);
                    bool has_link = false;
                    if ((unsigned short)node->source.type != 0xffff)
                        has_link = true;
                    else
                    {
                        link_index = node->source.sector_link_index;
                        if (link_index >= 0 && link_index < data->sector_links.count)
                            has_link = (_rotl((unsigned short)TAG_BLOCK_GET_ELEMENT(&data->sector_links, link_index, sector_link)->flags, 32 - _sector_link_threshold) & 1);
                    }
                    if (has_link)
                    {
                        thresholds_crossed[source_count] = node->source;
                        source_count++;
                    }
                }
            }
            if (node->depth >= 40)
                finished = false;
            else
            {
                if (count == 0)
                    count = (short)(node->depth + 1);
                raw_steps[node->depth].sector_ref = node->sector_ref;
                if (node->sector_ref != NONE)
                {
                    sector = node->sector_ref;
                    pathfinding_data *data = pathfinding_data_get(sector.m_bsp_index);
                    if ((TAG_BLOCK_GET_ELEMENT(&data->sectors, (short)sector.sector_index, pathfinding_sector)->flags & FLAG(_sector_floor)) == 0)
                        raw_steps[node->depth].flags |= FLAG(_path_step_climbing_bit);
                }
                if (prev_type == -1)
                    raw_steps[node->depth].point = path->endpoint.m_point;
                else
                {
                    raw_steps[node->depth].point = prev->entry_point;
                    if ((unsigned short)prev->source.type == 0xffff)
                    {
                        link_values[node->depth] = prev->source.sector_link_index;
                        link_indices[node->depth] = (unsigned short)prev->source.structure_index;
                    }
                }
                short hint = node->source.type;
                if (hint == _hint_type_jump || hint == _hint_type_wall_jump || hint == _hint_type_hoist)
                {
                    path_node *parent = &state->node_list[node->parent_node_index];
                    raw_steps[node->depth - 1].type = hint;
                    raw_steps[node->depth - 1].hint_ref.set(node->source.structure_index, (short)node->source.sector_link_index);
                    ai_hint_get_maneuver_point(actor_index, state->input.pathfinding_radius, node->source.sector_link_index, &parent->entry_point, parent->sector_ref,
                        &node->entry_point, &parent->sector_ref, &raw_steps[node->depth - 1].point, &raw_steps[node->depth - 1].sector_ref);
                }
                else if (hint == _hint_type_rail)
                {
                    raw_steps[node->depth - 1].type = _hint_type_rail;
                    raw_steps[node->depth - 1].hint_ref.set(node->source.structure_index, (short)node->source.sector_link_index);
                }
            }
            prev_type = node_index;
            prev = node;
            node_index = node->parent_node_index;
        } while (node_index != -1);
    }
    bool giant = actor_index != -1 ? actor_is_giant(datum_get<actor_datum>(tls_actor_data(), actor_index)) : false;
    float margin = state->input.pathfinding_radius * 1.2f;
    float limit;
    if (giant)
        limit = 300.0f;
    else
        limit = 40.0f;
    short total = count;
    if (total > 0)
    {
        short i = 0;
        do
        {
            pathfinding_data *data = 0;
            long link;
            unsigned short bsp;
            real_point3d *prev_point;
            c_ai_point3d *current_point;
            sector_link *edge_link;
            real_point3d *start_vertex;
            real_point3d *end_vertex;
            float length;
            float dot;
            float tmax;
            float hi;
            float t;
            link = link_values[i];
            if (link != -1 && link != 0xffff)
            {
                bsp = link_indices[i];
                if (bsp != 0xffff)
                {
                    if (i > 0)
                        prev_point = &raw_steps[i - 1].point.m_point;
                    else
                        prev_point = &state->input.start_point.m_point;
                    current_point = &raw_steps[i].point;
                    data = pathfinding_data_get((short)bsp);
                    edge_link = TAG_BLOCK_GET_ELEMENT(&data->sector_links, link, sector_link);
                    if (edge_link->start_vertex != 0xffff && edge_link->end_vertex != 0xffff)
                    {
                        start_vertex = TAG_BLOCK_GET_ELEMENT(&data->sector_vertices, edge_link->start_vertex, real_point3d);
                        end_vertex = TAG_BLOCK_GET_ELEMENT(&data->sector_vertices, edge_link->end_vertex, real_point3d);
                        vector_from_points3d(start_vertex, end_vertex, &edge);
                        vector_from_points3d(start_vertex, prev_point, &diff);
                        length = normalize3d(&edge);
                        if (length > margin * 2.0f)
                        {
                            dot = dot_product3d(&edge, &diff);
                            tmax = dot > margin ? dot : margin;
                            hi = length - margin;
                            if (tmax < hi)
                            {
                                if (dot > margin)
                                    t = dot;
                                else
                                    t = margin;
                            }
                            else
                                t = hi;
                            point_from_line3d(start_vertex, &edge, t, &current_point->m_point);
                        }
                    }
                    if (ai_distance_squared3d(&state->input.start_point, current_point) > limit * limit && i < total - 1)
                    {
                        finished = false;
                        count = (short)(i + 1);
                    }
                }
            }
            total = count;
            i = (short)(i + 1);
        } while (i < total);
    }
    if (steps_finish_path_ref)
        *steps_finish_path_ref = finished;
    if (threshold_count_ref)
        *threshold_count_ref = source_count;
    return count;
}

static __forceinline actor_datum *path_build_actor_get(long actor_index)
{
    return datum_get<actor_datum>(tls_actor_data(), actor_index);
}

static __forceinline long path_build_seconds_to_ticks_round(float seconds)
{
    return (long)((float)tls_game_time_globals()->tick_rate * seconds + 0.5f);
}

static __forceinline bool path_build_flag_test(short flags, long bit)
{
    return (flags & (1 << bit)) != 0;
}

// @address 0xdd788 ?path_state_build_path@@YA_NJPAUpath_state@@PAUpath_result@@@Z
bool path_state_build_path(long actor_index, path_state *state, path_result *path)
{
    actor_datum *actor = 0;
    if (actor_index != NONE)
        actor = path_build_actor_get(actor_index);
    path->valid = false;
    path->error_info = state->error_info;
    path->obstacle_on_goal = false;
    if (state->destination_valid)
    {
        short node_index = path_node_from_hash_table(state, state->destination.m_sector_ref);
        if (node_index != NONE)
        {
            path->endpoint = state->destination;
            path->endpoint.m_target_radius = 0.0f;
        }
        else if (state->closest_distance < state->destination.m_target_radius)
        {
            node_index = state->closest_node_index;
            path_node *node = path_state_get_node(state, node_index);
            path->endpoint.set(&state->closest_point, &node->sector_ref, state->closest_distance);
        }
        if (node_index != NONE)
        {
            path_step_source sources[10];
            short avoided_step_count;
            bool steps_finish_path = true;
            bool success = true;
            path_step avoided_steps[4];
            short raw_step_count = 0;
            path_step smoothed_steps[4];
            path_step raw_steps[40];
            short source_count;
            short smoothed_step_count = 0;
            avoided_step_count = 0;
            source_count = 0;
            raw_step_count = build_raw_path(actor_index, state, path, node_index, 40, raw_steps, &steps_finish_path, &source_count, sources, 10);
            path_smooth(state, raw_step_count, raw_steps, &smoothed_step_count, smoothed_steps, &steps_finish_path);
            if (actor && (actor_is_giant(path_build_actor_get(actor_index)) || actor->ignore_obstacles))
            {
                avoided_step_count = (short)(smoothed_step_count > 4 ? 4 : smoothed_step_count);
                memcpy(avoided_steps, smoothed_steps, avoided_step_count * sizeof(path_step));
            }
            else
            {
                long ignorable_object_index = NONE;
                short ignorable_flags = 0;
                bool allow_partial = state->force_destructible;
                if (!allow_partial && path->error_info.error_stage > _path_error_stage_none)
                    allow_partial = (path->error_info.error_stage / (1 << path->error_info.num_thresholds)) % 2 == 1;
                success = path_avoid_obstacles(actor_index, state, smoothed_step_count, smoothed_steps, allow_partial,
                    &avoided_step_count, avoided_steps, &steps_finish_path, &ignorable_object_index, &ignorable_flags, &path->obstacle_on_goal);
                if (success)
                {
                    if (path_build_flag_test(ignorable_flags, _obstacle_decelerate_bit))
                    {
                        if (actor)
                        {
                            actor->deceleration_object_index = ignorable_object_index;
                            actor->deceleration_ticks = (short)path_build_seconds_to_ticks_round(1.0f);
                        }
                        path->ignorable_object_index = NONE;
                        path->ignorable_object_flags = 0;
                    }
                    else
                    {
                        path->ignorable_object_index = ignorable_object_index;
                        path->ignorable_object_flags = ignorable_flags;
                    }
                    if (ignorable_object_index != NONE && actor_index != NONE && path_build_flag_test(ignorable_flags, _obstacle_destructible_bit))
                        stimulus_register(actor_index, _stimulus_destructible_obstacle, (short)path_build_seconds_to_ticks_round(0.2f), _desire_important);
                }
                else
                {
                    path->ignorable_object_index = NONE;
                    path->ignorable_object_flags = 0;
                }
            }
            if (path->error_info.error_stage == _path_error_stage_none)
            {
                if (source_count > 0)
                    path->error_info.failed_threshold[0] = sources[0];
                if (source_count > 1)
                    path->error_info.failed_threshold[1] = sources[source_count - 1];
                if (source_count > 2)
                    path->error_info.failed_threshold[2] = sources[source_count / 2];
                path->error_info.num_thresholds = (short)MIN(MAX(source_count, 0), 3);
            }
            if (success)
            {
                path->valid = true;
                path->steps_finish_path = steps_finish_path;
                path->step_index = 0;
                path->step_count = (char)avoided_step_count;
                path->start_point = state->input.start_point;
                memcpy(path->steps, avoided_steps, avoided_step_count * sizeof(path_step));
                if (path->steps_finish_path)
                {
                    if (path->step_count > 0)
                    {
                        path->endpoint.m_point = path->steps[path->step_count - 1].point;
                        path->endpoint.m_sector_ref = path->steps[path->step_count - 1].sector_ref;
                    }
                    else
                    {
                        path->endpoint.m_point = state->input.start_point;
                        path->endpoint.m_sector_ref = state->input.start_sector_ref;
                    }
                    path->endpoint.m_target_radius = sqrtf(ai_distance_squared3d(&path->endpoint.m_point, &state->destination.m_point));
                }
            }
            else
                path_error_stage_advance_for_find(&path->error_info);
        }
    }
    return path->valid;
}
