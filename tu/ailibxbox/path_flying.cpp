// ailibxbox/path_flying.obj: from the records 0x56e590 0x56e7f0 0x56e9f8 0x56eac0 0x56ebc8 0x56ed30 0x56ee00 0x56f510
// @flags /TP /O2 /Oc
#include "scenario/scenario_tag.h"
#include "ai/ai_direction_mode_types.h"
#include "memory/tls_globals.h"
#include "memory/data_types.h"
#include "tag_files/tag_groups.h"
#include "objects/object_header.h"
#include "ai/firing_position_ref.h"
#include "physics/collision_types.h"
#include "ai/path_types.h"
#include "ai/actor_firing_position.h"
#include "ai/path_flying.h"
#include "math/real_math_types.h"
#include "math/real_math.h"
#include "ai/sector_ref.h"
#include "ai/ai_point3d.h"
#include "ai/ai_direction.h"
#include <string.h>
#include "cseries/cseries_wrapped.h"
#include "memory/static_arrays.h"
#include "ai/ai_reference_frame.h"
#include "objects/object_datum.h"
#include "ai/sector.h"
#include "ai/user_hint_definitions.h"
#include "ai/Zone.h"
#include "scenario/scenario.h"
#include "devices/machine_datum.h"
#include "devices/device_definitions.h"
#include "physics/collision_test_flags.h"
#include "ai/firing_position_definition.h"
#include "physics/collision_test_vector.h"
#include <math.h>
#include "ai/hint_ref.h"
#include "ai/path_result.h"
#include "ai/actor_datum.h"
#include "memory/data.h"
#include "objects/object_type_access.h"
#include "ai/firing_position_ref_inline.h"
#include "physics/collision_result_types.h"
// @address 0x588390 ?flight_evaluation_cache_add_area@@YAXPAUflight_evaluation_cache@@FF@Z
// @address 0x5885f0 ?flight_test_points@@YA_NPBTreal_point3d@@0JJ@Z
// @address 0x5887f8 ?test_cache_entry_internal@@YAFPBTreal_point3d@@JFPAUflight_evaluation_cache@@@Z
// @address 0x5888c0 ?flight_hint_any_point_visible@@YA_NJPBTreal_point3d@@JPAUflight_evaluation_cache@@@Z
// @address 0x5889c8 ?firing_position_path_3d_available@@YA_NPBTreal_point3d@@JUfiring_position_ref@@PAUflight_evaluation_cache@@@Z
// @address 0x588b30 ?path_3d_available@@YA_NPBTreal_point3d@@PBVc_ai_point3d@@JUfiring_position_ref@@PAUflight_evaluation_cache@@@Z





// Local spelling of distance_squared3d summing j+(k+i); real_math.h sums i+j+k.
static __forceinline float distance_squared3d_inline(const real_point3d *point0,const real_point3d *point1)
{
 real_vector3d vector;
 vector_from_points3d(point0,point1,&vector);
 return vector.j*vector.j+(vector.k*vector.k+vector.i*vector.i);
}
// Inline expansion of collision_test_line; the out-of-line copy lives in collisions.obj.
static __forceinline bool collision_test_line_inline(s_collision_test_flags flags, const real_point3d *point0,
    const real_point3d *point1, long first_ignore_object_index, long second_ignore_object_index, collision_result *collision)
{
 real_vector3d vector;
 vector_from_points3d(point0,point1,&vector);
 return collision_test_vector(flags,false,point0,&vector,first_ignore_object_index,second_ignore_object_index,-1,collision);
}

