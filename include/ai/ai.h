#ifndef AI_AI_H
#define AI_AI_H

#include "ai/ai_sound_volume_types.h"
#include "ai/sound_types.h"
#include "game/game_types.h"
#include "objects/object_reference_types.h"

enum
{
    _ai_line_of_sight_normal = 0,
    _ai_line_of_sight_expand_source_on_primary_success,
    _ai_line_of_sight_expand_source_on_primary_failure,
    _ai_line_of_sight_expand_target,
    NUMBER_OF_AI_LINE_OF_SIGHT_MODES
};

// Functions defined in tu/ailibxbox/ai.cpp.

union real_point3d;
union real_vector3d;
struct s_damage_data;
struct s_location;

float ai_chance_this_tick(float chance_per_second);
void ai_erase(long squad_index, bool immediate);
void ai_initialize_for_saved_game(long game_state_proc_flags);
long ai_get_unit_responsible_for_damage(long damage_owner_object_index, bool responsible_for_weapon_fire);
void ai_handle_damage(long unit_index, long damage_owner_object_index, short damage_category, long damage_aftermath_flags,
    float fraction, const real_vector3d *damage_velocity, bool delayed);
long actor_endangering_player(bool must_be_attacking,bool build_player_mask,unsigned long *player_mask_out);
void ai_handle_weapon_trade(long actor_index, long player_index, long old_weapon_index, long new_weapon_index);
bool ai_enemies_can_see_player(long *object_index);
void *ai_scratch_allocate(unsigned int size);
bool ai_test_line_of_fire(long actor_index, long ignore_unit_index, const real_point3d *origin, const real_vector3d *vector, long *prop_index_reference);
bool ai_find_location(const real_point3d *position, s_location *location);
bool ai_try_vehicle_eviction(long actor_index, long requesting_unit_index, bool actually_evict);
void ai_handle_stun(long unit_index, float stun, const real_vector3d *damage_velocity);
void ai_get_center_of_mass(long object_index, real_point3d *center_of_mass);
void ai_update_team_status();
bool ai_adjust_damage(long owner_object_index, long damaged_object_index, s_damage_data *damage_data, float *damage);
void ai_handle_death(long unit_index, long damage_owner_object_index, short damage_category, float damage_fraction);
void ai_handle_projectile_attach(long unit_index, long projectile_index);
void ai_update(void);
bool ai_test_ballistic_line_of_fire(long actor_index, const real_point3d *origin, float arc_time,
    const real_vector3d *arc_initial_velocity, float arc_acceleration, long ignore_object_index, bool ignore_vehicles);

struct real_matrix4x3;

void ai_handle_effect_creation(int character_definition_index, short ticks, int object_index, short node_index, float velocity_min, float velocity_max, const real_matrix4x3 *local_transform);
extern "C" void ai_handle_equipment_release(long object_index, long creator_object_index);
extern "C" void ai_handle_noisemaker(long equipment_index);
extern "C" void squads_create_for_new_map();
extern "C" bool ai_test_line_of_fire_geometry(long actor_index, long ignore_object_index, const real_point3d *origin, const real_point3d *point);
extern "C" void ai_handle_spatial_effect(long object_index, const real_point3d *position, short sound_type, short volume);

struct line_of_fire_pill;

short ai_find_line_of_fire_friend_pills(long actor_index, short max_pill_count, line_of_fire_pill *pills);
extern "C" void actor_move_initialize(void);
void ai_globals_update();
short ai_test_line_of_sight(const real_point3d *start, s_cluster_reference p0_cluster_ref, const real_point3d *end, s_cluster_reference p1_cluster_ref,
    short mode, bool test_line_of_fire, long ignore_object_index, long ignore_object_index2, bool ignore_vehicles, bool allow_early_out, long *blocking_object_index_ref, bool *two_sided_obstruction_ref);
void ai_handle_allegiance_status_changed(e_game_team team1_index, e_game_team team2_index, bool broken, bool permanently_broken, bool propagate_broken);
void ai_handle_unit_effect(long owner_unit_index, e_sound_type effect_type, e_ai_sound_volume volume);
long ai_release_inactive_swarms(long garbage_collection_mode, unsigned char *working_memory, long working_memory_size,
    bool *more_to_release, char *description, long description_length);
long ai_release_inactive_squads(long garbage_collection_mode, unsigned char *working_memory, long working_memory_size,
    bool *more_to_release, char *description, long description_length);
void ai_find_inactive_squads(long garbage_collection_mode, unsigned char *working_memory, long working_memory_size);

void ai_initialize();
void ai_dispose();
void ai_initialize_for_new_map();
void ai_dispose_from_old_map();
void ai_initialize_for_new_structure_bsp(unsigned long activating_structure_bsp_mask);
void ai_dispose_from_old_structure_bsp(unsigned long deactivating_structure_bsp_mask);

#endif // AI_AI_H
