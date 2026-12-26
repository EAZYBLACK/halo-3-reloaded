#ifndef AI_ACTOR_FIRING_POSITION_H
#define AI_ACTOR_FIRING_POSITION_H

#include <stddef.h>

#include "ai/firing_position_definition.h"
#include "ai/firing_position_ref.h"
#include "ai/actor_firing_position_selection.h"
#include "math/real_math_types.h"
#include "ai/sector_ref.h"
#include "ai/ai_point3d.h"
#include "ai/path_flying.h"
#include "objects/object_reference_types.h"
#include "objects/object_placement.h"


// values of firing_position_attack_vector::type
enum
{
    _firing_position_attack_vector_friend = 0,
    _firing_position_attack_vector_friend_player,
    _firing_position_attack_vector_dangerous_enemy,
    NUMBER_OF_FIRING_POSITION_ATTACK_VECTOR_TYPES
};

// Combat tests and evaluation state for selecting an actor's firing position.
struct firing_position_attack_vector {
 short type;
 real_point3d point;
 real_vector3d vector;
 long object_index;
};
struct firing_position_influence_point {
 bool reject;
 bool attract;
 float radius;
 real_point3d point;
};
// values of firing_position_evaluation_context::standing
enum
{
    _actor_standing_none = 0,
    _actor_standing_follower,
    _actor_standing_peer,
    _actor_standing_leader,
    k_actor_standing_count
};

// values of firing_position_evaluation_context::evaluation_mode
enum
{
    _firing_point_evaluation_mode_fight = 0,
    _firing_point_evaluation_mode_panic,
    _firing_point_evaluation_mode_cover,
    _firing_point_evaluation_mode_uncover,
    _firing_point_evaluation_mode_guard,
    _firing_point_evaluation_mode_pursue,
    _firing_point_evaluation_mode_avoid,
    _firing_point_evaluation_mode_vehicle_cover,
    _firing_point_evaluation_mode_postsearch,
    NUMBER_OF_FIRING_POINT_EVALUATION_MODES
};

struct firing_position_evaluation_context {
 short evaluation_mode;
 // The mode-specific evaluation data starts on a word boundary.
 __declspec(align(4)) bool panic;
 union {
  float panic_minimum_distance;
  long pursue_orphan_prop_index;
 };
 float panic_minimum_target_distance;
 union {
  float panic_ideal_target_distance;
  struct { bool pursue_tenacious; bool pursue_friendly_pursuit; };
 };
 bool allow_rejected_positions;
 bool allow_outside_range;
 bool disallow_dynamic_positions;
 bool ignore_combat_range_unassailable;
 float maximum_allowable_range;
 float maximum_search_range;
 bool specific_target_enable;
 real_point3d specific_target_point;
 c_ai_point3d specific_target_pathfinding_point;
 c_sector_ref specific_target_sector_ref;
 s_cluster_reference specific_target_cluster_ref;
 bool attractor_enable;
 float attractor_weight;
 float attractor_radius;
 bool attractor_no_avoid;
 bool avoid_danger_zones;
 signed char find_path_direction_from_actor;
 unsigned char use_last_visible_target_position;       // Flee-position search mode.
 signed char find_path_distance_to_target;
 bool find_path_direction_from_target;
 bool find_direction_from_target;
 signed char use_straight_line_distance_to_fp;
 bool flying;
 bool allow_flying;
 bool allow_crouching;
 bool perch_only;
 bool allow_perch;
 bool prefer_perch;
 bool disallow_perch;
 bool allow_fly_to_perch;
 bool directional_driving;
 bool directional_driving_cannot_stop;
 float directional_weight;
 unsigned long preferred_groups;
 float preferred_weight;
 long influence_point_count;
 firing_position_influence_point influence_point[32];
 short attack_vector_count;
 short friend_attack_vector_count;
 short dangerous_enemy_attack_vector_count;
 firing_position_attack_vector attack_vectors[32];
 bool has_gun_offset_stand;
 real_vector3d gun_offset_stand;
 real_point3d center_of_mass;
 bool has_target;
 float target_current_distance;
 real_point3d target_point;
 real_point3d target_head_position;
 real_point3d target_line_of_sight_position;
 bool target_line_of_sight_optional;
 long target_ignore_object_index;
 c_sector_ref target_pathfinding_sector_ref;
 c_ai_point3d target_pathfinding_point;
 s_cluster_reference target_cluster_ref;
 long target_prop_index;
 float target_danger_radius;
 bool target_has_hint_vector;
 bool target_vector_avoid;
 union {
  real_vector3d target_hint_vector;      // (March asserts it is zero or unit length)
  real_point3d target_hint_position;     // Target point for stalking and charge recovery.
 };
 bool post_evaluation_bounded;
 float post_evaluation_bound;
 long target_distance_min;
 long target_distance_max;
 bool former_position_valid;
 bool former_position_prefer_strongly;
 firing_position_ref former_position_index; // (March asserts evaluation_context->former_position_index)
 bool consider_current_position;
 firing_position_definition current_position_definition;
 bool flag_prefs_valid;
 short flag_prefs;
 bool direction_preference_valid;
 bool direction_preference_maximize;
 bool direction_preference_cover;
 real_vector3d direction_preference_vector;
 bool facing_preference_valid;
 float facing_preference_dot;
 bool goal_points_only;
 short area_type_flags;
 short standing;
 flight_evaluation_cache flight_cache;
 float manual_combat_range_min;
 float manual_combat_range_max;
 float manual_firing_range_max;
 bool ignore_lower_bound;
 bool allow_cornering;
 bool dynamic_markers_valid;
 object_marker corner_markers[32];
 short corner_types[32];
 bool dont_reject_visible_points;
};
typedef char firing_context_hint_position_offset[(offsetof(firing_position_evaluation_context, target_hint_position) == 0x770) ? 1 : -1];
#include "ai/firing_position_types.h"