void flight_evaluation_cache_add_area(flight_evaluation_cache *cache,short zone_index,short area_index) {
 if(cache->point_count<30) {
  scenario *scenario_view=global_scenario;
  if(zone_index>=0 && zone_index<scenario_view->ai_zones.count) {
   zone_definition *flight_zone=&((zone_definition *)scenario_view->ai_zones.address)[zone_index];
   if(area_index>=0 && area_index<flight_zone->areas.count) {
    area_definition *flight_area=&((area_definition *)flight_zone->areas.address)[area_index]; c_static_flags_no_init<64> visited; visited.clear();
    for(short reference_index=0;reference_index<flight_area->flight_hint_references.count;reference_index++) {
     flight_hint_reference *reference=&((flight_hint_reference *)flight_area->flight_hint_references.address)[reference_index];
     if(!visited.test(reference->flight_hint_index)) {
      bool already_cached=false; visited.set(reference->flight_hint_index,true);
      for (short point_index = 0; point_index < cache->point_count; point_index++)
          if (cache->evaluations[point_index].flight_hint_index == reference->flight_hint_index && cache->evaluations[point_index].structure_index == reference->structure_index)
          {
              already_cached = true;
              break;
          }
      if(already_cached) break;
      short active_bsp_mask=(short)g_active_structure_bsp_mask;
      if(active_bsp_mask & (1<<(short)reference->structure_index)) {
       user_hint_data *flight_hints=(global_scenario)->ai_user_hints.count>0?(user_hint_data *)global_scenario->ai_user_hints.address:0;
       if(flight_hints && reference->flight_hint_index>=0 && reference->flight_hint_index<flight_hints->flight_hints_count) {
        s_flight_points *flight_points=&flight_hints->flight_hints[reference->flight_hint_index];
        for(short point_index=0;point_index<flight_points->count;point_index++) {
         cache->evaluations[cache->point_count].flight_hint_index=reference->flight_hint_index;
         cache->evaluations[cache->point_count].structure_index=reference->structure_index;
         cache->evaluations[cache->point_count].point_index=point_index;
         cache->evaluations[cache->point_count].evaluation=_flight_point_undefined;
         cache->point_count++;
         if(cache->point_count>=30) { break; }
        }
        if(cache->point_count>=30) break;
       }
      }
     }
    }
   }
  }
 }
}

bool flight_test_points(const real_point3d *point0,const real_point3d *point1,long first_ignore_object_index,long ignore_target_object_index)
{
 collision_result collision;
 short count=0;
 bool again=true;
 bool result=true;
 real_point3d point;
 s_collision_test_flags flags=k_movement_collision_flags;
 flags.object_flags&=~FLAG(_collision_test_objects_vehicles_bit);
 while(again && count<4)
 {
  again=false;
  if(collision_test_line_inline(flags,point0,point1,first_ignore_object_index,ignore_target_object_index,&collision))
  {
   if(collision.t>=1.0f || distance_squared3d_inline(point0,point1)*((1.0f-collision.t)*(1.0f-collision.t))<0.1f) result=true;
   else
   {
    result=false;
    if(collision.type==_collision_result_object && ((1<<object_get_type(collision.object_index))&_object_mask_machine))
    {
     _machine_datum *object=(_machine_datum *)object_get_and_verify_type(collision.object_index, NONE);
     machine_definition *definition=(machine_definition *)tag_get('mach',object->definition_index);
     if(definition->type==_machine_door && object->power>0.0f && !(object->machine_flags.test(_machine_does_not_operate_automatically_bit)))
     {
      point=collision.point; point0=&point; first_ignore_object_index=collision.object_index; again=true; result=true;
     }
    }
   }
  }
  count++;
 }
 return result;
}

short test_cache_entry_internal(const real_point3d *start_point,long first_ignore_object_index,short cache_entry_index,flight_evaluation_cache *flight_cache)
{
 flight_hint_evaluation *entry=&flight_cache->evaluations[cache_entry_index];
 short state=entry->evaluation;
 if(state==_flight_point_undefined)
 {
  scenario *scenario_view=global_scenario;
  user_hint_data *flight_hints=scenario_view->ai_user_hints.count>0?((user_hint_data *)scenario_view->ai_user_hints.address):0;
  state=_flight_point_obstructed;
  if(flight_hints)
  {
   s_flight_points *flight_points=&flight_hints->flight_hints[entry->flight_hint_index];
   real_point3d *end=&(flight_points->data)[entry->point_index];
   state=(flight_test_points(start_point,end,first_ignore_object_index,-1)==0)+1;
  }
  entry->evaluation=state;
 }
 return state;
}

