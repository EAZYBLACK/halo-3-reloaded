#ifndef AI_PATH_RESULT_H
#define AI_PATH_RESULT_H
#include <stddef.h>
#include "ai/path_types.h"
#include "math/real_math.h"

#include "ai/path_destination.h"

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
    path_step steps[4];
    union { path_error_info error_info; struct { short error_stage; short error_num_thresholds; long error_failed_threshold[6]; }; };
};
typedef char path_result_size[(sizeof(path_result) == 0xcc) ? 1 : -1];
typedef char path_result_steps_offset[(offsetof(path_result, steps) == 0x40) ? 1 : -1];
#endif
