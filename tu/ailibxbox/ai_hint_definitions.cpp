// ailibxbox/ai_hint_definitions.obj: from the records 0xcdf30 0xcf038 0xd0668 0xd06f0 0xd07b8 0x528858 0x5289d8 0x528c78 0x528e58 0x528f90 0x529100 0x5291e0 0x529508 0x529978 0x529b80 0x529d40 0x529f10 0x52a068 0x52a0f8 0x52a1e8
// @flags /TP /O2
#include "tag_files/string_ids.h"
#include "math/matrix_math_types.h"
#include "memory/tls_globals.h"
#include "objects/object_header.h"
#include "math/real_math_types.h"
#include "math/real_math.h"
#include "memory/data_types.h"
#include "ai/sector_ref.h"
#include "objects/object_placement.h"
#include "ai/actor_datum.h"
#include "cseries/cseries.h"
#include <float.h>
#include <math.h>
#include <string.h>
#include "tag_files/tag_groups.h"
#include "objects/objects.h"
#include "ai/ai_hint_definitions.h"
#include "ai/ai_reference_frame.h"
#include "ai/sector.h"
#include "items/projectiles.h"
#include "units/unit_animation.h"
#include "ai/character_definitions.h"
#include "ai/character_properties_types.h"
#include "objects/object_datum.h"
#include "ai/special_movement_types.h"
#include "game/game_globals.h"
#include "ai/ai_globals_definition.h"
#include "ai/ai_point3d.h"
#include "scenario/scenario_tag.h"
#include "ai/pathfinding_data.h"
#include "ai/pathfinding_geometry.h"
#include "scenario/scenario.h"
#include "scenario/scenario_access.h"
#include "units/unit_types.h"
#include "devices/machine_datum.h"
#include "objects/object_runtime_globals_types.h"
#include "math/real_math_constants.h"
#include "objects/object_runtime_tls.h"
#include "ai/ai_hint_jump.h"
#include "ai/sector_geometry.h"
#include "physics/collision_types.h"
#include "memory/data.h"
#include "units/motor_enums.h"
// @address 0xe0490 ?ai_hint_get_vault_markers@@YAFJPAUobject_marker@@FF@Z
// @address 0xe0518 ?ai_hint_get_mount_markers@@YAFJPAUobject_marker@@FF@Z
// @address 0xe05e0 ?ai_hint_get_hoist_markers@@YAFJPAUobject_marker@@FF@Z
enum e_action_hoist;

struct s_jump_index {
  short jump_index;
  short pad2;
};
struct s_jump_seam {
  short user_jump_index;
  short pad2;
  float length;
  union { s_tag_block jump_indices; struct { long jump_index_count; TAG_POINTER(s_jump_index) jump_index_elements; TAG_POINTER(void) jump_indices_definition; }; };
};
// @rdata 0x82024330 k_vault_score_numerator
static const float k_vault_score_numerator = 3.0f;
// @rdata 0x82024334 k_vault_score_scale
static const float k_vault_score_scale = 2.0f;
// @rdata 0x82021784 k_vault_initial_score
static const float k_vault_initial_score = FLT_MAX;
// @rdata 0x82022578 k_vault_score_zero
static const float k_vault_score_zero = 0.0f;
// @rdata 0x820222ec k_vault_score_one
static const float k_vault_score_one = 1.0f;
// @rdata 0x820221b8 k_vault_marker_vertical_threshold
static const float k_vault_marker_vertical_threshold = 0.95f;

struct pathfinding_hint_data
{
    long type;
    hint_jump_data jump;
};

static __forceinline const sector_link *hint_get(pathfinding_data *scenario, long index)
{
  return &((sector_link *)scenario->sector_links.address)[index];
}
static __forceinline const pathfinding_hint *volume_get(pathfinding_data *scenario, long index)
{
  return &((pathfinding_hint *)scenario->hints.address)[index];
}
static __forceinline bool object_name_traversable(long name_index)
{
  bool result = true;
  if (name_index >= 0 && name_index < global_scenario->machines.count) {
    s_object_globals *list = tls_object_runtime_globals();
    if (list->scenario_object_to_object_index_type_start_index[7] != -1) {
      long object_index = list->scenario_object_to_object_index[list->scenario_object_to_object_index_type_start_index[7] + name_index];
      if (object_index != -1) {
        _machine_datum *object = (_machine_datum *)object_get_and_verify_type(object_index, NONE);
#if defined(_XBOX) && !defined(__clang__)
        // match: 0xe05e0: the float loads through the constant-pool base register the function already holds
        if (((1 << object->type) & _object_mask_machine) && object->position <= (&k_real_zero_storage)[553])
#else
        if (((1 << object->type) & _object_mask_machine) && object->position <= 0.5f)
#endif
          result = object->power > k_real_zero_storage && !object->machine_flags.test(_machine_does_not_operate_automatically_bit);
      }
    }
  }
  return result;
}
static __forceinline unsigned char ai_hint_get_vault_height(short height_index, float *lower, float *upper)
{
    bool valid = false;
    if (!(height_index < 0) && !(height_index >= 2) && global_game_globals != 0 && global_game_globals->ai_globals.count() > 0) {
        s_ai_globals_definition *ai_globals = TAG_BLOCK_GET_ELEMENT(&global_game_globals->ai_globals, 0, s_ai_globals_definition);
        valid = 1;
        *lower = ai_globals->vault_ranges[height_index].lower;
        *upper = ai_globals->vault_ranges[height_index].upper;
    }
    return valid;
}

