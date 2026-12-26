// ailibxbox/ai_reference_frame.obj: from the records 0xb24b8 0xb7fd8 0xb8188 0xc1300 0xc4e80 0xc51d0 0xcd828 0xcd8d0 0xcebd8 0x50c9e0 0x50ca68 0x50cb50 0x50cc18 0x50ccc8 0x50ce58
// @flags /TP /O2
#include "objects/object_reference_types.h"
#include "math/real_math.h"
#include "math/matrix_math_types.h"
#include "tag_files/tag_types.h"
#include "objects/object_types.h"
#include "objects/object_datum.h"
#include "objects/object_header.h"
#include "tag_files/tag_groups.h"
#include "ai/ai_point3d.h"
// @address 0x526990 ?ai_refresh_reference_frames@@YAXXZ
// @address 0x526a58 ?ai_reference_frame_get_by_node_index@@YAFJF@Z
// @address 0x526b08 ?ai_reference_frame_transform_point@@YA_NFPBTreal_point3d@@PAT1@@Z
// @address 0xc22a0 ai_point3d_new
#include "ai/ai_reference_frame.h"
#include "ai/sector_environment_objects.h"
#include "math/matrix_math.h"
#include "math/projection_math.h"
#include "physics/collision_models.h"
#include "scenario/scenario.h"
#include "scenario/scenario_tag.h"

#include "physics/collision_model_types.h"
#include "scenario/scenario_object_reference_frame.h"






#include "devices/device_definitions.h"


// @address 0x526820 object_is_mobile
extern "C" bool object_is_mobile(long object_index)
{
    bool result = false;
    object_header_datum *header = object_header_get(object_index);
    int object_type = header->type;
    if (object_type != _object_type_machine) {
        if (object_type == _object_type_crate || object_type == _object_type_giant)
            result = true;
    } else {
        const machine_definition *machine_tag = TAG_GET('mach', const machine_definition, header->datum->definition_index);
        if ((machine_tag->flags & FLAG(_machine_is_pathfinding_stationary_bit)) == 0)
            result = machine_tag->type != _machine_door;
    }
    return result;
}

bool object_refresh_reference_frames(long runtime_object_index)
{
    bool result = false;
    if (object_is_mobile(runtime_object_index)) {
        scenario *globals = global_scenario;
        object_datum *object = object_get(runtime_object_index);
        bool set_flag = object->object_identifier.m_type == _object_type_giant;
        for (short index = 0; index < globals->ai_reference_frames.count; index++) {
            s_ai_reference_frame_definition *attachment = &((s_ai_reference_frame_definition *)globals->ai_reference_frames.address)[index];
            if (attachment->object_identifier.is_equal(&object->object_identifier)) {
                ai_reference_frame *state = &g_ai_reference_frame_data[index];
                state->object_index = runtime_object_index;
                if (set_flag)
                    state->runtime_flags |= FLAG(_ai_reference_frame_runtime_isolated_bit);
                else
                    state->runtime_flags &= -2;
                result = true;
            }
        }
    }
    return result;
}

void ai_refresh_reference_frames(void)
{
    c_pathfinding_object objects[4000];
    long count = find_pathfinding_objects(global_scenario, 0, objects, 4000, true);

    short index = 0;
    ai_reference_frame *frames = g_ai_reference_frame_data;
    do {
        frames[index].object_index = -1;
        frames[index].runtime_flags = 0;
        frames[index].reserved = 0;
        index = (short)(index + 1);
    } while (index < 150);

    if (count > 0) {
        index = 0;
        do {
            c_pathfinding_object *const &entry = &objects[index];
            int handle = entry->object_index;
            if (handle != -1)
                object_refresh_reference_frames(handle);
            index = (short)(index + 1);
        } while (index < count);
    }
}

