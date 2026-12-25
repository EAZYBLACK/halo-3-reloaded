#ifndef GAME_GAME_ENGINE_SANDBOX_H
#define GAME_GAME_ENGINE_SANDBOX_H

// Functions defined in tu/blamlibxbox/game_engine_sandbox.cpp.

bool game_engine_is_object_being_edited(long object_index, long * editing_player_index);
void game_engine_sandbox_start_editing_object(long player_index, long map_variant_index);
void game_engine_sandbox_stop_editing_object(long map_variant_index, float throw_force, bool skip_object_update);
void game_engine_sandbox_update_budget_quotas(long player_index, long object_definition_index, long new_maximum_count, long new_minimum_count);

union real_point3d;

extern "C" void game_engine_sandbox_change_gametype(int player_index, int selected_gametype);
extern "C" void game_engine_sandbox_toggle_player_mode(unsigned long player_index);

extern "C" bool game_engine_sandbox_is_active(void);
extern "C" bool detach_biped_from_player(long player_index);
extern "C" int game_engine_sandbox_get_player_chief_biped_unit_index(int player_index);
extern "C" void game_engine_sandbox_set_object_definition_index(long object_definition_index, long player_index, const real_point3d *point);

class c_game_engine;
class c_game_engine_sandbox_variant;
class c_map_variant;
class c_player_traits;
union real_vector3d;


extern "C" bool player_in_edit_mode(unsigned long player_index);
long get_player_who_is_editing_object(long object_index);
extern "C" unsigned char game_engine_sandbox_is_object_tracked(long object_index);
extern "C" bool game_engine_sandbox_is_object_fixed(long object_index);
extern "C" bool object_needs_soft_ceiling_check(long object_index);
void get_offset_to_bounding_sphere_center(long object_index, union real_vector3d * offset);
extern "C" void force_object_physics_to_dynamic(unsigned long object_index, long force);
void snapshot_object_position(bool reset_velocity, long object_index);
extern "C" void game_engine_sandbox_compute_budget_total(c_map_variant *state);
extern "C" float game_engine_sandbox_get_object_radius(unsigned long object_index);
void sandbox_update_object_position(bool reset_velocity, long object_index, union real_point3d const * origin,
	union real_vector3d const * forward, union real_vector3d const * up);
extern "C" void start_tracking_object(int object_index);
extern "C" void game_engine_sandbox_recalculate_budget_for_newly_placed_object(int definition_index, int number_of_placed_objects);
extern "C" void game_engine_sandbox_variant_properties_change_enqueue(long player_index, long map_variant_index, const int *properties);
extern "C" void map_variant_reset_objects(c_map_variant *map_variant);
extern "C" void player_drop_object(long object_index, float throw_force);
extern "C" bool remove_object_from_tracking_queue(long object_index, long tracking_index);
extern "C" void stop_tracking_object(long object_index, long tracking_index, bool being_deleted);
extern "C" void sandbox_engine_update_live_player(const c_game_engine *unused, long player_index);


extern "C" c_game_engine_sandbox_variant *sandbox_variant;
extern "C" float g_editor_default_object_distance;
extern "C" long local_effect_definition_index;

extern "C" void map_variant_update(c_map_variant *variant);
extern "C" bool can_place_object_at(long object_definition_index, real_point3d *position, long ignore_object_index);
extern "C" void update_tracked_objects(void);

enum e_player_editor_request_type;
void simulation_request_player_editor(long player_index, e_player_editor_request_type request_type, bool in_edit_mode, long edit_object_id);


#endif // GAME_GAME_ENGINE_SANDBOX_H
