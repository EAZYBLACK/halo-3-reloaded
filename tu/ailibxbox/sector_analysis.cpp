// ailibxbox/sector_analysis.obj: from the records 0x56a6b8 0x56a748 0x56aa10 0x56ad78
// @flags /TP /O2 /Oc
#include "tag_files/string_ids.h"
#include "math/real_math_types.h"
#include "ai/firing_position_ref.h"
#include "math/real_math.h"
#include "math/matrix_math_types.h"
// @address 0x5844b0 ?firing_position_get_normal@@YA_NPAUfiring_position_definition@@PATreal_vector3d@@@Z
#include <ppcintrinsics.h>
#include <math.h>
#include <stdlib.h>

#define COPY_PROVENANCE "Typed default-vector copy from the retail listing"
#include "ai/ai_hint_definitions.h"
#include "ai/ai_reference_frame.h"
#include "ai/sector_analysis.h"
#include "math/matrix_math.h"
#include "ai/sector.h"
#include "memory/tls_globals.h"
#include "ai/pathfinding_collision.h"
#include "ai/firing_position_accessors.h"


#include "ai/firing_position_definition.h"
#include "ai/firing_position_ref.h"
#include "ai/sector_ref.h"
#include "ai/actor_datum.h"
#include "ai/pathfinding_geometry.h"
#include "ai/pathfinding_data.h"
#include "memory/data.h"
#include "units/motor_request.h"

bool firing_position_get_normal(firing_position_definition *firing_position, real_vector3d *normal)
{
    bool result;
    real_vector3d untransformed_normal;
    if (!((firing_position->flags & FLAG(_firing_position_dynamic_cover_bit)) == 0)) {
        result = 1;
        *normal = *global_up3d;
    } else {
        vector3d_from_euler_angles2d(&untransformed_normal, &firing_position->normal);
        result = ai_reference_frame_transform_vector(firing_position->position.reference_frame(), &untransformed_normal, normal);
    }
    return result;
}



