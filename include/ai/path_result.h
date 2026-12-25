#ifndef AI_PATH_RESULT_H
#define AI_PATH_RESULT_H
#include <stddef.h>
#include "ai/path_point_types.h"
#include "ai/path_types.h"
#include "math/real_math.h"

// March 82f49660: point +0, vector +16, sector +28, distance +32.
class c_path_destination
{
public:
    c_ai_point3d point;
    real_vector3d alignment;
    c_sector_ref m_sector_ref;
    float target_radius;
    void set(const c_ai_point3d *new_point, const c_sector_ref *new_sector, float distance)
    {
        point = *new_point;
        m_sector_ref = *new_sector;
        alignment = *global_zero_vector3d;
        this->target_radius = distance;
    }
};
struct path_result
{
    bool valid;
    bool steps_finish_path;
    bool obstacle_on_goal;
    char pad3;
    c_ai_point3d start_point;
    c_path_destination endpoint;
    long ignorable_object_index;
    short ignorable_object_flags;
    char step_count;
    char step_index;
    path_point steps[4];
    union { path_error_info error_info; struct { short error_stage; short error_num_thresholds; long error_failed_threshold[6]; }; };
};
typedef char path_destination_size[(sizeof(c_path_destination) == 0x24) ? 1 : -1];
typedef char path_result_size[(sizeof(path_result) == 0xcc) ? 1 : -1];
typedef char path_result_steps_offset[(offsetof(path_result, steps) == 0x40) ? 1 : -1];
#endif