bool flight_hint_any_point_visible(long flight_hint_index,const real_point3d *start_point,long ignore_object_index,flight_evaluation_cache *flight_cache)
{
 bool visible=false;
 bool cached=false;
 for(short i=0;i<flight_cache->point_count;i++)
 {
  if(flight_cache->evaluations[i].flight_hint_index==flight_hint_index)
  {
   cached=true;
   if(flight_cache->evaluations[i].evaluation==_flight_point_clear) visible=true;
  }
 }
 if(!visible && cached)
 {
  for(short i=0;i<flight_cache->point_count;i++)
  {
   if(flight_cache->evaluations[i].flight_hint_index==flight_hint_index && test_cache_entry_internal(start_point,ignore_object_index,i,flight_cache)==_flight_point_clear) return true;
  }
 }
 return visible;
}

bool firing_position_path_3d_available(const real_point3d *start_point,long ignore_object_index,firing_position_ref firing_position_index,flight_evaluation_cache *flight_cache)
{
 bool result=false;
 short i=0;
 unsigned short zone_index=(unsigned short)firing_position_index.source_index;
 if((zone_index&0x8000)==0 && !fp_ref_equals(firing_position_index,FP_REF_CURRENT))
 {
  firing_position_definition *definition=(firing_position_definition *)firing_position_ref_get_definition(firing_position_index);
  if(definition)
  {
   short signed_zone=(short)zone_index;
   if(signed_zone>=0 && signed_zone<(global_scenario)->ai_zones.count)
   {
    zone_definition *zone=&((zone_definition *)global_scenario->ai_zones.address)[zone_index];
    if(definition->area_index>=0 && definition->area_index<zone->areas.count)
    {
     area_definition *area=&((area_definition *)zone->areas.address)[definition->area_index];
     c_static_flags_no_init<64> tested; tested.clear();
     for(;i<area->flight_hint_references.count;i=(short)(i+1))
     {
       flight_hint_reference *flight=&((flight_hint_reference *)area->flight_hint_references.address)[i];
       if(!tested.test(flight->flight_hint_index))
       {
        tested.set(flight->flight_hint_index,true);
        if(flight_hint_any_point_visible(flight->flight_hint_index,start_point,ignore_object_index,flight_cache)) { result=true; break; }
       }
     }
    }
   }
  }
 }
 return result;
}

