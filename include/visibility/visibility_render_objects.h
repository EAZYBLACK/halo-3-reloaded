#ifndef VISIBILITY_VISIBILITY_RENDER_OBJECTS_H
#define VISIBILITY_VISIBILITY_RENDER_OBJECTS_H

// Functions defined in tu/blamlibxbox/visibility_render_objects.cpp.

#include "rasterizer/rasterizer_memory_types.h"

struct s_model_level_of_detail;

rasterizer_main_memory_globals *rasterizer_memory_get_globals();
extern "C" void render_visibility_add_first_person_object_to_items(long user_index, long p1, bool , bool );
bool visibility_render_objects_find_geometry(int target_object_index, unsigned int render_model_index,
    unsigned int player_window_index, short *desired_level_of_detail, int last_level_of_detail,
    unsigned char *mesh_indices, int *region_count, bool *using_old_permutation);
bool visibility_render_objects_geometry_in_cache(long render_model_index, long region_count, const char *region_permutation_indices,
    char *last_region_permutation_indices, long level_of_detail, bool desired_geometry, unsigned char *mesh_indices, bool *using_old_permutation);
extern "C" int visibility_render_objects_compute_level_of_detail(long object_index, int player_window_index,
    const s_model_level_of_detail *level_of_detail_definition, float distance, signed char last_lod);

#endif // VISIBILITY_VISIBILITY_RENDER_OBJECTS_H
