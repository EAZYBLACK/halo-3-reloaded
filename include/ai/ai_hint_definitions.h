#ifndef AI_AI_HINT_DEFINITIONS_H
#define AI_AI_HINT_DEFINITIONS_H

// Functions defined in tu/ailibxbox/ai_hint_definitions.cpp that other units call.

class c_ai_point3d;
class c_sector_ref;
struct object_marker;
struct pathfinding_data;
struct real_matrix4x3;
union real_point3d;
union real_vector3d;
struct special_movement;
enum e_action_hoist;

bool ai_link_hint_traversable(pathfinding_data *pf_data, long link_index);
short ai_hint_get_vault_markers(long object_index, object_marker *markers, short max_vault_hints, short movement_flags);
short ai_hint_get_mount_markers(long object_index, object_marker *markers, short max_mount_hints, short movement_flags);
short ai_hint_get_hoist_markers(long object_index, object_marker *markers, short max_hoist_hints, short movement_flags);
bool ai_hint_vault_range_valid(const real_point3d *source, const real_point3d *target, const special_movement *movement);
bool pathfinding_find_seam_link(short current_structure_index, long hint_index, short * other_structure_ref, long * other_link_ref, long * other_sector_ref);
bool ai_hint_test_jump(union real_point3d * point0, union real_point3d * point1, union real_point3d * point2, union real_point3d * point3, short jump_height);
bool ai_hint_find_vault_marker(long actor_index, long object_index, float radius, object_marker *marker_ref, real_point3d *point_ref);
extern "C" unsigned char ai_hint_find_mount_marker(long actor_index, long object_index, float radius, object_marker *marker, real_point3d *point_ref);
bool ai_hint_find_root_entry_matrix(long unit_index, long mode_name, long state_name, const real_point3d *anchor_point,
    const real_vector3d *anchor_alignment, real_matrix4x3 *world_root_matrix);
bool ai_hint_find_pill_entry_point(long actor_index, long mode_name, long state_name, long exiting_mode_name, long exiting_state_name, const real_point3d *anchor_point,
    const real_vector3d *anchor_alignment, real_point3d *point_ref, c_ai_point3d *ai_point_ref, real_vector3d *alignment_ref, c_sector_ref *sector_ref);
bool ai_hint_find_root_entry_point(long actor_index, long mode_name, long state_name, const real_point3d *anchor_point,
    const real_vector3d *anchor_alignment, real_point3d *point_ref, c_ai_point3d *ai_point_ref, real_vector3d *alignment_ref, c_sector_ref *sector);
bool ai_hint_get_maneuver_point(long actor_index, float pathfinding_radius, long hint_index, const c_ai_point3d *origin, c_sector_ref sector_ref,
    c_ai_point3d *entry_point_reference, c_sector_ref *entry_sector_reference, c_ai_point3d *exit_point_reference, c_sector_ref *exit_sector_reference);
enum e_action_hoist ai_hint_get_best_hoist_height(long object_index, float height);
extern "C" bool ai_hint_find_hoist_marker(long actor_index, long object_index, float radius,
    object_marker *marker_ref, real_point3d *point_ref);

struct pathfinding_hint_data;
bool ai_hint_get_jump_maneuver_point(pathfinding_data *pf_data, pathfinding_hint_data *hint, const c_ai_point3d *origin, c_sector_ref sector_ref, float pathfinding_radius,
    c_ai_point3d *entry_point_reference, c_sector_ref *entry_sector_reference, c_ai_point3d *exit_point_reference, c_sector_ref *exit_sector_reference);

#endif // AI_AI_HINT_DEFINITIONS_H