bool path_3d_available(const real_point3d *start_point,const c_ai_point3d *end_point,long ignore_object_index,firing_position_ref firing_position_index,flight_evaluation_cache *flight_cache)
{
 bool result=false;
 real_point3d position;
 ai_point_get_position(end_point,&position);
 bool blocked=!flight_test_points(start_point,&position,ignore_object_index,-1);
 if (blocked && flight_cache != 0 && !fp_ref_equals(firing_position_index, FP_REF_NONE) && !(firing_position_index.source_index & 0x8000) &&
     !fp_ref_equals(firing_position_index, FP_REF_CURRENT))
     blocked = !firing_position_path_3d_available(start_point, ignore_object_index, firing_position_index, flight_cache);
 if(!blocked) result=true;
 return result;
}
static __forceinline const real_point3d *path_flying_hint_point(const s_flight_points *hint, long point_index)
{
  return &(hint->data)[point_index];
}
// @rdata 0x82021784 path_flying_maximum_distance
static const float path_flying_maximum_distance = 3.402823466e38f;
// @address 0x588c00 ?flight_hint_build_3d_path@@YA_NPBTreal_point3d@@JUfiring_position_ref@@PAUflight_evaluation_cache@@PAUpath_result@@@Z
bool flight_hint_build_3d_path(const real_point3d *start_point, long ignore_object_index, firing_position_ref firing_position_index, flight_evaluation_cache *flight_cache, path_result *path)
{
  float best_distance = path_flying_maximum_distance;
  short best_hint_index = -1;
  short best_structure_bsp_index = -1;
  short best_start_point_index = -1;
  short best_end_point_index = -1;
  bool success = false;
  scenario *scenario = global_scenario;
  unsigned short zone_index = (unsigned short)firing_position_index.source_index;
  if ((zone_index & 0x8000) == 0 && !fp_ref_equals(firing_position_index, FP_REF_CURRENT) &&
    (short)zone_index >= 0 && (short)zone_index < scenario->ai_zones.count)
  {
    firing_position_definition *definition = (firing_position_definition *)firing_position_ref_get_definition(firing_position_index);
    if (definition)
    {
      zone_definition *zone = &((zone_definition *)scenario->ai_zones.address)[zone_index];
      if (definition->area_index >= 0 && definition->area_index < zone->areas.count)
      {
        area_definition *area = &((area_definition *)zone->areas.address)[definition->area_index];
        c_static_flags<50> hints_visited;
        real_point3d destination;
        ai_point_get_position(&definition->position, &destination);
        hints_visited.clear();
        for (short i = 0; i < area->flight_hint_references.count; i++)
        {
          flight_hint_reference *flight_ref = &((flight_hint_reference *)area->flight_hint_references.address)[i];
          long hint_index = flight_ref->flight_hint_index;
          user_hint_data *flight_hints = (global_scenario)->ai_user_hints.count > 0 ? ((user_hint_data *)global_scenario->ai_user_hints.address) : 0;
          if (flight_hints && !hints_visited.test(flight_ref->flight_hint_index) && hint_index >= 0 && hint_index < flight_hints->flight_hints_count)
          {
            s_flight_points *hint = &flight_hints->flight_hints[hint_index];
            short first_point_index = flight_ref->point_index;
            short last_point_index = first_point_index;
            short nearest_point_index = -1;
            short cache_index = -1;
            c_static_flags<10> hint_points;
            hints_visited.set(flight_ref->flight_hint_index, true);
            hint_points.clear();
            float nearest_distance = path_flying_maximum_distance;
            for (short j = i; j < area->flight_hint_references.count; j++)
            {
              flight_hint_reference *temp_flight_ref = &((flight_hint_reference *)area->flight_hint_references.address)[j];
              if (temp_flight_ref->flight_hint_index != hint_index)
                break;
              last_point_index = temp_flight_ref->point_index;
              hint_points.set(last_point_index, true);
              if (last_point_index >= 0 && last_point_index < hint->count)
              {
                float distance = distance_squared3d(&destination, path_flying_hint_point(hint, last_point_index));
                if (distance < nearest_distance)
                {
                  nearest_distance = distance;
                  nearest_point_index = last_point_index;
                }
              }
            }
            if (nearest_point_index != -1)
            {
              for (short k = 0; k < flight_cache->point_count; k++)
              {
                flight_hint_evaluation *entry = &flight_cache->evaluations[k];
                if (entry->flight_hint_index == hint_index)
                {
                  cache_index = k;
                  break;
                }
              }
              short direction = 1;
              short point_index = nearest_point_index;
              for (short pass = 0; pass < 2; pass++)
              {
                bool found = false;
                short closest_point_index = nearest_point_index;
                const real_point3d *closest_point = path_flying_hint_point(hint, closest_point_index);
                float closest_distance = distance3d(closest_point, &destination);
                while (true)
                {
                  short cache_entry_index = point_index + cache_index;
                  if (point_index < 0 || point_index >= hint->count)
                    break;
                  if (found && ((pass == 0 && point_index > last_point_index) || (pass == 1 && point_index < first_point_index)))
                    break;
                  if (hint_points.test(point_index))
                  {
                    closest_point_index = point_index;
                    closest_point = path_flying_hint_point(hint, closest_point_index);
                    closest_distance = distance3d(closest_point, &destination);
                  }
                  if (cache_entry_index >= 0 && cache_entry_index < flight_cache->point_count)
                  {
                    flight_hint_evaluation *entry = &flight_cache->evaluations[cache_entry_index];
                    if (entry->evaluation != _flight_point_obstructed)
                    {
                      short current_point_index = point_index;
                      const real_point3d *current_point = path_flying_hint_point(hint, current_point_index);
                      float distance = distance3d(start_point, current_point) + distance3d(current_point, closest_point) + closest_distance;
                      if (distance < best_distance && test_cache_entry_internal(start_point, ignore_object_index, cache_entry_index, flight_cache) == _flight_point_clear)
                      {
                        best_distance = distance;
                        best_hint_index = (short)hint_index;
                        best_structure_bsp_index = entry->structure_index;
                        best_start_point_index = current_point_index;
                        best_end_point_index = closest_point_index;
                        found = true;
                      }
                    }
                  }
                  point_index += direction;
                }
                direction = -direction;
                point_index = nearest_point_index + direction;
              }
            }
          }
        }
        if (best_hint_index != -1 && best_structure_bsp_index != -1 && best_start_point_index != -1 && best_end_point_index != -1)
        {
          user_hint_data *flight_hints = (global_scenario)->ai_user_hints.count > 0 ? ((user_hint_data *)global_scenario->ai_user_hints.address) : 0;
          s_flight_points *hint = &flight_hints->flight_hints[best_hint_index];
          short point_index = best_start_point_index;
          short count = 0;
          while (count < 4)
          {
            short step = best_end_point_index > best_start_point_index ? 1 : -1;
            path_step *point = &path->steps[count];
            const real_point3d *position = path_flying_hint_point(hint, point_index);
            point->type = -1;
            point->hint_ref.clear();
            point->point.set(position);
            point->sector_ref.clear();
            point->flags = 0;
            count++;
            if (point_index == best_end_point_index)
              break;
            point_index += step;
          }
          if (count < 4)
          {
            path_step *point = &path->steps[count];
            point->type = -1;
            point->hint_ref.clear();
            point->point.set(&destination);
            point->sector_ref.clear();
            point->flags = 0;
            count++;
            path->steps_finish_path = true;
          }
          else
            path->steps_finish_path = false;
          path->step_count = (char)count;
          success = true;
        }
        else
          success = false;
      }
    }
  }
  return success;
}


