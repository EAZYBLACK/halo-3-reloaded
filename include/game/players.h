#ifndef GAME_PLAYERS_H
#define GAME_PLAYERS_H

// Functions defined in tu/blamlibxbox/players.cpp.
extern "C" bool player_is_film_recorder(long player_index);

struct game_options;
struct game_player_options;
struct player_action;
union real_euler_angles2d;
union real_point3d;
union real_vector3d;
struct s_campaign_armaments;
struct s_machine_identifier;
struct s_player_action_context;
struct s_player_configuration;
struct s_player_interaction;
struct s_unit_camera_info;
struct simulation_update;

long players_get_active_and_in_game_count(bool include_joined_in_progress_players);
void players_initialize_for_saved_game(long game_state_proc_flags);
void player_build_aiming_vector_from_facing(long player_index, const real_euler_angles2d *desired_facing_angles, real_vector3d *aiming_vector);
long player_index_from_user_index(long user_index);
void player_action_clear(player_action *action);
void player_control_set_facing(long input_user_index, const real_vector3d *forward);
bool players_joined_in_progress_and_waiting_to_respawn(void);
void player_force_spawn(long player_index);
void players_update_for_checkpoint(void);
long players_first_active_user(void);

#include "game/player_mapping_globals.h"
#include "game/player_mapping_types.h"

// Local inline body for inlined players_first_active_user call sites, named apart from
// the out-of-line function: this build emits bl for cross-unit calls, so inlined sites
// need this copy.
static __forceinline long inl_players_first_active_user(void)
{
    s_player_mapping_globals *players = player_mapping_globals;
    long result = -1;
    long user_index = 0;
    do {
        if (players->output_user_player_mapping[user_index] != -1) {
            result = user_index;
            break;
        }
        user_index++;
    } while (user_index < 4);
    return result;
}

// Local inline body for inlined next_active_user call sites, named apart from the
// private static in players.cpp: this build emits bl for cross-unit calls, so inlined
// sites need this copy.
static __forceinline long inl_next_active_user(long user_index)
{
    long result = -1;
    if (user_index == -1)
        user_index = 0;
    else
        user_index++;
    for (long index = user_index; index < 4; index++)
    {
        if (player_mapping_globals->output_user_player_mapping[index] != -1)
        {
            result = index;
            break;
        }
        else
        {
            continue;
        }
    }
    return result;
}
#include "game/player_active_users.h"
void player_copy_object_appearance(long player_index, long object_index);
void player_swap(long absolute_player_index1, long absolute_player_index2);
long player_try_and_get_player_index_from_absolute_player_index(long absolute_player_index);
void player_find_player_character_unit_and_variant_info(long player_index, long * out_unit_definition_index, long * out_unit_variant_name);
bool players_any_are_near_death(long *dangerous_object_index);
bool player_interaction_exists(long player_index, unsigned long object_type_mask, struct s_player_interaction const * interaction);
void players_build_persistent_player_options(game_options *options);
void player_set_facing(long player_index, const real_vector3d *forward);
extern "C" bool player_teleport(long player_index, long source_unit_index, bool always_use_raytest, const real_point3d *position);
bool game_engine_is_player_in_edit_mode(long player_index, long *edited_object_index, long *object_under_cursor);
void player_set_unit_index(long player_index, long unit_index);
void players_store_persistent_campaign_data_on_game_won(s_campaign_armaments *armaments);
void player_set_configuration(long player_index, const s_player_configuration *configuration_data);
void unit_get_camera_info(long unit_index,s_unit_camera_info *camera_info);
void players_set_local_machine(const s_machine_identifier *local_machine_identifier);
void players_set_machines(unsigned long new_machine_valid_mask, const s_machine_identifier *new_machine_identifiers);
long player_new(long player_array_index, const game_player_options *options, bool join_in_progress);
void player_rejoined_game(long player_index, const game_player_options *options, bool join_in_progress);
void players_detach_from_map();
void player_leave_game_internal(long player_index);
void players_update_before_game(const simulation_update *update);
void players_update_after_game(const struct simulation_update *);
void player_find_action_context(long player_index, s_player_action_context *out_action_context);
bool player_spawn(long player_index, const real_point3d *optional_desired_spawn_location, const float *optional_desired_facing);
extern "C" void player_mapping_attach_output_user(long output_user_index, long player_index);
extern "C" void player_died(long player_index);
extern "C" void player_delete(long player_index);

union real_rgb_color;

extern "C" int players_get_active_user_count(void);
extern "C" long player_get_user_from_controller(long controller_index);
// match: 0x141bf0: pointer __restrict qualifier prevents alias reload
extern "C" real_rgb_color *player_profile_get_rgb_color(real_rgb_color * __restrict color, long index);
extern "C" bool players_any_are_in_the_air(long *dangerous_object_index);

