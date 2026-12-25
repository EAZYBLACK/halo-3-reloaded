#ifndef VISIBILITY_VISIBILITY_RENDER_OBJECTS_LOD_H
#define VISIBILITY_VISIBILITY_RENDER_OBJECTS_LOD_H

struct s_render_object_info;

// match: This caller-facing declaration uses long previous_lod to preserve the
// caller's value without narrowing.
extern "C" bool render_object_get_object_render_info(long object_index, float lod_distance, long player_window_index,
    s_render_object_info *info, long last_lod, signed char *desired_object_lod);

#endif // VISIBILITY_VISIBILITY_RENDER_OBJECTS_LOD_H
