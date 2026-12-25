#ifndef AI_SECTOR_ANALYSIS_H
#define AI_SECTOR_ANALYSIS_H

#include "ai/firing_position_ref.h"

// Functions defined in tu/ailibxbox/sector_analysis.cpp that other units call.

class c_ai_point3d;
class c_sector_ref;
struct firing_position_definition;
struct pathfinding_data;
union real_point3d;
union real_vector3d;

bool firing_position_get_normal(firing_position_definition *firing_position, real_vector3d *normal);
bool runtime_cornering_get_entry(long actor_index, const c_ai_point3d *search_point, c_sector_ref search_sector_ref,
    const c_ai_point3d *marker_point, const real_vector3d *alignment, short corner_type, bool open, c_ai_point3d *destination_point_out, c_sector_ref *destination_sector_ref_out);
bool runtime_cornering_get_info(pathfinding_data *data, long link_index, const c_ai_point3d *ai_point,
    real_vector3d *direction, real_point3d *point, real_vector3d *out_normal, char *out_corner);
bool runtime_manual_cornering_get_info(long actor_index, firing_position_ref firing_position_index, c_ai_point3d *marker_point_out, real_vector3d *alignment_out, char *corner_out);

#endif // AI_SECTOR_ANALYSIS_H
