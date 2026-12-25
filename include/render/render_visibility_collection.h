#ifndef RENDER_RENDER_VISIBILITY_COLLECTION_H
#define RENDER_RENDER_VISIBILITY_COLLECTION_H

#include "objects/object_reference_types.h"

// Functions defined in tu/graphicslibxbox/render_visibility_collection.cpp that other units call.

long render_visibility_add_object_to_items(long object_index, long player_window_index, bool lit, bool shadow_casting);

struct s_render_object_info;

extern "C" char *render_object_get_render_state_last_level_of_detail(long object_index);
extern "C" int render_visibility_allocate_reset_memory(int a, int b, int size);
extern "C" bool visibility_render_objects_get_model_info(long object_index, float lod_distance, float screen_pixels,
	unsigned long player_window_index, s_render_object_info *info);

struct render_camera;
struct render_projection;

extern "C" void render_visibility_camera_collection_compute(const render_camera *camera, s_cluster_reference camera_cluster_reference,
	const render_projection *projection, long user_index, long player_window_index, bool single_cluster_only);

// Data defined in tu/graphicslibxbox/render_visibility_collection.cpp that other units use.

struct s_render_visibility_collection_globals;

extern s_render_visibility_collection_globals render_visibility_collection_globals;

extern "C" void render_object_get_object_values(long object_index, s_render_object_info *info);

#endif // RENDER_RENDER_VISIBILITY_COLLECTION_H