enum
{
    _actor_aiming_clear = 0,
    _actor_aiming_occluded,
    _actor_aiming_blocked,
    NUMBER_OF_ACTOR_AIMING_OBSTRUCTION_TYPES
};

typedef char firing_position_evaluation_context_size_must_be_0x1724[(sizeof(firing_position_evaluation_context) == 0x1724) ? 1 : -1];
typedef char firing_position_size_must_be_0x88[(sizeof(void *) != 4 || ((sizeof(firing_position) == 0x88) )) ? 1 : -1];
typedef char firing_context_flee_mode_offset[((offsetof(firing_position_evaluation_context, use_last_visible_target_position)) == 0x53) ? 1 : -1];
typedef char firing_context_influence_point_offset[((offsetof(firing_position_evaluation_context, influence_point)) == 0x74) ? 1 : -1];
typedef char firing_influence_size[(sizeof(firing_position_influence_point) == 20) ? 1 : -1];


// Functions defined in tu/ailibxbox/actor_firing_position.cpp.

void actor_check_firing_position(long actor_index);
bool firing_position_ref_hash_compare(const void *key1, const void *key2);
void actor_clear_discarded_firing_positions(long actor_index, bool clear_temporary_only);
bool actor_get_dynamic_firing_positions(long actor_index, firing_position *fp_array, short *total_count, long max_firing_positions,
    firing_position_evaluation_context *evaluation_context);
bool firing_position_setup_current_definition(long actor_index);
bool squad_get_available_firing_positions(long actor_index, long squad_index, firing_position *fp_array, short *total_count, long
    max_firing_positions, firing_position_evaluation_context *evaluation_context);
void actor_setup_evaluation_context(long actor_index, firing_position_evaluation_context *evaluation_context);

struct s_hash_table;
struct actor_datum;

extern "C" bool hash_table_insert(s_hash_table *table, void *key, void *value);
extern "C" void actor_set_current_firing_position(int actor_index, int fpindex);
extern "C" short actor_get_area_flags(long actor_index);
extern "C" short actor_get_desired_area_type(long actor_index);
extern "C" bool actor_bring_forward(long actor_index);

extern "C" bool consider_firing_position(long actor_index, actor_datum *actor, firing_position_ref fp_ref, firing_position_evaluation_context *evaluation_context);
void pre_evaluator_panic(long actor_index, firing_position_evaluation_context *evaluation_context, short firing_position_count, firing_position *firing_positions);
void pre_evaluator_global(long actor_index, firing_position_evaluation_context *evaluation_context, short firing_position_count, firing_position *firing_positions);
void pre_evaluator_obstacles(long actor_index, firing_position_evaluation_context *evaluation_context, short firing_position_count, firing_position *firing_positions);
void pre_evaluator_attack(long actor_index, firing_position_evaluation_context *evaluation_context, short firing_position_count, firing_position *firing_positions);
void pre_evaluator_combatmove(long actor_index, firing_position_evaluation_context *evaluation_context, short firing_position_count, firing_position *firing_positions);
void pre_evaluator_pursuit(long actor_index, firing_position_evaluation_context *evaluation_context, short firing_position_count, firing_position *firing_positions);
bool post_evaluator_pursuit(long actor_index, firing_position_evaluation_context *evaluation_context, firing_position *position);
bool firing_position_forced_evaluation(long actor_index, firing_position_evaluation_context *evaluation_context, firing_position *position);
extern "C" bool actor_at_firing_position(long actor_index);
short area_get_available_firing_positions(long actor_index, long zone_index, long area_index, firing_position *fp_array, short
    *total_count, long max_firing_positions, firing_position_evaluation_context *evaluation_context, short area_type, short area_flags);
void firing_position_compute_line_of_sight(long actor_index, firing_position_evaluation_context *evaluation_context, firing_position *position);
void runtime_firing_position_setup_cornering_info(long actor_index, firing_position *position, firing_position_evaluation_context *evaluation_context);