static __forceinline short ai_reference_frame_find_by_node_index(const c_object_identifier *identifier, short node_index)
{
    const scenario *globals = global_scenario;
    short result = -1;
    for (short index = 0; index < globals->ai_reference_frames.count; index++) {
        const s_ai_reference_frame_definition *attachment = &((s_ai_reference_frame_definition *)globals->ai_reference_frames.address)[index];
        if (attachment->object_identifier.is_equal(identifier) && attachment->node_index == node_index) {
            result = index;
            break;
        }
    }
    return result;
}

short ai_reference_frame_get_by_node_index(long runtime_object_index, short node_index)
{
    object_datum *object = object_get(runtime_object_index);
    return ai_reference_frame_find_by_node_index(&object->object_identifier, node_index);
}

bool ai_reference_frame_transform_point(short ai_reference_frame_index, const real_point3d *point_in, real_point3d *point_out)
{
    bool transformed = false;
    scenario *globals = global_scenario;

    if (ai_reference_frame_index >= 0 && ai_reference_frame_index < globals->ai_reference_frames.count) {
        ai_reference_frame *reference_frame = &g_ai_reference_frame_data[ai_reference_frame_index];
        s_ai_reference_frame_definition *attachment = &((s_ai_reference_frame_definition *)globals->ai_reference_frames.address)[ai_reference_frame_index];
        if (reference_frame->object_index != -1) {
            int node_index = attachment->node_index;
            object_datum *object = object_get(reference_frame->object_index);
            if (node_index >= 0 && node_index < (int)(object->node_matrices.size / sizeof(real_matrix4x3))) {
                short axis = attachment->projection_axis;
                bool flip = (attachment->flags & 1) != 0;
                real_point3d permuted;
                for (int i = 0; i < 3; i++)
                    permuted.n[i] = point_in->n[global_projection3d_inverse_mappings[axis][flip][i]];
                const real_matrix4x3 *nodes = (const real_matrix4x3 *)((char *)object + object->node_matrices.offset);
                matrix4x3_transform_point(&nodes[node_index], &permuted, point_out);
                return true;
            }
        }
        *point_out = *point_in;
    } else {
        *point_out = *point_in;
        transformed = true;
    }
    return transformed;
}


static __forceinline real_vector3d *ai_reference_frame_vector_from_points(const real_point3d *a, const real_point3d *b, real_vector3d *result)
{
    result->i = b->x - a->x;
    result->j = b->y - a->y;
    result->k = b->z - a->z;
    return result;
}

static __forceinline float ai_reference_frame_magnitude_squared(const real_vector3d *v)
{
    return v->i * v->i + v->j * v->j + v->k * v->k;
}

static __forceinline float ai_reference_frame_distance_squared(const real_point3d *a, const real_point3d *b)
{
    real_vector3d vector;
    ai_reference_frame_vector_from_points(a, b, &vector);
    return ai_reference_frame_magnitude_squared(&vector);
}

// @address 0xc7dc0 ?ai_distance_squared3d@@YAMPBVc_ai_point3d@@PBTreal_point3d@@@Z
float ai_distance_squared3d(const c_ai_point3d *point, const real_point3d *other)
{
    if (point->reference_frame() == -1)
        return ai_reference_frame_distance_squared(&point->m_point, other);
    real_point3d position;
    ai_point_get_position(point, &position);
    return ai_reference_frame_distance_squared(&position, other);
}

void ai_vector_from_points3d(const real_point3d *p0, const c_ai_point3d *p1, real_vector3d *result)
{
    if (p1->m_reference_frame == -1) {
        ai_reference_frame_vector_from_points(p0, &p1->m_point, result);
        return;
    }
    real_point3d position;
    ai_point_get_position(p1, &position);
    ai_reference_frame_vector_from_points(p0, &position, result);
}