static __forceinline float sector_analysis_alignment_dot(const real_vector3d *a, const real_vector3d *b)
{
    return (a->k * b->k + a->i * b->i) + a->j * b->j;
}
static __forceinline float sector_analysis_side_dot(const real_vector3d *a, const real_vector3d *b)
{
    return (a->k * b->k + a->j * b->j) + a->i * b->i;
}
static __forceinline float sector_analysis_accumulate_product(const float &sum, float value, float scale)
{
    return value * scale + sum;
}
// @address 0x584808 ?runtime_cornering_get_info@@YA_NPAUpathfinding_data@@JPBVc_ai_point3d@@PATreal_vector3d@@PATreal_point3d@@2PAD@Z
bool runtime_cornering_get_info(pathfinding_data *data, long link_index, const c_ai_point3d *ai_point, real_vector3d *direction,
    real_point3d *point, real_vector3d *out_normal, char *out_corner)
{
    bool result = false;
    if (link_index < data->sector_links.count)
    {
        sector_link *link = &((sector_link *)data->sector_links.address)[link_index];
        real_point3d *end_vertex = &data->sector_vertices[link->end_vertex];
        real_point3d *start_vertex = &data->sector_vertices[link->start_vertex];
        real_vector3d facing;
        real_vector3d normal;
        bool valid = false;
        float delta_x = end_vertex->x - start_vertex->x;
        float delta_y = end_vertex->y - start_vertex->y;
        normal.i = delta_y;
        normal.j = -delta_x;
        normal.k = 0.0f;
        if (normalize3d(&normal) > 0.0f)
            valid = true;
        if (valid)
        {
            bool facing_valid = true;
            if (direction)
            {
                ai_reference_frame_inverse_transform_vector(ai_point->reference_frame(), direction, &facing);
                float facing_dot = sector_analysis_alignment_dot(&facing, &normal);
                if (facing_dot < 0.0f)
                    facing_valid = false;
            }
            if (facing_valid)
            {
                if (out_normal)
                    *out_normal = normal;
                link = &((sector_link *)data->sector_links.address)[link_index];
                start_vertex = &data->sector_vertices[link->start_vertex];
                end_vertex = &data->sector_vertices[link->end_vertex];
                float start_x = start_vertex->x;
                float start_y = start_vertex->y;
                float start_z = start_vertex->z;
                float distance = 0.0f;
                real_vector3d edge;
                edge.i = end_vertex->x - start_x;
                edge.j = end_vertex->y - start_y;
                edge.k = end_vertex->z - start_z;
                float length = normalize3d(&edge);
                if (length > 0.0f)
                {
                    real_vector3d relative;
                    relative.i = ai_point->m_point.x - start_x;
                    relative.j = ai_point->m_point.y - start_y;
                    relative.k = ai_point->m_point.z - start_z;
                    distance = dot_product3d(&relative, &edge);
                    float pinned_distance;
                    if (distance > 0.0f)
                        pinned_distance = distance;
                    else
                        pinned_distance = 0.0f;
                    if (pinned_distance < length)
                    {
                        if (distance <= 0.0f)
                            distance = 0.0f;
                    }
                    else
                    {
                        distance = length;
                    }
                    if (out_corner)
                        *out_corner = 0;
                    real_vector3d side_vector;
                    side_vector.i = normal.j;
                    side_vector.j = -normal.i;
                    side_vector.k = normal.k;
                    bool check_start;
                    bool check_end;
                    if (direction)
                    {
                        float side = sector_analysis_accumulate_product(facing.k * side_vector.k, facing.j, side_vector.j)
                            + facing.i * side_vector.i;
                        if (side > 0.0f)
                        {
                            check_end = false;
                            check_start = true;
                        }
                        else
                        {
                            check_start = false;
                            check_end = true;
                        }
                    }
                    else
                    {
                        check_end = true;
                        check_start = true;
                    }
                    if (check_start)
                    {
                        if (distance < 0.4f && (link->flags & FLAG(_sector_link_leanable_start_corner)) != 0)
                        {
                            result = true;
                            distance = 0.0f;
                        }
                        if (result && out_corner)
                            *out_corner = 1;
                    }
                    if (check_end)
                    {
                        if (length - distance < 0.4f && (link->flags & FLAG(_sector_link_leanable_end_corner)) != 0)
                        {
                            result = true;
                            distance = length;
                        }
                        if (result && out_corner)
                            *out_corner = 2;
                    }
                    real_point3d closest;
                    closest.x = edge.i * distance + start_x;
                    closest.y = edge.j * distance + start_y;
                    closest.z = edge.k * distance + start_z;
                    if (point)
                        *point = closest;
                }
            }
        }
    }
    return result;
}
static __forceinline bool sector_analysis_root_entry_point(
    long actor_index, long entry, const real_point3d *point, const real_vector3d *direction, real_point3d *out)
{
    bool result = false;
    if (actor_index != -1)
    {
        actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
        real_matrix4x3 root;
        if (ai_hint_find_root_entry_matrix(actor->unit_index, entry, _string_id_global__enter, point, direction, &root))
        {
            if (out)
                *out = root.position;
            result = true;
        }
    }
    else
    {
        if (out)
            *out = *point;
        result = true;
    }
    return result;
}
// @rdata 0x82027624
static const float sector_analysis_ray_length = 0.35f;
static __forceinline bool sector_analysis_get_forward(firing_position_definition *position, real_vector3d *forward)
{
    bool result = false;
    real_vector3d normal;
    if (firing_position_get_normal(position, &normal))
    {
        real_matrix4x3 rotation;
        real_matrix4x3 facing;
        matrix4x3_rotation_between_vectors(&rotation, global_up3d, &normal);
        float cosine = (float)cos(position->yaw);
        float sine = (float)sin(position->yaw);
        matrix4x3_rotation_from_axis_and_angle(&facing, global_up3d, sine, cosine);
        matrix4x3_multiply(&rotation, &facing, &rotation);
        *forward = rotation.forward;
        result = true;
    }
    return result;
}
// @address 0x584540 ?runtime_manual_cornering_get_info@@YA_NJUfiring_position_ref@@PAVc_ai_point3d@@PATreal_vector3d@@PAD@Z
bool runtime_manual_cornering_get_info(long actor_index, firing_position_ref firing_position_index, c_ai_point3d *marker_point_out, real_vector3d *alignment_out, char *corner_out)
{
    bool result = false;
    firing_position_definition *position = firing_position_ref_get_definition(firing_position_index);
    real_vector3d forward;
    if (actor_index != -1 && position->posture_flags != 0 && sector_analysis_get_forward(position, &forward))
    {
        actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
        short type = -1;
        forward.k = 0.0f;
        if (actor->unit_index != -1 && normalize3d(&forward) > 0.0f)
        {
            ai_reference_frame_inverse_transform_vector(position->position.reference_frame(), &forward, &forward);
            path_collision_result collision;
            pathfinding_test_vector(position->position.point(), position->sector_ref, g_sector_none, &forward, sector_analysis_ray_length, 0, &collision);
            real_point3d corner;
            if (position->posture_flags & 4)
            {
                corner = collision.point;
                type = _action_bunker;
                result = true;
            }
            else
            {
                float offset = 0.0f;
                if (position->posture_flags & 1)
                {
                    type = _action_corner_left;
                    offset = -0.2f;
                }
                else if (position->posture_flags & 2)
                {
                    type = _action_corner_right;
                    offset = 0.2f;
                }
                real_vector3d up;
                if (ai_reference_frame_inverse_transform_vector(position->position.reference_frame(), global_up3d, &up))
                {
                    real_vector3d lateral;
                    cross_product3d(&up, &forward, &lateral);
                    point_from_line3d(&collision.point, &lateral, offset, &corner);
                    result = true;
                }
            }
            if (result)
            {
                if (marker_point_out)
                    marker_point_out->set(&corner, position->position.reference_frame(), position->position.bsp_index());
                if (alignment_out)
                    *alignment_out = forward;
                if (corner_out)
                    *corner_out = (char)type;
            }
        }
    }
    return result;
}
// @address 0x584b70 ?runtime_cornering_get_entry@@YA_NJPBVc_ai_point3d@@Vc_sector_ref@@0PBTreal_vector3d@@F_NPAV1@PAV2@@Z
bool runtime_cornering_get_entry(long actor_index, const c_ai_point3d *search_point, c_sector_ref search_sector_ref, const c_ai_point3d *marker_point,
    const real_vector3d *alignment, short corner_type, bool open, c_ai_point3d *destination_point_out, c_sector_ref *destination_sector_ref_out)
{
    long entry = -1;
    bool result = false;
    if (destination_sector_ref_out)
        *destination_sector_ref_out = g_sector_none;
    switch (corner_type)
    {
    case _action_corner_left: entry = 260 + (open ? 12 : 0); break;
    case _action_corner_right: entry = 261 + (open ? 12 : 0); break;
    case _action_bunker: entry = 726 + (open ? 1 : 0); break;
    }
    if (entry != -1)
    {
        real_point3d point;
        if (sector_analysis_root_entry_point(actor_index, entry, marker_point->point(), alignment, &point))
        {
            point.z = marker_point->point()->z;
            c_sector_ref found;
            if (sector_from_point_and_sector(search_point->point(), search_sector_ref, &point, &found))
            {
                if (destination_point_out)
                    destination_point_out->set(&point, search_point->reference_frame());
                if (destination_sector_ref_out)
                    *destination_sector_ref_out = found;
                result = true;
            }
        }
    }
    return result;
}