// Data defined in tu/ailibxbox/actor_firing_position.cpp that other units use.
extern firing_position_definition global_current_firing_position_definition;
extern "C" bool global_current_firing_position_definition_valid;

struct path_state;

void actor_discard_firing_position(long actor_index, firing_position_ref firing_position_index, bool temporary);
struct firing_position_ref actor_select_firing_position(long p0, struct firing_position_evaluation_context *p1, struct firing_position *p2,
    long *p3, struct path_state *p4, bool * p5);
firing_position_ref actor_select_firing_position_internal(long actor_index, firing_position_evaluation_context *context, firing_position
    *firing_positions, short firing_position_count, firing_position *current_position, long *owner_actor_index, path_state *area_path_state,
    bool *area_path_state_valid);
bool new_firing_position(long actor_index, firing_position_ref fp_index, firing_position *new_fp, firing_position_evaluation_context *evaluation_context);


extern "C" firing_position_definition *firing_position_ref_get_definition(firing_position_ref ref);

bool actor_firing_position_discarded(long actor_index, firing_position_ref firing_position_index);
bool actor_nearby_firing_positions(long actor_index, c_ai_point3d *test_point, c_sector_ref test_sector_ref, float desired_distance, float desired_path_distance);

extern const firing_position *global_temporary_sort_firing_position_array;

extern short global_temporary_sort_firing_position_count;

// Member boundaries around implicit alignment gaps.
typedef char actor_firing_position_combat_test_origin_layout[
    (offsetof(firing_position_attack_vector, point) == 4) ? 1 : -1];
typedef char actor_firing_position_influence_radius_layout[
    (offsetof(firing_position_influence_point, radius) == 4) ? 1 : -1];
typedef char firing_position_evaluation_context_mode_data_layout[
    (offsetof(firing_position_evaluation_context, panic) == 4 &&
     offsetof(firing_position_evaluation_context, panic_minimum_distance) == 8) ? 1 : -1];
typedef char firing_position_evaluation_context_ignore_dynamic_firing_positions_layout[
    (offsetof(firing_position_evaluation_context, disallow_dynamic_positions) == 0x16) ? 1 : -1];
typedef char firing_position_evaluation_context_target_override_position_layout[
    (offsetof(firing_position_evaluation_context, specific_target_point) == 0x24) ? 1 : -1];
typedef char firing_position_evaluation_context_attractor_weight_layout[
    (offsetof(firing_position_evaluation_context, attractor_weight) == 0x48) ? 1 : -1];
typedef char firing_position_evaluation_context_facing_weight_layout[
    (offsetof(firing_position_evaluation_context, directional_weight) == 0x64) ? 1 : -1];
typedef char firing_position_evaluation_context_combat_tests_layout[
    (offsetof(firing_position_evaluation_context, attack_vectors) == 0x2fc) ? 1 : -1];
typedef char firing_position_evaluation_context_estimate_direction_layout[
    (offsetof(firing_position_evaluation_context, gun_offset_stand) == 0x700) ? 1 : -1];
typedef char firing_position_evaluation_context_hide_distance_layout[
    (offsetof(firing_position_evaluation_context, target_current_distance) == 0x71c) ? 1 : -1];
typedef char firing_position_evaluation_context_target_object_index_layout[
    (offsetof(firing_position_evaluation_context, target_ignore_object_index) == 0x748) ? 1 : -1];
typedef char firing_position_evaluation_context_target_prop_index_layout[
    (offsetof(firing_position_evaluation_context, target_prop_index) == 0x764) ? 1 : -1];
typedef char firing_position_evaluation_context_score_layout[
    (offsetof(firing_position_evaluation_context, post_evaluation_bound) == 0x780) ? 1 : -1];
typedef char firing_position_evaluation_context_include_current_position_layout[
    (offsetof(firing_position_evaluation_context, consider_current_position) == 0x792) ? 1 : -1];
typedef char firing_position_evaluation_context_preferred_flags_layout[
    (offsetof(firing_position_evaluation_context, flag_prefs) == 0x7be) ? 1 : -1];
typedef char firing_position_evaluation_context_guard_plane_layout[
    (offsetof(firing_position_evaluation_context, direction_preference_vector) == 0x7c4) ? 1 : -1];
typedef char firing_position_evaluation_context_facing_threshold_layout[
    (offsetof(firing_position_evaluation_context, facing_preference_dot) == 0x7d4) ? 1 : -1];
typedef char firing_position_evaluation_context_area_flags_layout[
    (offsetof(firing_position_evaluation_context, area_type_flags) == 0x7da) ? 1 : -1];
typedef char firing_position_evaluation_context_standing_layout[
    (offsetof(firing_position_evaluation_context, standing) == 0x7dc) ? 1 : -1];
typedef char firing_position_evaluation_context_cornering_markers_layout[
    (offsetof(firing_position_evaluation_context, corner_markers) == 0x8e0) ? 1 : -1];

#endif