void ai_vector_from_points3d(const c_ai_point3d *p0, const c_ai_point3d *p1, real_vector3d *result)
{
    if (p0->m_reference_frame == p1->m_reference_frame) {
        ai_reference_frame_vector_from_points(&p0->m_point, &p1->m_point, result);
        if (p0->m_reference_frame != -1)
            ai_reference_frame_transform_vector(p0->m_reference_frame, result, result);
        return;
    }
    real_point3d a_position, b_position;
    ai_point_get_position(p0, &a_position);
    ai_point_get_position(p1, &b_position);
    ai_reference_frame_vector_from_points(&a_position, &b_position, result);
}

// @address 0xd4ff0 ?ai_point_get_position@@YAPATreal_point3d@@PBVc_ai_point3d@@PAT1@@Z
real_point3d *ai_point_get_position(const c_ai_point3d *position, real_point3d *result)
{
    if (position->reference_frame() != -1) {
        if (!ai_reference_frame_transform_point(position->m_reference_frame, &position->m_point, result))
            *result = position->m_point;
    } else {
        *result = position->m_point;
    }
    return result;
}

// @address 0xdd648 ?ai_distance_squared3d@@YAMPBVc_ai_point3d@@0@Z
float ai_distance_squared3d(const c_ai_point3d *p0, const c_ai_point3d *p1)
{
    if (p0->m_reference_frame == p1->m_reference_frame)
        return ai_reference_frame_distance_squared(&p0->m_point, &p1->m_point);
    real_point3d pa;
    real_point3d pb;
    ai_point_get_position(p0, &pa);
    ai_point_get_position(p1, &pb);
    return ai_reference_frame_distance_squared(&pa, &pb);
}

// @address 0xdd6f0 ?ai_reference_frames_isolated@@YA_NFF@Z
bool ai_reference_frames_isolated(short a, short b)
{
    bool result = false;
    if (a != b) {
        ai_reference_frame *state_a = a != -1 ? &g_ai_reference_frame_data[a] : 0;
        ai_reference_frame *state_b = b != -1 ? &g_ai_reference_frame_data[b] : 0;
        if (state_a && (state_a->runtime_flags & FLAG(_ai_reference_frame_runtime_isolated_bit)))
            result = true;
        else if (state_b && (state_b->runtime_flags & FLAG(_ai_reference_frame_runtime_isolated_bit)))
            result = true;
    }
    return result;
}

// @address 0xde9f8 ?ai_reference_frame_transform_vector@@YA_NFPBTreal_vector3d@@PAT1@@Z
bool ai_reference_frame_transform_vector(short ai_reference_frame_index, const real_vector3d *vector_in, real_vector3d *vector_out)
{
    bool transformed = false;
    scenario *globals = global_scenario;

    if (ai_reference_frame_index >= 0 && ai_reference_frame_index < globals->ai_reference_frames.count) {
        ai_reference_frame *reference_frame = &g_ai_reference_frame_data[ai_reference_frame_index];
        s_ai_reference_frame_definition *attachment = &((s_ai_reference_frame_definition *)globals->ai_reference_frames.address)[ai_reference_frame_index];
        if (reference_frame->object_index != -1) {
            int node_index = attachment->node_index;
            object_datum *object = object_get(reference_frame->object_index);
            if (node_index >= 0 && node_index < (int)(object->node_matrices.size / sizeof(real_matrix4x3))) {
                short axis = attachment->projection_axis;
                bool flip = (attachment->flags & 1) != 0;
                real_vector3d permuted;
                for (int i = 0; i < 3; i++)
                    permuted.n[i] = vector_in->n[global_projection3d_inverse_mappings[axis][flip][i]];
                const real_matrix4x3 *nodes = (const real_matrix4x3 *)((char *)object + object->node_matrices.offset);
                matrix4x3_transform_vector(&nodes[node_index], &permuted, vector_out);
                return true;
            }
        }
        *vector_out = *vector_in;
    } else {
        *vector_out = *vector_in;
        transformed = true;
    }
    return transformed;
}