bool ai_link_hint_traversable(pathfinding_data *pf_data, long link_index)
{
  bool result = true;
  const sector_link *hint = hint_get(pf_data, link_index);
  if (hint->hint_index != -1) {
    const pathfinding_hint *volume = volume_get(pf_data, hint->hint_index);
    if (volume->type == _hint_type_door)
      result = object_name_traversable(volume->jump.jump[1]);
  }
  return result;
}

short ai_hint_get_vault_markers(long object_index, object_marker *markers, short max_vault_hints, short movement_flags)
{
    short marker_count = 0;
    if (movement_flags & FLAG(_movement_hint_vault_step_bit))
    {
        marker_count = internal_object_get_markers_by_string_id(object_index, _string_id_global__hint_vault_step, markers, 32, false);
    }
    if (marker_count < 32 && (movement_flags & FLAG(_movement_hint_vault_crouch_bit)))
    {
        marker_count += internal_object_get_markers_by_string_id(object_index, _string_id_global__hint_vault_crouch, &markers[marker_count],
            32 - marker_count, false);
    }
    return marker_count;
}

short ai_hint_get_mount_markers(long object_index, object_marker *markers, short max_mount_hints, short movement_flags)
{
    short marker_count = 0;
    if (movement_flags & FLAG(_movement_hint_mount_step_bit))
    {
        marker_count = internal_object_get_markers_by_string_id(object_index, _string_id_global__hint_mount_step, markers, 32, false);
    }
    if (marker_count < 32)
    {
        if (movement_flags & FLAG(_movement_hint_mount_crouch_bit))
        {
            marker_count += internal_object_get_markers_by_string_id(object_index, _string_id_global__hint_mount_crouch, &markers[marker_count],
                32 - marker_count, false);
        }
        if (marker_count < 32 && (movement_flags & FLAG(_movement_hint_mount_stand_bit)))
        {
            marker_count += internal_object_get_markers_by_string_id(object_index, _string_id_global__hint_mount_stand, &markers[marker_count],
                32 - marker_count, false);
        }
    }
    return marker_count;
}

short ai_hint_get_hoist_markers(long object_index, object_marker *markers, short max_hoist_hints, short movement_flags)
{
    short marker_count = 0;
    if (movement_flags & FLAG(_movement_hint_hoist_crouch_bit))
    {
        marker_count = internal_object_get_markers_by_string_id(object_index, _string_id_global__hint_hoist_crouch, markers, 32, false);
    }
    if (marker_count < 32 && (movement_flags & FLAG(_movement_hint_hoist_stand_bit)))
    {
        marker_count += internal_object_get_markers_by_string_id(object_index, _string_id_global__hint_hoist_stand, &markers[marker_count],
            32 - marker_count, false);
    }
    return marker_count;
}

bool ai_hint_vault_range_valid(const real_point3d *source, const real_point3d *target, const special_movement *movement)
{
    bool result = false;
    int mask = movement->hint_type_flags & (FLAG(_movement_hint_vault_step_bit) | FLAG(_movement_hint_vault_crouch_bit));
    short vault_height;
    float lower;
    float upper;
    for (vault_height = 0; vault_height < 2; vault_height++) {
        if (((1 << vault_height) & mask) != 0 && ai_hint_get_vault_height(vault_height, &lower, &upper)) {
            float height = target->z - source->z;
            result = !(height < lower) && (height <= upper);
            if (result) break;
        }
    }
    return result;
}

