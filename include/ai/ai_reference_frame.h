#ifndef AI_AI_REFERENCE_FRAME_H
#define AI_AI_REFERENCE_FRAME_H

#include <math.h>

// bits of ai_reference_frame::runtime_flags
enum
{
    _ai_reference_frame_runtime_isolated_bit = 0
};

// Reference-frame storage: 150 eight-byte entries, allocated by actors.cpp.
struct ai_reference_frame
{
    long object_index;
    short runtime_flags;
    short reserved;
};

extern "C" {
extern __declspec(thread) ai_reference_frame *g_ai_reference_frame_data;
}

// Functions defined in tu/ailibxbox/ai_reference_frame.cpp that other units call.

class c_ai_point3d;
union real_point3d;
union real_vector3d;

bool object_refresh_reference_frames(long runtime_object_index);
void ai_refresh_reference_frames(void);
short ai_reference_frame_get_by_node_index(long runtime_object_index, short node_index);
bool ai_reference_frame_transform_point(short ai_reference_frame_index, const real_point3d *point_in, real_point3d *point_out);
float ai_distance_squared3d(const c_ai_point3d *point, const real_point3d *other);
void ai_vector_from_points3d(const real_point3d *p0, const c_ai_point3d *p1, real_vector3d *result);
void ai_vector_from_points3d(const c_ai_point3d *p0, const c_ai_point3d *p1, real_vector3d *result);
real_point3d *ai_point_get_position(const c_ai_point3d *position, real_point3d *result);
float ai_distance_squared3d(const c_ai_point3d *p0, const c_ai_point3d *p1);

static __forceinline float ai_distance3d(const c_ai_point3d *point, const real_point3d *other)
{
    return sqrtf(ai_distance_squared3d(point, other));
}

static __forceinline float ai_distance3d(const c_ai_point3d *p0, const c_ai_point3d *p1)
{
    return sqrtf(ai_distance_squared3d(p0, p1));
}
bool ai_reference_frame_transform_vector(short ai_reference_frame_index, const real_vector3d *vector_in, real_vector3d *vector_out);
bool ai_reference_frame_inverse_transform_vector(short ai_reference_frame_index, const real_vector3d *vector_in, real_vector3d *vector_out);
bool ai_reference_frame_inverse_transform_point(short ai_reference_frame_index, const real_point3d *point_in, real_point3d *point_out);
extern "C" bool object_is_mobile(long object_index);
bool ai_reference_frames_isolated(short a, short b);
extern "C" bool ai_point3d_new(const real_point3d *world_position, long object_index, long bsp_reference, c_ai_point3d *out);

#endif // AI_AI_REFERENCE_FRAME_H
