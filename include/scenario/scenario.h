#ifndef SCENARIO_SCENARIO_H
#define SCENARIO_SCENARIO_H

#include "objects/cluster_reference.h"

// Functions defined in tu/blamlibxbox/scenario.cpp that other units call.

struct bsp3d;
struct s_cluster_reference;
union real_point3d;
struct s_location;
struct s_scenario_game_state;
struct scenario;

extern scenario *global_scenario;
struct s_game_globals;
extern s_game_globals *global_game_globals;
extern long global_scenario_index;
extern long global_scenario_game_globals_index;
extern long global_zone_set_index;
extern unsigned long g_active_structure_bsp_mask;
extern unsigned long g_touched_structure_bsp_mask;
extern unsigned long g_touched_cinematic_zone_mask;

long scenario_leaf_index_from_point(const real_point3d *point, long *result_structure_bsp_index);
short scenario_structure_index_from_point(const real_point3d *point);
void scenario_location_from_point(s_location *location, const real_point3d *point);
void scenario_location_from_leaf(s_location *location, long structure_bsp_index, long leaf_index);
s_cluster_reference scenario_cluster_reference_from_point(const real_point3d *point);
s_cluster_reference scenario_cluster_reference_from_point(long structure_bsp_index, const real_point3d *point);
s_cluster_reference scenario_cluster_reference_from_leaf_index(long structure_bsp_index, long leaf_index);
bool scenario_location_deafening(const s_location *location);
struct bsp3d * global_bsp3d_get(long structure_bsp_index);
short scenario_object_name_index_from_string(scenario *scenario, const char *name);
bool scenario_game_states_match(const s_scenario_game_state *lhs_game_state, const s_scenario_game_state *rhs_game_state);
void scenario_tags_fixup();

struct s_scenario_zone_activation;
struct s_scenario_zone_change;
struct s_scenario_zone_state;

extern "C" bool scenario_zone_set_is_fully_active(long zone_set_index);
extern "C" long scenario_zone_set_name_get(void);
#if !defined(_XBOX) || defined(__clang__)
// Only a caller that can roll back the entire map may handle failure.
bool scenario_try_commit_zone_resources(bool synchronous);
#endif
extern "C" bool scenario_load_resources_blocking(int include_pending_in_blockingness);
extern "C" void scenario_get_global_zone_state(s_scenario_zone_state *out_zone_state);
extern "C" long cinematic_tag_reference_get_music_looping(long cinematic_index, long scene_index, long shot_index, long music_index);
extern "C" bool ai_scripting_flock_create(long flock_name);
extern "C" bool scenario_modify_zone_activation_internal(long new_zone_set_index, unsigned long old_structure_bsp_mask, unsigned long new_structure_bsp_mask,
    long new_touched_bsp_mask, s_scenario_zone_change *non_bsp_zone_change, long new_touched_cinematics_mask, bool);
extern "C" void scenario_modify_active_zones(const s_scenario_zone_activation *new_zone_activation);
extern "C" bool scenario_switch_zone_set_internal(long new_zone_set_index, bool unload_old_bsps);
extern "C" bool scenario_prepare_for_game_state_revert(const s_scenario_game_state *pending_game_state);
extern "C" unsigned char scenario_activate_initial_zone_set(long zone_set_index);

// Data defined in tu/blamlibxbox/scenario.cpp that other units use.

struct s_collision_bsp_cache;

extern s_collision_bsp_cache g_collision_bsp_cache;
bool scenario_test_pvs(s_cluster_reference cluster_reference0, s_cluster_reference cluster_reference1);

void scenario_initialize();
void scenario_dispose();
void scenario_initialize_for_new_map();
void scenario_dispose_from_old_map();
void scenario_initialize_for_new_structure_bsp(unsigned long activating_structure_bsp_mask);
void scenario_dispose_from_old_structure_bsp(unsigned long deactivating_structure_bsp_mask);

#endif // SCENARIO_SCENARIO_H