// @address 0x526c98 ?ai_reference_frame_inverse_transform_vector@@YA_NFPBTreal_vector3d@@PAT1@@Z
bool ai_reference_frame_inverse_transform_vector(short ai_reference_frame_index, const real_vector3d *vector_in, real_vector3d *vector_out)
{
    bool transformed = false;
    scenario *globals = global_scenario;

    if (ai_reference_frame_index >= 0 && ai_reference_frame_index < globals->ai_reference_frames.count) {
        ai_reference_frame *reference_frame = &g_ai_reference_frame_data[ai_reference_frame_index];
        s_ai_reference_frame_definition *attachment = &((s_ai_reference_frame_definition *)globals->ai_reference_frames.address)[ai_reference_frame_index];
        if (reference_frame->object_index != -1) {
            int node_index = attachment->node_index;
            object_datum *object = object_get(reference_frame->object_index);
            if (node_index >= 0 && node_index < (int)(object->node_matrices.size / sizeof(real_matrix4x3))) {
                const real_matrix4x3 *nodes = (const real_matrix4x3 *)((char *)object + object->node_matrices.offset);
                real_vector3d temp;
                matrix4x3_inverse_transform_vector(&nodes[node_index], vector_in, &temp);
                bool flip = (attachment->flags & 1) != 0;
                short axis = attachment->projection_axis;
                set_real_vector3d(vector_out, temp.n[global_projection3d_mappings[axis][flip][0]],
                    temp.n[global_projection3d_mappings[axis][flip][1]], temp.n[global_projection3d_mappings[axis][flip][2]]);
                return true;
            }
        }
        *vector_out = *vector_in;
    } else {
        *vector_out = *vector_in;
        transformed = true;
    }
    return transformed;
}

// 0xb24b8
extern "C" bool ai_point3d_new(const real_point3d *world_position, long object_index, long bsp_reference, c_ai_point3d *out)
{
    if (object_index == -1) {
        out->m_point = *world_position;
        out->m_reference_frame = -1;
    } else {
        short frame_index = -1;
        collision_model_instance instance;
        if (object_is_mobile(object_index) && bsp_reference != -1 &&
            ::collision_model_instance_new(&instance, object_index))
            frame_index = ai_reference_frame_get_by_node_index(object_index, bsp_reference & 255);
        if (frame_index == -1) {
            out->m_point = *world_position;
            out->m_reference_frame = -1;
        } else if (ai_reference_frame_inverse_transform_point(frame_index, world_position, &out->m_point)) {
            out->m_reference_frame = frame_index;
        } else {
            out->m_point = *world_position;
            out->m_reference_frame = -1;
        }
    }
    out->m_bsp_index = -1;
    return true;
}

// @address 0xd1128 ?ai_reference_frame_inverse_transform_point@@YA_NFPBTreal_point3d@@PAT1@@Z
bool ai_reference_frame_inverse_transform_point(short ai_reference_frame_index, const real_point3d *point_in, real_point3d *point_out)
{
    bool transformed = false;
    scenario *globals = global_scenario;

    if (ai_reference_frame_index >= 0 && ai_reference_frame_index < globals->ai_reference_frames.count) {
        ai_reference_frame *reference_frame = &g_ai_reference_frame_data[ai_reference_frame_index];
        s_ai_reference_frame_definition *attachment = &((s_ai_reference_frame_definition *)globals->ai_reference_frames.address)[ai_reference_frame_index];
        if (reference_frame->object_index != -1) {
            int node_index = attachment->node_index;
            object_datum *object = object_get(reference_frame->object_index);
            if (node_index >= 0 && node_index < (int)(object->node_matrices.size / sizeof(real_matrix4x3))) {
                const real_matrix4x3 *nodes = (const real_matrix4x3 *)((char *)object + object->node_matrices.offset);
                real_point3d temp;
                matrix4x3_inverse_transform_point(&nodes[node_index], point_in, &temp);
                project_point3d(&temp, attachment->projection_axis, (attachment->flags & 1) != 0, point_out);
                return true;
            }
        }
        *point_out = *point_in;
    } else {
        *point_out = *point_in;
        transformed = true;
    }
    return transformed;
}