struct s_campaign_armaments_player;
struct s_player_appearance;
extern "C" void equipment_throw_release(long unit_index, long premature, const real_point3d *predicted_aiming_origin, const real_vector3d *predicted_aiming_vector);
struct s_aim_assist_targeting_result;
struct cs_point;
struct s_scenario_game_state;

extern "C" bool aim_assist_targeting_valid(s_aim_assist_targeting_result *record);
extern "C" bool player_function_get_function_value(long player_index, long field, float *value, bool *active);
extern "C" long player_get_first_output_user(long index);
void __tls_set_g_players_globals_allocator(void *new_address);
void __tls_set_g_player_data_allocator(void *new_address);
extern "C" void player_increment_control_context(unsigned long player_index);
extern "C" bool players_zone_set_switch_trigger_active(void);
extern "C" void map_editor_process_player_control(long player_index, player_action *action);
extern "C" void players_force_detach_from_object(long object_index);
void player_prepare_action(long player_index, struct player_action * action);
extern "C" bool saved_film_director_unit_is_film_recorder(long unit_index);
extern "C" bool unit_is_arbiter(long unit_index);
void __tls_set_g_player_mapping_globals_allocator(void *new_address);
extern "C" void player_mapping_initialize(void);
extern "C" long players_get_next_user_with_player(long user_index);
extern "C" void player_mapping_set_player_unit(int player_index, int unit_index);
extern "C" void player_mapping_detach_output_users(long player_index);
extern "C" void player_mapping_input_user_set_unit(int input_user_index, int unit_index);
extern "C" void player_mapping_output_user_set_unit(int output_user_index, int unit_index);
extern "C" bool players_is_zone_loading_required(const s_scenario_game_state *zone_state, long zone_set_index);
bool players_arm_unit_from_persistent_campaign_data(struct s_campaign_armaments_player const * _sym_p0, long _sym_p1);
extern "C" bool player_appearance_valid(const s_player_appearance *player_appearance);
extern "C" short point_distance(const cs_point *scenario_point);
extern "C" bool player_action_valid(player_action *action);
extern "C" bool zone_set_switches_compatible(long local_begin_zone_set_switch_trigger_volume_index, long local_commit_zone_set_switch_trigger_volume_index, long global_begin_zone_set_switch_trigger_volume_index, long global_commit_zone_set_switch_trigger_volume_index);
void players_update_activation(void);
extern "C" void players_rebuild_user_mapping(int force_rebuild);
extern "C" unsigned char player_handle_interaction_press(long player_index, const s_player_interaction *interaction);
extern "C" void player_mapping_set_input_controller(long player_index, long input_controller_index);
extern "C" float player_evaluate_interaction_compute_weight(long unit_index, long object_index);
extern "C" void player_teleport_internal_postprocess(long player_index, long source_unit_index, bool play_teleport_effect);
extern "C" void player_mapping_set_input_user(long player_index, long input_user_index);
extern "C" void players_remap_local_machine(s_machine_identifier *local_machine_identifier, game_player_options *local_players);
extern "C" bool player_teleport_internal(long player_index, long source_unit_index, const real_point3d *position, bool always_use_raytest, bool play_teleport_effect);
extern "C" void players_coop_update_respawn(long player_index);

struct unit_weapon_pickup_result;

bool player_find_best_spawn_location(long player_index, real_point3d *location, float *facing, float *pitch, bool single_player, bool initial_spawn);
extern "C" void players_death_status_calculate(unsigned char * any_dead, unsigned char * all_dead);
void player_approve_pickup_weapon(long player_index, long weapon_index, unit_weapon_pickup_result *pickup_result);
bool player_should_auto_pickup_weapon(long player_index, long weapon_index);

extern "C" int player_get_team_index(unsigned int index);

void players_initialize(void);
void players_dispose(void);
void players_initialize_for_new_map(void);
void players_dispose_from_old_map(void);
void players_initialize_for_new_structure_bsp(unsigned long structure_bsp_mask);
void players_dispose_from_old_structure_bsp(unsigned long structure_bsp_mask);
void player_positions_initialize(void);
void player_positions_dispose(void);
void player_positions_initialize_for_new_map(void);
void player_positions_dispose_from_old_map(void);
void player_positions_initialize_for_new_structure_bsp(unsigned long structure_bsp_mask);
void player_positions_dispose_from_old_structure_bsp(unsigned long structure_bsp_mask);

#endif // GAME_PLAYERS_H