// Inline expansion of object_get_ultimate_parent; the out-of-line copy lives in objects.obj.
static __forceinline long object_get_ultimate_parent_inline(long object_index)
{
  long ultimate_index;
  long parent_index = object_index;
  do
  {
    ultimate_index = parent_index;
    parent_index = ((const object_datum *)object_get_and_verify_type(parent_index, NONE))->parent_object_index;
  } while (parent_index != -1);
  return ultimate_index;
}

// @address 0x589310 ?path_3d_build_path@@YA_NJPAVc_destination_orders@@PBTreal_point3d@@PBVc_path_destination@@Ufiring_position_ref@@PAUflight_evaluation_cache@@JPAUpath_result@@@Z
bool path_3d_build_path(long actor_index, c_destination_orders *destination_orders, const real_point3d *start_point,
    const c_path_destination *raw_destination, firing_position_ref firing_position_index, flight_evaluation_cache *flight_cache,
    long ignore_target_object_index, path_result *path)
{
  actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
  long object_index = actor->unit_index;
  long ultimate_parent_index;
  bool append_facing_point = false;
  bool facing_point_available = false;
  bool path_available;
  c_ai_point3d ai_point;
  c_ai_point3d ai_point2;
  if (object_index != -1)
  {
    ultimate_parent_index = object_get_ultimate_parent_inline(object_index);
  }
  else
  {
    ultimate_parent_index = -1;
  }
  memset(path, 0, sizeof(*path));
  if (destination_orders->m_destination_action.m_ai_action == _ai_action_perch)
  {
    ai_point = raw_destination->m_point;
    real_vector3d direction;
    if (destination_orders->m_destination_action.m_alignment.get(actor_index, _ai_direction_mode_alignment, 0, &direction, 0, 0))
    {
      ai_point2 = ai_point;
      ai_point2.m_point.x = ai_point2.m_point.x + direction.i * 1.5f;
      ai_point2.m_point.y = ai_point2.m_point.y + direction.j * 1.5f;
      ai_point2.m_point.z = ai_point2.m_point.z + direction.k * 1.5f;
      if (destination_orders->m_flags.test(_destination_hit_waypoint_bit))
      {
        destination_orders->m_flags.set(_destination_desired_facing_valid_bit, true);
        destination_orders->m_destination_facing = raw_destination->m_alignment;
      }
      else
      {
        append_facing_point = true;
      }
      facing_point_available = true;
    }
  }
  if (!facing_point_available)
  {
    ai_point = raw_destination->m_point;
    append_facing_point = false;
  }
  {
    real_point3d position;
    ai_point_get_position(&ai_point, &position);
    path->start_point.set(start_point);
    path->endpoint.set(&ai_point, &g_sector_none, 0.0f);
    path->step_index = 0;
    if (flight_test_points(start_point, &position, ultimate_parent_index, ignore_target_object_index))
    {
      path->steps[0].type = -1;
      path->steps[0].point = ai_point;
      path->steps[0].sector_ref.clear();
      path->steps[0].hint_ref.clear();
      path->step_count = 1;
      path->steps_finish_path = true;
      path_available = true;
    }
    else if (!fp_ref_equals(firing_position_index, FP_REF_NONE))
    {
      unsigned short zone_index = (unsigned short)firing_position_index.source_index;
      if ((zone_index & 0x8000) == 0 && !fp_ref_equals(firing_position_index, FP_REF_CURRENT))
      {
        flight_evaluation_cache local_cache;
        if (flight_cache == 0)
        {
          local_cache.point_count = 0;
          flight_cache = &local_cache;
          firing_position_definition *definition = (firing_position_definition *)firing_position_ref_get_definition(firing_position_index);
          flight_evaluation_cache_add_area(flight_cache, zone_index, definition->area_index);
        }
        path_available = flight_hint_build_3d_path(start_point, ultimate_parent_index, firing_position_index, flight_cache, path);
        if (path_available && path->steps_finish_path && path->step_count > 0)
        {
          path->steps[path->step_count - 1].type = -1;
          path->steps[path->step_count - 1].point = ai_point;
          path->steps[path->step_count - 1].sector_ref.clear();
          path->steps[path->step_count - 1].hint_ref.clear();
        }
      }
      else
      {
        path_available = false;
      }
    }
    else
    {
      path_available = false;
    }
  }
  if (path_available && path->steps_finish_path && append_facing_point)
  {
    char count = path->step_count;
    short index = (short)(count - 1);
    if (count < 4)
    {
      path->steps[count] = path->steps[count - 1];
      path->step_count++;
    }
    else
    {
      path->steps_finish_path = false;
    }
    path_step *entry = &path->steps[index];
    entry->type = -1;
    entry->hint_ref.clear();
    entry->point = ai_point2;
    entry->sector_ref.clear();
    entry->flags = 0;
  }
  path->valid = path_available;
  if (!path_available)
  {
    short fail_count = (short)(actor->path_error_stage + 1);
    actor->path_error_stage = fail_count;
    if (fail_count > 32)
      actor->path_error_stage = _path_error_stage_none;
  }
  return path->valid;
}