// @address 0x542638 ?pathfinding_find_seam_link@@YA_NFJPAFPAJ1@Z
bool pathfinding_find_seam_link(short current_structure_index, long hint_index, short * other_structure_ref,
    long * other_link_ref, long * other_sector_ref)
{
    pathfinding_data *bsp = (pathfinding_data *)pathfinding_data_get(current_structure_index);
    pathfinding_hint *marker = &((pathfinding_hint *)bsp->hints.address)[hint_index];
    *other_structure_ref = -1;
    *other_link_ref = -1;
    *other_sector_ref = -1;
    const struct scenario *scenario = global_scenario;
    bool result = false;
    short active_mask = (short)g_active_structure_bsp_mask;
    if (marker->type == _hint_type_seam) {
        for (short i = 0; i < scenario->structure_bsp_references.count; i++) {
            if (i != current_structure_index && (active_mask & (1 << i)) != 0) {
                pathfinding_data *other = (pathfinding_data *)pathfinding_data_get(i);
                if (other) {
                    long group_index = marker->jump.jump[0];
                    if (group_index >= 0 && group_index < other->seams.count) {
                        s_tag_block *group = &((s_tag_block *)other->seams.address)[marker->jump.jump[0]];
                        long element_index = marker->jump.jump[1];
                        if (element_index >= 0 && element_index < group->count) {
                            long *element = &((long *)group->address)[element_index];
                            if (*element != -1 && *element != 0xffff) {
                                long cluster_index = *element;
                                sector_link *cluster = &((sector_link *)other->sector_links.address)[cluster_index];
                                *other_structure_ref = i;
                                *other_link_ref = cluster_index;
                                short portal_index = cluster->hint_index;
                                if (portal_index != -1) {
                                    pathfinding_hint *portal = &((pathfinding_hint *)other->hints.address)[portal_index];
                                    if (portal->type == _hint_type_seam)
                                        *other_sector_ref = portal->jump.jump[2];
                                }
                                result = true;
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
    return result;
}

// @address 0x5427b8 ?pathfinding_find_jump_seam@@YAJPAUpathfinding_data@@FMPAF@Z
long pathfinding_find_jump_seam(pathfinding_data *current_pf_data, short user_jump_index, float distance, short *structure_index_ref)
{
    long jump_index = -1;
    long structure_bsp_count = global_scenario->structure_bsp_references.count;
    for (short structure_bsp_index = 0; structure_bsp_index < structure_bsp_count; structure_bsp_index++)
    {
        if (structure_bsp_is_active(structure_bsp_index))
        {
            pathfinding_data *data = pathfinding_data_get(structure_bsp_index);
            if (data && data != current_pf_data)
            {
                for (short seam = 0; seam < data->jump_seams.count; seam++)
                {
                    s_jump_seam *jump_seam = (s_jump_seam *)tag_block_get_element_with_size(&data->jump_seams, seam,
                        sizeof(s_jump_seam));
                    if (jump_seam->user_jump_index == user_jump_index)
                    {
                        if (jump_seam->jump_index_count > 0)
                        {
                            const s_jump_index *first = (const s_jump_index *)tag_block_get_element_with_size(
                                &jump_seam->jump_indices, 0, sizeof(s_jump_index));
                            if (first->jump_index >= 0 && first->jump_index < data->hints.count)
                            {
                                jump_index = first->jump_index;
                                if (jump_seam->jump_index_count > 1)
                                {
                                    const hint_jump_data *hint = &((const pathfinding_hint *)tag_block_get_element_with_size(
                                                                              &data->hints, first->jump_index,
                                                                                  sizeof(pathfinding_hint)))
                                                                             ->jump;
                                    if (!(hint->flags & 2))
                                    {
                                    real_vector3d direction;
                                    const real_point3d *destination;
                                    const real_point3d *origin;
                                    origin = TAG_BLOCK_GET_ELEMENT(&data->sector_vertices, hint->jump_start_vertex, real_point3d);
                                    destination = TAG_BLOCK_GET_ELEMENT(&data->sector_vertices, hint->jump_end_vertex, real_point3d);
                                    vector_from_points3d(origin, destination, &direction);
                                    if (normalize3d(&direction) > 0.0f)
                                    {
                                        float origin_distance = dot_product3d(origin, &direction);
                                        for (short i = 1; i < jump_seam->jump_index_count; i++)
                                        {
                                            short next = jump_seam->jump_index_elements[i].jump_index;
                                            if (next >= 0 && next < data->hints.count)
                                            {
                                                const real_point3d *point = TAG_BLOCK_GET_ELEMENT(&data->sector_vertices,
                                                    ((pathfinding_hint *)data->hints.address)[next].jump.jump_start_vertex, real_point3d);
                                                if ((dot_product3d(point, &direction) - origin_distance) / jump_seam->length >= distance)
                                                    break;
                                                jump_index = next;
                                            }
                                        }
                                    }
                                }
                                    }
                                if (structure_index_ref)
                                    *structure_index_ref = structure_bsp_index;
                            }
                        }
                        break;
                    }
                }
                if (jump_index != -1)
                    break;
            }
        }
    }
    return jump_index;
}

static __forceinline float ai_hint_definitions_jump_velocity(short type)
{
  float velocity = 0.0f;
  if (type >= 0 && type < 6 && global_game_globals != 0 && global_game_globals->ai_globals.count() > 0)
    velocity = TAG_BLOCK_GET_ELEMENT(&global_game_globals->ai_globals, 0, s_ai_globals_definition)->jump_speeds[type];
  return velocity;
}

static __forceinline float ai_hint_definitions_max_jump_down_height(short type)
{
  float height = 0.0f;
  if (type >= 0 && type < 6 && global_game_globals != 0 && global_game_globals->ai_globals.count() > 0)
    height = TAG_BLOCK_GET_ELEMENT(&global_game_globals->ai_globals, 0, s_ai_globals_definition)->jump_down_heights[type];
  return height;
}


// @address 0x542c38 ?ai_hint_test_jump@@YA_NPATreal_point3d@@000F@Z
bool ai_hint_test_jump(union real_point3d * point0, union real_point3d * point1, union real_point3d * point2,
    union real_point3d * point3, short jump_height)
{
  // match: 0x542c38: value range assumption guides branch lowering
  __assume(point3 == 0);
  bool result = true;
  float jump_velocity = ai_hint_definitions_jump_velocity(jump_height);
  if (point0->z > point2->z || (point1 && point3 && point1->z > point3->z))
  {
    float max_down_height = ai_hint_definitions_max_jump_down_height(jump_height);
    float down_height = point0->z - point2->z;
    if (point1 && point3)
      down_height = down_height > point1->z - point3->z ? down_height : point1->z - point3->z;
    result = !(max_down_height != 0.0f && down_height >= max_down_height);
  }
  if (result)
  {
    real_vector3d aim;
    result = projectile_aim_ballistic(jump_velocity, 1.0f, point0, point2, 0, 0, 0, true, &aim, 0, 0, 0, 0, 0);
    if (result && point1 && point3)
      result = projectile_aim_ballistic(jump_velocity, 1.0f, point1, point3, 0, 0, 0, true, &aim, 0, 0, 0, 0, 0);
  }
  return result;
}

// @address 0x543cf0 ?ai_hint_find_closest_point@@YA_NPAUobject_marker@@PBTreal_point3d@@MPAT2@@Z
bool ai_hint_find_closest_point(object_marker *marker, const real_point3d *point, float radius, real_point3d *closest_point)
{
    if (marker->radius > 0.0f)
    {
        real_vector3d vector;
        vector_from_points3d(&marker->matrix.position, point, &vector);
        float t = dot_product3d(&vector, &marker->matrix.up);
        t = PIN(t, 0.0f, marker->radius);
        if (marker->radius > 2.0f * radius)
            t = PIN(t, radius, marker->radius - radius);
        else
            t = PIN(t, 0.0f, marker->radius);
        point_from_line3d(&marker->matrix.position, &marker->matrix.up, t, closest_point);
    }
    else
    {
        *closest_point = marker->matrix.position;
    }
    return true;
}

// @address 0x543b20 ai_hint_find_hoist_marker
static __forceinline bool ai_hint_definitions_marker_valid(object_marker *marker)
{
    bool valid = false;
    const real_vector3d up = { 0.0f, 0.0f, 1.0f };
    if (dot_product3d(&marker->matrix.forward, &up) > 0.95f)
        valid = true;
    return valid;
}

extern "C" bool ai_hint_find_hoist_marker(
    // Without it the final *point_ref copy stays in load/store order with y in r10.
    // match: 0x543b20: __restrict on point_ref hoists the copy's y/z loads above the stores (y in r9, z reuses r11).
    long actor_index, long object_index, float radius, object_marker * marker_ref, real_point3d *__restrict point_ref)
{
    bool success = false;
    actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
    character_movement_properties *movement = character_definition_movement_properties_get(actor->character_definition_index);
    if (movement)
    {
        object_marker markers[32];
        short marker_count = 0;
        float best_distance = FLT_MAX;
        short best_marker = -1;
        marker_count = ai_hint_get_hoist_markers(object_index, markers, 32, (short)movement->movement_hint_flags);
        for (short marker_index = 0; marker_index < marker_count; marker_index++)
        {
            if (ai_hint_definitions_marker_valid(&markers[marker_index]))
            {
                real_vector3d vector;
                scale_vector3d(&markers[marker_index].matrix.up, markers[marker_index].radius, &vector);
                float distance = point_to_line_distance_squared3d(&actor->position.body_position,
                    &markers[marker_index].matrix.position, &vector);
                if (distance < best_distance)
                {
                    best_distance = distance;
                    best_marker = marker_index;
                }
            }
        }
        if (best_marker != -1)
        {
            memcpy(marker_ref, &markers[best_marker], sizeof(object_marker));
            if (point_ref && !ai_hint_find_closest_point(marker_ref, &actor->position.body_position, radius, point_ref))
                *point_ref = marker_ref->matrix.position;
            success = true;
        }
    }
    return success;
}

// ---------------------------------------------------------------------------
// added from the records: 0xcdf30


// @address 0x542a58 ?pathfinding_find_jump_seam@@YAJPAUpathfinding_data@@PAUhint_jump_data@@PBTreal_point3d@@PAF@Z
long pathfinding_find_jump_seam(pathfinding_data *current_pf_data, hint_jump_data *jump, const real_point3d *anchor,
    short *structure_index_ref)
{
    s_jump_seam *seam = (s_jump_seam *)tag_block_get_element_with_size(&current_pf_data->jump_seams, (unsigned short)jump->jump[1],
        sizeof(s_jump_seam));
    float distance = 0.0f;
    if (anchor && seam->jump_index_count > 0 && seam->length > 0.0001f)
    {
        const real_point3d *origin = TAG_BLOCK_GET_ELEMENT(&current_pf_data->sector_vertices, jump->jump_start_vertex, real_point3d);
        const real_point3d *destination = TAG_BLOCK_GET_ELEMENT(&current_pf_data->sector_vertices, jump->jump_end_vertex, real_point3d);
        real_vector3d direction;
        vector_from_points3d(origin, destination, &direction);
        float length = normalize3d(&direction);
        if (length > 0.0f)
        {
            const s_jump_index *first = (const s_jump_index *)tag_block_get_element_with_size(
                &seam->jump_indices, 0, sizeof(s_jump_index));
            if (first->jump_index >= 0 && first->jump_index < current_pf_data->hints.count)
            {
                const pathfinding_hint *volume = (const pathfinding_hint *)tag_block_get_element_with_size(&current_pf_data->hints,
                    first->jump_index, sizeof(pathfinding_hint));
                const real_point3d *hint_point = TAG_BLOCK_GET_ELEMENT(&current_pf_data->sector_vertices, volume->jump.jump_start_vertex, real_point3d);
                float closest = distance3d(hint_point, origin);
                real_vector3d relative;
                vector_from_points3d(hint_point, anchor, &relative);
                float along = dot_product3d(&relative, &direction);
                float maximum = closest + length;
                along = PIN(along, closest, maximum);
                distance = along / seam->length;
            }
        }
    }
    return pathfinding_find_jump_seam(current_pf_data, seam->user_jump_index, distance, structure_index_ref);
}

// @address 0xddd50 ai_hint_get_jump_destination_rail
unsigned char ai_hint_get_jump_destination_rail(short structure_index, hint_jump_data *jump, const real_point3d *anchor,
    // match: 0xddd50: pointer __restrict qualifier prevents alias reload
    real_point3d *__restrict point_ref0, real_point3d *__restrict point_ref1, c_sector_ref *destination_sector_ref, short *destination_reference_frame)
{
    bool result = false;
    pathfinding_data *data = pathfinding_data_get(structure_index);
    long flags = jump->jump[2];
    if (flags & 4)
    {
        short destination_bsp = -1;
        long seam = pathfinding_find_jump_seam((pathfinding_data *)data, jump, anchor, &destination_bsp);
        if (destination_bsp != -1)
        {
            pathfinding_data *destination_data = pathfinding_data_get(destination_bsp);
            hint_jump_data *destination = &((pathfinding_hint *)destination_data->hints.address)[seam].jump;
            if (destination_sector_ref)
                destination_sector_ref->set(destination_bsp, (unsigned short)(destination->jump[2] >> 16));
            if (destination_reference_frame)
                *destination_reference_frame = (short)destination->jump[3];
            if (point_ref0)
                *point_ref0 = *TAG_BLOCK_GET_ELEMENT(&destination_data->sector_vertices, (unsigned short)destination->jump[0], real_point3d);
            if (point_ref1)
            {
                if ((destination->jump[2] & FLAG(_jump_control_contains_normals_bit)) || (unsigned short)(destination->jump[0] >> 16) == 0xffff)
                    *point_ref1 = *TAG_BLOCK_GET_ELEMENT(&destination_data->sector_vertices, (unsigned short)destination->jump[0], real_point3d);
                else
                    *point_ref1 = *TAG_BLOCK_GET_ELEMENT(&destination_data->sector_vertices, (unsigned short)(destination->jump[0] >> 16), real_point3d);
            }
            result = 1;
        }
    }
    else
    {
        if (destination_sector_ref)
            destination_sector_ref->set(structure_index, jump->sector_index);
        if (destination_reference_frame)
            *destination_reference_frame = (short)(jump->jump[3] >> 16);
        if (point_ref0)
            *point_ref0 = *TAG_BLOCK_GET_ELEMENT(&data->sector_vertices, (unsigned short)jump->jump[1], real_point3d);
        if (point_ref1)
        {
            if ((flags & 2) || (unsigned short)(jump->jump[1] >> 16) == 0xffff)
                *point_ref1 = *TAG_BLOCK_GET_ELEMENT(&data->sector_vertices, (unsigned short)jump->jump[1], real_point3d);
            else
                *point_ref1 = *TAG_BLOCK_GET_ELEMENT(&data->sector_vertices, (unsigned short)(jump->jump[1] >> 16), real_point3d);
        }
        result = 1;
    }
    return result;
}

// ---------------------------------------------------------------------------
// added from the records: 0x528f90

// @address 0x542d70 ?ai_hint_get_best_hoist_height@@YA?AW4e_action_hoist@@JM@Z
enum e_action_hoist ai_hint_get_best_hoist_height(long object_index, float height)
{
    long result = _action_hoist_default;
    long allowed = 0xffff;
    unit_datum *object =
        (unit_datum *)object_get_and_verify_type(object_index, NONE);
    if (((1 << object->object.type) & _object_mask_unit) != 0)
    {
        if (object->unit.actor_index != -1)
        {
            actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), object->unit.actor_index);
            character_movement_properties *movement =
                character_definition_movement_properties_get(actor->character_definition_index);
            if (movement)
                allowed = movement->movement_hint_flags >> 10;
        }
    }
    short best = -1;
    s_game_globals *globals = global_game_globals;
    if (globals && globals->ai_globals.count() > 0)
    {
        s_ai_globals_definition *ai_globals = TAG_BLOCK_GET_ELEMENT(&globals->ai_globals, 0, s_ai_globals_definition);
        float best_distance = 3.402823466e+38F;
        for (short i = 0; i < 3; i++)
        {
            if ((allowed & (1 << i)) != 0)
            {
                float midpoint = (ai_globals->climb_ranges[i].upper + ai_globals->climb_ranges[i].lower) * 0.5f;
                float distance = fabsf(midpoint - height);
                if (distance < best_distance)
                {
                    best_distance = distance;
                    best = i;
                }
            }
        }
    }
    switch (best)
    {
    case _climb_hint_hoist_crouch_bit: result = _action_hoist_crouch; break;
    case _climb_hint_hoist_stand_bit: result = _action_hoist_stand; break;
    }
    return (e_action_hoist)result;
}

// ---------------------------------------------------------------------------
// added from the records: 0x529b80

static __forceinline bool ai_hint_definitions_mount_marker_valid(const real_vector3d *up)
{
    bool result = false;
    if ((up->i + up->j) * 0.0f + up->k > 0.95f)
        result = true;
    return result;
}

static __forceinline float ai_hint_definitions_vault_score(const real_vector3d *direction,
    const real_vector3d *up, float length, float three, float two, float one, const float &direction_i)
{
    float dot = (direction->j * up->j + direction->k * up->k) + direction_i * up->i;
    float scaled = fabs(dot) * two;
    float denominator = scaled + one;
    float factor = three / denominator;
    float score = length * factor;
    return score;
}

static __forceinline bool ai_hint_definitions_vault_marker_valid(const real_vector3d *forward,
    float zero, float threshold)
{
    bool valid = false;
    if ((forward->j + forward->i) * zero + forward->k > threshold)
        valid = true;
    return valid;
}

// @address 0x543960 ai_hint_find_mount_marker
unsigned char ai_hint_find_mount_marker(long actor_index, long object_index, float radius,
    // match: 0x543960: pointer __restrict qualifier prevents alias reload
    object_marker *marker_ref, real_point3d *__restrict point_ref)
{
    bool result = false;
    actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
    character_movement_properties *movement = character_definition_movement_properties_get(actor->character_definition_index);
    if (movement)
    {
        object_marker markers[32];
        float best_distance = FLT_MAX;
        short best_marker = -1;
        short marker_count = ai_hint_get_mount_markers(object_index, markers, 32, (short)movement->movement_hint_flags);
        for (short marker_index = 0; marker_index < marker_count; marker_index++)
        {
            if (ai_hint_definitions_mount_marker_valid(&markers[marker_index].matrix.forward))
            {
                float distance = distance_squared3d(&markers[marker_index].matrix.position,
                    &actor->position.body_position);
                if (distance < best_distance)
                {
                    best_distance = distance;
                    best_marker = marker_index;
                }
            }
        }
        if (best_marker != -1)
        {
            memcpy(marker_ref, &markers[best_marker], sizeof(object_marker));
            if (point_ref && !ai_hint_find_closest_point(marker_ref, &actor->position.body_position, radius, point_ref))
                *point_ref = marker_ref->matrix.position;
            result = 1;
        }
    }
    return result;
}

// @address 0x543758 ?ai_hint_find_vault_marker@@YA_NJJMPAUobject_marker@@PATreal_point3d@@@Z
bool ai_hint_find_vault_marker(long actor_index, long object_index, float radius,
    object_marker *marker_ref, real_point3d *point_ref)
{
    bool result = false;
    actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
    character_movement_properties *movement =
        character_definition_movement_properties_get(actor->character_definition_index);
    if (movement)
    {
        object_marker markers[32];
        real_point3d closest_point;
        real_point3d best_point;
        float best_score = k_vault_initial_score;
        short best_marker = -1;
        short marker_count = ai_hint_get_vault_markers(object_index, markers, 32,
            (short)movement->movement_hint_flags);
        short previous_marker_index = 0;
        if (marker_count > 0)
        {
            long marker_index = 0;
            float zero = k_vault_score_zero;
            float one = k_vault_score_one;
            float threshold = k_vault_marker_vertical_threshold;
            float two = k_vault_score_scale;
            float three = k_vault_score_numerator;
            do
            {
                real_vector3d *const &forward = &markers[marker_index].matrix.forward;
                if (ai_hint_definitions_vault_marker_valid(forward, zero, threshold))
                {
                    ai_hint_find_closest_point(&markers[marker_index], &actor->position.body_position, radius, &closest_point);
                    real_vector3d direction;
                    vector_from_points3d(&closest_point, &actor->position.body_position, &direction);
                    float length = normalize3d(&direction);
                    real_vector3d *const &left = &markers[marker_index].matrix.left;
                    const float &direction_i = +direction.i;
                    float score = ai_hint_definitions_vault_score(&direction, left,
                        length, three, two, one, direction_i);
                    if (!(score >= best_score))
                    {
                        best_score = score;
                        best_marker = previous_marker_index;
                        best_point = closest_point;
                    }
                }
                previous_marker_index = (short)(marker_index + 1);
                marker_index = previous_marker_index;
            } while (marker_index < marker_count);
        }
        if (best_marker != -1)
        {
            memcpy(marker_ref, &markers[best_marker], sizeof(object_marker));
            if (point_ref)
            {
                *point_ref = best_point;
            }
            result = true;
        }
    }
    return result;
}


// @address 0x543e48 ?ai_hint_find_root_entry_matrix@@YA_NJJJPBTreal_point3d@@PBTreal_vector3d@@PAUreal_matrix4x3@@@Z
bool ai_hint_find_root_entry_matrix(
    long unit_index, long mode_name, long state_name, const real_point3d *anchor_point, const real_vector3d *anchor_alignment, real_matrix4x3 *world_root_matrix)
{
    bool result = false;
    real_matrix4x3 root_matrix;
    real_matrix4x3 entry_matrix;
    if (unit_animation_build_root_matrix_by_seat_and_state(unit_index, mode_name, state_name, false, 3, &root_matrix))
    {
        matrix4x3_rotation_from_vectors(&entry_matrix, anchor_alignment, global_up3d);
        entry_matrix.position = *anchor_point;
        matrix4x3_multiply(&entry_matrix, &root_matrix, world_root_matrix);
        result = true;
    }
    return result;
}

// @address 0x543ed8 ?ai_hint_find_pill_entry_point@@YA_NJJJJJPBTreal_point3d@@PBTreal_vector3d@@PAT1@PAVc_ai_point3d@@PAT2@PAVc_sector_ref@@@Z
bool ai_hint_find_pill_entry_point(long actor_index, long mode_name, long state_name, long exiting_mode_name, long exiting_state_name,
    const real_point3d *anchor_point,
    const real_vector3d *anchor_alignment, real_point3d *point_ref, c_ai_point3d *ai_point_ref, real_vector3d *alignment_ref, c_sector_ref *sector_ref)
{
    bool result = false;
    real_matrix4x3 root_matrix;
    real_matrix4x3 inverse_matrix;
    real_matrix4x3 pill_matrix;
    actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
    if (ai_hint_find_root_entry_matrix(actor->unit_index, mode_name, state_name, anchor_point, anchor_alignment, &root_matrix)
        && unit_animation_build_root_matrix_by_seat_and_state(actor->unit_index, _string_id_global__flight, _string_id_global__idle, false, 3, &pill_matrix))
    {
        matrix4x3_inverse(&pill_matrix, &inverse_matrix);
        matrix4x3_multiply(&root_matrix, &inverse_matrix, &pill_matrix);
        if (point_ref)
            *point_ref = pill_matrix.position;
        if (alignment_ref)
            *alignment_ref = pill_matrix.forward;
        result = true;
    }
    return result;
}


static __forceinline c_sector_ref ai_hint_definitions_sector_from_point(const real_point3d *point, c_ai_point3d *ai_point)
{
    collision_result collision;
    return sector_from_point(point, global_up3d, ai_point, &collision, 0.5f);
}

// @address 0x543fc8 ?ai_hint_find_root_entry_point@@YA_NJJJPBTreal_point3d@@PBTreal_vector3d@@PAT1@PAVc_ai_point3d@@PAT2@PAVc_sector_ref@@@Z
bool ai_hint_find_root_entry_point(long actor_index, long mode_name, long state_name, const real_point3d *anchor_point,
    const real_vector3d *anchor_alignment,
    real_point3d *point_ref, c_ai_point3d *ai_point_ref, real_vector3d *alignment_ref, c_sector_ref *sector)
{
    bool success = false;
    if (actor_index != -1)
    {
        actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
        real_matrix4x3 root_matrix;
        if (ai_hint_find_root_entry_matrix(actor->unit_index, mode_name, _string_id_global__enter, anchor_point, anchor_alignment, &root_matrix))
        {
            if (point_ref)
                *point_ref = root_matrix.position;
            if (ai_point_ref || sector)
            {
                c_sector_ref sector_ref = ai_hint_definitions_sector_from_point(&root_matrix.position, ai_point_ref);
                if (sector)
                    *sector = sector_ref;
            }
            success = true;
        }
    }
    else
    {
        if (point_ref)
            *point_ref = *anchor_point;
        if (sector || ai_point_ref)
        {
            c_sector_ref sector_ref = ai_hint_definitions_sector_from_point(anchor_point, ai_point_ref);
            if (sector)
                *sector = sector_ref;
        }
        success = true;
    }
    return success;
}

static __forceinline float ai_hint_definitions_rail_dot(const real_vector3d *direction, const real_point3d *point)
{
    return direction->i * point->x + (direction->k * point->z + direction->j * point->y);
}

// @address 0x542fc0 ?ai_hint_get_jump_maneuver_point@@YA_NPAUpathfinding_data@@PAUpathfinding_hint_data@@PBVc_ai_point3d@@Vc_sector_ref@@MPAV3@PAV4@45@Z
bool ai_hint_get_jump_maneuver_point(pathfinding_data *pf_data, pathfinding_hint_data *hint,
    const c_ai_point3d *origin, c_sector_ref sector_ref, float pathfinding_radius,
    c_ai_point3d *entry_point_reference, c_sector_ref *entry_sector_reference,
    c_ai_point3d *exit_point_reference, c_sector_ref *exit_sector_reference)
{
    bool result = false;
    if (origin)
    {
        hint_jump_data *jump = &hint->jump;
        if (hint->jump.vertex1 != -1 && (long)hint->jump.vertex3 != -1)
        {
            real_point3d destination_start;
            real_point3d destination_end;
            c_sector_ref destination_sector;
            short destination_reference_frame;
            if (ai_hint_get_jump_destination_rail(sector_ref.m_bsp_index, jump, origin->point(),
                &destination_start, &destination_end, &destination_sector, &destination_reference_frame))
            {
                const real_point3d *start = TAG_BLOCK_GET_ELEMENT(&((pathfinding_data *)pf_data)->sector_vertices, hint->jump.vertex1, real_point3d);
                if (!(hint->jump.flags & 2))
                {
                    const real_point3d *end = TAG_BLOCK_GET_ELEMENT(&((pathfinding_data *)pf_data)->sector_vertices, jump->vertex0, real_point3d);
                    real_vector3d direction;
                    vector_from_points3d(start, end, &direction);
                    float length = normalize3d(&direction);
                    if (length > 0.0f)
                    {
                        real_vector3d destination_direction;
                        vector_from_points3d(&destination_start, &destination_end, &destination_direction);
                        float destination_length = normalize3d(&destination_direction);
                        if (destination_length > 0.0f)
                        {
                            float inverse_length = 1.0f / length;
                            float t = (ai_hint_definitions_rail_dot(&direction, origin->point())
                                - ai_hint_definitions_rail_dot(&direction, start)) * inverse_length;
                            if (length > 2.0f * pathfinding_radius)
                                t = PIN(t, inverse_length * pathfinding_radius, 1.0f - inverse_length * pathfinding_radius);
                            else
                                t = 0.5f;
                            real_point3d maneuver_point;
                            point_from_line3d(start, &direction, t * length, &maneuver_point);
                            entry_point_reference->set(&maneuver_point, origin->reference_frame(), sector_ref.m_bsp_index);
                            point_from_line3d(&destination_start, &destination_direction, t * destination_length,
                                &maneuver_point);
                            exit_point_reference->set(&maneuver_point, destination_reference_frame, destination_sector.m_bsp_index);
                            if (entry_sector_reference)
                                *entry_sector_reference = sector_ref;
                            if (exit_sector_reference)
                                *exit_sector_reference = destination_sector;
                            result = true;
                        }
                    }
                }
                if (!result)
                {
                    entry_point_reference->set(start, origin->reference_frame(), sector_ref.m_bsp_index);
                    exit_point_reference->set(&destination_start, destination_reference_frame, destination_sector.m_bsp_index);
                    if (entry_sector_reference)
                        *entry_sector_reference = sector_ref;
                    if (exit_sector_reference)
                        *exit_sector_reference = destination_sector;
                    result = true;
                }
            }
        }
    }
    return result;
}

struct pathfinding_hint_data;
// @rdata 0x8202b664
static const float k_ai_hint_maneuver_entry_distance = 0.15f;
// @rdata 0x82022e14
static const float k_ai_hint_maneuver_entry_height = 0.4f;
// @address 0x5432e8 ?ai_hint_get_maneuver_point@@YA_NJMJPBVc_ai_point3d@@Vc_sector_ref@@PAV1@PAV2@23@Z
bool ai_hint_get_maneuver_point(long actor_index, float pathfinding_radius, long hint_index,
    const c_ai_point3d *origin, c_sector_ref sector_ref,
    c_ai_point3d *entry_point_reference, c_sector_ref *entry_sector_reference,
    c_ai_point3d *exit_point_reference, c_sector_ref *exit_sector_reference)
{
    pathfinding_data *data = pathfinding_data_get(sector_ref.m_bsp_index);
    const pathfinding_hint *hint = (const pathfinding_hint *)volume_get(data, hint_index);
    bool result = false;
    switch (hint->type)
    {
    case _hint_type_jump:
    case _hint_type_wall_jump:
        if (ai_hint_get_jump_maneuver_point(data, (pathfinding_hint_data *)hint, origin, sector_ref, pathfinding_radius,
            entry_point_reference, entry_sector_reference, exit_point_reference, exit_sector_reference))
        {
            result = true;
            if (TEST_BIT(hint->fields.flags, _jump_control_vault_bit))
            {
                real_point3d start;
                real_point3d end;
                ai_point_get_position(entry_point_reference, &start);
                ai_point_get_position(exit_point_reference, &end);
                real_vector3d direction;
                vector_from_points3d(&start, &end, &direction);
                direction.k = 0.0f;
                if (normalize3d(&direction) > 0.0f)
                {
                    real_point3d maneuver_point;
                    point_from_line3d(&start, &direction, k_ai_hint_maneuver_entry_distance, &maneuver_point);
                    point_from_line3d(&maneuver_point, global_up3d, k_ai_hint_maneuver_entry_height, &maneuver_point);
                    c_ai_point3d maneuver_ai_point;
                    c_sector_ref maneuver_sector;
                    if (ai_hint_find_root_entry_point(actor_index, _string_id_global__vault, _string_id_global__enter, &maneuver_point, &direction, 0,
                        &maneuver_ai_point, 0, &maneuver_sector))
                    {
                        *entry_point_reference = maneuver_ai_point;
                        *entry_sector_reference = maneuver_sector;
                    }
                }
            }
        }
        break;
    case _hint_type_hoist:
        {
            bool success = false;
            const real_point3d *anchor = TAG_BLOCK_GET_ELEMENT(&data->sector_vertices, (unsigned short)hint->jump.jump[1], real_point3d);
            real_vector3d direction;
            memcpy(&direction, TAG_BLOCK_GET_ELEMENT(&data->sector_vertices, hint->fields.index2, real_point3d), sizeof(direction));
            scale_vector3d(&direction, -1.0f, &direction);
            if (actor_index != -1)
            {
                actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
                if (actor->unit_index != -1)
                {
                    long hoist = ai_hint_get_best_hoist_height(actor->unit_index,
                        anchor->z - TAG_BLOCK_GET_ELEMENT(&data->sector_vertices, hint->fields.index0, real_point3d)->z);
                    long root_type = -1;
                    switch (hoist)
                    {
                    case _action_hoist_crouch:
                        root_type = _string_id_global__hoist_crouch;
                        break;
                    case _action_hoist_stand:
                        root_type = _string_id_global__hoist_stand;
                        break;
                    }
                    if (root_type != -1)
                        success = ai_hint_find_root_entry_point(actor_index, root_type, _string_id_global__enter, anchor, &direction, 0,
                            entry_point_reference, 0, entry_sector_reference);
                    if (!success)
                        success = ai_hint_find_root_entry_point(actor_index, _string_id_global__hoist, _string_id_global__enter, anchor, &direction, 0,
                            entry_point_reference, 0, entry_sector_reference);
                    if (success)
                    {
                        exit_point_reference->set(anchor, origin->reference_frame(), sector_ref.m_bsp_index);
                        exit_sector_reference->set(sector_ref.m_bsp_index, (unsigned short)hint->jump.jump[0]);
                    }
                }
            }
            if (!success)
            {
                *entry_point_reference = *origin;
                *entry_sector_reference = sector_ref;
                exit_point_reference->set(anchor, origin->reference_frame(), sector_ref.m_bsp_index);
                exit_sector_reference->set(sector_ref.m_bsp_index, (unsigned short)hint->jump.jump[0]);
            }
            result = true;
        }
        break;
    }
    return result;
}
