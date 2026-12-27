// Native PC HaloScript function definition descriptors and hs_function_table (replaces hs.spec).
#include "cseries/cseries.h"
#if !defined(_XBOX) || defined(__clang__)

#include <stddef.h>
#include "hs/hs_function.h"
#include "hs/hs_function_definition.h"
#include "hs/hs_types.h"

template<int k_parameter_count>
struct s_hs_function_definition_storage
{
    short return_type;
    unsigned char flags;
    unsigned char pad;
    hs_evaluate_function_definition evaluate;
    void *parse;
    short formal_parameter_count;
    short formal_parameters[k_parameter_count];
};

typedef char hs_fn_storage_return_check[(offsetof(s_hs_function_definition_storage<1>, return_type) == offsetof(hs_function_definition, return_type)) ? 1 : -1];
typedef char hs_fn_storage_flags_check[(offsetof(s_hs_function_definition_storage<1>, flags) == offsetof(hs_function_definition, flags)) ? 1 : -1];
typedef char hs_fn_storage_evaluate_check[(offsetof(s_hs_function_definition_storage<1>, evaluate) == offsetof(hs_function_definition, evaluate)) ? 1 : -1];
typedef char hs_fn_storage_parse_check[(offsetof(s_hs_function_definition_storage<1>, parse) == offsetof(hs_function_definition, parse)) ? 1 : -1];
typedef char hs_fn_storage_count_check[(offsetof(s_hs_function_definition_storage<1>, formal_parameter_count) == offsetof(hs_function_definition, formal_parameter_count)) ? 1 : -1];
typedef char hs_fn_storage_params1_check[(offsetof(s_hs_function_definition_storage<1>, formal_parameters) == offsetof(hs_function_definition, formal_parameters)) ? 1 : -1];
typedef char hs_fn_storage_params10_check[(offsetof(s_hs_function_definition_storage<10>, formal_parameters) == offsetof(hs_function_definition, formal_parameters)) ? 1 : -1];
typedef char hs_fn_storage_size1_check[(sizeof(s_hs_function_definition_storage<1>) == sizeof(hs_function_definition)) ? 1 : -1];

extern "C" {
void ai_scripting_player_any_needs_vehicle_evaluate(short function_index, long thread_index, bool initialize);
void ai_globals_infection_suppress_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_carrying_player_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_migrate_infantry_evaluate(short function_index, long thread_index, bool initialize);
void ai_play_line_on_point_set_evaluate(short function_index, long thread_index, bool initialize);
void ai_play_line_on_point_set2_evaluate(short function_index, long thread_index, bool initialize);
void ai_play_line_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_player_needs_vehicle_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_attach_units_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_detach_units_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_force_active_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_set_targeting_group_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_set_targeting_group2_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_flood_disperse_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_prefer_target_ai_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_dont_do_avoidance_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_erase_inactive_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_body_count_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_vehicle_count_evaluate(short function_index, long thread_index, bool initialize);
void play_bink_movie_evaluate(short function_index, long thread_index, bool initialize);
void play_credits_movie_unskippable_evaluate(short function_index, long thread_index, bool initialize);
void play_credits_movie_skippable_to_main_menu_evaluate(short function_index, long thread_index, bool initialize);
void predict_bink_movie_from_tag_evaluate(short function_index, long thread_index, bool initialize);
void bink_playback_stop_evaluate(short function_index, long thread_index, bool initialize);
void biped_force_ground_fitting_on_evaluate(short function_index, long thread_index, bool initialize);
void campaign_metagame_award_primary_skull_evaluate(short function_index, long thread_index, bool initialize);
void campaign_metagame_time_pause_evaluate(short function_index, long thread_index, bool initialize);
void chud_activate_team_nav_point_with_flag_evaluate(short function_index, long thread_index, bool initialize);
void cortana_effect_play_evaluate(short function_index, long thread_index, bool initialize);
void cortana_effect_kill_evaluate(short function_index, long thread_index, bool initialize);
void cortana_tag_reference_get_scene_evaluate(short function_index, long thread_index, bool initialize);
void chud_deactivate_team_nav_point_with_flag_evaluate(short function_index, long thread_index, bool initialize);
void chud_scripting_show_fire_grenades_evaluate(short function_index, long thread_index, bool initialize);
void chud_scripting_show_spike_grenades_evaluate(short function_index, long thread_index, bool initialize);
void chud_show_arbiter_ai_navpoint_evaluate(short function_index, long thread_index, bool initialize);
void cinematic_lights_initialize_for_shot_evaluate(short function_index, long thread_index, bool initialize);
void cinematic_get_early_exit_evaluate(short function_index, long thread_index, bool initialize);
void cinematic_tag_reference_get_bink_evaluate(short function_index, long thread_index, bool initialize);
void cinematic_lights_destroy_evaluate(short function_index, long thread_index, bool initialize);
void cinematic_light_object_off_evaluate(short function_index, long thread_index, bool initialize);
void cinematic_lighting_rebuild_all_evaluate(short function_index, long thread_index, bool initialize);
void cinematic_light_object_evaluate(short function_index, long thread_index, bool initialize);
void cinematic_scripting_create_cinematic_object_evaluate(short function_index, long thread_index, bool initialize);
void cinematic_object_get_effect_scenery_evaluate(short function_index, long thread_index, bool initialize);
void cinematic_scripting_start_animation_evaluate(short function_index, long thread_index, bool initialize);
void cinematic_scripting_start_dialogue_evaluate(short function_index, long thread_index, bool initialize);
void cinematic_scripting_destroy_cortana_effect_cinematic_evaluate(short function_index, long thread_index, bool initialize);
void cinematic_clips_destroy_evaluate(short function_index, long thread_index, bool initialize);
void cinematic_scripting_create_and_animate_cinematic_object_no_animation_evaluate(short function_index, long thread_index, bool initialize);
void cinematic_scripting_create_and_animate_cinematic_object_evaluate(short function_index, long thread_index, bool initialize);
void cinematic_scripting_create_and_animate_object_evaluate(short function_index, long thread_index, bool initialize);
void cinematic_scripting_create_and_animate_object_no_animation_evaluate(short function_index, long thread_index, bool initialize);
void cinematic_scripting_destroy_object_evaluate(short function_index, long thread_index, bool initialize);
void cinematic_clips_initialize_for_shot_evaluate(short function_index, long thread_index, bool initialize);
void cinematic_scripting_fade_out_evaluate(short function_index, long thread_index, bool initialize);
void cinematic_scripting_start_effect_evaluate(short function_index, long thread_index, bool initialize);
void cinematic_scripting_play_cortana_effect_evaluate(short function_index, long thread_index, bool initialize);
void cinematic_scripting_start_music_evaluate(short function_index, long thread_index, bool initialize);
void cinematic_tag_reference_get_animation_evaluate(short function_index, long thread_index, bool initialize);
void cinematic_scripting_object_coop_flags_valid_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_suppress_activity_termination_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_action_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_action_at_object_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_action_at_player_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_lower_weapon_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_move_towards_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_move_towards2_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_walk_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_shoot_secondary_trigger_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_start_custom_animation_death2_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_start_custom_animation_death_evaluate(short function_index, long thread_index, bool initialize);
void cinematic_set_chud_objective_evaluate(short function_index, long thread_index, bool initialize);
void director_setup_flying_camera_at_scenario_point_evaluate(short function_index, long thread_index, bool initialize);
void rasterizer_game_state_set_cinematic_motion_blur_enable_evaluate(short function_index, long thread_index, bool initialize);
void rasterizer_game_state_set_atmosphere_fog_enable_evaluate(short function_index, long thread_index, bool initialize);
void rasterizer_game_state_set_weather_enable_evaluate(short function_index, long thread_index, bool initialize);
void rasterizer_game_state_set_motion_blur_enable_evaluate(short function_index, long thread_index, bool initialize);
void rasterizer_game_state_set_patchy_fog_enable_evaluate(short function_index, long thread_index, bool initialize);
void first_person_end_custom_animation_on_unit_evaluate(short function_index, long thread_index, bool initialize);
void first_person_custom_animation_running_on_unit_evaluate(short function_index, long thread_index, bool initialize);
void first_person_setup_custom_animation_on_unit_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_flock_create_evaluate(short function_index, long thread_index, bool initialize);
void font_initialize_emergency_evaluate(short function_index, long thread_index, bool initialize);
void campaign_metagame_enabled_evaluate(short function_index, long thread_index, bool initialize);
void game_insertion_point_lock_evaluate(short function_index, long thread_index, bool initialize);
void game_engine_finish_game_evaluate(short function_index, long thread_index, bool initialize);
void game_insertion_point_get_evaluate(short function_index, long thread_index, bool initialize);
void campaign_metagame_is_campaign_finished_normal_evaluate(short function_index, long thread_index, bool initialize);
void campaign_metagame_is_campaign_finished_legendary_evaluate(short function_index, long thread_index, bool initialize);
void campaign_metagame_is_campaign_finished_heroic_evaluate(short function_index, long thread_index, bool initialize);
void campaign_metagame_is_campaign_finished_easy_evaluate(short function_index, long thread_index, bool initialize);
void scenario_budget_resource_get_model_animation_graph_reference_evaluate(short function_index, long thread_index, bool initialize);
void saved_film_manager_set_reproduction_enabled_evaluate(short function_index, long thread_index, bool initialize);
void game_insertion_point_unlock_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_allegiance_broken_evaluate(short function_index, long thread_index, bool initialize);
void get_performance_throttle_evaluate(short function_index, long thread_index, bool initialize);
void set_performance_throttle_evaluate(short function_index, long thread_index, bool initialize);
void game_award_level_complete_achievements_evaluate(short function_index, long thread_index, bool initialize);
void hs_object_buckling_magnitude_get_evaluate(short function_index, long thread_index, bool initialize);
void hs_damage_object_effect_list_evaluate(short function_index, long thread_index, bool initialize);
void hs_damage_object_list_evaluate(short function_index, long thread_index, bool initialize);
void hs_interpolator_is_active_evaluate(short function_index, long thread_index, bool initialize);
void hs_interpolator_is_finished_evaluate(short function_index, long thread_index, bool initialize);
void hs_object_create_if_necessary_evaluate(short function_index, long thread_index, bool initialize);
void hs_object_set_facing_evaluate(short function_index, long thread_index, bool initialize);
void hs_object_set_shadowless_evaluate(short function_index, long thread_index, bool initialize);
void hs_object_teleport_ai_evaluate(short function_index, long thread_index, bool initialize);
void hs_object_create_folder_evaluate(short function_index, long thread_index, bool initialize);
void hs_object_destroy_folder_evaluate(short function_index, long thread_index, bool initialize);
void hs_objects_predict_high_evaluate(short function_index, long thread_index, bool initialize);
void hs_objects_predict_low_evaluate(short function_index, long thread_index, bool initialize);
void main_activate_cinematic_zone_evaluate(short function_index, long thread_index, bool initialize);
void main_activate_cinematic_zone_for_debugging_evaluate(short function_index, long thread_index, bool initialize);
void main_deactivate_cinematic_zone_evaluate(short function_index, long thread_index, bool initialize);
void main_noop_evaluate(short function_index, long thread_index, bool initialize);
void main_save_core_evaluate(short function_index, long thread_index, bool initialize);
void main_save_core_name_evaluate(short function_index, long thread_index, bool initialize);
void main_prepare_for_switch_zone_set_evaluate(short function_index, long thread_index, bool initialize);
void hs_object_list_get_element_evaluate(short function_index, long thread_index, bool initialize);
void water_physics_object_float_reset_evaluate(short function_index, long thread_index, bool initialize);
void object_list_count_not_dead_evaluate(short function_index, long thread_index, bool initialize);
void object_set_invalid_for_recycling_evaluate(short function_index, long thread_index, bool initialize);
void object_scripting_set_collision_damage_armor_scale_evaluate(short function_index, long thread_index, bool initialize);
void object_scripting_set_inertia_tensor_scale_evaluate(short function_index, long thread_index, bool initialize);
void player0_set_pitch_evaluate(short function_index, long thread_index, bool initialize);
void player1_set_pitch_evaluate(short function_index, long thread_index, bool initialize);
void player2_set_pitch_evaluate(short function_index, long thread_index, bool initialize);
void player3_set_pitch_evaluate(short function_index, long thread_index, bool initialize);
void player_control_action_test_look_pitch_end_evaluate(short function_index, long thread_index, bool initialize);
void player_control_fade_in_all_input_evaluate(short function_index, long thread_index, bool initialize);
void player_control_fade_out_all_input_evaluate(short function_index, long thread_index, bool initialize);
void unit_scripting_player_lock_gaze_evaluate(short function_index, long thread_index, bool initialize);
void player_control_scale_all_input_evaluate(short function_index, long thread_index, bool initialize);
void player_control_action_test_look_up_begin_evaluate(short function_index, long thread_index, bool initialize);
void player_control_action_test_look_down_begin_evaluate(short function_index, long thread_index, bool initialize);
void unit_scripting_player_unlock_gaze_evaluate(short function_index, long thread_index, bool initialize);
void hs_user_interface_controller_get_last_level_played_evaluate(short function_index, long thread_index, bool initialize);
void terminal_is_being_read_evaluate(short function_index, long thread_index, bool initialize);
void player_weapon_pickup_inhibit_evaluate(short function_index, long thread_index, bool initialize);
void players_set_safe_to_respawn_evaluate(short function_index, long thread_index, bool initialize);
void render_enable_autoexposure_evaluate(short function_index, long thread_index, bool initialize);
void rasterizer_get_current_tiling_configuration_evaluate(short function_index, long thread_index, bool initialize);
void render_animate_exposure_evaluate(short function_index, long thread_index, bool initialize);
void render_animate_exposure_full_evaluate(short function_index, long thread_index, bool initialize);
void render_exposure_set_environment_darken_evaluate(short function_index, long thread_index, bool initialize);
void render_texture_camera_off_evaluate(short function_index, long thread_index, bool initialize);
void render_texture_camera_bink_evaluate(short function_index, long thread_index, bool initialize);
void render_texture_camera_attach_to_object_evaluate(short function_index, long thread_index, bool initialize);
void render_texture_camera_enable_dynamic_lights_evaluate(short function_index, long thread_index, bool initialize);
void render_texture_camera_set_aspect_ratio_evaluate(short function_index, long thread_index, bool initialize);
void render_texture_camera_set_fov_evaluate(short function_index, long thread_index, bool initialize);
void render_texture_camera_set_fov_frame_target_evaluate(short function_index, long thread_index, bool initialize);
void render_texture_camera_position_world_offset_evaluate(short function_index, long thread_index, bool initialize);
void render_texture_camera_set_resolution_evaluate(short function_index, long thread_index, bool initialize);
void scenario_zone_set_index_get_if_fully_activated_evaluate(short function_index, long thread_index, bool initialize);
void scenery_animation_start_at_frame_loop_evaluate(short function_index, long thread_index, bool initialize);
void scripted_camera_set_animation_evaluate(short function_index, long thread_index, bool initialize);
void scripted_camera_set_animation_relative_with_speed_loop_offset_evaluate(short function_index, long thread_index, bool initialize);
void scripted_camera_set_animation_relative_evaluate(short function_index, long thread_index, bool initialize);
void scripted_camera_set_animation_relative_with_speed_loop_evaluate(short function_index, long thread_index, bool initialize);
void scripted_camera_set_animation_relative_with_speed_evaluate(short function_index, long thread_index, bool initialize);
void scripted_camera_set_animation_with_speed_evaluate(short function_index, long thread_index, bool initialize);
void scripted_looping_sound_start_with_effect_evaluate(short function_index, long thread_index, bool initialize);
void cinematic_scripting_stop_music_evaluate(short function_index, long thread_index, bool initialize);
void scripted_sound_new_with_subtitle_evaluate(short function_index, long thread_index, bool initialize);
void sound_set_voice_gain_evaluate(short function_index, long thread_index, bool initialize);
void terminal_was_accessed_evaluate(short function_index, long thread_index, bool initialize);
void terminal_was_completed_evaluate(short function_index, long thread_index, bool initialize);
void unit_play_random_ping_evaluate(short function_index, long thread_index, bool initialize);
void unit_get_current_primary_weapon_evaluate(short function_index, long thread_index, bool initialize);
void unit_scripting_drop_support_weapon_evaluate(short function_index, long thread_index, bool initialize);
void unit_falling_damage_disable_evaluate(short function_index, long thread_index, bool initialize);
void unit_scripting_limit_lipsync_to_mouth_only_evaluate(short function_index, long thread_index, bool initialize);
void unit_scripting_spew_action_evaluate(short function_index, long thread_index, bool initialize);
void object_set_custom_animation_speed_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_player_in_vehicle_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_suppress_activity_termination_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_action_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_action_at_object_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_action_at_player_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_lower_weapon_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_move_towards_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_move_towards2_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_walk_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_shoot_secondary_trigger_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_start_custom_animation2_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_start_custom_animation_death2_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_start_custom_animation_death_evaluate(short function_index, long thread_index, bool initialize);
}

void ai_attach_cs_evaluate(short function_index, long thread_index, bool initialize);
void ai_enter_squad_vehicles_evaluate(short function_index, long thread_index, bool initialize);
void ai_fighting_count_evaluate(short function_index, long thread_index, bool initialize);
void ai_globals_dialogue_enable_evaluate(short function_index, long thread_index, bool initialize);
void ai_globals_get_ai_active_evaluate(short function_index, long thread_index, bool initialize);
void ai_globals_grenades_enabled_evaluate(short function_index, long thread_index, bool initialize);
void ai_globals_set_ai_active_evaluate(short function_index, long thread_index, bool initialize);
void ai_magically_see_evaluate(short function_index, long thread_index, bool initialize);
void ai_magically_see_object_evaluate(short function_index, long thread_index, bool initialize);
void ai_play_line_at_player_evaluate(short function_index, long thread_index, bool initialize);
void ai_play_line_on_object_evaluate(short function_index, long thread_index, bool initialize);
void ai_play_line_on_object_for_team_evaluate(short function_index, long thread_index, bool initialize);
void ai_player_get_vehicle_squad_evaluate(short function_index, long thread_index, bool initialize);
void ai_queue_cs_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_abort_activity_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_allegiance_break_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_allegiance_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_allegiance_remove_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_attach_unit_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_berserk_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_biped_morph_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_braindead_by_unit_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_braindead_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_bring_forward_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_cannot_die_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_combat_status_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_detach_unit_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_disposable_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_erase_all_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_erase_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_exit_vehicle2_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_exit_vehicle_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_flock_definition_set_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_flock_unperch_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_flock_delete_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_force_active_by_unit_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_get_squad_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_get_turret_ai_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_get_unit_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_ignore_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_in_vehicle_count_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_kill_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_kill_multiplayer_cinematic_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_kill_silent_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_kill_silent_multiplayer_cinematic_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_leadership_all_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_leadership_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_living_count_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_living_fraction_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_migrate_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_morph_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_nearest_point_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_nonswarm_count_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_pathfinding_generate_all_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_place2_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_place2_multiplayer_cinematic_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_place_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_place_in_vehicle_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_place_multiplayer_cinematic_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_point_count_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_point_set_get_point_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_prefer_target_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_prefer_target_team_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_random_point_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_renew_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_resurrect_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_set_active_camo_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_set_activity_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_set_blind_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_set_deaf_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_set_task2_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_set_task_condition_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_set_task_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_set_team_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_set_weapon_up_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_squad_migrate_form_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_strength_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_suppress_combat_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_swarm_count_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_task_status_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_teleport_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_teleport_to_starting_location_if_outside_bsp_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_vitality_pinned_evaluate(short function_index, long thread_index, bool initialize);
void ai_scripting_wall_lean_evaluate(short function_index, long thread_index, bool initialize);
void ai_spawn_count_evaluate(short function_index, long thread_index, bool initialize);
void ai_stack_cs_evaluate(short function_index, long thread_index, bool initialize);
void ai_task_count_evaluate(short function_index, long thread_index, bool initialize);
void ai_vehicle_enter2_evaluate(short function_index, long thread_index, bool initialize);
void ai_vehicle_enter_evaluate(short function_index, long thread_index, bool initialize);
void ai_vehicle_enter_immediate2_evaluate(short function_index, long thread_index, bool initialize);
void ai_vehicle_enter_immediate_evaluate(short function_index, long thread_index, bool initialize);
void ai_vehicle_flip_evaluate(short function_index, long thread_index, bool initialize);
void ai_vehicle_get_evaluate(short function_index, long thread_index, bool initialize);
void ai_vehicle_get_from_starting_location_evaluate(short function_index, long thread_index, bool initialize);
void ai_vehicle_overturned_evaluate(short function_index, long thread_index, bool initialize);
void ai_vehicle_reserve_evaluate(short function_index, long thread_index, bool initialize);
void ai_vehicle_reserve_seat_evaluate(short function_index, long thread_index, bool initialize);
void animation_manager_add_preferred_animation_evaluate(short function_index, long thread_index, bool initialize);
void play_bink_movie_from_tag_evaluate(short function_index, long thread_index, bool initialize);
void bink_playback_time_left_hs_ticks_evaluate(short function_index, long thread_index, bool initialize);
void biped_ragdoll_evaluate(short function_index, long thread_index, bool initialize);
void breakable_surfaces_enable_evaluate(short function_index, long thread_index, bool initialize);
void breakable_surfaces_reset_evaluate(short function_index, long thread_index, bool initialize);
void camera_render_main_camera_to_texture_camera_evaluate(short function_index, long thread_index, bool initialize);
void campaign_metagame_award_secondary_skull_evaluate(short function_index, long thread_index, bool initialize);
void campaign_metagame_award_points_evaluate(short function_index, long thread_index, bool initialize);
void chud_scripting_set_fade_evaluate(short function_index, long thread_index, bool initialize);
void chud_scripting_show_crosshair_evaluate(short function_index, long thread_index, bool initialize);
void chud_scripting_show_evaluate(short function_index, long thread_index, bool initialize);
void chud_scripting_show_grenades_evaluate(short function_index, long thread_index, bool initialize);
void chud_scripting_show_messages_evaluate(short function_index, long thread_index, bool initialize);
void chud_scripting_show_motion_sensor_evaluate(short function_index, long thread_index, bool initialize);
void chud_scripting_show_shield_evaluate(short function_index, long thread_index, bool initialize);
void chud_scripting_show_weapon_stats_evaluate(short function_index, long thread_index, bool initialize);
void chud_texture_cam_set_evaluate(short function_index, long thread_index, bool initialize);
void cinematic_camera_set_easing_in_evaluate(short function_index, long thread_index, bool initialize);
void cinematic_camera_set_easing_out_evaluate(short function_index, long thread_index, bool initialize);
void cinematic_create_and_attach_players_weapon_evaluate(short function_index, long thread_index, bool initialize);
void cinematic_destroy_evaluate(short function_index, long thread_index, bool initialize);
void cinematic_move_attached_objects_evaluate(short function_index, long thread_index, bool initialize);
void cinematic_object_create_from_cinematic_scene_evaluate(short function_index, long thread_index, bool initialize);
void cinematic_object_destroy_evaluate(short function_index, long thread_index, bool initialize);
void cinematic_object_get_evaluate(short function_index, long thread_index, bool initialize);
void cinematic_object_get_scenery_evaluate(short function_index, long thread_index, bool initialize);
void cinematic_object_get_unit_evaluate(short function_index, long thread_index, bool initialize);
void cinematic_outro_start_evaluate(short function_index, long thread_index, bool initialize);
void cinematic_scripting_suppress_bsp_object_creation_evaluate(short function_index, long thread_index, bool initialize);
void cinematic_set_active_camera_evaluate(short function_index, long thread_index, bool initialize);
void cinematic_set_early_exit_evaluate(short function_index, long thread_index, bool initialize);
void cinematic_set_evaluate(short function_index, long thread_index, bool initialize);
void cinematic_set_shot_evaluate(short function_index, long thread_index, bool initialize);
void cinematic_set_title_delayed_evaluate(short function_index, long thread_index, bool initialize);
void cinematic_set_title_evaluate(short function_index, long thread_index, bool initialize);
void cinematic_show_letterbox_evaluate(short function_index, long thread_index, bool initialize);
void cinematic_show_letterbox_immediate_evaluate(short function_index, long thread_index, bool initialize);
void cinematic_skip_start_evaluate(short function_index, long thread_index, bool initialize);
void cinematic_skip_stop_evaluate(short function_index, long thread_index, bool initialize);
void cinematic_start_evaluate(short function_index, long thread_index, bool initialize);
void cinematic_stop_evaluate(short function_index, long thread_index, bool initialize);
void cinematic_tag_reference_get_cinematic_evaluate(short function_index, long thread_index, bool initialize);
void cinematic_tag_reference_get_dialogue_evaluate(short function_index, long thread_index, bool initialize);
void cinematic_tag_reference_get_effect_evaluate(short function_index, long thread_index, bool initialize);
void cinematic_tag_reference_get_music_evaluate(short function_index, long thread_index, bool initialize);
void cinematic_tag_reference_get_scene_evaluate(short function_index, long thread_index, bool initialize);
void closed_caption_enable_evaluate(short function_index, long thread_index, bool initialize);
void cs_abort_on_alert_thread_1_evaluate(short function_index, long thread_index, bool initialize);
void cs_abort_on_combat_status_thread_1_evaluate(short function_index, long thread_index, bool initialize);
void cs_abort_on_damage_thread_1_evaluate(short function_index, long thread_index, bool initialize);
void cs_command_script_queued_evaluate(short function_index, long thread_index, bool initialize);
void cs_command_script_running_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_abort_on_alert2_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_abort_on_combat_status2_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_abort_on_damage2_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_abort_on_vehicle_exit2_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_jump_to_point_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_aim_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_aim_object_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_aim_player_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_approach_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_approach_player_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_approach_stop_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_boost_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_crouch2_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_crouch_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_deploy_turret_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_die_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_draw_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_enable_dialogue_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_enable_looking_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_enable_moving_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_enable_pathfinding_failsafe_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_enable_targeting_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_face_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_face_object_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_face_player_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_fly_by2_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_fly_by_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_fly_to2_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_fly_to_and_face2_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_fly_to_and_face_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_fly_to_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_force_combat_status_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_go_by2_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_go_by_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_go_to2_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_go_to_and_face_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_go_to_and_posture_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_go_to_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_go_to_nearest_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_go_to_vehicle2_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_go_to_vehicle_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_grenade_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_ignore_obstacles_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_equipment_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_jump_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_look_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_look_object_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_look_player_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_melee_direction_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_move_in_direction_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_movement_mode_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_moving_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_pause_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_play_line_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_play_sound2_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_play_sound3_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_play_sound_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_player_melee_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_posture_exit_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_posture_set_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_set_pathfinding_radius_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_set_style_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_shoot_at_point_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_shoot_at_target2_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_shoot_at_target_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_smash_direction_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_start_custom_animation2_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_start_custom_animation_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_start_looping_custom_animation2_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_start_looping_custom_animation_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_stop_custom_animation_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_stop_sound_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_stow_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_suppress_dialogue_global_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_swarm_from_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_swarm_to_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_teleport_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_turn_sharpness_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_vehicle_speed_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_vehicle_speed_instantaneous_evaluate(short function_index, long thread_index, bool initialize);
void cs_cs_vocalize_evaluate(short function_index, long thread_index, bool initialize);
void cs_number_queued_evaluate(short function_index, long thread_index, bool initialize);
void cs_running_atom_action_evaluate(short function_index, long thread_index, bool initialize);
void cs_running_atom_dialogue_evaluate(short function_index, long thread_index, bool initialize);
void cs_running_atom_evaluate(short function_index, long thread_index, bool initialize);
void cs_running_atom_movement_evaluate(short function_index, long thread_index, bool initialize);
void device_animate_overlay_evaluate(short function_index, long thread_index, bool initialize);
void device_animate_position_evaluate(short function_index, long thread_index, bool initialize);
void device_closes_automatically_set_evaluate(short function_index, long thread_index, bool initialize);
void device_get_position_evaluate(short function_index, long thread_index, bool initialize);
void device_get_power_evaluate(short function_index, long thread_index, bool initialize);
void device_group_change_only_once_more_set_evaluate(short function_index, long thread_index, bool initialize);
void device_group_get_value_evaluate(short function_index, long thread_index, bool initialize);
void device_group_set_actual_value_evaluate(short function_index, long thread_index, bool initialize);
void device_group_set_desired_value_evaluate(short function_index, long thread_index, bool initialize);
void device_ignore_player_set_evaluate(short function_index, long thread_index, bool initialize);
void device_one_sided_set_evaluate(short function_index, long thread_index, bool initialize);
void device_operates_automatically_set_evaluate(short function_index, long thread_index, bool initialize);
void device_set_actual_position_evaluate(short function_index, long thread_index, bool initialize);
void device_set_desired_position_evaluate(short function_index, long thread_index, bool initialize);
void device_set_never_appears_locked_evaluate(short function_index, long thread_index, bool initialize);
void device_set_overlay_track_evaluate(short function_index, long thread_index, bool initialize);
void device_set_position_track_evaluate(short function_index, long thread_index, bool initialize);
void device_set_power_evaluate(short function_index, long thread_index, bool initialize);
void director_get_camera_third_person_evaluate(short function_index, long thread_index, bool initialize);
void director_script_camera_evaluate(short function_index, long thread_index, bool initialize);
void director_set_camera_third_person_evaluate(short function_index, long thread_index, bool initialize);
void cinematic_object_create_cinematic_anchor_evaluate(short function_index, long thread_index, bool initialize);
void disable_character_ground_adhesion_forces_evaluate(short function_index, long thread_index, bool initialize);
void flock_start_evaluate(short function_index, long thread_index, bool initialize);
void flock_stop_evaluate(short function_index, long thread_index, bool initialize);
void game_all_quiet_evaluate(short function_index, long thread_index, bool initialize);
void game_can_use_flashlights_set_evaluate(short function_index, long thread_index, bool initialize);
void game_coop_player_count_evaluate(short function_index, long thread_index, bool initialize);
void game_difficulty_level_get_evaluate(short function_index, long thread_index, bool initialize);
void game_difficulty_level_get_ignore_easy_evaluate(short function_index, long thread_index, bool initialize);
void game_engine_active_player_count_by_team_evaluate(short function_index, long thread_index, bool initialize);
void game_engine_ai_scripting_allegiance_evaluate(short function_index, long thread_index, bool initialize);
void game_engine_game_won_evaluate(short function_index, long thread_index, bool initialize);
void game_engine_garbage_collect_evaluate(short function_index, long thread_index, bool initialize);
void game_engine_get_game_object_list_evaluate(short function_index, long thread_index, bool initialize);
void game_engine_give_object_ownership_to_team_evaluate(short function_index, long thread_index, bool initialize);
void game_engine_in_round_evaluate(short function_index, long thread_index, bool initialize);
void game_engine_mp_team_allegiance_evaluate(short function_index, long thread_index, bool initialize);
void game_engine_players_by_team_evaluate(short function_index, long thread_index, bool initialize);
void game_engine_respawn_override_timers_evaluate(short function_index, long thread_index, bool initialize);
void game_is_cooperative_evaluate(short function_index, long thread_index, bool initialize);
void game_is_playtest_evaluate(short function_index, long thread_index, bool initialize);
void game_lost_evaluate(short function_index, long thread_index, bool initialize);
void game_pvs_scripted_clear_evaluate(short function_index, long thread_index, bool initialize);
void game_pvs_scripted_set_camera_point_evaluate(short function_index, long thread_index, bool initialize);
void game_pvs_scripted_set_object_evaluate(short function_index, long thread_index, bool initialize);
void game_safe_to_save_evaluate(short function_index, long thread_index, bool initialize);
void game_safe_to_speak_evaluate(short function_index, long thread_index, bool initialize);
void game_save_cancel_evaluate(short function_index, long thread_index, bool initialize);
void game_save_cinematic_skip_evaluate(short function_index, long thread_index, bool initialize);
void game_save_immediate_evaluate(short function_index, long thread_index, bool initialize);
void game_save_no_timeout_evaluate(short function_index, long thread_index, bool initialize);
void game_save_safe_evaluate(short function_index, long thread_index, bool initialize);
void game_saving_evaluate(short function_index, long thread_index, bool initialize);
void game_state_reverted_evaluate(short function_index, long thread_index, bool initialize);
void game_time_get_evaluate(short function_index, long thread_index, bool initialize);
void game_time_set_rate_scale_evaluate(short function_index, long thread_index, bool initialize);
void game_won_evaluate(short function_index, long thread_index, bool initialize);
void garbage_collect_now_evaluate(short function_index, long thread_index, bool initialize);
void garbage_collect_unsafe_evaluate(short function_index, long thread_index, bool initialize);
void global_physics_velocity_frame_set_evaluate(short function_index, long thread_index, bool initialize);
void hs_damage_new_evaluate(short function_index, long thread_index, bool initialize);
void hs_damage_object_effect_evaluate(short function_index, long thread_index, bool initialize);
void hs_damage_object_evaluate(short function_index, long thread_index, bool initialize);
void hs_damage_players_evaluate(short function_index, long thread_index, bool initialize);
void hs_director_set_camera_mode_evaluate(short function_index, long thread_index, bool initialize);
void hs_disable_cinematic_lightmap_shadow_evaluate(short function_index, long thread_index, bool initialize);
void hs_effect_new_at_ai_point_evaluate(short function_index, long thread_index, bool initialize);
void hs_effect_new_evaluate(short function_index, long thread_index, bool initialize);
void hs_effect_new_from_object_marker_evaluate(short function_index, long thread_index, bool initialize);
void hs_effect_new_on_ground_evaluate(short function_index, long thread_index, bool initialize);
void hs_effect_new_random_evaluate(short function_index, long thread_index, bool initialize);
void hs_enable_cinematic_lightmap_shadow_evaluate(short function_index, long thread_index, bool initialize);
void hs_enable_debug_globals_evaluate(short function_index, long thread_index, bool initialize);
void hs_enable_debug_scripting_evaluate(short function_index, long thread_index, bool initialize);
void hs_evaluate_arithmetic(short function_index, long thread_index, bool initialize);
void hs_evaluate_begin(short function_index, long thread_index, bool initialize);
void hs_evaluate_begin_random(short function_index, long thread_index, bool initialize);
void hs_evaluate_equality(short function_index, long thread_index, bool initialize);
void hs_evaluate_if(short function_index, long thread_index, bool initialize);
void hs_evaluate_inequality(short function_index, long thread_index, bool initialize);
void hs_evaluate_inspect(short function_index, long thread_index, bool initialize);
void hs_evaluate_logical(short function_index, long thread_index, bool initialize);
void hs_evaluate_object_cast_up(short function_index, long thread_index, bool initialize);
void hs_evaluate_set(short function_index, long thread_index, bool initialize);
void hs_evaluate_sleep(short function_index, long thread_index, bool initialize);
void hs_evaluate_sleep_forever(short function_index, long thread_index, bool initialize);
void hs_evaluate_sleep_until(short function_index, long thread_index, bool initialize);
void hs_evaluate_wake(short function_index, long thread_index, bool initialize);
void hs_interpolator_evaluate_at_evaluate(short function_index, long thread_index, bool initialize);
void hs_interpolator_evaluate_at_time_delta_evaluate(short function_index, long thread_index, bool initialize);
void hs_interpolator_evaluate_at_time_evaluate(short function_index, long thread_index, bool initialize);
void hs_interpolator_evaluate_at_time_fraction_evaluate(short function_index, long thread_index, bool initialize);
void hs_interpolator_flip_last_interpolator_evaluate(short function_index, long thread_index, bool initialize);
void hs_interpolator_get_current_phase_evaluate(short function_index, long thread_index, bool initialize);
void hs_interpolator_get_current_time_fraction_evaluate(short function_index, long thread_index, bool initialize);
void hs_interpolator_get_current_value_evaluate(short function_index, long thread_index, bool initialize);
void hs_interpolator_get_final_time_evaluate(short function_index, long thread_index, bool initialize);
void hs_interpolator_get_final_value_evaluate(short function_index, long thread_index, bool initialize);
void hs_interpolator_get_start_time_evaluate(short function_index, long thread_index, bool initialize);
void hs_interpolator_get_start_value_evaluate(short function_index, long thread_index, bool initialize);
void hs_interpolator_restart_all_evaluate(short function_index, long thread_index, bool initialize);
void hs_interpolator_restart_evaluate(short function_index, long thread_index, bool initialize);
void hs_interpolator_set_current_value_evaluate(short function_index, long thread_index, bool initialize);
void hs_interpolator_start_evaluate(short function_index, long thread_index, bool initialize);
void hs_interpolator_start_smooth_evaluate(short function_index, long thread_index, bool initialize);
void hs_interpolator_stop_all_evaluate(short function_index, long thread_index, bool initialize);
void hs_interpolator_stop_evaluate(short function_index, long thread_index, bool initialize);
void hs_not_evaluate(short function_index, long thread_index, bool initialize);
void hs_object_create_anew_containing_evaluate(short function_index, long thread_index, bool initialize);
void hs_object_create_anew_evaluate(short function_index, long thread_index, bool initialize);
void hs_object_create_anew_multiplayer_cinematic_evaluate(short function_index, long thread_index, bool initialize);
void hs_object_create_clone_containing_evaluate(short function_index, long thread_index, bool initialize);
void hs_object_create_clone_evaluate(short function_index, long thread_index, bool initialize);
void hs_object_create_clone_multiplayer_cinematic_evaluate(short function_index, long thread_index, bool initialize);
void hs_object_create_containing_evaluate(short function_index, long thread_index, bool initialize);
void hs_object_create_evaluate(short function_index, long thread_index, bool initialize);
void hs_object_create_multiplayer_cinematic_evaluate(short function_index, long thread_index, bool initialize);
void hs_object_destroy_all_evaluate(short function_index, long thread_index, bool initialize);
void hs_object_destroy_all_type_mask_evaluate(short function_index, long thread_index, bool initialize);
void hs_object_destroy_containing_evaluate(short function_index, long thread_index, bool initialize);
void hs_object_destroy_evaluate(short function_index, long thread_index, bool initialize);
void hs_object_hide_evaluate(short function_index, long thread_index, bool initialize);
void zone_set_switch_trigger_volume_enable_evaluate(short function_index, long thread_index, bool initialize);
void hs_object_set_permutation_evaluate(short function_index, long thread_index, bool initialize);
void hs_object_set_region_state_evaluate(short function_index, long thread_index, bool initialize);
void scripted_object_function_set_evaluate(short function_index, long thread_index, bool initialize);
void hs_object_set_shield_evaluate(short function_index, long thread_index, bool initialize);
void hs_object_set_shield_stun_evaluate(short function_index, long thread_index, bool initialize);
void hs_object_set_shield_stun_infinite_evaluate(short function_index, long thread_index, bool initialize);
void hs_object_teleport_evaluate(short function_index, long thread_index, bool initialize);
void hs_objects_can_see_flag_evaluate(short function_index, long thread_index, bool initialize);
void hs_objects_can_see_object_evaluate(short function_index, long thread_index, bool initialize);
void hs_objects_delete_by_definition_evaluate(short function_index, long thread_index, bool initialize);
void hs_objects_distance_to_flag_evaluate(short function_index, long thread_index, bool initialize);
void hs_objects_distance_to_object_evaluate(short function_index, long thread_index, bool initialize);
void hs_pin_evaluate(short function_index, long thread_index, bool initialize);
void hs_players_evaluate(short function_index, long thread_index, bool initialize);
void hs_print_evaluate(short function_index, long thread_index, bool initialize);
void hs_random_range_evaluate(short function_index, long thread_index, bool initialize);
void hs_real_random_range_evaluate(short function_index, long thread_index, bool initialize);
void hs_reset_scripts_evaluate(short function_index, long thread_index, bool initialize);
void hs_script_finished_evaluate(short function_index, long thread_index, bool initialize);
void hs_script_started_evaluate(short function_index, long thread_index, bool initialize);
void hs_scripting_get_executing_thread_index_evaluate(short function_index, long thread_index, bool initialize);
void hs_scripting_kill_all_threads_evaluate(short function_index, long thread_index, bool initialize);
void hs_scripting_kill_running_thread_evaluate(short function_index, long thread_index, bool initialize);
void hs_subtitle_evaluate(short function_index, long thread_index, bool initialize);
void hs_teleport_players_not_in_trigger_volume_evaluate(short function_index, long thread_index, bool initialize);
void hs_trigger_volume_test_objects_all_evaluate(short function_index, long thread_index, bool initialize);
void hs_trigger_volume_test_objects_any_evaluate(short function_index, long thread_index, bool initialize);
void input_feedback_suppress_evaluate(short function_index, long thread_index, bool initialize);
void lights_enable_evaluate(short function_index, long thread_index, bool initialize);
void main_activate_designer_zone_evaluate(short function_index, long thread_index, bool initialize);
void main_deactivate_designer_zone_evaluate(short function_index, long thread_index, bool initialize);
void main_load_core_evaluate(short function_index, long thread_index, bool initialize);
void main_load_core_name_evaluate(short function_index, long thread_index, bool initialize);
void main_reset_map_evaluate(short function_index, long thread_index, bool initialize);
void main_revert_map_scripting_evaluate(short function_index, long thread_index, bool initialize);
void main_switch_bsp_evaluate(short function_index, long thread_index, bool initialize);
void main_switch_zone_set_evaluate(short function_index, long thread_index, bool initialize);
void mover_scripting_set_program_evaluate(short function_index, long thread_index, bool initialize);
void object_at_marker_evaluate(short function_index, long thread_index, bool initialize);
void object_can_take_damage_evaluate(short function_index, long thread_index, bool initialize);
void object_cannot_take_damage_evaluate(short function_index, long thread_index, bool initialize);
void object_cinematic_collision_evaluate(short function_index, long thread_index, bool initialize);
void object_cinematic_lod_evaluate(short function_index, long thread_index, bool initialize);
void object_cinematic_visibility_evaluate(short function_index, long thread_index, bool initialize);
void object_damage_damage_section_evaluate(short function_index, long thread_index, bool initialize);
void object_get_ai_evaluate(short function_index, long thread_index, bool initialize);
void object_list_children_by_definition_evaluate(short function_index, long thread_index, bool initialize);
void object_list_count_evaluate(short function_index, long thread_index, bool initialize);
void game_engine_debug_award_medal_evaluate(short function_index, long thread_index, bool initialize);
void object_list_from_ai_reference_evaluate(short function_index, long thread_index, bool initialize);
void object_model_target_destroyed_evaluate(short function_index, long thread_index, bool initialize);
void object_model_targets_destroyed_evaluate(short function_index, long thread_index, bool initialize);
void object_recycling_system_add_volume_evaluate(short function_index, long thread_index, bool initialize);
void object_scripting_cannot_die_evaluate(short function_index, long thread_index, bool initialize);
void object_scripting_clear_all_function_variables_evaluate(short function_index, long thread_index, bool initialize);
void object_scripting_clear_function_variable_evaluate(short function_index, long thread_index, bool initialize);
void object_scripting_dynamic_simulation_disable_evaluate(short function_index, long thread_index, bool initialize);
void object_scripting_get_health_evaluate(short function_index, long thread_index, bool initialize);
void object_scripting_get_parent_evaluate(short function_index, long thread_index, bool initialize);
void object_scripting_get_shield_evaluate(short function_index, long thread_index, bool initialize);
void object_scripting_set_deleted_when_deactivated_evaluate(short function_index, long thread_index, bool initialize);
void object_scripting_set_function_variable_evaluate(short function_index, long thread_index, bool initialize);
void object_scripting_set_phantom_power_evaluate(short function_index, long thread_index, bool initialize);
void object_scripting_set_physics_evaluate(short function_index, long thread_index, bool initialize);
void object_scripting_set_shield_effect_evaluate(short function_index, long thread_index, bool initialize);
void object_scripting_set_velocity2_evaluate(short function_index, long thread_index, bool initialize);
void object_scripting_set_velocity_evaluate(short function_index, long thread_index, bool initialize);
void object_scripting_vitality_pinned_evaluate(short function_index, long thread_index, bool initialize);
void object_scripting_wake_physics_evaluate(short function_index, long thread_index, bool initialize);
void object_set_always_active_evaluate(short function_index, long thread_index, bool initialize);
void object_set_custom_animations_hold_on_last_frame_evaluate(short function_index, long thread_index, bool initialize);
void object_set_custom_animations_prevent_lipsync_head_movement_evaluate(short function_index, long thread_index, bool initialize);
void object_set_melee_attack_inhibited_evaluate(short function_index, long thread_index, bool initialize);
void object_set_ranged_attack_inhibited_evaluate(short function_index, long thread_index, bool initialize);
void objects_enable_warthog_chaingun_light_evaluate(short function_index, long thread_index, bool initialize);
void objects_scripting_attach_evaluate(short function_index, long thread_index, bool initialize);
void objects_scripting_detach_evaluate(short function_index, long thread_index, bool initialize);
void objects_scripting_set_scale_evaluate(short function_index, long thread_index, bool initialize);
void observer_block_for_one_frame_evaluate(short function_index, long thread_index, bool initialize);
void overlapped_task_toggle_debug_rendering_evaluate(short function_index, long thread_index, bool initialize);
void physics_constants_reset_evaluate(short function_index, long thread_index, bool initialize);
void physics_constants_set_gravity_halo_relative_evaluate(short function_index, long thread_index, bool initialize);
void player0_controller_get_look_invert_evaluate(short function_index, long thread_index, bool initialize);
void player0_controller_set_look_invert_evaluate(short function_index, long thread_index, bool initialize);
void player0_looking_down_evaluate(short function_index, long thread_index, bool initialize);
void player0_looking_up_evaluate(short function_index, long thread_index, bool initialize);
void player_active_camouflage_on_evaluate(short function_index, long thread_index, bool initialize);
void player_control_action_test_accept_evaluate(short function_index, long thread_index, bool initialize);
void player_control_action_test_action_evaluate(short function_index, long thread_index, bool initialize);
void player_control_action_test_back_evaluate(short function_index, long thread_index, bool initialize);
void player_control_action_test_cancel_evaluate(short function_index, long thread_index, bool initialize);
void player_control_action_test_cinematic_skip_evaluate(short function_index, long thread_index, bool initialize);
void player_control_action_test_grenade_trigger_evaluate(short function_index, long thread_index, bool initialize);
void player_control_action_test_jump_evaluate(short function_index, long thread_index, bool initialize);
void player_control_action_test_look_relative_all_directions_evaluate(short function_index, long thread_index, bool initialize);
void player_control_action_test_look_relative_down_evaluate(short function_index, long thread_index, bool initialize);
void player_control_action_test_look_relative_left_evaluate(short function_index, long thread_index, bool initialize);
void player_control_action_test_look_relative_right_evaluate(short function_index, long thread_index, bool initialize);
void player_control_action_test_look_relative_up_evaluate(short function_index, long thread_index, bool initialize);
void player_control_action_test_lookstick_backward_evaluate(short function_index, long thread_index, bool initialize);
void player_control_action_test_lookstick_forward_evaluate(short function_index, long thread_index, bool initialize);
void player_control_action_test_melee_evaluate(short function_index, long thread_index, bool initialize);
void player_control_action_test_move_relative_all_directions_evaluate(short function_index, long thread_index, bool initialize);
void player_control_action_test_primary_trigger_evaluate(short function_index, long thread_index, bool initialize);
void player_control_action_test_reset_evaluate(short function_index, long thread_index, bool initialize);
void player_control_action_test_rotate_grenades_next_evaluate(short function_index, long thread_index, bool initialize);
void player_control_action_test_rotate_weapons_evaluate(short function_index, long thread_index, bool initialize);
void player_control_action_test_start_evaluate(short function_index, long thread_index, bool initialize);
void player_control_action_test_vision_trigger_evaluate(short function_index, long thread_index, bool initialize);
void player_control_action_test_zoom_evaluate(short function_index, long thread_index, bool initialize);
void player_control_unzoom_all_evaluate(short function_index, long thread_index, bool initialize);
void player_flashlight_on_evaluate(short function_index, long thread_index, bool initialize);
void player_input_enable_evaluate(short function_index, long thread_index, bool initialize);
void player_input_mostly_inhibit_evaluate(short function_index, long thread_index, bool initialize);
void player_training_activate_crouch_evaluate(short function_index, long thread_index, bool initialize);
void player_training_activate_flashlight_evaluate(short function_index, long thread_index, bool initialize);
void player_training_activate_jump_evaluate(short function_index, long thread_index, bool initialize);
void player_training_activate_stealth_evaluate(short function_index, long thread_index, bool initialize);
void player_training_enable_scripted_evaluate(short function_index, long thread_index, bool initialize);
void player_training_set_scripted_training_text_evaluate(short function_index, long thread_index, bool initialize);
void player_training_show_scripted_training_text_evaluate(short function_index, long thread_index, bool initialize);
void predict_bink_movie_evaluate(short function_index, long thread_index, bool initialize);
void recorded_animation_get_time_left_for_scripting_evaluate(short function_index, long thread_index, bool initialize);
void recorded_animation_kill_evaluate(short function_index, long thread_index, bool initialize);
void recorded_animation_play_and_delete_evaluate(short function_index, long thread_index, bool initialize);
void recorded_animation_play_and_hover_evaluate(short function_index, long thread_index, bool initialize);
void recorded_animation_play_evaluate(short function_index, long thread_index, bool initialize);
void render_animate_depth_of_field_blur_evaluate(short function_index, long thread_index, bool initialize);
void render_animate_depth_of_field_evaluate(short function_index, long thread_index, bool initialize);
void render_animate_exposure_fade_out_evaluate(short function_index, long thread_index, bool initialize);
void render_autoexposure_instant_evaluate(short function_index, long thread_index, bool initialize);
void render_enable_depth_of_field_evaluate(short function_index, long thread_index, bool initialize);
void render_postprocess_reset_color_tweaking_evaluate(short function_index, long thread_index, bool initialize);
void render_set_depth_of_field_evaluate(short function_index, long thread_index, bool initialize);
void render_texture_camera_on_evaluate(short function_index, long thread_index, bool initialize);
void render_texture_camera_render_mode_evaluate(short function_index, long thread_index, bool initialize);
void render_texture_camera_set_object_marker_evaluate(short function_index, long thread_index, bool initialize);
void render_texture_camera_set_position_evaluate(short function_index, long thread_index, bool initialize);
void render_texture_camera_set_target_evaluate(short function_index, long thread_index, bool initialize);
void render_texture_camera_target_object_evaluate(short function_index, long thread_index, bool initialize);
void runtime_platform_on_target_platform_evaluate(short function_index, long thread_index, bool initialize);
void saved_film_manager_set_playback_game_speed_evaluate(short function_index, long thread_index, bool initialize);
void scenario_active_zone_is_tag_available_evaluate(short function_index, long thread_index, bool initialize);
void scenario_kill_trigger_volume_disable_evaluate(short function_index, long thread_index, bool initialize);
void scenario_kill_trigger_volume_enable_evaluate(short function_index, long thread_index, bool initialize);
void scenario_soft_ceiling_enable_evaluate(short function_index, long thread_index, bool initialize);
void scenario_trigger_volume_return_objects_by_type_evaluate(short function_index, long thread_index, bool initialize);
void scenario_trigger_volume_return_objects_evaluate(short function_index, long thread_index, bool initialize);
void scenario_trigger_volume_test_object_evaluate(short function_index, long thread_index, bool initialize);
void scenario_trigger_volume_test_players_all_evaluate(short function_index, long thread_index, bool initialize);
void scenario_trigger_volume_test_players_evaluate(short function_index, long thread_index, bool initialize);
void scenario_zone_set_index_get_evaluate(short function_index, long thread_index, bool initialize);
void scenery_animation_get_ticks_remaining_for_scripting_evaluate(short function_index, long thread_index, bool initialize);
void scenery_animation_start_at_frame_evaluate(short function_index, long thread_index, bool initialize);
void scenery_animation_start_evaluate(short function_index, long thread_index, bool initialize);
void scenery_animation_start_idle_evaluate(short function_index, long thread_index, bool initialize);
void scenery_animation_start_loop_evaluate(short function_index, long thread_index, bool initialize);
void scenery_animation_start_relative_at_frame_evaluate(short function_index, long thread_index, bool initialize);
void scenery_animation_start_relative_evaluate(short function_index, long thread_index, bool initialize);
void scenery_animation_start_relative_loop_evaluate(short function_index, long thread_index, bool initialize);
void scripted_camera_pan_evaluate(short function_index, long thread_index, bool initialize);
void scripted_camera_set_absolute_evaluate(short function_index, long thread_index, bool initialize);
void cinematic_scripting_create_object_evaluate(short function_index, long thread_index, bool initialize);
void scripted_camera_set_cinematic_evaluate(short function_index, long thread_index, bool initialize);
void scripted_camera_set_cinematic_scene_evaluate(short function_index, long thread_index, bool initialize);
void scripted_camera_set_evaluate(short function_index, long thread_index, bool initialize);
void scripted_camera_set_field_of_view_evaluate(short function_index, long thread_index, bool initialize);
void scripted_camera_set_first_person_evaluate(short function_index, long thread_index, bool initialize);
void scripted_camera_set_pan_evaluate(short function_index, long thread_index, bool initialize);
void scripted_camera_time_in_hs_ticks_evaluate(short function_index, long thread_index, bool initialize);
void scripted_foley_predict_evaluate(short function_index, long thread_index, bool initialize);
void scripted_game_sound_player_effects_set_global_effect_evaluate(short function_index, long thread_index, bool initialize);
void scripted_game_sound_player_effects_set_global_effect_scale_evaluate(short function_index, long thread_index, bool initialize);
void scripted_looping_sound_set_alternate_evaluate(short function_index, long thread_index, bool initialize);
void scripted_looping_sound_set_scale_evaluate(short function_index, long thread_index, bool initialize);
void scripted_looping_sound_start_evaluate(short function_index, long thread_index, bool initialize);
void scripted_looping_sound_stop_evaluate(short function_index, long thread_index, bool initialize);
void scripted_looping_sound_stop_immediately_evaluate(short function_index, long thread_index, bool initialize);
void scripted_player_control_set_camera_control_evaluate(short function_index, long thread_index, bool initialize);
void scripted_player_effect_screen_fade_in_evaluate(short function_index, long thread_index, bool initialize);
void scripted_player_effect_screen_fade_out_evaluate(short function_index, long thread_index, bool initialize);
void scripted_player_effect_set_rotation_evaluate(short function_index, long thread_index, bool initialize);
void scripted_player_effect_set_rumble_evaluate(short function_index, long thread_index, bool initialize);
void scripted_player_effect_set_translation_evaluate(short function_index, long thread_index, bool initialize);
void scripted_player_effect_start_evaluate(short function_index, long thread_index, bool initialize);
void scripted_player_effect_stop_evaluate(short function_index, long thread_index, bool initialize);
void scripted_sound_language_time_explicit_hs_ticks_evaluate(short function_index, long thread_index, bool initialize);
void scripted_sound_mark_as_outro_evaluate(short function_index, long thread_index, bool initialize);
void scripted_sound_new_3d_evaluate(short function_index, long thread_index, bool initialize);
void scripted_sound_new_cutscene_evaluate(short function_index, long thread_index, bool initialize);
void scripted_sound_new_evaluate(short function_index, long thread_index, bool initialize);
void scripted_sound_new_with_effect_evaluate(short function_index, long thread_index, bool initialize);
void scripted_sound_predict_evaluate(short function_index, long thread_index, bool initialize);
void scripted_sound_stop_evaluate(short function_index, long thread_index, bool initialize);
void scripted_sound_time_explicit_hs_ticks_evaluate(short function_index, long thread_index, bool initialize);
void scripted_sound_time_legacy_do_not_use_evaluate(short function_index, long thread_index, bool initialize);
void scripted_sound_trigger_evaluate(short function_index, long thread_index, bool initialize);
void scripting_game_sound_enable_ambience_details_evaluate(short function_index, long thread_index, bool initialize);
void scripting_game_sound_set_global_environment_evaluate(short function_index, long thread_index, bool initialize);
void scripting_game_sound_suppress_ambience_update_on_revert_evaluate(short function_index, long thread_index, bool initialize);
void scripting_gamer_has_achievement_by_name_evaluate(short function_index, long thread_index, bool initialize);
void scripting_grant_achievement_by_name_evaluate(short function_index, long thread_index, bool initialize);
void scripting_sound_class_enable_ducker_evaluate(short function_index, long thread_index, bool initialize);
void scripting_sound_class_set_gain_db_evaluate(short function_index, long thread_index, bool initialize);
void scripting_sound_class_set_gain_evaluate(short function_index, long thread_index, bool initialize);
void unit_add_starting_profile_equipment_evaluate(short function_index, long thread_index, bool initialize);
void unit_custom_animation_at_frame_evaluate(short function_index, long thread_index, bool initialize);
void unit_custom_animation_relative_at_frame_evaluate(short function_index, long thread_index, bool initialize);
void unit_enable_eye_tracking_evaluate(short function_index, long thread_index, bool initialize);
void unit_get_custom_animation_scripting_ticks_remaining_evaluate(short function_index, long thread_index, bool initialize);
void unit_get_team_index_evaluate(short function_index, long thread_index, bool initialize);
void unit_is_playing_custom_animation_evaluate(short function_index, long thread_index, bool initialize);
void unit_kill_evaluate(short function_index, long thread_index, bool initialize);
void unit_kill_silent_evaluate(short function_index, long thread_index, bool initialize);
void unit_scripting_actively_controlled_evaluate(short function_index, long thread_index, bool initialize);
void unit_scripting_aim_without_turning_evaluate(short function_index, long thread_index, bool initialize);
void unit_scripting_board_vehicle_evaluate(short function_index, long thread_index, bool initialize);
void unit_scripting_can_blink_evaluate(short function_index, long thread_index, bool initialize);
void unit_scripting_close_evaluate(short function_index, long thread_index, bool initialize);
void unit_scripting_doesnt_drop_items_evaluate(short function_index, long thread_index, bool initialize);
void unit_scripting_enter_vehicle_evaluate(short function_index, long thread_index, bool initialize);
void unit_scripting_exit_vehicle2_evaluate(short function_index, long thread_index, bool initialize);
void unit_scripting_exit_vehicle_evaluate(short function_index, long thread_index, bool initialize);
void unit_scripting_get_enterable_by_player_evaluate(short function_index, long thread_index, bool initialize);
void unit_scripting_get_grenade_count_evaluate(short function_index, long thread_index, bool initialize);
void unit_scripting_has_any_equipment_evaluate(short function_index, long thread_index, bool initialize);
void unit_scripting_has_equipment_evaluate(short function_index, long thread_index, bool initialize);
void unit_scripting_has_weapon_evaluate(short function_index, long thread_index, bool initialize);
void unit_scripting_has_weapon_readied_evaluate(short function_index, long thread_index, bool initialize);
void unit_scripting_impervious_evaluate(short function_index, long thread_index, bool initialize);
void unit_scripting_in_vehicle_evaluate(short function_index, long thread_index, bool initialize);
void unit_scripting_is_emitting_evaluate(short function_index, long thread_index, bool initialize);
void unit_scripting_lower_weapon_evaluate(short function_index, long thread_index, bool initialize);
void unit_scripting_magic_melee_attack_evaluate(short function_index, long thread_index, bool initialize);
void unit_scripting_object_get_turret_count_evaluate(short function_index, long thread_index, bool initialize);
void unit_scripting_object_get_turret_evaluate(short function_index, long thread_index, bool initialize);
void unit_scripting_open_evaluate(short function_index, long thread_index, bool initialize);
void unit_scripting_raise_weapon_evaluate(short function_index, long thread_index, bool initialize);
void unit_scripting_set_active_camo_evaluate(short function_index, long thread_index, bool initialize);
void unit_scripting_set_animation_mode_evaluate(short function_index, long thread_index, bool initialize);
void unit_scripting_set_current_vitality_evaluate(short function_index, long thread_index, bool initialize);
void unit_scripting_set_emotion_by_name_evaluate(short function_index, long thread_index, bool initialize);
void unit_scripting_set_emotion_evaluate(short function_index, long thread_index, bool initialize);
void unit_scripting_set_enterable_by_player_evaluate(short function_index, long thread_index, bool initialize);
void unit_scripting_set_integrated_flashlight_evaluate(short function_index, long thread_index, bool initialize);
void unit_scripting_set_maximum_vitality_evaluate(short function_index, long thread_index, bool initialize);
void unit_scripting_set_only_takes_damage_from_players_team_bit_evaluate(short function_index, long thread_index, bool initialize);
void unit_scripting_start_user_animation_list_evaluate(short function_index, long thread_index, bool initialize);
void unit_scripting_stop_custom_animation_evaluate(short function_index, long thread_index, bool initialize);
void unit_scripting_suspended_evaluate(short function_index, long thread_index, bool initialize);
void unit_scripting_unit_driver_evaluate(short function_index, long thread_index, bool initialize);
void unit_scripting_unit_gunner_evaluate(short function_index, long thread_index, bool initialize);
void unit_scripting_unit_riders_evaluate(short function_index, long thread_index, bool initialize);
void unit_scripting_vehicle_test_seat_evaluate(short function_index, long thread_index, bool initialize);
void unit_scripting_vehicle_test_seat_list_evaluate(short function_index, long thread_index, bool initialize);
void unit_set_prefer_tight_camera_track_evaluate(short function_index, long thread_index, bool initialize);
void unit_start_user_animation_evaluate(short function_index, long thread_index, bool initialize);
void unit_start_user_animation_loop_evaluate(short function_index, long thread_index, bool initialize);
void unit_start_user_animation_relative_evaluate(short function_index, long thread_index, bool initialize);
void unit_start_user_animation_relative_loop_evaluate(short function_index, long thread_index, bool initialize);
void units_scripting_set_current_vitality_evaluate(short function_index, long thread_index, bool initialize);
void units_scripting_set_maximum_vitality_evaluate(short function_index, long thread_index, bool initialize);
void user_interface_objectives_clear_evaluate(short function_index, long thread_index, bool initialize);
void user_interface_primary_objectives_finish_up_to_evaluate(short function_index, long thread_index, bool initialize);
void user_interface_primary_objectives_show_up_to_evaluate(short function_index, long thread_index, bool initialize);
void user_interface_secondary_objective_finish_evaluate(short function_index, long thread_index, bool initialize);
void user_interface_secondary_objective_make_unavailable_evaluate(short function_index, long thread_index, bool initialize);
void user_interface_secondary_objective_show_evaluate(short function_index, long thread_index, bool initialize);
void vehicle_count_bipeds_killed_evaluate(short function_index, long thread_index, bool initialize);
void vehicle_enable_ghost_effects_evaluate(short function_index, long thread_index, bool initialize);
void vehicle_hover_evaluate(short function_index, long thread_index, bool initialize);
void vehicle_scripting_load_magic_evaluate(short function_index, long thread_index, bool initialize);
void vehicle_scripting_unload_evaluate(short function_index, long thread_index, bool initialize);
void vehicle_set_auto_turret_evaluate(short function_index, long thread_index, bool initialize);
void vs_abort_on_vehicle_exit_thread_1_evaluate(short function_index, long thread_index, bool initialize);
void vs_cast_1_evaluate(short function_index, long thread_index, bool initialize);
void vs_cast_2_evaluate(short function_index, long thread_index, bool initialize);
void vs_cast_3_evaluate(short function_index, long thread_index, bool initialize);
void vs_cast_4_evaluate(short function_index, long thread_index, bool initialize);
void vs_cast_5_evaluate(short function_index, long thread_index, bool initialize);
void vs_cast_6_evaluate(short function_index, long thread_index, bool initialize);
void vs_cast_7_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_abort_on_alert2_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_abort_on_combat_status2_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_abort_on_damage2_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_abort_on_vehicle_exit2_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_jump_to_point_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_aim_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_aim_object_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_aim_player_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_approach_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_approach_player_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_approach_stop_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_boost_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_crouch2_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_crouch_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_deploy_turret_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_die_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_draw_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_enable_dialogue_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_enable_looking_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_enable_moving_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_enable_pathfinding_failsafe_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_enable_targeting_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_face_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_face_object_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_face_player_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_fly_by2_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_fly_by_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_fly_to2_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_fly_to_and_face2_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_fly_to_and_face_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_fly_to_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_force_combat_status_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_go_by2_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_go_by_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_go_to2_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_go_to_and_face_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_go_to_and_posture_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_go_to_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_go_to_nearest_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_go_to_vehicle2_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_go_to_vehicle_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_grenade_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_ignore_obstacles_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_equipment_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_jump_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_look_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_look_object_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_look_player_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_melee_direction_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_move_in_direction_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_movement_mode_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_moving_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_pause_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_play_line_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_play_sound2_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_play_sound3_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_play_sound_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_player_melee_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_posture_exit_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_posture_set_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_set_pathfinding_radius_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_set_style_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_shoot_at_point_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_shoot_at_target2_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_shoot_at_target_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_smash_direction_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_start_custom_animation_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_start_looping_custom_animation2_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_start_looping_custom_animation_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_stop_custom_animation_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_stop_sound_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_stow_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_suppress_dialogue_global_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_swarm_from_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_swarm_to_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_teleport_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_turn_sharpness_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_vehicle_speed_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_vehicle_speed_instantaneous_evaluate(short function_index, long thread_index, bool initialize);
void vs_cs_vocalize_evaluate(short function_index, long thread_index, bool initialize);
void vs_release_all_thread_0_evaluate(short function_index, long thread_index, bool initialize);
void vs_release_thread_1_evaluate(short function_index, long thread_index, bool initialize);
void vs_reserve_thread_2_evaluate(short function_index, long thread_index, bool initialize);
void vs_reserve_thread_3_evaluate(short function_index, long thread_index, bool initialize);
void vs_role_evaluate(short function_index, long thread_index, bool initialize);
void vs_set_cleanup_script_thread_1_evaluate(short function_index, long thread_index, bool initialize);
void weapon_hold_trigger_hs_evaluate(short function_index, long thread_index, bool initialize);

static const s_hs_function_definition_storage<1> k_hs_fn_begin = { _hs_passthrough, FLAG(_hs_function_flag_internal), 0, hs_evaluate_begin, (void *)"<expression(s)>", 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_begin_random = { _hs_passthrough, FLAG(_hs_function_flag_internal), 0, hs_evaluate_begin_random, (void *)"<expression(s)>", 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_if = { _hs_passthrough, FLAG(_hs_function_flag_internal), 0, hs_evaluate_if, (void *)"<boolean> <then> [<else>]", 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_cond = { _hs_passthrough, FLAG(_hs_function_flag_internal), 0, 0, (void *)"(<boolean1> <result1>) [(<boolean2> <result2>) [...]]", 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_set = { _hs_passthrough, FLAG(_hs_function_flag_internal), 0, hs_evaluate_set, (void *)"<variable name> <expression>", 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_and = { _hs_type_boolean, FLAG(_hs_function_flag_internal), 0, hs_evaluate_logical, (void *)"<boolean(s)>", 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_or = { _hs_type_boolean, FLAG(_hs_function_flag_internal), 0, hs_evaluate_logical, (void *)"<boolean(s)>", 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_add = { _hs_type_real, FLAG(_hs_function_flag_internal), 0, hs_evaluate_arithmetic, (void *)"<number(s)>", 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_subtract = { _hs_type_real, FLAG(_hs_function_flag_internal), 0, hs_evaluate_arithmetic, (void *)"<number> <number>", 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_multiply = { _hs_type_real, FLAG(_hs_function_flag_internal), 0, hs_evaluate_arithmetic, (void *)"<number(s)>", 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_divide = { _hs_type_real, FLAG(_hs_function_flag_internal), 0, hs_evaluate_arithmetic, (void *)"<number> <number>", 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_min = { _hs_type_real, FLAG(_hs_function_flag_internal), 0, hs_evaluate_arithmetic, (void *)"<number(s)>", 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_max = { _hs_type_real, FLAG(_hs_function_flag_internal), 0, hs_evaluate_arithmetic, (void *)"<number(s)>", 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_equal = { _hs_type_boolean, FLAG(_hs_function_flag_internal), 0, hs_evaluate_equality, (void *)"<expression> <expression>", 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_not_equal = { _hs_type_boolean, FLAG(_hs_function_flag_internal), 0, hs_evaluate_equality, (void *)"<expression> <expression>", 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_gt = { _hs_type_boolean, FLAG(_hs_function_flag_internal), 0, hs_evaluate_inequality, (void *)"<number> <number>", 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_lt = { _hs_type_boolean, FLAG(_hs_function_flag_internal), 0, hs_evaluate_inequality, (void *)"<number> <number>", 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_gte = { _hs_type_boolean, FLAG(_hs_function_flag_internal), 0, hs_evaluate_inequality, (void *)"<number> <number>", 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_lte = { _hs_type_boolean, FLAG(_hs_function_flag_internal), 0, hs_evaluate_inequality, (void *)"<number> <number>", 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_sleep = { _hs_type_void, FLAG(_hs_function_flag_internal), 0, hs_evaluate_sleep, (void *)"<short> [<script>]", 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_sleep_forever = { _hs_type_void, FLAG(_hs_function_flag_internal), 0, hs_evaluate_sleep_forever, (void *)"[<script>]", 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_sleep_until = { _hs_type_boolean, FLAG(_hs_function_flag_internal), 0, hs_evaluate_sleep_until, (void *)"<boolean> [<short>]", 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_wake = { _hs_type_void, FLAG(_hs_function_flag_internal), 0, hs_evaluate_wake, (void *)"<script name>", 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_inspect = { _hs_type_void, FLAG(_hs_function_flag_internal), 0, hs_evaluate_inspect, (void *)"<expression>", 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_object_to_unit = { _hs_type_unit, FLAG(_hs_function_flag_internal), 0, hs_evaluate_object_cast_up, (void *)"<object>", 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_not_1 = { _hs_type_boolean, 0, 0, hs_not_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<3> k_hs_fn_pin_3 = { _hs_type_real, 0, 0, hs_pin_evaluate, 0, 3, { _hs_type_real, _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_print_1 = { _hs_type_void, 0, 0, hs_print_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_log_print_1 = { _hs_type_void, 0, 0, hs_print_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<2> k_hs_fn_debug_scripting_show_thread_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_string, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_debug_script_thread_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_string, _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_debug_scripting_1 = { _hs_type_void, 0, 0, hs_enable_debug_scripting_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_debug_scripting_globals_1 = { _hs_type_void, 0, 0, hs_enable_debug_globals_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_breakpoint_1 = { _hs_type_void, 0, 0, hs_print_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_kill_active_scripts_0 = { _hs_type_void, 0, 0, hs_scripting_kill_all_threads_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_get_executing_running_thread_0 = { _hs_type_long_integer, 0, 0, hs_scripting_get_executing_thread_index_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_kill_thread_1 = { _hs_type_void, 0, 0, hs_scripting_kill_running_thread_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_script_started_1 = { _hs_type_boolean, 0, 0, hs_script_started_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_script_finished_1 = { _hs_type_boolean, 0, 0, hs_script_finished_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_players_0 = { _hs_type_object_list, 0, 0, hs_players_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_kill_volume_enable_1 = { _hs_type_void, 0, 0, scenario_kill_trigger_volume_enable_evaluate, 0, 1, { _hs_type_trigger_volume } };
static const s_hs_function_definition_storage<1> k_hs_fn_kill_volume_disable_1 = { _hs_type_void, 0, 0, scenario_kill_trigger_volume_disable_evaluate, 0, 1, { _hs_type_trigger_volume } };
static const s_hs_function_definition_storage<2> k_hs_fn_volume_teleport_players_not_inside_2 = { _hs_type_void, 0, 0, hs_teleport_players_not_in_trigger_volume_evaluate, 0, 2, { _hs_type_trigger_volume, _hs_type_cutscene_flag } };
static const s_hs_function_definition_storage<2> k_hs_fn_volume_test_object_2 = { _hs_type_boolean, 0, 0, scenario_trigger_volume_test_object_evaluate, 0, 2, { _hs_type_trigger_volume, _hs_type_object } };
static const s_hs_function_definition_storage<2> k_hs_fn_volume_test_objects_2 = { _hs_type_boolean, 0, 0, hs_trigger_volume_test_objects_any_evaluate, 0, 2, { _hs_type_trigger_volume, _hs_type_object_list } };
static const s_hs_function_definition_storage<2> k_hs_fn_volume_test_objects_all_2 = { _hs_type_boolean, 0, 0, hs_trigger_volume_test_objects_all_evaluate, 0, 2, { _hs_type_trigger_volume, _hs_type_object_list } };
static const s_hs_function_definition_storage<1> k_hs_fn_volume_test_players_1 = { _hs_type_boolean, 0, 0, scenario_trigger_volume_test_players_evaluate, 0, 1, { _hs_type_trigger_volume } };
static const s_hs_function_definition_storage<1> k_hs_fn_volume_test_players_all_1 = { _hs_type_boolean, 0, 0, scenario_trigger_volume_test_players_all_evaluate, 0, 1, { _hs_type_trigger_volume } };
static const s_hs_function_definition_storage<1> k_hs_fn_volume_return_objects_1 = { _hs_type_object_list, 0, 0, scenario_trigger_volume_return_objects_evaluate, 0, 1, { _hs_type_trigger_volume } };
static const s_hs_function_definition_storage<2> k_hs_fn_volume_return_objects_by_type_2 = { _hs_type_object_list, 0, 0, scenario_trigger_volume_return_objects_by_type_evaluate, 0, 2, { _hs_type_trigger_volume, _hs_type_long_integer } };
static const s_hs_function_definition_storage<2> k_hs_fn_zone_set_trigger_volume_enable_2 = { _hs_type_void, 0, 0, zone_set_switch_trigger_volume_enable_evaluate, 0, 2, { _hs_type_string_id, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_list_get_2 = { _hs_type_object, 0, 0, hs_object_list_get_element_evaluate, 0, 2, { _hs_type_object_list, _hs_type_short_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_list_count_1 = { _hs_type_short_integer, 0, 0, object_list_count_evaluate, 0, 1, { _hs_type_object_list } };
static const s_hs_function_definition_storage<1> k_hs_fn_list_count_not_dead_1 = { _hs_type_short_integer, 0, 0, object_list_count_not_dead_evaluate, 0, 1, { _hs_type_object_list } };
static const s_hs_function_definition_storage<2> k_hs_fn_effect_new_2 = { _hs_type_void, 0, 0, hs_effect_new_evaluate, 0, 2, { _hs_type_effect, _hs_type_cutscene_flag } };
static const s_hs_function_definition_storage<2> k_hs_fn_effect_new_random_2 = { _hs_type_void, 0, 0, hs_effect_new_random_evaluate, 0, 2, { _hs_type_effect, _hs_type_point_ref } };
static const s_hs_function_definition_storage<2> k_hs_fn_effect_new_at_ai_point_2 = { _hs_type_void, 0, 0, hs_effect_new_at_ai_point_evaluate, 0, 2, { _hs_type_effect, _hs_type_point_ref } };
static const s_hs_function_definition_storage<3> k_hs_fn_effect_new_on_object_marker_3 = { _hs_type_void, 0, 0, hs_effect_new_from_object_marker_evaluate, 0, 3, { _hs_type_effect, _hs_type_object, _hs_type_string_id } };
static const s_hs_function_definition_storage<2> k_hs_fn_effect_new_on_ground_2 = { _hs_type_void, 0, 0, hs_effect_new_on_ground_evaluate, 0, 2, { _hs_type_effect, _hs_type_object } };
static const s_hs_function_definition_storage<2> k_hs_fn_damage_new_2 = { _hs_type_void, 0, 0, hs_damage_new_evaluate, 0, 2, { _hs_type_damage, _hs_type_cutscene_flag } };
static const s_hs_function_definition_storage<2> k_hs_fn_damage_object_effect_2 = { _hs_type_void, 0, 0, hs_damage_object_effect_evaluate, 0, 2, { _hs_type_damage, _hs_type_object } };
static const s_hs_function_definition_storage<2> k_hs_fn_damage_objects_effect_2 = { _hs_type_void, 0, 0, hs_damage_object_effect_list_evaluate, 0, 2, { _hs_type_damage, _hs_type_object_list } };
static const s_hs_function_definition_storage<3> k_hs_fn_damage_object_3 = { _hs_type_void, 0, 0, hs_damage_object_evaluate, 0, 3, { _hs_type_object, _hs_type_string_id, _hs_type_real } };
static const s_hs_function_definition_storage<3> k_hs_fn_damage_objects_3 = { _hs_type_void, 0, 0, hs_damage_object_list_evaluate, 0, 3, { _hs_type_object_list, _hs_type_string_id, _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_damage_players_1 = { _hs_type_void, 0, 0, hs_damage_players_evaluate, 0, 1, { _hs_type_damage } };
static const s_hs_function_definition_storage<2> k_hs_fn_soft_ceiling_enable_2 = { _hs_type_void, 0, 0, scenario_soft_ceiling_enable_evaluate, 0, 2, { _hs_type_string_id, _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_object_create_1 = { _hs_type_void, 0, 0, hs_object_create_evaluate, 0, 1, { _hs_type_object_name } };
static const s_hs_function_definition_storage<1> k_hs_fn_object_create_clone_1 = { _hs_type_void, 0, 0, hs_object_create_clone_evaluate, 0, 1, { _hs_type_object_name } };
static const s_hs_function_definition_storage<1> k_hs_fn_object_create_anew_1 = { _hs_type_void, 0, 0, hs_object_create_anew_evaluate, 0, 1, { _hs_type_object_name } };
static const s_hs_function_definition_storage<1> k_hs_fn_object_create_if_necessary_1 = { _hs_type_void, 0, 0, hs_object_create_if_necessary_evaluate, 0, 1, { _hs_type_object_name } };
static const s_hs_function_definition_storage<1> k_hs_fn_object_create_containing_1 = { _hs_type_void, 0, 0, hs_object_create_containing_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_object_create_clone_containing_1 = { _hs_type_void, 0, 0, hs_object_create_clone_containing_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_object_create_anew_containing_1 = { _hs_type_void, 0, 0, hs_object_create_anew_containing_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_object_create_folder_1 = { _hs_type_void, 0, 0, hs_object_create_folder_evaluate, 0, 1, { _hs_type_folder } };
static const s_hs_function_definition_storage<1> k_hs_fn_object_destroy_1 = { _hs_type_void, 0, 0, hs_object_destroy_evaluate, 0, 1, { _hs_type_object } };
static const s_hs_function_definition_storage<1> k_hs_fn_object_destroy_containing_1 = { _hs_type_void, 0, 0, hs_object_destroy_containing_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_object_destroy_all_0 = { _hs_type_void, 0, 0, hs_object_destroy_all_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_object_destroy_type_mask_1 = { _hs_type_void, 0, 0, hs_object_destroy_all_type_mask_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_objects_delete_by_definition_1 = { _hs_type_void, 0, 0, hs_objects_delete_by_definition_evaluate, 0, 1, { _hs_type_object_definition } };
static const s_hs_function_definition_storage<1> k_hs_fn_object_destroy_folder_1 = { _hs_type_void, 0, 0, hs_object_destroy_folder_evaluate, 0, 1, { _hs_type_folder } };
static const s_hs_function_definition_storage<2> k_hs_fn_object_hide_2 = { _hs_type_void, 0, 0, hs_object_hide_evaluate, 0, 2, { _hs_type_object, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_object_set_shadowless_2 = { _hs_type_void, 0, 0, hs_object_set_shadowless_evaluate, 0, 2, { _hs_type_object, _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_object_buckling_magnitude_get_1 = { _hs_type_real, 0, 0, hs_object_buckling_magnitude_get_evaluate, 0, 1, { _hs_type_object } };
static const s_hs_function_definition_storage<2> k_hs_fn_object_function_set_2 = { _hs_type_void, 0, 0, scripted_object_function_set_evaluate, 0, 2, { _hs_type_long_integer, _hs_type_real } };
static const s_hs_function_definition_storage<4> k_hs_fn_object_set_function_variable_4 = { _hs_type_void, 0, 0, object_scripting_set_function_variable_evaluate, 0, 4, { _hs_type_object, _hs_type_string_id, _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<2> k_hs_fn_object_clear_function_variable_2 = { _hs_type_void, 0, 0, object_scripting_clear_function_variable_evaluate, 0, 2, { _hs_type_object, _hs_type_string_id } };
static const s_hs_function_definition_storage<1> k_hs_fn_object_clear_all_function_variables_1 = { _hs_type_void, 0, 0, object_scripting_clear_all_function_variables_evaluate, 0, 1, { _hs_type_object } };
static const s_hs_function_definition_storage<2> k_hs_fn_object_dynamic_simulation_disable_2 = { _hs_type_void, 0, 0, object_scripting_dynamic_simulation_disable_evaluate, 0, 2, { _hs_type_object, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_object_set_phantom_power_2 = { _hs_type_void, 0, 0, object_scripting_set_phantom_power_evaluate, 0, 2, { _hs_type_object, _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_object_wake_physics_1 = { _hs_type_void, 0, 0, object_scripting_wake_physics_evaluate, 0, 1, { _hs_type_object } };
static const s_hs_function_definition_storage<2> k_hs_fn_object_set_ranged_attack_inhibited_2 = { _hs_type_void, 0, 0, object_set_ranged_attack_inhibited_evaluate, 0, 2, { _hs_type_object, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_object_set_melee_attack_inhibited_2 = { _hs_type_void, 0, 0, object_set_melee_attack_inhibited_evaluate, 0, 2, { _hs_type_object, _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_objects_dump_memory_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_object_get_health_1 = { _hs_type_real, 0, 0, object_scripting_get_health_evaluate, 0, 1, { _hs_type_object } };
static const s_hs_function_definition_storage<1> k_hs_fn_object_get_shield_1 = { _hs_type_real, 0, 0, object_scripting_get_shield_evaluate, 0, 1, { _hs_type_object } };
static const s_hs_function_definition_storage<3> k_hs_fn_object_set_shield_effect_3 = { _hs_type_void, 0, 0, object_scripting_set_shield_effect_evaluate, 0, 3, { _hs_type_object, _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<2> k_hs_fn_object_set_physics_2 = { _hs_type_void, 0, 0, object_scripting_set_physics_evaluate, 0, 2, { _hs_type_object, _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_object_get_parent_1 = { _hs_type_object, 0, 0, object_scripting_get_parent_evaluate, 0, 1, { _hs_type_object } };
static const s_hs_function_definition_storage<4> k_hs_fn_objects_attach_4 = { _hs_type_void, 0, 0, objects_scripting_attach_evaluate, 0, 4, { _hs_type_object, _hs_type_string_id, _hs_type_object, _hs_type_string_id } };
static const s_hs_function_definition_storage<2> k_hs_fn_object_at_marker_2 = { _hs_type_object, 0, 0, object_at_marker_evaluate, 0, 2, { _hs_type_object, _hs_type_string_id } };
static const s_hs_function_definition_storage<2> k_hs_fn_objects_detach_2 = { _hs_type_void, 0, 0, objects_scripting_detach_evaluate, 0, 2, { _hs_type_object, _hs_type_object } };
static const s_hs_function_definition_storage<3> k_hs_fn_object_set_scale_3 = { _hs_type_void, 0, 0, objects_scripting_set_scale_evaluate, 0, 3, { _hs_type_object, _hs_type_real, _hs_type_short_integer } };
static const s_hs_function_definition_storage<2> k_hs_fn_object_set_velocity_2 = { _hs_type_void, 0, 0, object_scripting_set_velocity_evaluate, 0, 2, { _hs_type_object, _hs_type_real } };
static const s_hs_function_definition_storage<2> k_hs_fn_object_set_inertia_tensor_scale_2 = { _hs_type_void, 0, 0, object_scripting_set_inertia_tensor_scale_evaluate, 0, 2, { _hs_type_object, _hs_type_real } };
static const s_hs_function_definition_storage<2> k_hs_fn_object_set_collision_damage_armor_scale_2 = { _hs_type_void, 0, 0, object_scripting_set_collision_damage_armor_scale_evaluate, 0, 2, { _hs_type_object, _hs_type_real } };
static const s_hs_function_definition_storage<4> k_hs_fn_object_set_velocity_4 = { _hs_type_void, 0, 0, object_scripting_set_velocity2_evaluate, 0, 4, { _hs_type_object, _hs_type_real, _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_object_set_deleted_when_deactivated_1 = { _hs_type_void, 0, 0, object_scripting_set_deleted_when_deactivated_evaluate, 0, 1, { _hs_type_object } };
static const s_hs_function_definition_storage<2> k_hs_fn_object_copy_player_appearance_2 = { _hs_type_void, 0, 0, hs_print_evaluate, 0, 2, { _hs_type_object, _hs_type_long_integer } };
static const s_hs_function_definition_storage<2> k_hs_fn_object_model_target_destroyed_2 = { _hs_type_boolean, 0, 0, object_model_target_destroyed_evaluate, 0, 2, { _hs_type_object, _hs_type_string_id } };
static const s_hs_function_definition_storage<2> k_hs_fn_object_model_targets_destroyed_2 = { _hs_type_short_integer, 0, 0, object_model_targets_destroyed_evaluate, 0, 2, { _hs_type_object, _hs_type_string_id } };
static const s_hs_function_definition_storage<3> k_hs_fn_object_damage_damage_section_3 = { _hs_type_void, 0, 0, object_damage_damage_section_evaluate, 0, 3, { _hs_type_object, _hs_type_string_id, _hs_type_real } };
static const s_hs_function_definition_storage<2> k_hs_fn_object_cannot_die_2 = { _hs_type_void, 0, 0, object_scripting_cannot_die_evaluate, 0, 2, { _hs_type_object, _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_object_vitality_pinned_1 = { _hs_type_boolean, 0, 0, object_scripting_vitality_pinned_evaluate, 0, 1, { _hs_type_object } };
static const s_hs_function_definition_storage<1> k_hs_fn_garbage_collect_now_0 = { _hs_type_void, 0, 0, garbage_collect_now_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_garbage_collect_unsafe_0 = { _hs_type_void, 0, 0, garbage_collect_unsafe_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_garbage_collect_multiplayer_0 = { _hs_type_void, 0, 0, game_engine_garbage_collect_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_object_cannot_take_damage_1 = { _hs_type_void, 0, 0, object_cannot_take_damage_evaluate, 0, 1, { _hs_type_object_list } };
static const s_hs_function_definition_storage<1> k_hs_fn_object_can_take_damage_1 = { _hs_type_void, 0, 0, object_can_take_damage_evaluate, 0, 1, { _hs_type_object_list } };
static const s_hs_function_definition_storage<2> k_hs_fn_object_cinematic_lod_2 = { _hs_type_void, 0, 0, object_cinematic_lod_evaluate, 0, 2, { _hs_type_object, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_object_cinematic_collision_2 = { _hs_type_void, 0, 0, object_cinematic_collision_evaluate, 0, 2, { _hs_type_object, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_object_cinematic_visibility_2 = { _hs_type_void, 0, 0, object_cinematic_visibility_evaluate, 0, 2, { _hs_type_object, _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_objects_predict_1 = { _hs_type_void, 0, 0, hs_objects_predict_high_evaluate, 0, 1, { _hs_type_object_list } };
static const s_hs_function_definition_storage<1> k_hs_fn_objects_predict_high_1 = { _hs_type_void, 0, 0, hs_objects_predict_high_evaluate, 0, 1, { _hs_type_object_list } };
static const s_hs_function_definition_storage<1> k_hs_fn_objects_predict_low_1 = { _hs_type_void, 0, 0, hs_objects_predict_low_evaluate, 0, 1, { _hs_type_object_list } };
static const s_hs_function_definition_storage<1> k_hs_fn_object_type_predict_high_1 = { _hs_type_void, 0, 0, hs_print_evaluate, 0, 1, { _hs_type_object_definition } };
static const s_hs_function_definition_storage<1> k_hs_fn_object_type_predict_low_1 = { _hs_type_void, 0, 0, hs_print_evaluate, 0, 1, { _hs_type_object_definition } };
static const s_hs_function_definition_storage<1> k_hs_fn_object_type_predict_1 = { _hs_type_void, 0, 0, hs_print_evaluate, 0, 1, { _hs_type_object_definition } };
static const s_hs_function_definition_storage<2> k_hs_fn_object_teleport_2 = { _hs_type_void, 0, 0, hs_object_teleport_evaluate, 0, 2, { _hs_type_object, _hs_type_cutscene_flag } };
static const s_hs_function_definition_storage<2> k_hs_fn_object_teleport_to_ai_point_2 = { _hs_type_void, 0, 0, hs_object_teleport_ai_evaluate, 0, 2, { _hs_type_object, _hs_type_point_ref } };
static const s_hs_function_definition_storage<2> k_hs_fn_object_set_facing_2 = { _hs_type_void, 0, 0, hs_object_set_facing_evaluate, 0, 2, { _hs_type_object, _hs_type_cutscene_flag } };
static const s_hs_function_definition_storage<2> k_hs_fn_object_set_shield_2 = { _hs_type_void, 0, 0, hs_object_set_shield_evaluate, 0, 2, { _hs_type_object, _hs_type_real } };
static const s_hs_function_definition_storage<2> k_hs_fn_object_set_shield_stun_2 = { _hs_type_void, 0, 0, hs_object_set_shield_stun_evaluate, 0, 2, { _hs_type_object, _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_object_set_shield_stun_infinite_1 = { _hs_type_void, 0, 0, hs_object_set_shield_stun_infinite_evaluate, 0, 1, { _hs_type_object } };
static const s_hs_function_definition_storage<3> k_hs_fn_object_set_permutation_3 = { _hs_type_void, 0, 0, hs_object_set_permutation_evaluate, 0, 3, { _hs_type_object, _hs_type_string_id, _hs_type_string_id } };
static const s_hs_function_definition_storage<3> k_hs_fn_object_set_region_state_3 = { _hs_type_void, 0, 0, hs_object_set_region_state_evaluate, 0, 3, { _hs_type_object, _hs_type_string_id, _hs_type_enum_model_state } };
static const s_hs_function_definition_storage<3> k_hs_fn_objects_can_see_object_3 = { _hs_type_boolean, 0, 0, hs_objects_can_see_object_evaluate, 0, 3, { _hs_type_object_list, _hs_type_object, _hs_type_real } };
static const s_hs_function_definition_storage<3> k_hs_fn_objects_can_see_flag_3 = { _hs_type_boolean, 0, 0, hs_objects_can_see_flag_evaluate, 0, 3, { _hs_type_object_list, _hs_type_cutscene_flag, _hs_type_real } };
static const s_hs_function_definition_storage<2> k_hs_fn_objects_distance_to_object_2 = { _hs_type_real, 0, 0, hs_objects_distance_to_object_evaluate, 0, 2, { _hs_type_object_list, _hs_type_object } };
static const s_hs_function_definition_storage<2> k_hs_fn_objects_distance_to_flag_2 = { _hs_type_real, 0, 0, hs_objects_distance_to_flag_evaluate, 0, 2, { _hs_type_object_list, _hs_type_cutscene_flag } };
static const s_hs_function_definition_storage<1> k_hs_fn_map_info_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<3> k_hs_fn_position_predict_3 = { _hs_type_void, 0, 0, hs_print_evaluate, 0, 3, { _hs_type_real, _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_shader_predict_1 = { _hs_type_void, 0, 0, hs_print_evaluate, 0, 1, { _hs_type_shader } };
static const s_hs_function_definition_storage<1> k_hs_fn_bitmap_predict_1 = { _hs_type_void, 0, 0, hs_print_evaluate, 0, 1, { _hs_type_bitmap } };
static const s_hs_function_definition_storage<1> k_hs_fn_script_recompile_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_script_doc_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_help_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_game_engine_objects_0 = { _hs_type_object_list, 0, 0, game_engine_get_game_object_list_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<2> k_hs_fn_random_range_2 = { _hs_type_short_integer, 0, 0, hs_random_range_evaluate, 0, 2, { _hs_type_short_integer, _hs_type_short_integer } };
static const s_hs_function_definition_storage<2> k_hs_fn_real_random_range_2 = { _hs_type_real, 0, 0, hs_real_random_range_evaluate, 0, 2, { _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_physics_constants_reset_0 = { _hs_type_void, 0, 0, physics_constants_reset_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_physics_set_gravity_1 = { _hs_type_void, 0, 0, physics_constants_set_gravity_halo_relative_evaluate, 0, 1, { _hs_type_real } };
static const s_hs_function_definition_storage<3> k_hs_fn_physics_set_velocity_frame_3 = { _hs_type_void, 0, 0, global_physics_velocity_frame_set_evaluate, 0, 3, { _hs_type_real, _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_physics_disable_character_ground_adhesion_forces_1 = { _hs_type_void, 0, 0, disable_character_ground_adhesion_forces_evaluate, 0, 1, { _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_havok_debug_start_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<2> k_hs_fn_havok_dump_world_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_string, _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_havok_dump_world_close_movie_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_havok_profile_start_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_havok_profile_stop_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<2> k_hs_fn_havok_profile_range_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_long_integer, _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_havok_reset_allocated_state_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_breakable_surfaces_enable_1 = { _hs_type_void, 0, 0, breakable_surfaces_enable_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_breakable_surfaces_reset_0 = { _hs_type_void, 0, 0, breakable_surfaces_reset_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<2> k_hs_fn_recording_play_2 = { _hs_type_boolean, 0, 0, recorded_animation_play_evaluate, 0, 2, { _hs_type_unit, _hs_type_cutscene_recording } };
static const s_hs_function_definition_storage<2> k_hs_fn_recording_play_and_delete_2 = { _hs_type_boolean, 0, 0, recorded_animation_play_and_delete_evaluate, 0, 2, { _hs_type_unit, _hs_type_cutscene_recording } };
static const s_hs_function_definition_storage<2> k_hs_fn_recording_play_and_hover_2 = { _hs_type_boolean, 0, 0, recorded_animation_play_and_hover_evaluate, 0, 2, { _hs_type_vehicle, _hs_type_cutscene_recording } };
static const s_hs_function_definition_storage<1> k_hs_fn_recording_kill_1 = { _hs_type_void, 0, 0, recorded_animation_kill_evaluate, 0, 1, { _hs_type_unit } };
static const s_hs_function_definition_storage<1> k_hs_fn_recording_time_1 = { _hs_type_short_integer, 0, 0, recorded_animation_get_time_left_for_scripting_evaluate, 0, 1, { _hs_type_unit } };
static const s_hs_function_definition_storage<1> k_hs_fn_render_lights_1 = { _hs_type_boolean, 0, 0, lights_enable_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_print_light_state_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<4> k_hs_fn_render_lights_enable_cinematic_shadow_4 = { _hs_type_void, 0, 0, hs_print_evaluate, 0, 4, { _hs_type_boolean, _hs_type_object, _hs_type_string_id, _hs_type_real } };
static const s_hs_function_definition_storage<3> k_hs_fn_texture_camera_set_object_marker_3 = { _hs_type_void, 0, 0, render_texture_camera_set_object_marker_evaluate, 0, 3, { _hs_type_object, _hs_type_string_id, _hs_type_real } };
static const s_hs_function_definition_storage<3> k_hs_fn_texture_camera_set_position_3 = { _hs_type_void, 0, 0, render_texture_camera_set_position_evaluate, 0, 3, { _hs_type_real, _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<3> k_hs_fn_texture_camera_set_target_3 = { _hs_type_void, 0, 0, render_texture_camera_set_target_evaluate, 0, 3, { _hs_type_real, _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<2> k_hs_fn_texture_camera_attach_to_object_2 = { _hs_type_void, 0, 0, render_texture_camera_attach_to_object_evaluate, 0, 2, { _hs_type_object, _hs_type_string_id } };
static const s_hs_function_definition_storage<2> k_hs_fn_texture_camera_target_object_2 = { _hs_type_void, 0, 0, render_texture_camera_target_object_evaluate, 0, 2, { _hs_type_object, _hs_type_string_id } };
static const s_hs_function_definition_storage<3> k_hs_fn_texture_camera_position_world_offset_3 = { _hs_type_void, 0, 0, render_texture_camera_position_world_offset_evaluate, 0, 3, { _hs_type_real, _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_texture_camera_on_0 = { _hs_type_void, 0, 0, render_texture_camera_on_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_texture_camera_bink_0 = { _hs_type_void, 0, 0, render_texture_camera_bink_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_texture_camera_off_0 = { _hs_type_void, 0, 0, render_texture_camera_off_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_texture_camera_set_aspect_ratio_1 = { _hs_type_void, 0, 0, render_texture_camera_set_aspect_ratio_evaluate, 0, 1, { _hs_type_real } };
static const s_hs_function_definition_storage<2> k_hs_fn_texture_camera_set_resolution_2 = { _hs_type_void, 0, 0, render_texture_camera_set_resolution_evaluate, 0, 2, { _hs_type_long_integer, _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_texture_camera_render_mode_1 = { _hs_type_void, 0, 0, render_texture_camera_render_mode_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_texture_camera_set_fov_1 = { _hs_type_void, 0, 0, render_texture_camera_set_fov_evaluate, 0, 1, { _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_texture_camera_set_fov_frame_target_1 = { _hs_type_void, 0, 0, render_texture_camera_set_fov_frame_target_evaluate, 0, 1, { _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_texture_camera_enable_dynamic_lights_1 = { _hs_type_void, 0, 0, render_texture_camera_enable_dynamic_lights_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_render_debug_texture_camera_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_debug_structure_cluster_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_long_integer, _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_render_debug_structure_cluster_fog_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_render_debug_structure_fog_plane_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_render_debug_structure_fog_plane_infinite_extent_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_render_debug_structure_fog_zone_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_render_debug_structure_fog_zone_floodfill_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_render_debug_structure_all_fog_planes_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_render_debug_structure_all_cluster_errors_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<4> k_hs_fn_render_debug_structure_line_opacity_4 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 4, { _hs_type_real, _hs_type_real, _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<4> k_hs_fn_render_debug_structure_text_opacity_4 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 4, { _hs_type_real, _hs_type_real, _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<4> k_hs_fn_render_debug_structure_opacity_4 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 4, { _hs_type_real, _hs_type_real, _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_render_debug_structure_non_occluded_fog_planes_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_render_debug_query_object_bitmaps_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<2> k_hs_fn_render_debug_query_bsp_resources_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_long_integer, _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_render_debug_query_all_object_resources_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_render_debug_query_d3d_resources_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_render_debug_text_using_simple_font_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_render_postprocess_color_tweaking_reset_0 = { _hs_type_void, 0, 0, render_postprocess_reset_color_tweaking_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<3> k_hs_fn_scenery_animation_start_3 = { _hs_type_void, 0, 0, scenery_animation_start_evaluate, 0, 3, { _hs_type_scenery, _hs_type_animation_graph, _hs_type_string_id } };
static const s_hs_function_definition_storage<3> k_hs_fn_scenery_animation_start_loop_3 = { _hs_type_void, 0, 0, scenery_animation_start_loop_evaluate, 0, 3, { _hs_type_scenery, _hs_type_animation_graph, _hs_type_string_id } };
static const s_hs_function_definition_storage<4> k_hs_fn_scenery_animation_start_relative_4 = { _hs_type_void, 0, 0, scenery_animation_start_relative_evaluate, 0, 4, { _hs_type_scenery, _hs_type_animation_graph, _hs_type_string_id, _hs_type_object } };
static const s_hs_function_definition_storage<4> k_hs_fn_scenery_animation_start_relative_loop_4 = { _hs_type_void, 0, 0, scenery_animation_start_relative_loop_evaluate, 0, 4, { _hs_type_scenery, _hs_type_animation_graph, _hs_type_string_id, _hs_type_object } };
static const s_hs_function_definition_storage<4> k_hs_fn_scenery_animation_start_at_frame_4 = { _hs_type_void, 0, 0, scenery_animation_start_at_frame_evaluate, 0, 4, { _hs_type_scenery, _hs_type_animation_graph, _hs_type_string_id, _hs_type_short_integer } };
static const s_hs_function_definition_storage<5> k_hs_fn_scenery_animation_start_relative_at_frame_5 = { _hs_type_void, 0, 0, scenery_animation_start_relative_at_frame_evaluate, 0, 5, { _hs_type_scenery, _hs_type_animation_graph, _hs_type_string_id, _hs_type_object, _hs_type_short_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_scenery_animation_idle_1 = { _hs_type_void, 0, 0, scenery_animation_start_idle_evaluate, 0, 1, { _hs_type_scenery } };
static const s_hs_function_definition_storage<1> k_hs_fn_scenery_get_animation_time_1 = { _hs_type_short_integer, 0, 0, scenery_animation_get_ticks_remaining_for_scripting_evaluate, 0, 1, { _hs_type_scenery } };
static const s_hs_function_definition_storage<2> k_hs_fn_unit_can_blink_2 = { _hs_type_void, 0, 0, unit_scripting_can_blink_evaluate, 0, 2, { _hs_type_unit, _hs_type_boolean } };
static const s_hs_function_definition_storage<3> k_hs_fn_unit_set_active_camo_3 = { _hs_type_void, 0, 0, unit_scripting_set_active_camo_evaluate, 0, 3, { _hs_type_unit, _hs_type_boolean, _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_unit_open_1 = { _hs_type_void, 0, 0, unit_scripting_open_evaluate, 0, 1, { _hs_type_unit } };
static const s_hs_function_definition_storage<1> k_hs_fn_unit_close_1 = { _hs_type_void, 0, 0, unit_scripting_close_evaluate, 0, 1, { _hs_type_unit } };
static const s_hs_function_definition_storage<1> k_hs_fn_unit_kill_1 = { _hs_type_void, 0, 0, unit_kill_evaluate, 0, 1, { _hs_type_unit } };
static const s_hs_function_definition_storage<1> k_hs_fn_unit_kill_silent_1 = { _hs_type_void, 0, 0, unit_kill_silent_evaluate, 0, 1, { _hs_type_unit } };
static const s_hs_function_definition_storage<1> k_hs_fn_unit_is_emitting_1 = { _hs_type_boolean, 0, 0, unit_scripting_is_emitting_evaluate, 0, 1, { _hs_type_unit } };
static const s_hs_function_definition_storage<1> k_hs_fn_unit_get_custom_animation_time_1 = { _hs_type_short_integer, 0, 0, unit_get_custom_animation_scripting_ticks_remaining_evaluate, 0, 1, { _hs_type_unit } };
static const s_hs_function_definition_storage<1> k_hs_fn_unit_stop_custom_animation_1 = { _hs_type_void, 0, 0, unit_scripting_stop_custom_animation_evaluate, 0, 1, { _hs_type_unit } };
static const s_hs_function_definition_storage<4> k_hs_fn_custom_animation_4 = { _hs_type_boolean, 0, 0, unit_start_user_animation_evaluate, 0, 4, { _hs_type_unit, _hs_type_animation_graph, _hs_type_string_id, _hs_type_boolean } };
static const s_hs_function_definition_storage<4> k_hs_fn_custom_animation_loop_4 = { _hs_type_boolean, 0, 0, unit_start_user_animation_loop_evaluate, 0, 4, { _hs_type_unit, _hs_type_animation_graph, _hs_type_string_id, _hs_type_boolean } };
static const s_hs_function_definition_storage<5> k_hs_fn_custom_animation_relative_5 = { _hs_type_boolean, 0, 0, unit_start_user_animation_relative_evaluate, 0, 5, { _hs_type_unit, _hs_type_animation_graph, _hs_type_string_id, _hs_type_boolean, _hs_type_object } };
static const s_hs_function_definition_storage<5> k_hs_fn_custom_animation_relative_loop_5 = { _hs_type_boolean, 0, 0, unit_start_user_animation_relative_loop_evaluate, 0, 5, { _hs_type_unit, _hs_type_animation_graph, _hs_type_string_id, _hs_type_boolean, _hs_type_object } };
static const s_hs_function_definition_storage<4> k_hs_fn_custom_animation_list_4 = { _hs_type_boolean, 0, 0, unit_scripting_start_user_animation_list_evaluate, 0, 4, { _hs_type_object_list, _hs_type_animation_graph, _hs_type_string_id, _hs_type_boolean } };
static const s_hs_function_definition_storage<5> k_hs_fn_unit_custom_animation_at_frame_5 = { _hs_type_boolean, 0, 0, unit_custom_animation_at_frame_evaluate, 0, 5, { _hs_type_unit, _hs_type_animation_graph, _hs_type_string_id, _hs_type_boolean, _hs_type_short_integer } };
static const s_hs_function_definition_storage<6> k_hs_fn_unit_custom_animation_relative_at_frame_6 = { _hs_type_boolean, 0, 0, unit_custom_animation_relative_at_frame_evaluate, 0, 6, { _hs_type_unit, _hs_type_animation_graph, _hs_type_string_id, _hs_type_string_id, _hs_type_boolean, _hs_type_short_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_unit_is_playing_custom_animation_1 = { _hs_type_boolean, 0, 0, unit_is_playing_custom_animation_evaluate, 0, 1, { _hs_type_unit } };
static const s_hs_function_definition_storage<1> k_hs_fn_object_set_custom_animations_hold_on_last_frame_1 = { _hs_type_void, 0, 0, object_set_custom_animations_hold_on_last_frame_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_object_set_custom_animations_prevent_lipsync_head_movement_1 = { _hs_type_void, 0, 0, object_set_custom_animations_prevent_lipsync_head_movement_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_preferred_animation_list_add_2 = { _hs_type_boolean, 0, 0, animation_manager_add_preferred_animation_evaluate, 0, 2, { _hs_type_object, _hs_type_string_id } };
static const s_hs_function_definition_storage<1> k_hs_fn_preferred_animation_list_clear_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<2> k_hs_fn_unit_set_actively_controlled_2 = { _hs_type_void, 0, 0, unit_scripting_actively_controlled_evaluate, 0, 2, { _hs_type_unit, _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_unit_get_team_index_1 = { _hs_type_short_integer, 0, 0, unit_get_team_index_evaluate, 0, 1, { _hs_type_unit } };
static const s_hs_function_definition_storage<2> k_hs_fn_unit_aim_without_turning_2 = { _hs_type_void, 0, 0, unit_scripting_aim_without_turning_evaluate, 0, 2, { _hs_type_unit, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_unit_set_enterable_by_player_2 = { _hs_type_void, 0, 0, unit_scripting_set_enterable_by_player_evaluate, 0, 2, { _hs_type_unit, _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_unit_get_enterable_by_player_1 = { _hs_type_boolean, 0, 0, unit_scripting_get_enterable_by_player_evaluate, 0, 1, { _hs_type_unit } };
static const s_hs_function_definition_storage<2> k_hs_fn_unit_only_takes_damage_from_players_team_2 = { _hs_type_void, 0, 0, unit_scripting_set_only_takes_damage_from_players_team_bit_evaluate, 0, 2, { _hs_type_unit, _hs_type_boolean } };
static const s_hs_function_definition_storage<3> k_hs_fn_unit_enter_vehicle_3 = { _hs_type_void, 0, 0, unit_scripting_enter_vehicle_evaluate, 0, 3, { _hs_type_unit, _hs_type_vehicle, _hs_type_string_id } };
static const s_hs_function_definition_storage<2> k_hs_fn_unit_falling_damage_disable_2 = { _hs_type_void, 0, 0, unit_falling_damage_disable_evaluate, 0, 2, { _hs_type_unit, _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_object_get_turret_count_1 = { _hs_type_short_integer, 0, 0, unit_scripting_object_get_turret_count_evaluate, 0, 1, { _hs_type_object } };
static const s_hs_function_definition_storage<2> k_hs_fn_object_get_turret_2 = { _hs_type_vehicle, 0, 0, unit_scripting_object_get_turret_evaluate, 0, 2, { _hs_type_object, _hs_type_short_integer } };
static const s_hs_function_definition_storage<2> k_hs_fn_unit_board_vehicle_2 = { _hs_type_void, 0, 0, unit_scripting_board_vehicle_evaluate, 0, 2, { _hs_type_unit, _hs_type_string_id } };
static const s_hs_function_definition_storage<4> k_hs_fn_unit_set_emotion_4 = { _hs_type_void, 0, 0, unit_scripting_set_emotion_evaluate, 0, 4, { _hs_type_unit, _hs_type_long_integer, _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<4> k_hs_fn_unit_set_emotion_by_name_4 = { _hs_type_void, 0, 0, unit_scripting_set_emotion_by_name_evaluate, 0, 4, { _hs_type_unit, _hs_type_string_id, _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<2> k_hs_fn_unit_enable_eye_tracking_2 = { _hs_type_void, 0, 0, unit_enable_eye_tracking_evaluate, 0, 2, { _hs_type_unit, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_unit_set_integrated_flashlight_2 = { _hs_type_void, 0, 0, unit_scripting_set_integrated_flashlight_evaluate, 0, 2, { _hs_type_unit, _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_unit_in_vehicle_1 = { _hs_type_boolean, 0, 0, unit_scripting_in_vehicle_evaluate, 0, 1, { _hs_type_unit } };
static const s_hs_function_definition_storage<3> k_hs_fn_vehicle_test_seat_list_3 = { _hs_type_boolean, 0, 0, unit_scripting_vehicle_test_seat_list_evaluate, 0, 3, { _hs_type_vehicle, _hs_type_string_id, _hs_type_object_list } };
static const s_hs_function_definition_storage<3> k_hs_fn_vehicle_test_seat_3 = { _hs_type_boolean, 0, 0, unit_scripting_vehicle_test_seat_evaluate, 0, 3, { _hs_type_vehicle, _hs_type_string_id, _hs_type_unit } };
static const s_hs_function_definition_storage<2> k_hs_fn_unit_set_prefer_tight_camera_track_2 = { _hs_type_void, 0, 0, unit_set_prefer_tight_camera_track_evaluate, 0, 2, { _hs_type_unit, _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_unit_exit_vehicle_1 = { _hs_type_void, 0, 0, unit_scripting_exit_vehicle_evaluate, 0, 1, { _hs_type_unit } };
static const s_hs_function_definition_storage<2> k_hs_fn_unit_exit_vehicle_2 = { _hs_type_void, 0, 0, unit_scripting_exit_vehicle2_evaluate, 0, 2, { _hs_type_unit, _hs_type_short_integer } };
static const s_hs_function_definition_storage<3> k_hs_fn_unit_set_maximum_vitality_3 = { _hs_type_void, 0, 0, unit_scripting_set_maximum_vitality_evaluate, 0, 3, { _hs_type_unit, _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<3> k_hs_fn_units_set_maximum_vitality_3 = { _hs_type_void, 0, 0, units_scripting_set_maximum_vitality_evaluate, 0, 3, { _hs_type_object_list, _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<3> k_hs_fn_unit_set_current_vitality_3 = { _hs_type_void, 0, 0, unit_scripting_set_current_vitality_evaluate, 0, 3, { _hs_type_unit, _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<3> k_hs_fn_units_set_current_vitality_3 = { _hs_type_void, 0, 0, units_scripting_set_current_vitality_evaluate, 0, 3, { _hs_type_object_list, _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<3> k_hs_fn_vehicle_load_magic_3 = { _hs_type_short_integer, 0, 0, vehicle_scripting_load_magic_evaluate, 0, 3, { _hs_type_object, _hs_type_unit_seat_mapping, _hs_type_object_list } };
static const s_hs_function_definition_storage<2> k_hs_fn_vehicle_unload_2 = { _hs_type_short_integer, 0, 0, vehicle_scripting_unload_evaluate, 0, 2, { _hs_type_object, _hs_type_unit_seat_mapping } };
static const s_hs_function_definition_storage<2> k_hs_fn_unit_set_animation_mode_2 = { _hs_type_void, 0, 0, unit_scripting_set_animation_mode_evaluate, 0, 2, { _hs_type_unit, _hs_type_string_id } };
static const s_hs_function_definition_storage<1> k_hs_fn_magic_melee_attack_0 = { _hs_type_void, 0, 0, unit_scripting_magic_melee_attack_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_vehicle_riders_1 = { _hs_type_object_list, 0, 0, unit_scripting_unit_riders_evaluate, 0, 1, { _hs_type_unit } };
static const s_hs_function_definition_storage<1> k_hs_fn_vehicle_driver_1 = { _hs_type_unit, 0, 0, unit_scripting_unit_driver_evaluate, 0, 1, { _hs_type_unit } };
static const s_hs_function_definition_storage<1> k_hs_fn_vehicle_gunner_1 = { _hs_type_unit, 0, 0, unit_scripting_unit_gunner_evaluate, 0, 1, { _hs_type_unit } };
static const s_hs_function_definition_storage<1> k_hs_fn_unit_get_health_1 = { _hs_type_real, 0, 0, object_scripting_get_health_evaluate, 0, 1, { _hs_type_unit } };
static const s_hs_function_definition_storage<1> k_hs_fn_unit_get_shield_1 = { _hs_type_real, 0, 0, object_scripting_get_shield_evaluate, 0, 1, { _hs_type_unit } };
static const s_hs_function_definition_storage<1> k_hs_fn_unit_get_total_grenade_count_1 = { _hs_type_short_integer, 0, 0, unit_scripting_get_grenade_count_evaluate, 0, 1, { _hs_type_unit } };
static const s_hs_function_definition_storage<2> k_hs_fn_unit_has_weapon_2 = { _hs_type_boolean, 0, 0, unit_scripting_has_weapon_evaluate, 0, 2, { _hs_type_unit, _hs_type_object_definition } };
static const s_hs_function_definition_storage<2> k_hs_fn_unit_has_weapon_readied_2 = { _hs_type_boolean, 0, 0, unit_scripting_has_weapon_readied_evaluate, 0, 2, { _hs_type_unit, _hs_type_object_definition } };
static const s_hs_function_definition_storage<1> k_hs_fn_unit_has_any_equipment_1 = { _hs_type_boolean, 0, 0, unit_scripting_has_any_equipment_evaluate, 0, 1, { _hs_type_unit } };
static const s_hs_function_definition_storage<2> k_hs_fn_unit_has_equipment_2 = { _hs_type_boolean, 0, 0, unit_scripting_has_equipment_evaluate, 0, 2, { _hs_type_unit, _hs_type_object_definition } };
static const s_hs_function_definition_storage<2> k_hs_fn_unit_lower_weapon_2 = { _hs_type_void, 0, 0, unit_scripting_lower_weapon_evaluate, 0, 2, { _hs_type_unit, _hs_type_short_integer } };
static const s_hs_function_definition_storage<2> k_hs_fn_unit_raise_weapon_2 = { _hs_type_void, 0, 0, unit_scripting_raise_weapon_evaluate, 0, 2, { _hs_type_unit, _hs_type_short_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_unit_drop_support_weapon_1 = { _hs_type_void, 0, 0, unit_scripting_drop_support_weapon_evaluate, 0, 1, { _hs_type_unit } };
static const s_hs_function_definition_storage<1> k_hs_fn_unit_spew_action_1 = { _hs_type_void, 0, 0, unit_scripting_spew_action_evaluate, 0, 1, { _hs_type_unit } };
static const s_hs_function_definition_storage<1> k_hs_fn_unit_animation_forced_seat_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string_id } };
static const s_hs_function_definition_storage<1> k_hs_fn_unit_doesnt_drop_items_1 = { _hs_type_void, 0, 0, unit_scripting_doesnt_drop_items_evaluate, 0, 1, { _hs_type_object_list } };
static const s_hs_function_definition_storage<2> k_hs_fn_unit_impervious_2 = { _hs_type_void, 0, 0, unit_scripting_impervious_evaluate, 0, 2, { _hs_type_object_list, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_unit_suspended_2 = { _hs_type_void, 0, 0, unit_scripting_suspended_evaluate, 0, 2, { _hs_type_unit, _hs_type_boolean } };
static const s_hs_function_definition_storage<4> k_hs_fn_unit_add_equipment_4 = { _hs_type_void, 0, 0, unit_add_starting_profile_equipment_evaluate, 0, 4, { _hs_type_unit, _hs_type_starting_profile, _hs_type_boolean, _hs_type_boolean } };
static const s_hs_function_definition_storage<3> k_hs_fn_weapon_hold_trigger_3 = { _hs_type_void, 0, 0, weapon_hold_trigger_hs_evaluate, 0, 3, { _hs_type_weapon, _hs_type_long_integer, _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_weapon_enable_warthog_chaingun_light_1 = { _hs_type_void, 0, 0, objects_enable_warthog_chaingun_light_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_device_set_never_appears_locked_2 = { _hs_type_void, 0, 0, device_set_never_appears_locked_evaluate, 0, 2, { _hs_type_device, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_device_set_power_2 = { _hs_type_void, 0, 0, device_set_power_evaluate, 0, 2, { _hs_type_device, _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_device_get_power_1 = { _hs_type_real, 0, 0, device_get_power_evaluate, 0, 1, { _hs_type_device } };
static const s_hs_function_definition_storage<2> k_hs_fn_device_set_position_2 = { _hs_type_boolean, 0, 0, device_set_desired_position_evaluate, 0, 2, { _hs_type_device, _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_device_get_position_1 = { _hs_type_real, 0, 0, device_get_position_evaluate, 0, 1, { _hs_type_device } };
static const s_hs_function_definition_storage<2> k_hs_fn_device_set_position_immediate_2 = { _hs_type_void, 0, 0, device_set_actual_position_evaluate, 0, 2, { _hs_type_device, _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_device_group_get_1 = { _hs_type_real, 0, 0, device_group_get_value_evaluate, 0, 1, { _hs_type_device_group } };
static const s_hs_function_definition_storage<3> k_hs_fn_device_group_set_3 = { _hs_type_boolean, 0, 0, device_group_set_desired_value_evaluate, 0, 3, { _hs_type_device, _hs_type_device_group, _hs_type_real } };
static const s_hs_function_definition_storage<2> k_hs_fn_device_group_set_immediate_2 = { _hs_type_void, 0, 0, device_group_set_actual_value_evaluate, 0, 2, { _hs_type_device_group, _hs_type_real } };
static const s_hs_function_definition_storage<2> k_hs_fn_device_one_sided_set_2 = { _hs_type_void, 0, 0, device_one_sided_set_evaluate, 0, 2, { _hs_type_device, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_device_ignore_player_set_2 = { _hs_type_void, 0, 0, device_ignore_player_set_evaluate, 0, 2, { _hs_type_device, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_device_operates_automatically_set_2 = { _hs_type_void, 0, 0, device_operates_automatically_set_evaluate, 0, 2, { _hs_type_device, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_device_closes_automatically_set_2 = { _hs_type_void, 0, 0, device_closes_automatically_set_evaluate, 0, 2, { _hs_type_device, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_device_group_change_only_once_more_set_2 = { _hs_type_void, 0, 0, device_group_change_only_once_more_set_evaluate, 0, 2, { _hs_type_device_group, _hs_type_boolean } };
static const s_hs_function_definition_storage<3> k_hs_fn_device_set_position_track_3 = { _hs_type_boolean, 0, 0, device_set_position_track_evaluate, 0, 3, { _hs_type_device, _hs_type_string_id, _hs_type_real } };
static const s_hs_function_definition_storage<2> k_hs_fn_device_set_overlay_track_2 = { _hs_type_boolean, 0, 0, device_set_overlay_track_evaluate, 0, 2, { _hs_type_device, _hs_type_string_id } };
static const s_hs_function_definition_storage<6> k_hs_fn_device_animate_position_6 = { _hs_type_void, 0, 0, device_animate_position_evaluate, 0, 6, { _hs_type_device, _hs_type_real, _hs_type_real, _hs_type_real, _hs_type_real, _hs_type_boolean } };
static const s_hs_function_definition_storage<5> k_hs_fn_device_animate_overlay_5 = { _hs_type_void, 0, 0, device_animate_overlay_evaluate, 0, 5, { _hs_type_device, _hs_type_real, _hs_type_real, _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_cheat_all_powerups_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_cheat_all_weapons_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_cheat_all_vehicles_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_cheat_teleport_to_camera_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_cheat_active_camouflage_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_cheat_active_camouflage_by_player_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_short_integer, _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_cheats_load_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_drop_safe_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_any_tag } };
static const s_hs_function_definition_storage<1> k_hs_fn_drop_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_ai_enable_1 = { _hs_type_void, 0, 0, ai_globals_set_ai_active_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_ai_enabled_0 = { _hs_type_boolean, 0, 0, ai_globals_get_ai_active_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_ai_grenades_1 = { _hs_type_void, 0, 0, ai_globals_grenades_enabled_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_ai_dialogue_enable_1 = { _hs_type_void, 0, 0, ai_globals_dialogue_enable_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_ai_infection_suppress_1 = { _hs_type_void, 0, 0, ai_globals_infection_suppress_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_ai_dialogue_log_reset_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_ai_dialogue_log_dump_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_ai_get_object_1 = { _hs_type_object, 0, 0, ai_scripting_get_unit_evaluate, 0, 1, { _hs_type_ai } };
static const s_hs_function_definition_storage<1> k_hs_fn_ai_get_unit_1 = { _hs_type_unit, 0, 0, ai_scripting_get_unit_evaluate, 0, 1, { _hs_type_ai } };
static const s_hs_function_definition_storage<1> k_hs_fn_ai_get_squad_1 = { _hs_type_ai, 0, 0, ai_scripting_get_squad_evaluate, 0, 1, { _hs_type_ai } };
static const s_hs_function_definition_storage<2> k_hs_fn_ai_get_turret_ai_2 = { _hs_type_ai, 0, 0, ai_scripting_get_turret_ai_evaluate, 0, 2, { _hs_type_ai, _hs_type_short_integer } };
static const s_hs_function_definition_storage<4> k_hs_fn_ai_random_smart_point_4 = { _hs_type_point_ref, 0, 0, ai_scripting_random_point_evaluate, 0, 4, { _hs_type_point_ref, _hs_type_real, _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<2> k_hs_fn_ai_nearest_point_2 = { _hs_type_point_ref, 0, 0, ai_scripting_nearest_point_evaluate, 0, 2, { _hs_type_object, _hs_type_point_ref } };
static const s_hs_function_definition_storage<1> k_hs_fn_ai_get_point_count_1 = { _hs_type_long_integer, 0, 0, ai_scripting_point_count_evaluate, 0, 1, { _hs_type_point_ref } };
static const s_hs_function_definition_storage<2> k_hs_fn_ai_point_set_get_point_2 = { _hs_type_point_ref, 0, 0, ai_scripting_point_set_get_point_evaluate, 0, 2, { _hs_type_point_ref, _hs_type_short_integer } };
static const s_hs_function_definition_storage<2> k_hs_fn_ai_attach_2 = { _hs_type_void, 0, 0, ai_scripting_attach_unit_evaluate, 0, 2, { _hs_type_unit, _hs_type_ai } };
static const s_hs_function_definition_storage<2> k_hs_fn_ai_attach_units_2 = { _hs_type_void, 0, 0, ai_scripting_attach_units_evaluate, 0, 2, { _hs_type_object_list, _hs_type_ai } };
static const s_hs_function_definition_storage<1> k_hs_fn_ai_detach_1 = { _hs_type_void, 0, 0, ai_scripting_detach_unit_evaluate, 0, 1, { _hs_type_unit } };
static const s_hs_function_definition_storage<1> k_hs_fn_ai_detach_units_1 = { _hs_type_void, 0, 0, ai_scripting_detach_units_evaluate, 0, 1, { _hs_type_object_list } };
static const s_hs_function_definition_storage<1> k_hs_fn_ai_place_1 = { _hs_type_void, 0, 0, ai_scripting_place_evaluate, 0, 1, { _hs_type_ai } };
static const s_hs_function_definition_storage<2> k_hs_fn_ai_place_2 = { _hs_type_void, 0, 0, ai_scripting_place2_evaluate, 0, 2, { _hs_type_ai, _hs_type_short_integer } };
static const s_hs_function_definition_storage<2> k_hs_fn_ai_place_in_vehicle_2 = { _hs_type_void, 0, 0, ai_scripting_place_in_vehicle_evaluate, 0, 2, { _hs_type_ai, _hs_type_ai } };
static const s_hs_function_definition_storage<2> k_hs_fn_ai_cannot_die_2 = { _hs_type_void, 0, 0, ai_scripting_cannot_die_evaluate, 0, 2, { _hs_type_ai, _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_ai_vitality_pinned_1 = { _hs_type_boolean, 0, 0, ai_scripting_vitality_pinned_evaluate, 0, 1, { _hs_type_ai } };
static const s_hs_function_definition_storage<1> k_hs_fn_ai_resurrect_1 = { _hs_type_void, 0, 0, ai_scripting_resurrect_evaluate, 0, 1, { _hs_type_object } };
static const s_hs_function_definition_storage<1> k_hs_fn_ai_kill_1 = { _hs_type_void, 0, 0, ai_scripting_kill_evaluate, 0, 1, { _hs_type_ai } };
static const s_hs_function_definition_storage<1> k_hs_fn_ai_kill_silent_1 = { _hs_type_void, 0, 0, ai_scripting_kill_silent_evaluate, 0, 1, { _hs_type_ai } };
static const s_hs_function_definition_storage<1> k_hs_fn_ai_erase_1 = { _hs_type_void, 0, 0, ai_scripting_erase_evaluate, 0, 1, { _hs_type_ai } };
static const s_hs_function_definition_storage<1> k_hs_fn_ai_erase_all_0 = { _hs_type_void, 0, 0, ai_scripting_erase_all_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<2> k_hs_fn_ai_disposable_2 = { _hs_type_void, 0, 0, ai_scripting_disposable_evaluate, 0, 2, { _hs_type_ai, _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_ai_select_1 = { _hs_type_void, 0, 0, hs_print_evaluate, 0, 1, { _hs_type_ai } };
static const s_hs_function_definition_storage<1> k_hs_fn_ai_deselect_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<2> k_hs_fn_ai_set_deaf_2 = { _hs_type_void, 0, 0, ai_scripting_set_deaf_evaluate, 0, 2, { _hs_type_ai, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_ai_set_blind_2 = { _hs_type_void, 0, 0, ai_scripting_set_blind_evaluate, 0, 2, { _hs_type_ai, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_ai_set_weapon_up_2 = { _hs_type_void, 0, 0, ai_scripting_set_weapon_up_evaluate, 0, 2, { _hs_type_ai, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_ai_flood_disperse_2 = { _hs_type_void, 0, 0, ai_scripting_flood_disperse_evaluate, 0, 2, { _hs_type_ai, _hs_type_ai } };
static const s_hs_function_definition_storage<2> k_hs_fn_ai_magically_see_2 = { _hs_type_void, 0, 0, ai_magically_see_evaluate, 0, 2, { _hs_type_ai, _hs_type_ai } };
static const s_hs_function_definition_storage<2> k_hs_fn_ai_magically_see_object_2 = { _hs_type_void, 0, 0, ai_magically_see_object_evaluate, 0, 2, { _hs_type_ai, _hs_type_object } };
static const s_hs_function_definition_storage<2> k_hs_fn_ai_set_active_camo_2 = { _hs_type_void, 0, 0, ai_scripting_set_active_camo_evaluate, 0, 2, { _hs_type_ai, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_ai_suppress_combat_2 = { _hs_type_void, 0, 0, ai_scripting_suppress_combat_evaluate, 0, 2, { _hs_type_ai, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_ai_migrate_2 = { _hs_type_void, 0, 0, ai_scripting_migrate_evaluate, 0, 2, { _hs_type_ai, _hs_type_ai } };
static const s_hs_function_definition_storage<2> k_hs_fn_ai_allegiance_2 = { _hs_type_void, 0, 0, ai_scripting_allegiance_evaluate, 0, 2, { _hs_type_enum_team, _hs_type_enum_team } };
static const s_hs_function_definition_storage<2> k_hs_fn_ai_allegiance_remove_2 = { _hs_type_void, 0, 0, ai_scripting_allegiance_remove_evaluate, 0, 2, { _hs_type_enum_team, _hs_type_enum_team } };
static const s_hs_function_definition_storage<2> k_hs_fn_ai_allegiance_break_2 = { _hs_type_void, 0, 0, ai_scripting_allegiance_break_evaluate, 0, 2, { _hs_type_enum_team, _hs_type_enum_team } };
static const s_hs_function_definition_storage<2> k_hs_fn_ai_braindead_2 = { _hs_type_void, 0, 0, ai_scripting_braindead_evaluate, 0, 2, { _hs_type_ai, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_ai_braindead_by_unit_2 = { _hs_type_void, 0, 0, ai_scripting_braindead_by_unit_evaluate, 0, 2, { _hs_type_object_list, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_ai_disregard_2 = { _hs_type_void, 0, 0, ai_scripting_ignore_evaluate, 0, 2, { _hs_type_object_list, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_ai_prefer_target_2 = { _hs_type_void, 0, 0, ai_scripting_prefer_target_evaluate, 0, 2, { _hs_type_object_list, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_ai_prefer_target_team_2 = { _hs_type_void, 0, 0, ai_scripting_prefer_target_team_evaluate, 0, 2, { _hs_type_ai, _hs_type_enum_team } };
static const s_hs_function_definition_storage<3> k_hs_fn_ai_prefer_target_ai_3 = { _hs_type_void, 0, 0, ai_scripting_prefer_target_ai_evaluate, 0, 3, { _hs_type_ai, _hs_type_ai, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_ai_set_targeting_group_2 = { _hs_type_void, 0, 0, ai_scripting_set_targeting_group_evaluate, 0, 2, { _hs_type_ai, _hs_type_short_integer } };
static const s_hs_function_definition_storage<3> k_hs_fn_ai_set_targeting_group_3 = { _hs_type_void, 0, 0, ai_scripting_set_targeting_group2_evaluate, 0, 3, { _hs_type_ai, _hs_type_short_integer, _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_ai_teleport_to_starting_location_if_outside_bsp_1 = { _hs_type_void, 0, 0, ai_scripting_teleport_to_starting_location_if_outside_bsp_evaluate, 0, 1, { _hs_type_ai } };
static const s_hs_function_definition_storage<2> k_hs_fn_ai_teleport_2 = { _hs_type_void, 0, 0, ai_scripting_teleport_evaluate, 0, 2, { _hs_type_ai, _hs_type_point_ref } };
static const s_hs_function_definition_storage<2> k_hs_fn_ai_bring_forward_2 = { _hs_type_void, 0, 0, ai_scripting_bring_forward_evaluate, 0, 2, { _hs_type_object, _hs_type_real } };
static const s_hs_function_definition_storage<3> k_hs_fn_ai_migrate_form_3 = { _hs_type_short_integer, 0, 0, ai_scripting_squad_migrate_form_evaluate, 0, 3, { _hs_type_ai, _hs_type_ai, _hs_type_short_integer } };
static const s_hs_function_definition_storage<2> k_hs_fn_ai_morph_2 = { _hs_type_boolean, 0, 0, ai_scripting_morph_evaluate, 0, 2, { _hs_type_ai, _hs_type_short_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_biped_morph_1 = { _hs_type_boolean, 0, 0, ai_scripting_biped_morph_evaluate, 0, 1, { _hs_type_object } };
static const s_hs_function_definition_storage<1> k_hs_fn_ai_renew_1 = { _hs_type_void, 0, 0, ai_scripting_renew_evaluate, 0, 1, { _hs_type_ai } };
static const s_hs_function_definition_storage<2> k_hs_fn_ai_force_active_2 = { _hs_type_void, 0, 0, ai_scripting_force_active_evaluate, 0, 2, { _hs_type_ai, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_ai_force_active_by_unit_2 = { _hs_type_void, 0, 0, ai_scripting_force_active_by_unit_evaluate, 0, 2, { _hs_type_unit, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_ai_playfight_2 = { _hs_type_void, 0, 0, hs_print_evaluate, 0, 2, { _hs_type_ai, _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_ai_reconnect_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<2> k_hs_fn_ai_berserk_2 = { _hs_type_void, 0, 0, ai_scripting_berserk_evaluate, 0, 2, { _hs_type_ai, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_ai_set_team_2 = { _hs_type_void, 0, 0, ai_scripting_set_team_evaluate, 0, 2, { _hs_type_ai, _hs_type_enum_team } };
static const s_hs_function_definition_storage<2> k_hs_fn_ai_allow_dormant_2 = { _hs_type_void, 0, 0, hs_print_evaluate, 0, 2, { _hs_type_ai, _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_ai_is_attacking_1 = { _hs_type_boolean, 0, 0, animation_manager_add_preferred_animation_evaluate, 0, 1, { _hs_type_ai } };
static const s_hs_function_definition_storage<1> k_hs_fn_ai_fighting_count_1 = { _hs_type_short_integer, 0, 0, ai_fighting_count_evaluate, 0, 1, { _hs_type_ai } };
static const s_hs_function_definition_storage<1> k_hs_fn_ai_living_count_1 = { _hs_type_short_integer, 0, 0, ai_scripting_living_count_evaluate, 0, 1, { _hs_type_ai } };
static const s_hs_function_definition_storage<1> k_hs_fn_ai_living_fraction_1 = { _hs_type_real, 0, 0, ai_scripting_living_fraction_evaluate, 0, 1, { _hs_type_ai } };
static const s_hs_function_definition_storage<1> k_hs_fn_ai_in_vehicle_count_1 = { _hs_type_short_integer, 0, 0, ai_scripting_in_vehicle_count_evaluate, 0, 1, { _hs_type_ai } };
static const s_hs_function_definition_storage<1> k_hs_fn_ai_body_count_1 = { _hs_type_short_integer, 0, 0, ai_scripting_body_count_evaluate, 0, 1, { _hs_type_ai } };
static const s_hs_function_definition_storage<1> k_hs_fn_ai_strength_1 = { _hs_type_real, 0, 0, ai_scripting_strength_evaluate, 0, 1, { _hs_type_ai } };
static const s_hs_function_definition_storage<1> k_hs_fn_ai_swarm_count_1 = { _hs_type_short_integer, 0, 0, ai_scripting_swarm_count_evaluate, 0, 1, { _hs_type_ai } };
static const s_hs_function_definition_storage<1> k_hs_fn_ai_nonswarm_count_1 = { _hs_type_short_integer, 0, 0, ai_scripting_nonswarm_count_evaluate, 0, 1, { _hs_type_ai } };
static const s_hs_function_definition_storage<1> k_hs_fn_ai_actors_1 = { _hs_type_object_list, 0, 0, object_list_from_ai_reference_evaluate, 0, 1, { _hs_type_ai } };
static const s_hs_function_definition_storage<2> k_hs_fn_ai_allegiance_broken_2 = { _hs_type_boolean, 0, 0, ai_scripting_allegiance_broken_evaluate, 0, 2, { _hs_type_enum_team, _hs_type_enum_team } };
static const s_hs_function_definition_storage<1> k_hs_fn_ai_spawn_count_1 = { _hs_type_short_integer, 0, 0, ai_spawn_count_evaluate, 0, 1, { _hs_type_ai } };
static const s_hs_function_definition_storage<1> k_hs_fn_object_get_ai_1 = { _hs_type_ai, 0, 0, object_get_ai_evaluate, 0, 1, { _hs_type_object } };
static const s_hs_function_definition_storage<4> k_hs_fn_ai_rotate_scenario_4 = { _hs_type_boolean, 0, 0, animation_manager_add_preferred_animation_evaluate, 0, 4, { _hs_type_real, _hs_type_real, _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<3> k_hs_fn_ai_translate_scenario_3 = { _hs_type_boolean, 0, 0, animation_manager_add_preferred_animation_evaluate, 0, 3, { _hs_type_real, _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<3> k_hs_fn_ai_set_task_3 = { _hs_type_boolean, 0, 0, ai_scripting_set_task_evaluate, 0, 3, { _hs_type_ai, _hs_type_string_id, _hs_type_string_id } };
static const s_hs_function_definition_storage<2> k_hs_fn_ai_set_objective_2 = { _hs_type_boolean, 0, 0, ai_scripting_set_task2_evaluate, 0, 2, { _hs_type_ai, _hs_type_string_id } };
static const s_hs_function_definition_storage<1> k_hs_fn_ai_task_status_1 = { _hs_type_short_integer, 0, 0, ai_scripting_task_status_evaluate, 0, 1, { _hs_type_ai } };
static const s_hs_function_definition_storage<2> k_hs_fn_ai_set_task_condition_2 = { _hs_type_boolean, 0, 0, ai_scripting_set_task_condition_evaluate, 0, 2, { _hs_type_ai, _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_ai_leadership_1 = { _hs_type_boolean, 0, 0, ai_scripting_leadership_evaluate, 0, 1, { _hs_type_ai } };
static const s_hs_function_definition_storage<1> k_hs_fn_ai_leadership_all_1 = { _hs_type_boolean, 0, 0, ai_scripting_leadership_all_evaluate, 0, 1, { _hs_type_ai } };
static const s_hs_function_definition_storage<1> k_hs_fn_ai_task_count_1 = { _hs_type_short_integer, 0, 0, ai_task_count_evaluate, 0, 1, { _hs_type_ai } };
static const s_hs_function_definition_storage<1> k_hs_fn_generate_pathfinding_0 = { _hs_type_boolean, 0, 0, ai_scripting_pathfinding_generate_all_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_ai_render_paths_all_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<2> k_hs_fn_ai_activity_set_2 = { _hs_type_void, 0, 0, ai_scripting_set_activity_evaluate, 0, 2, { _hs_type_ai, _hs_type_string_id } };
static const s_hs_function_definition_storage<1> k_hs_fn_ai_activity_abort_1 = { _hs_type_void, 0, 0, ai_scripting_abort_activity_evaluate, 0, 1, { _hs_type_ai } };
static const s_hs_function_definition_storage<1> k_hs_fn_ai_vehicle_get_1 = { _hs_type_vehicle, 0, 0, ai_vehicle_get_evaluate, 0, 1, { _hs_type_ai } };
static const s_hs_function_definition_storage<1> k_hs_fn_ai_vehicle_get_from_starting_location_1 = { _hs_type_vehicle, 0, 0, ai_vehicle_get_from_starting_location_evaluate, 0, 1, { _hs_type_ai } };
static const s_hs_function_definition_storage<3> k_hs_fn_ai_vehicle_reserve_seat_3 = { _hs_type_boolean, 0, 0, ai_vehicle_reserve_seat_evaluate, 0, 3, { _hs_type_vehicle, _hs_type_unit_seat_mapping, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_ai_vehicle_reserve_2 = { _hs_type_boolean, 0, 0, ai_vehicle_reserve_evaluate, 0, 2, { _hs_type_vehicle, _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_ai_player_get_vehicle_squad_1 = { _hs_type_ai, 0, 0, ai_player_get_vehicle_squad_evaluate, 0, 1, { _hs_type_unit } };
static const s_hs_function_definition_storage<1> k_hs_fn_ai_vehicle_count_1 = { _hs_type_short_integer, 0, 0, ai_scripting_vehicle_count_evaluate, 0, 1, { _hs_type_ai } };
static const s_hs_function_definition_storage<1> k_hs_fn_ai_carrying_player_1 = { _hs_type_boolean, 0, 0, ai_scripting_carrying_player_evaluate, 0, 1, { _hs_type_ai } };
static const s_hs_function_definition_storage<1> k_hs_fn_player_in_vehicle_1 = { _hs_type_boolean, 0, 0, ai_scripting_player_in_vehicle_evaluate, 0, 1, { _hs_type_vehicle } };
static const s_hs_function_definition_storage<1> k_hs_fn_ai_player_needs_vehicle_1 = { _hs_type_boolean, 0, 0, ai_scripting_player_needs_vehicle_evaluate, 0, 1, { _hs_type_unit } };
static const s_hs_function_definition_storage<1> k_hs_fn_ai_player_any_needs_vehicle_0 = { _hs_type_boolean, 0, 0, ai_scripting_player_any_needs_vehicle_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<3> k_hs_fn_ai_vehicle_enter_3 = { _hs_type_void, 0, 0, ai_vehicle_enter_evaluate, 0, 3, { _hs_type_ai, _hs_type_unit, _hs_type_unit_seat_mapping } };
static const s_hs_function_definition_storage<2> k_hs_fn_ai_vehicle_enter_2 = { _hs_type_void, 0, 0, ai_vehicle_enter2_evaluate, 0, 2, { _hs_type_ai, _hs_type_unit } };
static const s_hs_function_definition_storage<3> k_hs_fn_ai_vehicle_enter_immediate_3 = { _hs_type_void, 0, 0, ai_vehicle_enter_immediate_evaluate, 0, 3, { _hs_type_ai, _hs_type_unit, _hs_type_unit_seat_mapping } };
static const s_hs_function_definition_storage<2> k_hs_fn_ai_vehicle_enter_immediate_2 = { _hs_type_void, 0, 0, ai_vehicle_enter_immediate2_evaluate, 0, 2, { _hs_type_ai, _hs_type_unit } };
static const s_hs_function_definition_storage<1> k_hs_fn_ai_enter_squad_vehicles_1 = { _hs_type_short_integer, 0, 0, ai_enter_squad_vehicles_evaluate, 0, 1, { _hs_type_ai } };
static const s_hs_function_definition_storage<2> k_hs_fn_ai_vehicle_exit_2 = { _hs_type_void, 0, 0, ai_scripting_exit_vehicle_evaluate, 0, 2, { _hs_type_ai, _hs_type_unit_seat_mapping } };
static const s_hs_function_definition_storage<1> k_hs_fn_ai_vehicle_exit_1 = { _hs_type_void, 0, 0, ai_scripting_exit_vehicle2_evaluate, 0, 1, { _hs_type_ai } };
static const s_hs_function_definition_storage<1> k_hs_fn_vehicle_overturned_1 = { _hs_type_boolean, 0, 0, ai_vehicle_overturned_evaluate, 0, 1, { _hs_type_vehicle } };
static const s_hs_function_definition_storage<1> k_hs_fn_vehicle_flip_1 = { _hs_type_void, 0, 0, ai_vehicle_flip_evaluate, 0, 1, { _hs_type_vehicle } };
static const s_hs_function_definition_storage<1> k_hs_fn_ai_combat_status_1 = { _hs_type_short_integer, 0, 0, ai_scripting_combat_status_evaluate, 0, 1, { _hs_type_ai } };
static const s_hs_function_definition_storage<1> k_hs_fn_flock_start_1 = { _hs_type_boolean, 0, 0, flock_start_evaluate, 0, 1, { _hs_type_string_id } };
static const s_hs_function_definition_storage<1> k_hs_fn_flock_stop_1 = { _hs_type_boolean, 0, 0, flock_stop_evaluate, 0, 1, { _hs_type_string_id } };
static const s_hs_function_definition_storage<1> k_hs_fn_flock_create_1 = { _hs_type_boolean, 0, 0, ai_scripting_flock_create_evaluate, 0, 1, { _hs_type_string_id } };
static const s_hs_function_definition_storage<1> k_hs_fn_flock_delete_1 = { _hs_type_boolean, 0, 0, ai_scripting_flock_delete_evaluate, 0, 1, { _hs_type_string_id } };
static const s_hs_function_definition_storage<2> k_hs_fn_flock_definition_set_2 = { _hs_type_boolean, 0, 0, ai_scripting_flock_definition_set_evaluate, 0, 2, { _hs_type_string_id, _hs_type_any_tag } };
static const s_hs_function_definition_storage<1> k_hs_fn_flock_unperch_1 = { _hs_type_void, 0, 0, ai_scripting_flock_unperch_evaluate, 0, 1, { _hs_type_string_id } };
static const s_hs_function_definition_storage<2> k_hs_fn_drop_ai_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_string, _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_ai_verify_tags_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_ai_wall_lean_1 = { _hs_type_boolean, 0, 0, ai_scripting_wall_lean_evaluate, 0, 1, { _hs_type_ai } };
static const s_hs_function_definition_storage<2> k_hs_fn_ai_play_line_2 = { _hs_type_real, 0, 0, ai_play_line_evaluate, 0, 2, { _hs_type_ai, _hs_type_ai_line } };
static const s_hs_function_definition_storage<2> k_hs_fn_ai_play_line_at_player_2 = { _hs_type_real, 0, 0, ai_play_line_at_player_evaluate, 0, 2, { _hs_type_ai, _hs_type_ai_line } };
static const s_hs_function_definition_storage<2> k_hs_fn_ai_play_line_on_object_2 = { _hs_type_real, 0, 0, ai_play_line_on_object_evaluate, 0, 2, { _hs_type_object, _hs_type_ai_line } };
static const s_hs_function_definition_storage<3> k_hs_fn_ai_play_line_on_object_for_team_3 = { _hs_type_real, 0, 0, ai_play_line_on_object_for_team_evaluate, 0, 3, { _hs_type_object, _hs_type_ai_line, _hs_type_enum_mp_team } };
static const s_hs_function_definition_storage<3> k_hs_fn_ai_play_line_on_point_set_3 = { _hs_type_short_integer, 0, 0, ai_play_line_on_point_set_evaluate, 0, 3, { _hs_type_string_id, _hs_type_point_ref, _hs_type_short_integer } };
static const s_hs_function_definition_storage<4> k_hs_fn_ai_play_line_on_point_set_4 = { _hs_type_short_integer, 0, 0, ai_play_line_on_point_set2_evaluate, 0, 4, { _hs_type_string_id, _hs_type_point_ref, _hs_type_short_integer, _hs_type_string_id } };
static const s_hs_function_definition_storage<1> k_hs_fn_campaign_metagame_time_pause_1 = { _hs_type_void, 0, 0, campaign_metagame_time_pause_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_campaign_metagame_award_points_2 = { _hs_type_void, 0, 0, campaign_metagame_award_points_evaluate, 0, 2, { _hs_type_object, _hs_type_short_integer } };
static const s_hs_function_definition_storage<2> k_hs_fn_campaign_metagame_award_primary_skull_2 = { _hs_type_void, 0, 0, campaign_metagame_award_primary_skull_evaluate, 0, 2, { _hs_type_object, _hs_type_short_integer } };
static const s_hs_function_definition_storage<2> k_hs_fn_campaign_metagame_award_secondary_skull_2 = { _hs_type_void, 0, 0, campaign_metagame_award_secondary_skull_evaluate, 0, 2, { _hs_type_object, _hs_type_short_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_campaign_metagame_enabled_0 = { _hs_type_boolean, 0, 0, campaign_metagame_enabled_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_campaign_is_finished_easy_0 = { _hs_type_boolean, 0, 0, campaign_metagame_is_campaign_finished_easy_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_campaign_is_finished_normal_0 = { _hs_type_boolean, 0, 0, campaign_metagame_is_campaign_finished_normal_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_campaign_is_finished_heroic_0 = { _hs_type_boolean, 0, 0, campaign_metagame_is_campaign_finished_heroic_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_campaign_is_finished_legendary_0 = { _hs_type_boolean, 0, 0, campaign_metagame_is_campaign_finished_legendary_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<2> k_hs_fn_cs_run_command_script_2 = { _hs_type_void, 0, 0, ai_attach_cs_evaluate, 0, 2, { _hs_type_ai, _hs_type_ai_command_script } };
static const s_hs_function_definition_storage<2> k_hs_fn_cs_queue_command_script_2 = { _hs_type_void, 0, 0, ai_queue_cs_evaluate, 0, 2, { _hs_type_ai, _hs_type_ai_command_script } };
static const s_hs_function_definition_storage<2> k_hs_fn_cs_stack_command_script_2 = { _hs_type_void, 0, 0, ai_stack_cs_evaluate, 0, 2, { _hs_type_ai, _hs_type_ai_command_script } };
static const s_hs_function_definition_storage<2> k_hs_fn_vs_reserve_thread_2 = { _hs_type_void, 0, 0, vs_reserve_thread_2_evaluate, 0, 2, { _hs_type_ai, _hs_type_short_integer } };
static const s_hs_function_definition_storage<3> k_hs_fn_vs_reserve_thread_3 = { _hs_type_void, 0, 0, vs_reserve_thread_3_evaluate, 0, 3, { _hs_type_ai, _hs_type_boolean, _hs_type_short_integer } };
static const s_hs_function_definition_storage<4> k_hs_fn_vs_cast_1 = { _hs_type_boolean, 0, 0, vs_cast_1_evaluate, 0, 4, { _hs_type_ai, _hs_type_boolean, _hs_type_short_integer, _hs_type_string_id } };
static const s_hs_function_definition_storage<5> k_hs_fn_vs_cast_2 = { _hs_type_boolean, 0, 0, vs_cast_2_evaluate, 0, 5, { _hs_type_ai, _hs_type_boolean, _hs_type_short_integer, _hs_type_string_id, _hs_type_string_id } };
static const s_hs_function_definition_storage<6> k_hs_fn_vs_cast_3 = { _hs_type_boolean, 0, 0, vs_cast_3_evaluate, 0, 6, { _hs_type_ai, _hs_type_boolean, _hs_type_short_integer, _hs_type_string_id, _hs_type_string_id, _hs_type_string_id } };
static const s_hs_function_definition_storage<7> k_hs_fn_vs_cast_4 = { _hs_type_boolean, 0, 0, vs_cast_4_evaluate, 0, 7, { _hs_type_ai, _hs_type_boolean, _hs_type_short_integer, _hs_type_string_id, _hs_type_string_id, _hs_type_string_id, _hs_type_string_id } };
static const s_hs_function_definition_storage<8> k_hs_fn_vs_cast_5 = { _hs_type_boolean, 0, 0, vs_cast_5_evaluate, 0, 8, { _hs_type_ai, _hs_type_boolean, _hs_type_short_integer, _hs_type_string_id, _hs_type_string_id, _hs_type_string_id, _hs_type_string_id, _hs_type_string_id } };
static const s_hs_function_definition_storage<9> k_hs_fn_vs_cast_6 = { _hs_type_boolean, 0, 0, vs_cast_6_evaluate, 0, 9, { _hs_type_ai, _hs_type_boolean, _hs_type_short_integer, _hs_type_string_id, _hs_type_string_id, _hs_type_string_id, _hs_type_string_id, _hs_type_string_id, _hs_type_string_id } };
static const s_hs_function_definition_storage<10> k_hs_fn_vs_cast_7 = { _hs_type_boolean, 0, 0, vs_cast_7_evaluate, 0, 10, { _hs_type_ai, _hs_type_boolean, _hs_type_short_integer, _hs_type_string_id, _hs_type_string_id, _hs_type_string_id, _hs_type_string_id, _hs_type_string_id, _hs_type_string_id, _hs_type_string_id } };
static const s_hs_function_definition_storage<1> k_hs_fn_vs_role_1 = { _hs_type_ai, 0, 0, vs_role_evaluate, 0, 1, { _hs_type_short_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_vs_abort_on_alert_thread_1 = { _hs_type_void, 0, 0, cs_abort_on_alert_thread_1_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_vs_abort_on_damage_thread_1 = { _hs_type_void, 0, 0, cs_abort_on_damage_thread_1_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_vs_abort_on_combat_status_thread_1 = { _hs_type_void, 0, 0, cs_abort_on_combat_status_thread_1_evaluate, 0, 1, { _hs_type_short_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_vs_abort_on_vehicle_exit_thread_1 = { _hs_type_void, 0, 0, vs_abort_on_vehicle_exit_thread_1_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_cs_abort_on_alert_thread_1 = { _hs_type_void, 0, 0, cs_abort_on_alert_thread_1_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_cs_abort_on_damage_thread_1 = { _hs_type_void, 0, 0, cs_abort_on_damage_thread_1_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_cs_abort_on_combat_status_thread_1 = { _hs_type_void, 0, 0, cs_abort_on_combat_status_thread_1_evaluate, 0, 1, { _hs_type_short_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_cs_abort_on_vehicle_exit_thread_1 = { _hs_type_void, 0, 0, vs_abort_on_vehicle_exit_thread_1_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_cs_abort_on_alert_1 = { _hs_type_void, 0, 0, cs_cs_abort_on_alert2_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_vs_abort_on_alert_1 = { _hs_type_void, 0, 0, vs_cs_abort_on_alert2_evaluate, 0, 2, { _hs_type_ai, _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_cs_abort_on_damage_1 = { _hs_type_void, 0, 0, cs_cs_abort_on_damage2_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_vs_abort_on_damage_1 = { _hs_type_void, 0, 0, vs_cs_abort_on_damage2_evaluate, 0, 2, { _hs_type_ai, _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_cs_abort_on_combat_status_1 = { _hs_type_void, 0, 0, cs_cs_abort_on_combat_status2_evaluate, 0, 1, { _hs_type_short_integer } };
static const s_hs_function_definition_storage<2> k_hs_fn_vs_abort_on_combat_status_1 = { _hs_type_void, 0, 0, vs_cs_abort_on_combat_status2_evaluate, 0, 2, { _hs_type_ai, _hs_type_short_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_cs_abort_on_vehicle_exit_1 = { _hs_type_void, 0, 0, cs_cs_abort_on_vehicle_exit2_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_vs_abort_on_vehicle_exit_1 = { _hs_type_void, 0, 0, vs_cs_abort_on_vehicle_exit2_evaluate, 0, 2, { _hs_type_ai, _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_vs_set_cleanup_script_thread_1 = { _hs_type_void, 0, 0, vs_set_cleanup_script_thread_1_evaluate, 0, 1, { _hs_type_script } };
static const s_hs_function_definition_storage<1> k_hs_fn_vs_release_thread_1 = { _hs_type_void, 0, 0, vs_release_thread_1_evaluate, 0, 1, { _hs_type_ai } };
static const s_hs_function_definition_storage<1> k_hs_fn_vs_release_all_thread_0 = { _hs_type_void, 0, 0, vs_release_all_thread_0_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<2> k_hs_fn_cs_command_script_running_2 = { _hs_type_boolean, 0, 0, cs_command_script_running_evaluate, 0, 2, { _hs_type_ai, _hs_type_ai_command_script } };
static const s_hs_function_definition_storage<2> k_hs_fn_cs_command_script_queued_2 = { _hs_type_boolean, 0, 0, cs_command_script_queued_evaluate, 0, 2, { _hs_type_ai, _hs_type_ai_command_script } };
static const s_hs_function_definition_storage<1> k_hs_fn_cs_number_queued_1 = { _hs_type_short_integer, 0, 0, cs_number_queued_evaluate, 0, 1, { _hs_type_ai } };
static const s_hs_function_definition_storage<1> k_hs_fn_cs_cs_moving_0 = { _hs_type_boolean, 0, 0, cs_cs_moving_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_vs_cs_moving_0 = { _hs_type_boolean, 0, 0, vs_cs_moving_evaluate, 0, 1, { _hs_type_ai } };
static const s_hs_function_definition_storage<1> k_hs_fn_vs_running_atom_1 = { _hs_type_boolean, 0, 0, cs_running_atom_evaluate, 0, 1, { _hs_type_ai } };
static const s_hs_function_definition_storage<1> k_hs_fn_vs_running_atom_movement_1 = { _hs_type_boolean, 0, 0, cs_running_atom_movement_evaluate, 0, 1, { _hs_type_ai } };
static const s_hs_function_definition_storage<1> k_hs_fn_vs_running_atom_action_1 = { _hs_type_boolean, 0, 0, cs_running_atom_action_evaluate, 0, 1, { _hs_type_ai } };
static const s_hs_function_definition_storage<1> k_hs_fn_vs_running_atom_dialogue_1 = { _hs_type_boolean, 0, 0, cs_running_atom_dialogue_evaluate, 0, 1, { _hs_type_ai } };
static const s_hs_function_definition_storage<1> k_hs_fn_cs_fly_to_1 = { _hs_type_void, FLAG(_hs_function_flag_command_script_atom), 0, cs_cs_fly_to_evaluate, 0, 1, { _hs_type_point_ref } };
static const s_hs_function_definition_storage<3> k_hs_fn_vs_fly_to_1 = { _hs_type_void, 0, 0, vs_cs_fly_to_evaluate, 0, 3, { _hs_type_ai, _hs_type_boolean, _hs_type_point_ref } };
static const s_hs_function_definition_storage<2> k_hs_fn_cs_fly_to_2 = { _hs_type_void, FLAG(_hs_function_flag_command_script_atom), 0, cs_cs_fly_to2_evaluate, 0, 2, { _hs_type_point_ref, _hs_type_real } };
static const s_hs_function_definition_storage<4> k_hs_fn_vs_fly_to_2 = { _hs_type_void, 0, 0, vs_cs_fly_to2_evaluate, 0, 4, { _hs_type_ai, _hs_type_boolean, _hs_type_point_ref, _hs_type_real } };
static const s_hs_function_definition_storage<2> k_hs_fn_cs_fly_to_and_face_2 = { _hs_type_void, FLAG(_hs_function_flag_command_script_atom), 0, cs_cs_fly_to_and_face_evaluate, 0, 2, { _hs_type_point_ref, _hs_type_point_ref } };
static const s_hs_function_definition_storage<4> k_hs_fn_vs_fly_to_and_face_2 = { _hs_type_void, 0, 0, vs_cs_fly_to_and_face_evaluate, 0, 4, { _hs_type_ai, _hs_type_boolean, _hs_type_point_ref, _hs_type_point_ref } };
static const s_hs_function_definition_storage<3> k_hs_fn_cs_fly_to_and_face_3 = { _hs_type_void, FLAG(_hs_function_flag_command_script_atom), 0, cs_cs_fly_to_and_face2_evaluate, 0, 3, { _hs_type_point_ref, _hs_type_point_ref, _hs_type_real } };
static const s_hs_function_definition_storage<5> k_hs_fn_vs_fly_to_and_face_3 = { _hs_type_void, 0, 0, vs_cs_fly_to_and_face2_evaluate, 0, 5, { _hs_type_ai, _hs_type_boolean, _hs_type_point_ref, _hs_type_point_ref, _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_cs_fly_by_1 = { _hs_type_void, FLAG(_hs_function_flag_command_script_atom), 0, cs_cs_fly_by_evaluate, 0, 1, { _hs_type_point_ref } };
static const s_hs_function_definition_storage<3> k_hs_fn_vs_fly_by_1 = { _hs_type_void, 0, 0, vs_cs_fly_by_evaluate, 0, 3, { _hs_type_ai, _hs_type_boolean, _hs_type_point_ref } };
static const s_hs_function_definition_storage<2> k_hs_fn_cs_fly_by_2 = { _hs_type_void, FLAG(_hs_function_flag_command_script_atom), 0, cs_cs_fly_by2_evaluate, 0, 2, { _hs_type_point_ref, _hs_type_real } };
static const s_hs_function_definition_storage<4> k_hs_fn_vs_fly_by_2 = { _hs_type_void, 0, 0, vs_cs_fly_by2_evaluate, 0, 4, { _hs_type_ai, _hs_type_boolean, _hs_type_point_ref, _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_cs_go_to_1 = { _hs_type_void, FLAG(_hs_function_flag_command_script_atom), 0, cs_cs_go_to_evaluate, 0, 1, { _hs_type_point_ref } };
static const s_hs_function_definition_storage<3> k_hs_fn_vs_go_to_1 = { _hs_type_void, 0, 0, vs_cs_go_to_evaluate, 0, 3, { _hs_type_ai, _hs_type_boolean, _hs_type_point_ref } };
static const s_hs_function_definition_storage<2> k_hs_fn_cs_go_to_2 = { _hs_type_void, FLAG(_hs_function_flag_command_script_atom), 0, cs_cs_go_to2_evaluate, 0, 2, { _hs_type_point_ref, _hs_type_real } };
static const s_hs_function_definition_storage<4> k_hs_fn_vs_go_to_2 = { _hs_type_void, 0, 0, vs_cs_go_to2_evaluate, 0, 4, { _hs_type_ai, _hs_type_boolean, _hs_type_point_ref, _hs_type_real } };
static const s_hs_function_definition_storage<2> k_hs_fn_cs_go_by_2 = { _hs_type_void, FLAG(_hs_function_flag_command_script_atom), 0, cs_cs_go_by_evaluate, 0, 2, { _hs_type_point_ref, _hs_type_point_ref } };
static const s_hs_function_definition_storage<4> k_hs_fn_vs_go_by_2 = { _hs_type_void, 0, 0, vs_cs_go_by_evaluate, 0, 4, { _hs_type_ai, _hs_type_boolean, _hs_type_point_ref, _hs_type_point_ref } };
static const s_hs_function_definition_storage<3> k_hs_fn_cs_go_by_3 = { _hs_type_void, FLAG(_hs_function_flag_command_script_atom), 0, cs_cs_go_by2_evaluate, 0, 3, { _hs_type_point_ref, _hs_type_point_ref, _hs_type_real } };
static const s_hs_function_definition_storage<5> k_hs_fn_vs_go_by_3 = { _hs_type_void, 0, 0, vs_cs_go_by2_evaluate, 0, 5, { _hs_type_ai, _hs_type_boolean, _hs_type_point_ref, _hs_type_point_ref, _hs_type_real } };
static const s_hs_function_definition_storage<2> k_hs_fn_cs_go_to_and_face_2 = { _hs_type_void, FLAG(_hs_function_flag_command_script_atom), 0, cs_cs_go_to_and_face_evaluate, 0, 2, { _hs_type_point_ref, _hs_type_point_ref } };
static const s_hs_function_definition_storage<4> k_hs_fn_vs_go_to_and_face_2 = { _hs_type_void, 0, 0, vs_cs_go_to_and_face_evaluate, 0, 4, { _hs_type_ai, _hs_type_boolean, _hs_type_point_ref, _hs_type_point_ref } };
static const s_hs_function_definition_storage<2> k_hs_fn_cs_go_to_and_posture_2 = { _hs_type_void, FLAG(_hs_function_flag_command_script_atom), 0, cs_cs_go_to_and_posture_evaluate, 0, 2, { _hs_type_point_ref, _hs_type_string_id } };
static const s_hs_function_definition_storage<4> k_hs_fn_vs_go_to_and_posture_2 = { _hs_type_void, 0, 0, vs_cs_go_to_and_posture_evaluate, 0, 4, { _hs_type_ai, _hs_type_boolean, _hs_type_point_ref, _hs_type_string_id } };
static const s_hs_function_definition_storage<1> k_hs_fn_cs_go_to_nearest_1 = { _hs_type_void, FLAG(_hs_function_flag_command_script_atom), 0, cs_cs_go_to_nearest_evaluate, 0, 1, { _hs_type_point_ref } };
static const s_hs_function_definition_storage<3> k_hs_fn_vs_go_to_nearest_1 = { _hs_type_void, 0, 0, vs_cs_go_to_nearest_evaluate, 0, 3, { _hs_type_ai, _hs_type_boolean, _hs_type_point_ref } };
static const s_hs_function_definition_storage<3> k_hs_fn_cs_move_in_direction_3 = { _hs_type_void, FLAG(_hs_function_flag_command_script_atom), 0, cs_cs_move_in_direction_evaluate, 0, 3, { _hs_type_real, _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<5> k_hs_fn_vs_move_in_direction_3 = { _hs_type_void, 0, 0, vs_cs_move_in_direction_evaluate, 0, 5, { _hs_type_ai, _hs_type_boolean, _hs_type_real, _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_cs_move_towards_1 = { _hs_type_void, FLAG(_hs_function_flag_command_script_atom), 0, cs_cs_move_towards_evaluate, 0, 1, { _hs_type_object } };
static const s_hs_function_definition_storage<3> k_hs_fn_vs_move_towards_1 = { _hs_type_void, 0, 0, vs_cs_move_towards_evaluate, 0, 3, { _hs_type_ai, _hs_type_boolean, _hs_type_object } };
static const s_hs_function_definition_storage<2> k_hs_fn_cs_move_towards_2 = { _hs_type_void, FLAG(_hs_function_flag_command_script_atom), 0, cs_cs_move_towards2_evaluate, 0, 2, { _hs_type_object, _hs_type_boolean } };
static const s_hs_function_definition_storage<4> k_hs_fn_vs_move_towards_2 = { _hs_type_void, 0, 0, vs_cs_move_towards2_evaluate, 0, 4, { _hs_type_ai, _hs_type_boolean, _hs_type_object, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_cs_swarm_to_2 = { _hs_type_void, FLAG(_hs_function_flag_command_script_atom), 0, cs_cs_swarm_to_evaluate, 0, 2, { _hs_type_point_ref, _hs_type_real } };
static const s_hs_function_definition_storage<4> k_hs_fn_vs_swarm_to_2 = { _hs_type_void, 0, 0, vs_cs_swarm_to_evaluate, 0, 4, { _hs_type_ai, _hs_type_boolean, _hs_type_point_ref, _hs_type_real } };
static const s_hs_function_definition_storage<2> k_hs_fn_cs_swarm_from_2 = { _hs_type_void, FLAG(_hs_function_flag_command_script_atom), 0, cs_cs_swarm_from_evaluate, 0, 2, { _hs_type_point_ref, _hs_type_real } };
static const s_hs_function_definition_storage<4> k_hs_fn_vs_swarm_from_2 = { _hs_type_void, 0, 0, vs_cs_swarm_from_evaluate, 0, 4, { _hs_type_ai, _hs_type_boolean, _hs_type_point_ref, _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_cs_pause_1 = { _hs_type_void, FLAG(_hs_function_flag_command_script_atom), 0, cs_cs_pause_evaluate, 0, 1, { _hs_type_real } };
static const s_hs_function_definition_storage<3> k_hs_fn_vs_pause_1 = { _hs_type_void, 0, 0, vs_cs_pause_evaluate, 0, 3, { _hs_type_ai, _hs_type_boolean, _hs_type_real } };
static const s_hs_function_definition_storage<2> k_hs_fn_cs_grenade_2 = { _hs_type_void, FLAG(_hs_function_flag_command_script_atom), 0, cs_cs_grenade_evaluate, 0, 2, { _hs_type_point_ref, _hs_type_short_integer } };
static const s_hs_function_definition_storage<4> k_hs_fn_vs_grenade_2 = { _hs_type_void, 0, 0, vs_cs_grenade_evaluate, 0, 4, { _hs_type_ai, _hs_type_boolean, _hs_type_point_ref, _hs_type_short_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_cs_equipment_1 = { _hs_type_void, FLAG(_hs_function_flag_command_script_atom), 0, cs_cs_equipment_evaluate, 0, 1, { _hs_type_point_ref } };
static const s_hs_function_definition_storage<3> k_hs_fn_vs_equipment_1 = { _hs_type_void, 0, 0, vs_cs_equipment_evaluate, 0, 3, { _hs_type_ai, _hs_type_boolean, _hs_type_point_ref } };
static const s_hs_function_definition_storage<2> k_hs_fn_cs_jump_2 = { _hs_type_void, FLAG(_hs_function_flag_command_script_atom), 0, cs_cs_jump_evaluate, 0, 2, { _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<4> k_hs_fn_vs_jump_2 = { _hs_type_void, 0, 0, vs_cs_jump_evaluate, 0, 4, { _hs_type_ai, _hs_type_boolean, _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<2> k_hs_fn_cs_jump_to_point_2 = { _hs_type_void, FLAG(_hs_function_flag_command_script_atom), 0, cs_cs_jump_to_point_evaluate, 0, 2, { _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<4> k_hs_fn_vs_jump_to_point_2 = { _hs_type_void, 0, 0, vs_cs_jump_to_point_evaluate, 0, 4, { _hs_type_ai, _hs_type_boolean, _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_cs_vocalize_1 = { _hs_type_void, FLAG(_hs_function_flag_command_script_atom), 0, cs_cs_vocalize_evaluate, 0, 1, { _hs_type_short_integer } };
static const s_hs_function_definition_storage<3> k_hs_fn_vs_vocalize_1 = { _hs_type_void, 0, 0, vs_cs_vocalize_evaluate, 0, 3, { _hs_type_ai, _hs_type_boolean, _hs_type_short_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_cs_play_sound_1 = { _hs_type_void, FLAG(_hs_function_flag_command_script_atom), 0, cs_cs_play_sound_evaluate, 0, 1, { _hs_type_sound } };
static const s_hs_function_definition_storage<3> k_hs_fn_vs_play_sound_1 = { _hs_type_void, 0, 0, vs_cs_play_sound_evaluate, 0, 3, { _hs_type_ai, _hs_type_boolean, _hs_type_sound } };
static const s_hs_function_definition_storage<2> k_hs_fn_cs_play_sound_2 = { _hs_type_void, FLAG(_hs_function_flag_command_script_atom), 0, cs_cs_play_sound2_evaluate, 0, 2, { _hs_type_sound, _hs_type_real } };
static const s_hs_function_definition_storage<4> k_hs_fn_vs_play_sound_2 = { _hs_type_void, 0, 0, vs_cs_play_sound2_evaluate, 0, 4, { _hs_type_ai, _hs_type_boolean, _hs_type_sound, _hs_type_real } };
static const s_hs_function_definition_storage<3> k_hs_fn_cs_play_sound_3 = { _hs_type_void, FLAG(_hs_function_flag_command_script_atom), 0, cs_cs_play_sound3_evaluate, 0, 3, { _hs_type_sound, _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<5> k_hs_fn_vs_play_sound_3 = { _hs_type_void, 0, 0, vs_cs_play_sound3_evaluate, 0, 5, { _hs_type_ai, _hs_type_boolean, _hs_type_sound, _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<2> k_hs_fn_cs_action_2 = { _hs_type_void, FLAG(_hs_function_flag_command_script_atom), 0, cs_cs_action_evaluate, 0, 2, { _hs_type_point_ref, _hs_type_short_integer } };
static const s_hs_function_definition_storage<4> k_hs_fn_vs_action_2 = { _hs_type_void, 0, 0, vs_cs_action_evaluate, 0, 4, { _hs_type_ai, _hs_type_boolean, _hs_type_point_ref, _hs_type_short_integer } };
static const s_hs_function_definition_storage<2> k_hs_fn_cs_action_at_object_2 = { _hs_type_void, FLAG(_hs_function_flag_command_script_atom), 0, cs_cs_action_at_object_evaluate, 0, 2, { _hs_type_object, _hs_type_short_integer } };
static const s_hs_function_definition_storage<4> k_hs_fn_vs_action_at_object_2 = { _hs_type_void, 0, 0, vs_cs_action_at_object_evaluate, 0, 4, { _hs_type_ai, _hs_type_boolean, _hs_type_object, _hs_type_short_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_cs_action_at_player_1 = { _hs_type_void, FLAG(_hs_function_flag_command_script_atom), 0, cs_cs_action_at_player_evaluate, 0, 1, { _hs_type_short_integer } };
static const s_hs_function_definition_storage<3> k_hs_fn_vs_action_at_player_1 = { _hs_type_void, 0, 0, vs_cs_action_at_player_evaluate, 0, 3, { _hs_type_ai, _hs_type_boolean, _hs_type_short_integer } };
static const s_hs_function_definition_storage<3> k_hs_fn_cs_custom_animation_3 = { _hs_type_void, FLAG(_hs_function_flag_command_script_atom), 0, cs_cs_start_custom_animation_evaluate, 0, 3, { _hs_type_animation_graph, _hs_type_string_id, _hs_type_boolean } };
static const s_hs_function_definition_storage<5> k_hs_fn_vs_custom_animation_3 = { _hs_type_void, 0, 0, vs_cs_start_custom_animation_evaluate, 0, 5, { _hs_type_ai, _hs_type_boolean, _hs_type_animation_graph, _hs_type_string_id, _hs_type_boolean } };
static const s_hs_function_definition_storage<4> k_hs_fn_cs_custom_animation_4 = { _hs_type_void, FLAG(_hs_function_flag_command_script_atom), 0, cs_cs_start_custom_animation2_evaluate, 0, 4, { _hs_type_animation_graph, _hs_type_string_id, _hs_type_boolean, _hs_type_point_ref } };
static const s_hs_function_definition_storage<6> k_hs_fn_vs_custom_animation_4 = { _hs_type_void, 0, 0, vs_cs_start_custom_animation2_evaluate, 0, 6, { _hs_type_ai, _hs_type_boolean, _hs_type_animation_graph, _hs_type_string_id, _hs_type_boolean, _hs_type_point_ref } };
static const s_hs_function_definition_storage<3> k_hs_fn_cs_custom_animation_death_3 = { _hs_type_void, FLAG(_hs_function_flag_command_script_atom), 0, cs_cs_start_custom_animation_death_evaluate, 0, 3, { _hs_type_animation_graph, _hs_type_string_id, _hs_type_boolean } };
static const s_hs_function_definition_storage<5> k_hs_fn_vs_custom_animation_death_3 = { _hs_type_void, 0, 0, vs_cs_start_custom_animation_death_evaluate, 0, 5, { _hs_type_ai, _hs_type_boolean, _hs_type_animation_graph, _hs_type_string_id, _hs_type_boolean } };
static const s_hs_function_definition_storage<4> k_hs_fn_cs_custom_animation_death_4 = { _hs_type_void, FLAG(_hs_function_flag_command_script_atom), 0, cs_cs_start_custom_animation_death2_evaluate, 0, 4, { _hs_type_animation_graph, _hs_type_string_id, _hs_type_boolean, _hs_type_point_ref } };
static const s_hs_function_definition_storage<6> k_hs_fn_vs_custom_animation_death_4 = { _hs_type_void, 0, 0, vs_cs_start_custom_animation_death2_evaluate, 0, 6, { _hs_type_ai, _hs_type_boolean, _hs_type_animation_graph, _hs_type_string_id, _hs_type_boolean, _hs_type_point_ref } };
static const s_hs_function_definition_storage<3> k_hs_fn_cs_custom_animation_loop_3 = { _hs_type_void, 0, 0, cs_cs_start_looping_custom_animation_evaluate, 0, 3, { _hs_type_animation_graph, _hs_type_string_id, _hs_type_boolean } };
static const s_hs_function_definition_storage<4> k_hs_fn_vs_custom_animation_loop_3 = { _hs_type_void, 0, 0, vs_cs_start_looping_custom_animation_evaluate, 0, 4, { _hs_type_ai, _hs_type_animation_graph, _hs_type_string_id, _hs_type_boolean } };
static const s_hs_function_definition_storage<4> k_hs_fn_cs_custom_animation_loop_4 = { _hs_type_void, 0, 0, cs_cs_start_looping_custom_animation2_evaluate, 0, 4, { _hs_type_animation_graph, _hs_type_string_id, _hs_type_boolean, _hs_type_point_ref } };
static const s_hs_function_definition_storage<5> k_hs_fn_vs_custom_animation_loop_4 = { _hs_type_void, 0, 0, vs_cs_start_looping_custom_animation2_evaluate, 0, 5, { _hs_type_ai, _hs_type_animation_graph, _hs_type_string_id, _hs_type_boolean, _hs_type_point_ref } };
static const s_hs_function_definition_storage<1> k_hs_fn_cs_play_line_1 = { _hs_type_void, FLAG(_hs_function_flag_command_script_atom), 0, cs_cs_play_line_evaluate, 0, 1, { _hs_type_ai_line } };
static const s_hs_function_definition_storage<3> k_hs_fn_vs_play_line_1 = { _hs_type_void, 0, 0, vs_cs_play_line_evaluate, 0, 3, { _hs_type_ai, _hs_type_boolean, _hs_type_ai_line } };
static const s_hs_function_definition_storage<1> k_hs_fn_cs_die_1 = { _hs_type_void, FLAG(_hs_function_flag_command_script_atom), 0, cs_cs_die_evaluate, 0, 1, { _hs_type_short_integer } };
static const s_hs_function_definition_storage<3> k_hs_fn_vs_die_1 = { _hs_type_void, 0, 0, vs_cs_die_evaluate, 0, 3, { _hs_type_ai, _hs_type_boolean, _hs_type_short_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_cs_deploy_turret_1 = { _hs_type_void, FLAG(_hs_function_flag_command_script_atom), 0, cs_cs_deploy_turret_evaluate, 0, 1, { _hs_type_point_ref } };
static const s_hs_function_definition_storage<3> k_hs_fn_vs_deploy_turret_1 = { _hs_type_void, 0, 0, vs_cs_deploy_turret_evaluate, 0, 3, { _hs_type_ai, _hs_type_boolean, _hs_type_point_ref } };
static const s_hs_function_definition_storage<4> k_hs_fn_cs_approach_4 = { _hs_type_void, FLAG(_hs_function_flag_command_script_atom), 0, cs_cs_approach_evaluate, 0, 4, { _hs_type_object, _hs_type_real, _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<6> k_hs_fn_vs_approach_4 = { _hs_type_void, 0, 0, vs_cs_approach_evaluate, 0, 6, { _hs_type_ai, _hs_type_boolean, _hs_type_object, _hs_type_real, _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<3> k_hs_fn_cs_approach_player_3 = { _hs_type_void, FLAG(_hs_function_flag_command_script_atom), 0, cs_cs_approach_player_evaluate, 0, 3, { _hs_type_real, _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<5> k_hs_fn_vs_approach_player_3 = { _hs_type_void, 0, 0, vs_cs_approach_player_evaluate, 0, 5, { _hs_type_ai, _hs_type_boolean, _hs_type_real, _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_cs_go_to_vehicle_1 = { _hs_type_void, FLAG(_hs_function_flag_command_script_atom), 0, cs_cs_go_to_vehicle_evaluate, 0, 1, { _hs_type_vehicle } };
static const s_hs_function_definition_storage<3> k_hs_fn_vs_go_to_vehicle_1 = { _hs_type_void, 0, 0, vs_cs_go_to_vehicle_evaluate, 0, 3, { _hs_type_ai, _hs_type_boolean, _hs_type_vehicle } };
static const s_hs_function_definition_storage<2> k_hs_fn_cs_go_to_vehicle_2 = { _hs_type_void, FLAG(_hs_function_flag_command_script_atom), 0, cs_cs_go_to_vehicle2_evaluate, 0, 2, { _hs_type_vehicle, _hs_type_unit_seat_mapping } };
static const s_hs_function_definition_storage<4> k_hs_fn_vs_go_to_vehicle_2 = { _hs_type_void, 0, 0, vs_cs_go_to_vehicle2_evaluate, 0, 4, { _hs_type_ai, _hs_type_boolean, _hs_type_vehicle, _hs_type_unit_seat_mapping } };
static const s_hs_function_definition_storage<1> k_hs_fn_cs_set_style_1 = { _hs_type_void, 0, 0, cs_cs_set_style_evaluate, 0, 1, { _hs_type_style } };
static const s_hs_function_definition_storage<2> k_hs_fn_vs_set_style_1 = { _hs_type_void, 0, 0, vs_cs_set_style_evaluate, 0, 2, { _hs_type_ai, _hs_type_style } };
static const s_hs_function_definition_storage<1> k_hs_fn_cs_force_combat_status_1 = { _hs_type_void, 0, 0, cs_cs_force_combat_status_evaluate, 0, 1, { _hs_type_short_integer } };
static const s_hs_function_definition_storage<2> k_hs_fn_vs_force_combat_status_1 = { _hs_type_void, 0, 0, vs_cs_force_combat_status_evaluate, 0, 2, { _hs_type_ai, _hs_type_short_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_cs_enable_targeting_1 = { _hs_type_void, 0, 0, cs_cs_enable_targeting_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_vs_enable_targeting_1 = { _hs_type_void, 0, 0, vs_cs_enable_targeting_evaluate, 0, 2, { _hs_type_ai, _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_cs_enable_looking_1 = { _hs_type_void, 0, 0, cs_cs_enable_looking_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_vs_enable_looking_1 = { _hs_type_void, 0, 0, vs_cs_enable_looking_evaluate, 0, 2, { _hs_type_ai, _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_cs_enable_moving_1 = { _hs_type_void, 0, 0, cs_cs_enable_moving_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_vs_enable_moving_1 = { _hs_type_void, 0, 0, vs_cs_enable_moving_evaluate, 0, 2, { _hs_type_ai, _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_cs_enable_dialogue_1 = { _hs_type_void, 0, 0, cs_cs_enable_dialogue_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_vs_enable_dialogue_1 = { _hs_type_void, 0, 0, vs_cs_enable_dialogue_evaluate, 0, 2, { _hs_type_ai, _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_cs_suppress_activity_termination_1 = { _hs_type_void, 0, 0, cs_cs_suppress_activity_termination_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_vs_suppress_activity_termination_1 = { _hs_type_void, 0, 0, vs_cs_suppress_activity_termination_evaluate, 0, 2, { _hs_type_ai, _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_cs_suppress_dialogue_global_1 = { _hs_type_void, 0, 0, cs_cs_suppress_dialogue_global_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_vs_suppress_dialogue_global_1 = { _hs_type_void, 0, 0, vs_cs_suppress_dialogue_global_evaluate, 0, 2, { _hs_type_ai, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_cs_look_2 = { _hs_type_void, 0, 0, cs_cs_look_evaluate, 0, 2, { _hs_type_boolean, _hs_type_point_ref } };
static const s_hs_function_definition_storage<3> k_hs_fn_vs_look_2 = { _hs_type_void, 0, 0, vs_cs_look_evaluate, 0, 3, { _hs_type_ai, _hs_type_boolean, _hs_type_point_ref } };
static const s_hs_function_definition_storage<1> k_hs_fn_cs_look_player_1 = { _hs_type_void, 0, 0, cs_cs_look_player_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_vs_look_player_1 = { _hs_type_void, 0, 0, vs_cs_look_player_evaluate, 0, 2, { _hs_type_ai, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_cs_look_object_2 = { _hs_type_void, 0, 0, cs_cs_look_object_evaluate, 0, 2, { _hs_type_boolean, _hs_type_object } };
static const s_hs_function_definition_storage<3> k_hs_fn_vs_look_object_2 = { _hs_type_void, 0, 0, vs_cs_look_object_evaluate, 0, 3, { _hs_type_ai, _hs_type_boolean, _hs_type_object } };
static const s_hs_function_definition_storage<2> k_hs_fn_cs_aim_2 = { _hs_type_void, 0, 0, cs_cs_aim_evaluate, 0, 2, { _hs_type_boolean, _hs_type_point_ref } };
static const s_hs_function_definition_storage<3> k_hs_fn_vs_aim_2 = { _hs_type_void, 0, 0, vs_cs_aim_evaluate, 0, 3, { _hs_type_ai, _hs_type_boolean, _hs_type_point_ref } };
static const s_hs_function_definition_storage<1> k_hs_fn_cs_aim_player_1 = { _hs_type_void, 0, 0, cs_cs_aim_player_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_vs_aim_player_1 = { _hs_type_void, 0, 0, vs_cs_aim_player_evaluate, 0, 2, { _hs_type_ai, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_cs_aim_object_2 = { _hs_type_void, 0, 0, cs_cs_aim_object_evaluate, 0, 2, { _hs_type_boolean, _hs_type_object } };
static const s_hs_function_definition_storage<3> k_hs_fn_vs_aim_object_2 = { _hs_type_void, 0, 0, vs_cs_aim_object_evaluate, 0, 3, { _hs_type_ai, _hs_type_boolean, _hs_type_object } };
static const s_hs_function_definition_storage<2> k_hs_fn_cs_face_2 = { _hs_type_void, 0, 0, cs_cs_face_evaluate, 0, 2, { _hs_type_boolean, _hs_type_point_ref } };
static const s_hs_function_definition_storage<3> k_hs_fn_vs_face_2 = { _hs_type_void, 0, 0, vs_cs_face_evaluate, 0, 3, { _hs_type_ai, _hs_type_boolean, _hs_type_point_ref } };
static const s_hs_function_definition_storage<1> k_hs_fn_cs_face_player_1 = { _hs_type_void, 0, 0, cs_cs_face_player_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_vs_face_player_1 = { _hs_type_void, 0, 0, vs_cs_face_player_evaluate, 0, 2, { _hs_type_ai, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_cs_face_object_2 = { _hs_type_void, 0, 0, cs_cs_face_object_evaluate, 0, 2, { _hs_type_boolean, _hs_type_object } };
static const s_hs_function_definition_storage<3> k_hs_fn_vs_face_object_2 = { _hs_type_void, 0, 0, vs_cs_face_object_evaluate, 0, 3, { _hs_type_ai, _hs_type_boolean, _hs_type_object } };
static const s_hs_function_definition_storage<1> k_hs_fn_cs_shoot_1 = { _hs_type_void, 0, 0, cs_cs_shoot_at_target_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_vs_shoot_1 = { _hs_type_void, 0, 0, vs_cs_shoot_at_target_evaluate, 0, 2, { _hs_type_ai, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_cs_shoot_2 = { _hs_type_void, 0, 0, cs_cs_shoot_at_target2_evaluate, 0, 2, { _hs_type_boolean, _hs_type_object } };
static const s_hs_function_definition_storage<3> k_hs_fn_vs_shoot_2 = { _hs_type_void, 0, 0, vs_cs_shoot_at_target2_evaluate, 0, 3, { _hs_type_ai, _hs_type_boolean, _hs_type_object } };
static const s_hs_function_definition_storage<2> k_hs_fn_cs_shoot_point_2 = { _hs_type_void, 0, 0, cs_cs_shoot_at_point_evaluate, 0, 2, { _hs_type_boolean, _hs_type_point_ref } };
static const s_hs_function_definition_storage<3> k_hs_fn_vs_shoot_point_2 = { _hs_type_void, 0, 0, vs_cs_shoot_at_point_evaluate, 0, 3, { _hs_type_ai, _hs_type_boolean, _hs_type_point_ref } };
static const s_hs_function_definition_storage<1> k_hs_fn_cs_shoot_secondary_trigger_1 = { _hs_type_void, 0, 0, cs_cs_shoot_secondary_trigger_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_vs_shoot_secondary_trigger_1 = { _hs_type_void, 0, 0, vs_cs_shoot_secondary_trigger_evaluate, 0, 2, { _hs_type_ai, _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_cs_lower_weapon_1 = { _hs_type_void, 0, 0, cs_cs_lower_weapon_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_vs_lower_weapon_1 = { _hs_type_void, 0, 0, vs_cs_lower_weapon_evaluate, 0, 2, { _hs_type_ai, _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_cs_vehicle_speed_1 = { _hs_type_void, 0, 0, cs_cs_vehicle_speed_evaluate, 0, 1, { _hs_type_real } };
static const s_hs_function_definition_storage<2> k_hs_fn_vs_vehicle_speed_1 = { _hs_type_void, 0, 0, vs_cs_vehicle_speed_evaluate, 0, 2, { _hs_type_ai, _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_cs_vehicle_speed_instantaneous_1 = { _hs_type_void, 0, 0, cs_cs_vehicle_speed_instantaneous_evaluate, 0, 1, { _hs_type_real } };
static const s_hs_function_definition_storage<2> k_hs_fn_vs_vehicle_speed_instantaneous_1 = { _hs_type_void, 0, 0, vs_cs_vehicle_speed_instantaneous_evaluate, 0, 2, { _hs_type_ai, _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_cs_vehicle_boost_1 = { _hs_type_void, 0, 0, cs_cs_boost_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_vs_vehicle_boost_1 = { _hs_type_void, 0, 0, vs_cs_boost_evaluate, 0, 2, { _hs_type_ai, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_cs_turn_sharpness_2 = { _hs_type_void, 0, 0, cs_cs_turn_sharpness_evaluate, 0, 2, { _hs_type_boolean, _hs_type_real } };
static const s_hs_function_definition_storage<3> k_hs_fn_vs_turn_sharpness_2 = { _hs_type_void, 0, 0, vs_cs_turn_sharpness_evaluate, 0, 3, { _hs_type_ai, _hs_type_boolean, _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_cs_enable_pathfinding_failsafe_1 = { _hs_type_void, 0, 0, cs_cs_enable_pathfinding_failsafe_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_vs_enable_pathfinding_failsafe_1 = { _hs_type_void, 0, 0, vs_cs_enable_pathfinding_failsafe_evaluate, 0, 2, { _hs_type_ai, _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_cs_set_pathfinding_radius_1 = { _hs_type_void, 0, 0, cs_cs_set_pathfinding_radius_evaluate, 0, 1, { _hs_type_real } };
static const s_hs_function_definition_storage<2> k_hs_fn_vs_set_pathfinding_radius_1 = { _hs_type_void, 0, 0, vs_cs_set_pathfinding_radius_evaluate, 0, 2, { _hs_type_ai, _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_cs_ignore_obstacles_1 = { _hs_type_void, 0, 0, cs_cs_ignore_obstacles_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_vs_ignore_obstacles_1 = { _hs_type_void, 0, 0, vs_cs_ignore_obstacles_evaluate, 0, 2, { _hs_type_ai, _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_cs_approach_stop_0 = { _hs_type_void, 0, 0, cs_cs_approach_stop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_vs_approach_stop_0 = { _hs_type_void, 0, 0, vs_cs_approach_stop_evaluate, 0, 1, { _hs_type_ai } };
static const s_hs_function_definition_storage<1> k_hs_fn_cs_movement_mode_1 = { _hs_type_void, 0, 0, cs_cs_movement_mode_evaluate, 0, 1, { _hs_type_short_integer } };
static const s_hs_function_definition_storage<2> k_hs_fn_vs_movement_mode_1 = { _hs_type_void, 0, 0, vs_cs_movement_mode_evaluate, 0, 2, { _hs_type_ai, _hs_type_short_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_cs_crouch_1 = { _hs_type_void, 0, 0, cs_cs_crouch_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_vs_crouch_1 = { _hs_type_void, 0, 0, vs_cs_crouch_evaluate, 0, 2, { _hs_type_ai, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_cs_crouch_2 = { _hs_type_void, 0, 0, cs_cs_crouch2_evaluate, 0, 2, { _hs_type_boolean, _hs_type_real } };
static const s_hs_function_definition_storage<3> k_hs_fn_vs_crouch_2 = { _hs_type_void, 0, 0, vs_cs_crouch2_evaluate, 0, 3, { _hs_type_ai, _hs_type_boolean, _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_cs_walk_1 = { _hs_type_void, 0, 0, cs_cs_walk_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_vs_walk_1 = { _hs_type_void, 0, 0, vs_cs_walk_evaluate, 0, 2, { _hs_type_ai, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_cs_posture_set_2 = { _hs_type_void, 0, 0, cs_cs_posture_set_evaluate, 0, 2, { _hs_type_string_id, _hs_type_boolean } };
static const s_hs_function_definition_storage<3> k_hs_fn_vs_posture_set_2 = { _hs_type_void, 0, 0, vs_cs_posture_set_evaluate, 0, 3, { _hs_type_ai, _hs_type_string_id, _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_cs_posture_exit_0 = { _hs_type_void, 0, 0, cs_cs_posture_exit_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_vs_posture_exit_0 = { _hs_type_void, 0, 0, vs_cs_posture_exit_evaluate, 0, 1, { _hs_type_ai } };
static const s_hs_function_definition_storage<1> k_hs_fn_cs_stow_0 = { _hs_type_void, 0, 0, cs_cs_stow_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_vs_stow_0 = { _hs_type_void, 0, 0, vs_cs_stow_evaluate, 0, 1, { _hs_type_ai } };
static const s_hs_function_definition_storage<1> k_hs_fn_cs_draw_0 = { _hs_type_void, 0, 0, cs_cs_draw_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_vs_draw_0 = { _hs_type_void, 0, 0, vs_cs_draw_evaluate, 0, 1, { _hs_type_ai } };
static const s_hs_function_definition_storage<2> k_hs_fn_cs_teleport_2 = { _hs_type_void, 0, 0, cs_cs_teleport_evaluate, 0, 2, { _hs_type_point_ref, _hs_type_point_ref } };
static const s_hs_function_definition_storage<3> k_hs_fn_vs_teleport_2 = { _hs_type_void, 0, 0, vs_cs_teleport_evaluate, 0, 3, { _hs_type_ai, _hs_type_point_ref, _hs_type_point_ref } };
static const s_hs_function_definition_storage<1> k_hs_fn_cs_stop_custom_animation_0 = { _hs_type_void, 0, 0, cs_cs_stop_custom_animation_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_vs_stop_custom_animation_0 = { _hs_type_void, 0, 0, vs_cs_stop_custom_animation_evaluate, 0, 1, { _hs_type_ai } };
static const s_hs_function_definition_storage<1> k_hs_fn_cs_stop_sound_1 = { _hs_type_void, 0, 0, cs_cs_stop_sound_evaluate, 0, 1, { _hs_type_sound } };
static const s_hs_function_definition_storage<2> k_hs_fn_vs_stop_sound_1 = { _hs_type_void, 0, 0, vs_cs_stop_sound_evaluate, 0, 2, { _hs_type_ai, _hs_type_sound } };
static const s_hs_function_definition_storage<1> k_hs_fn_cs_player_melee_1 = { _hs_type_void, FLAG(_hs_function_flag_command_script_atom), 0, cs_cs_player_melee_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<3> k_hs_fn_vs_player_melee_1 = { _hs_type_void, 0, 0, vs_cs_player_melee_evaluate, 0, 3, { _hs_type_ai, _hs_type_boolean, _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_cs_melee_direction_1 = { _hs_type_void, FLAG(_hs_function_flag_command_script_atom), 0, cs_cs_melee_direction_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<3> k_hs_fn_vs_melee_direction_1 = { _hs_type_void, 0, 0, vs_cs_melee_direction_evaluate, 0, 3, { _hs_type_ai, _hs_type_boolean, _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_cs_smash_direction_1 = { _hs_type_void, FLAG(_hs_function_flag_command_script_atom), 0, cs_cs_smash_direction_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<3> k_hs_fn_vs_smash_direction_1 = { _hs_type_void, 0, 0, vs_cs_smash_direction_evaluate, 0, 3, { _hs_type_ai, _hs_type_boolean, _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_camera_control_1 = { _hs_type_void, 0, 0, director_script_camera_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_camera_set_2 = { _hs_type_void, 0, 0, scripted_camera_set_absolute_evaluate, 0, 2, { _hs_type_cutscene_camera_point, _hs_type_short_integer } };
static const s_hs_function_definition_storage<3> k_hs_fn_camera_set_relative_3 = { _hs_type_void, 0, 0, scripted_camera_set_evaluate, 0, 3, { _hs_type_cutscene_camera_point, _hs_type_short_integer, _hs_type_object } };
static const s_hs_function_definition_storage<2> k_hs_fn_camera_set_animation_2 = { _hs_type_void, 0, 0, scripted_camera_set_animation_evaluate, 0, 2, { _hs_type_animation_graph, _hs_type_string_id } };
static const s_hs_function_definition_storage<4> k_hs_fn_camera_set_animation_relative_4 = { _hs_type_void, 0, 0, scripted_camera_set_animation_relative_evaluate, 0, 4, { _hs_type_animation_graph, _hs_type_string_id, _hs_type_unit, _hs_type_cutscene_flag } };
static const s_hs_function_definition_storage<3> k_hs_fn_camera_set_animation_with_speed_3 = { _hs_type_void, 0, 0, scripted_camera_set_animation_with_speed_evaluate, 0, 3, { _hs_type_animation_graph, _hs_type_string_id, _hs_type_real } };
static const s_hs_function_definition_storage<5> k_hs_fn_camera_set_animation_relative_with_speed_5 = { _hs_type_void, 0, 0, scripted_camera_set_animation_relative_with_speed_evaluate, 0, 5, { _hs_type_animation_graph, _hs_type_string_id, _hs_type_unit, _hs_type_cutscene_flag, _hs_type_real } };
static const s_hs_function_definition_storage<6> k_hs_fn_camera_set_animation_relative_with_speed_loop_6 = { _hs_type_void, 0, 0, scripted_camera_set_animation_relative_with_speed_loop_evaluate, 0, 6, { _hs_type_animation_graph, _hs_type_string_id, _hs_type_unit, _hs_type_cutscene_flag, _hs_type_real, _hs_type_boolean } };
static const s_hs_function_definition_storage<7> k_hs_fn_camera_set_animation_relative_with_speed_loop_offset_7 = { _hs_type_void, 0, 0, scripted_camera_set_animation_relative_with_speed_loop_offset_evaluate, 0, 7, { _hs_type_animation_graph, _hs_type_string_id, _hs_type_unit, _hs_type_cutscene_flag, _hs_type_real, _hs_type_boolean, _hs_type_real } };
static const s_hs_function_definition_storage<5> k_hs_fn_camera_predict_resources_at_frame_5 = { _hs_type_void, 0, 0, hs_print_evaluate, 0, 5, { _hs_type_animation_graph, _hs_type_string_id, _hs_type_unit, _hs_type_cutscene_flag, _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_camera_predict_resources_at_point_1 = { _hs_type_void, 0, 0, hs_print_evaluate, 0, 1, { _hs_type_cutscene_camera_point } };
static const s_hs_function_definition_storage<1> k_hs_fn_camera_set_first_person_1 = { _hs_type_void, 0, 0, scripted_camera_set_first_person_evaluate, 0, 1, { _hs_type_unit } };
static const s_hs_function_definition_storage<1> k_hs_fn_camera_set_cinematic_0 = { _hs_type_void, 0, 0, scripted_camera_set_cinematic_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<3> k_hs_fn_camera_set_cinematic_scene_3 = { _hs_type_void, 0, 0, scripted_camera_set_cinematic_scene_evaluate, 0, 3, { _hs_type_cinematic_scene_definition, _hs_type_long_integer, _hs_type_cutscene_flag } };
static const s_hs_function_definition_storage<1> k_hs_fn_camera_place_relative_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_object } };
static const s_hs_function_definition_storage<1> k_hs_fn_camera_place_worldspace_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_camera_time_0 = { _hs_type_short_integer, 0, 0, scripted_camera_time_in_hs_ticks_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<2> k_hs_fn_camera_set_field_of_view_2 = { _hs_type_void, 0, 0, scripted_camera_set_field_of_view_evaluate, 0, 2, { _hs_type_real, _hs_type_short_integer } };
static const s_hs_function_definition_storage<6> k_hs_fn_cinematic_camera_set_easing_in_6 = { _hs_type_void, 0, 0, cinematic_camera_set_easing_in_evaluate, 0, 6, { _hs_type_real, _hs_type_real, _hs_type_real, _hs_type_real, _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_cinematic_camera_set_easing_out_1 = { _hs_type_void, 0, 0, cinematic_camera_set_easing_out_evaluate, 0, 1, { _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_cinematic_print_1 = { _hs_type_void, 0, 0, hs_print_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<2> k_hs_fn_camera_set_pan_2 = { _hs_type_void, 0, 0, scripted_camera_set_pan_evaluate, 0, 2, { _hs_type_cutscene_camera_point, _hs_type_short_integer } };
static const s_hs_function_definition_storage<7> k_hs_fn_camera_pan_7 = { _hs_type_void, 0, 0, scripted_camera_pan_evaluate, 0, 7, { _hs_type_cutscene_camera_point, _hs_type_cutscene_camera_point, _hs_type_short_integer, _hs_type_short_integer, _hs_type_real, _hs_type_short_integer, _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_debug_camera_save_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_debug_camera_load_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_debug_camera_save_name_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_debug_camera_load_name_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_director_debug_camera_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_game_difficulty_get_0 = { _hs_type_enum_game_difficulty, 0, 0, game_difficulty_level_get_ignore_easy_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_game_difficulty_get_real_0 = { _hs_type_enum_game_difficulty, 0, 0, game_difficulty_level_get_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_game_insertion_point_get_0 = { _hs_type_short_integer, 0, 0, game_insertion_point_get_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_game_insertion_point_set_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_short_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_pvs_set_object_1 = { _hs_type_void, 0, 0, game_pvs_scripted_set_object_evaluate, 0, 1, { _hs_type_object } };
static const s_hs_function_definition_storage<1> k_hs_fn_pvs_set_camera_1 = { _hs_type_void, 0, 0, game_pvs_scripted_set_camera_point_evaluate, 0, 1, { _hs_type_cutscene_camera_point } };
static const s_hs_function_definition_storage<1> k_hs_fn_pvs_clear_0 = { _hs_type_void, 0, 0, game_pvs_scripted_clear_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_pvs_reset_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_players_unzoom_all_0 = { _hs_type_void, 0, 0, player_control_unzoom_all_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_player_enable_input_1 = { _hs_type_void, 0, 0, player_input_enable_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_player_disable_movement_1 = { _hs_type_void, 0, 0, player_input_mostly_inhibit_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_player_disable_weapon_pickup_1 = { _hs_type_void, 0, 0, player_weapon_pickup_inhibit_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_player_flashlight_on_0 = { _hs_type_boolean, 0, 0, player_flashlight_on_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_player_active_camouflage_on_0 = { _hs_type_boolean, 0, 0, player_active_camouflage_on_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_player_camera_control_1 = { _hs_type_boolean, 0, 0, scripted_player_control_set_camera_control_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_player_action_test_reset_0 = { _hs_type_void, 0, 0, player_control_action_test_reset_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_player_action_test_jump_0 = { _hs_type_boolean, 0, 0, player_control_action_test_jump_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_player_action_test_primary_trigger_0 = { _hs_type_boolean, 0, 0, player_control_action_test_primary_trigger_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_player_action_test_grenade_trigger_0 = { _hs_type_boolean, 0, 0, player_control_action_test_grenade_trigger_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_player_action_test_vision_trigger_0 = { _hs_type_boolean, 0, 0, player_control_action_test_vision_trigger_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_player_action_test_zoom_0 = { _hs_type_boolean, 0, 0, player_control_action_test_zoom_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_player_action_test_rotate_weapons_0 = { _hs_type_boolean, 0, 0, player_control_action_test_rotate_weapons_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_player_action_test_rotate_grenades_0 = { _hs_type_boolean, 0, 0, player_control_action_test_rotate_grenades_next_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_player_action_test_melee_0 = { _hs_type_boolean, 0, 0, player_control_action_test_melee_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_player_action_test_action_0 = { _hs_type_boolean, 0, 0, player_control_action_test_action_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_player_action_test_accept_0 = { _hs_type_boolean, 0, 0, player_control_action_test_accept_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_player_action_test_cancel_0 = { _hs_type_boolean, 0, 0, player_control_action_test_cancel_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_player_action_test_look_relative_up_0 = { _hs_type_boolean, 0, 0, player_control_action_test_look_relative_up_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_player_action_test_look_relative_down_0 = { _hs_type_boolean, 0, 0, player_control_action_test_look_relative_down_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_player_action_test_look_relative_left_0 = { _hs_type_boolean, 0, 0, player_control_action_test_look_relative_left_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_player_action_test_look_relative_right_0 = { _hs_type_boolean, 0, 0, player_control_action_test_look_relative_right_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_player_action_test_look_relative_all_directions_0 = { _hs_type_boolean, 0, 0, player_control_action_test_look_relative_all_directions_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_player_action_test_move_relative_all_directions_0 = { _hs_type_boolean, 0, 0, player_control_action_test_move_relative_all_directions_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_player_action_test_cinematic_skip_0 = { _hs_type_boolean, 0, 0, player_control_action_test_cinematic_skip_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_player_action_test_start_0 = { _hs_type_boolean, 0, 0, player_control_action_test_start_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_player_action_test_back_0 = { _hs_type_boolean, 0, 0, player_control_action_test_back_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_player0_looking_up_0 = { _hs_type_boolean, 0, 0, player0_looking_up_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_player0_looking_down_0 = { _hs_type_boolean, 0, 0, player0_looking_down_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<2> k_hs_fn_player0_set_pitch_2 = { _hs_type_void, 0, 0, player0_set_pitch_evaluate, 0, 2, { _hs_type_real, _hs_type_long_integer } };
static const s_hs_function_definition_storage<2> k_hs_fn_player1_set_pitch_2 = { _hs_type_void, 0, 0, player1_set_pitch_evaluate, 0, 2, { _hs_type_real, _hs_type_long_integer } };
static const s_hs_function_definition_storage<2> k_hs_fn_player2_set_pitch_2 = { _hs_type_void, 0, 0, player2_set_pitch_evaluate, 0, 2, { _hs_type_real, _hs_type_long_integer } };
static const s_hs_function_definition_storage<2> k_hs_fn_player3_set_pitch_2 = { _hs_type_void, 0, 0, player3_set_pitch_evaluate, 0, 2, { _hs_type_real, _hs_type_long_integer } };
static const s_hs_function_definition_storage<2> k_hs_fn_player_action_test_look_up_begin_2 = { _hs_type_void, 0, 0, player_control_action_test_look_up_begin_evaluate, 0, 2, { _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<2> k_hs_fn_player_action_test_look_down_begin_2 = { _hs_type_void, 0, 0, player_control_action_test_look_down_begin_evaluate, 0, 2, { _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_player_action_test_look_pitch_end_0 = { _hs_type_void, 0, 0, player_control_action_test_look_pitch_end_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_player_action_test_lookstick_forward_0 = { _hs_type_boolean, 0, 0, player_control_action_test_lookstick_forward_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_player_action_test_lookstick_backward_0 = { _hs_type_boolean, 0, 0, player_control_action_test_lookstick_backward_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<2> k_hs_fn_debug_teleport_player_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_long_integer, _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_map_reset_0 = { _hs_type_void, 0, 0, main_reset_map_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_map_reset_random_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_switch_bsp_1 = { _hs_type_void, 0, 0, main_switch_bsp_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_switch_zone_set_1 = { _hs_type_void, 0, 0, main_switch_zone_set_evaluate, 0, 1, { _hs_type_zone_set } };
static const s_hs_function_definition_storage<1> k_hs_fn_current_zone_set_0 = { _hs_type_long_integer, 0, 0, scenario_zone_set_index_get_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_current_zone_set_fully_active_0 = { _hs_type_long_integer, 0, 0, scenario_zone_set_index_get_if_fully_activated_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<2> k_hs_fn_switch_map_and_zone_set_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_string, _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_crash_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_version_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_status_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<4> k_hs_fn_record_movie_4 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 4, { _hs_type_short_integer, _hs_type_real, _hs_type_short_integer, _hs_type_short_integer } };
static const s_hs_function_definition_storage<5> k_hs_fn_record_movie_distributed_5 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 5, { _hs_type_short_integer, _hs_type_long_integer, _hs_type_short_integer, _hs_type_long_integer, _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_screenshot_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_screenshot_debug_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<2> k_hs_fn_screenshot_big_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_short_integer, _hs_type_string } };
static const s_hs_function_definition_storage<2> k_hs_fn_screenshot_big_raw_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_short_integer, _hs_type_string } };
static const s_hs_function_definition_storage<3> k_hs_fn_screenshot_size_3 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 3, { _hs_type_short_integer, _hs_type_short_integer, _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_screenshot_simple_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_screenshot_cubemap_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_screenshot_webmap_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_cubemap_dynamic_generate_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_main_menu_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_main_halt_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_map_name_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_game_multiplayer_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_game_splitscreen_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_game_difficulty_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_enum_game_difficulty } };
static const s_hs_function_definition_storage<1> k_hs_fn_game_active_primary_skulls_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_game_active_secondary_skulls_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_game_coop_players_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_game_initial_zone_set_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_game_tick_rate_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_game_start_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_game_start_when_ready_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_game_start_when_joined_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<3> k_hs_fn_game_rate_3 = { _hs_type_void, 0, 0, game_time_set_rate_scale_evaluate, 0, 3, { _hs_type_real, _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_texture_cache_flush_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_geometry_cache_flush_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_sound_cache_flush_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_animation_cache_flush_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_font_cache_flush_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_language_set_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_texture_cache_test_malloc_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_debug_memory_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_debug_memory_by_file_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_debug_memory_for_file_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_debug_tags_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_tags_verify_all_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_profiler_enable_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_profiler_set_thread_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_profiler_set_sort_method_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_profiler_set_range_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_profiler_set_attribute_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_trace_next_frame_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<2> k_hs_fn_trace_next_frame_to_file_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_long_integer, _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_trace_tick_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_collision_log_enable_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_damage_control_get_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<2> k_hs_fn_damage_control_set_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_string, _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_ai_lines_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_ai_dialogue_break_on_vocalization_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string_id } };
static const s_hs_function_definition_storage<4> k_hs_fn_fade_in_4 = { _hs_type_void, 0, 0, scripted_player_effect_screen_fade_in_evaluate, 0, 4, { _hs_type_real, _hs_type_real, _hs_type_real, _hs_type_short_integer } };
static const s_hs_function_definition_storage<4> k_hs_fn_fade_out_4 = { _hs_type_void, 0, 0, scripted_player_effect_screen_fade_out_evaluate, 0, 4, { _hs_type_real, _hs_type_real, _hs_type_real, _hs_type_short_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_cinematic_start_0 = { _hs_type_void, 0, 0, cinematic_start_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_cinematic_stop_0 = { _hs_type_void, 0, 0, cinematic_stop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_cinematic_skip_start_internal_0 = { _hs_type_void, 0, 0, cinematic_skip_start_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_cinematic_skip_stop_internal_0 = { _hs_type_void, 0, 0, cinematic_skip_stop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_cinematic_show_letterbox_1 = { _hs_type_void, 0, 0, cinematic_show_letterbox_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_cinematic_show_letterbox_immediate_1 = { _hs_type_void, 0, 0, cinematic_show_letterbox_immediate_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_cinematic_set_title_1 = { _hs_type_void, 0, 0, cinematic_set_title_evaluate, 0, 1, { _hs_type_cutscene_title } };
static const s_hs_function_definition_storage<2> k_hs_fn_cinematic_set_title_delayed_2 = { _hs_type_void, 0, 0, cinematic_set_title_delayed_evaluate, 0, 2, { _hs_type_cutscene_title, _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_cinematic_suppress_bsp_object_creation_1 = { _hs_type_void, 0, 0, cinematic_scripting_suppress_bsp_object_creation_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_cinematic_subtitle_2 = { _hs_type_void, 0, 0, hs_subtitle_evaluate, 0, 2, { _hs_type_string_id, _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_cinematic_set_1 = { _hs_type_void, 0, 0, cinematic_set_evaluate, 0, 1, { _hs_type_cinematic_definition } };
static const s_hs_function_definition_storage<2> k_hs_fn_cinematic_set_shot_2 = { _hs_type_void, 0, 0, cinematic_set_shot_evaluate, 0, 2, { _hs_type_cinematic_scene_definition, _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_cinematic_get_shot_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_cinematic_set_early_exit_1 = { _hs_type_void, 0, 0, cinematic_set_early_exit_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_cinematic_get_early_exit_0 = { _hs_type_long_integer, 0, 0, cinematic_get_early_exit_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_cinematic_set_active_camera_1 = { _hs_type_void, 0, 0, cinematic_set_active_camera_evaluate, 0, 1, { _hs_type_string_id } };
static const s_hs_function_definition_storage<1> k_hs_fn_cinematic_object_create_1 = { _hs_type_void, 0, 0, cinematic_object_create_from_cinematic_scene_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<2> k_hs_fn_cinematic_object_create_cinematic_anchor_2 = { _hs_type_void, 0, 0, cinematic_object_create_cinematic_anchor_evaluate, 0, 2, { _hs_type_string, _hs_type_cutscene_flag } };
static const s_hs_function_definition_storage<1> k_hs_fn_cinematic_object_destroy_1 = { _hs_type_void, 0, 0, cinematic_object_destroy_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_cinematic_destroy_0 = { _hs_type_void, 0, 0, cinematic_destroy_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_cinematic_clips_initialize_for_shot_1 = { _hs_type_void, 0, 0, cinematic_clips_initialize_for_shot_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_cinematic_clips_destroy_0 = { _hs_type_void, 0, 0, cinematic_clips_destroy_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_cinematic_lights_initialize_for_shot_1 = { _hs_type_void, 0, 0, cinematic_lights_initialize_for_shot_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_cinematic_lights_destroy_0 = { _hs_type_void, 0, 0, cinematic_lights_destroy_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<4> k_hs_fn_cinematic_light_object_4 = { _hs_type_void, 0, 0, cinematic_light_object_evaluate, 0, 4, { _hs_type_object, _hs_type_string_id, _hs_type_cinematic_lightprobe, _hs_type_cutscene_camera_point } };
static const s_hs_function_definition_storage<1> k_hs_fn_cinematic_light_object_off_1 = { _hs_type_void, 0, 0, cinematic_light_object_off_evaluate, 0, 1, { _hs_type_object } };
static const s_hs_function_definition_storage<1> k_hs_fn_cinematic_lighting_rebuild_all_0 = { _hs_type_void, 0, 0, cinematic_lighting_rebuild_all_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_cinematic_object_get_1 = { _hs_type_object, 0, 0, cinematic_object_get_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_cinematic_object_get_unit_1 = { _hs_type_unit, 0, 0, cinematic_object_get_unit_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_cinematic_object_get_scenery_1 = { _hs_type_scenery, 0, 0, cinematic_object_get_scenery_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_cinematic_object_get_effect_scenery_1 = { _hs_type_effect_scenery, 0, 0, cinematic_object_get_effect_scenery_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_cinematic_reset_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_camera_set_briefing_1 = { _hs_type_void, 0, 0, camera_render_main_camera_to_texture_camera_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_cinematic_tag_reference_get_cinematic_1 = { _hs_type_cinematic_definition, 0, 0, cinematic_tag_reference_get_cinematic_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<2> k_hs_fn_cinematic_tag_reference_get_scene_2 = { _hs_type_cinematic_scene_definition, 0, 0, cinematic_tag_reference_get_scene_evaluate, 0, 2, { _hs_type_long_integer, _hs_type_long_integer } };
static const s_hs_function_definition_storage<4> k_hs_fn_cinematic_tag_reference_get_effect_4 = { _hs_type_effect, 0, 0, cinematic_tag_reference_get_effect_evaluate, 0, 4, { _hs_type_long_integer, _hs_type_long_integer, _hs_type_long_integer, _hs_type_long_integer } };
static const s_hs_function_definition_storage<4> k_hs_fn_cinematic_tag_reference_get_dialogue_4 = { _hs_type_sound, 0, 0, cinematic_tag_reference_get_dialogue_evaluate, 0, 4, { _hs_type_long_integer, _hs_type_long_integer, _hs_type_long_integer, _hs_type_long_integer } };
static const s_hs_function_definition_storage<4> k_hs_fn_cinematic_tag_reference_get_music_4 = { _hs_type_sound, 0, 0, cinematic_tag_reference_get_music_evaluate, 0, 4, { _hs_type_long_integer, _hs_type_long_integer, _hs_type_long_integer, _hs_type_long_integer } };
static const s_hs_function_definition_storage<4> k_hs_fn_cinematic_tag_reference_get_music_looping_4 = { _hs_type_looping_sound, 0, 0, cinematic_tag_reference_get_music_evaluate, 0, 4, { _hs_type_long_integer, _hs_type_long_integer, _hs_type_long_integer, _hs_type_long_integer } };
static const s_hs_function_definition_storage<3> k_hs_fn_cinematic_tag_reference_get_animation_3 = { _hs_type_animation_graph, 0, 0, cinematic_tag_reference_get_animation_evaluate, 0, 3, { _hs_type_long_integer, _hs_type_long_integer, _hs_type_long_integer } };
static const s_hs_function_definition_storage<3> k_hs_fn_cinematic_scripting_object_coop_flags_valid_3 = { _hs_type_boolean, 0, 0, cinematic_scripting_object_coop_flags_valid_evaluate, 0, 3, { _hs_type_long_integer, _hs_type_long_integer, _hs_type_long_integer } };
static const s_hs_function_definition_storage<4> k_hs_fn_cinematic_scripting_fade_out_4 = { _hs_type_void, 0, 0, cinematic_scripting_fade_out_evaluate, 0, 4, { _hs_type_real, _hs_type_real, _hs_type_real, _hs_type_short_integer } };
static const s_hs_function_definition_storage<4> k_hs_fn_cinematic_scripting_create_object_4 = { _hs_type_void, 0, 0, cinematic_scripting_create_object_evaluate, 0, 4, { _hs_type_long_integer, _hs_type_long_integer, _hs_type_long_integer, _hs_type_object_name } };
static const s_hs_function_definition_storage<3> k_hs_fn_cinematic_scripting_create_cinematic_object_3 = { _hs_type_void, 0, 0, cinematic_scripting_create_cinematic_object_evaluate, 0, 3, { _hs_type_long_integer, _hs_type_long_integer, _hs_type_long_integer } };
static const s_hs_function_definition_storage<5> k_hs_fn_cinematic_scripting_start_animation_5 = { _hs_type_void, 0, 0, cinematic_scripting_start_animation_evaluate, 0, 5, { _hs_type_long_integer, _hs_type_long_integer, _hs_type_long_integer, _hs_type_object, _hs_type_string_id } };
static const s_hs_function_definition_storage<4> k_hs_fn_cinematic_scripting_destroy_object_4 = { _hs_type_void, 0, 0, cinematic_scripting_destroy_object_evaluate, 0, 4, { _hs_type_long_integer, _hs_type_long_integer, _hs_type_long_integer, _hs_type_object } };
static const s_hs_function_definition_storage<5> k_hs_fn_cinematic_scripting_start_effect_5 = { _hs_type_void, 0, 0, cinematic_scripting_start_effect_evaluate, 0, 5, { _hs_type_long_integer, _hs_type_long_integer, _hs_type_long_integer, _hs_type_long_integer, _hs_type_object } };
static const s_hs_function_definition_storage<4> k_hs_fn_cinematic_scripting_start_music_4 = { _hs_type_void, 0, 0, cinematic_scripting_start_music_evaluate, 0, 4, { _hs_type_long_integer, _hs_type_long_integer, _hs_type_long_integer, _hs_type_long_integer } };
static const s_hs_function_definition_storage<5> k_hs_fn_cinematic_scripting_start_dialogue_5 = { _hs_type_void, 0, 0, cinematic_scripting_start_dialogue_evaluate, 0, 5, { _hs_type_long_integer, _hs_type_long_integer, _hs_type_long_integer, _hs_type_long_integer, _hs_type_object } };
static const s_hs_function_definition_storage<4> k_hs_fn_cinematic_scripting_stop_music_4 = { _hs_type_void, 0, 0, cinematic_scripting_stop_music_evaluate, 0, 4, { _hs_type_long_integer, _hs_type_long_integer, _hs_type_long_integer, _hs_type_long_integer } };
static const s_hs_function_definition_storage<7> k_hs_fn_cinematic_scripting_create_and_animate_object_7 = { _hs_type_void, 0, 0, cinematic_scripting_create_and_animate_object_evaluate, 0, 7, { _hs_type_long_integer, _hs_type_long_integer, _hs_type_long_integer, _hs_type_object_name, _hs_type_object, _hs_type_string_id, _hs_type_boolean } };
static const s_hs_function_definition_storage<6> k_hs_fn_cinematic_scripting_create_and_animate_cinematic_object_6 = { _hs_type_void, 0, 0, cinematic_scripting_create_and_animate_cinematic_object_evaluate, 0, 6, { _hs_type_long_integer, _hs_type_long_integer, _hs_type_long_integer, _hs_type_object, _hs_type_string_id, _hs_type_boolean } };
static const s_hs_function_definition_storage<6> k_hs_fn_cinematic_scripting_create_and_animate_object_no_animation_6 = { _hs_type_void, 0, 0, cinematic_scripting_create_and_animate_object_no_animation_evaluate, 0, 6, { _hs_type_long_integer, _hs_type_long_integer, _hs_type_long_integer, _hs_type_object_name, _hs_type_object, _hs_type_boolean } };
static const s_hs_function_definition_storage<5> k_hs_fn_cinematic_scripting_create_and_animate_cinematic_object_no_animation_5 = { _hs_type_void, 0, 0, cinematic_scripting_create_and_animate_cinematic_object_no_animation_evaluate, 0, 5, { _hs_type_long_integer, _hs_type_long_integer, _hs_type_long_integer, _hs_type_object, _hs_type_boolean } };
static const s_hs_function_definition_storage<4> k_hs_fn_cinematic_scripting_play_cortana_effect_4 = { _hs_type_void, 0, 0, cinematic_scripting_play_cortana_effect_evaluate, 0, 4, { _hs_type_long_integer, _hs_type_long_integer, _hs_type_long_integer, _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_attract_mode_start_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_attract_mode_set_seconds_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_game_won_0 = { _hs_type_void, 0, 0, game_won_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_game_lost_1 = { _hs_type_void, 0, 0, game_lost_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_game_revert_0 = { _hs_type_void, 0, 0, main_revert_map_scripting_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_game_is_cooperative_0 = { _hs_type_boolean, 0, 0, game_is_cooperative_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_game_is_playtest_0 = { _hs_type_boolean, 0, 0, game_is_playtest_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_game_can_use_flashlights_1 = { _hs_type_void, 0, 0, game_can_use_flashlights_set_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_game_save_and_quit_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_game_save_unsafe_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_game_insertion_point_unlock_1 = { _hs_type_void, 0, 0, game_insertion_point_unlock_evaluate, 0, 1, { _hs_type_short_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_game_insertion_point_lock_1 = { _hs_type_void, 0, 0, game_insertion_point_lock_evaluate, 0, 1, { _hs_type_short_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_saved_games_enumerate_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_enum_controller } };
static const s_hs_function_definition_storage<1> k_hs_fn_saved_games_delete_campaign_save_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_enum_controller } };
static const s_hs_function_definition_storage<1> k_hs_fn_saved_games_save_last_film_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_enum_controller } };
static const s_hs_function_definition_storage<1> k_hs_fn_saved_games_autosave_free_up_space_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<3> k_hs_fn_content_catalogue_display_status_3 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 3, { _hs_type_enum_controller, _hs_type_boolean, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_achievement_was_earned_by_player_2 = { _hs_type_boolean, 0, 0, scripting_gamer_has_achievement_by_name_evaluate, 0, 2, { _hs_type_enum_controller, _hs_type_string_id } };
static const s_hs_function_definition_storage<2> k_hs_fn_achievement_grant_to_player_2 = { _hs_type_void, 0, 0, scripting_grant_achievement_by_name_evaluate, 0, 2, { _hs_type_enum_controller, _hs_type_string_id } };
static const s_hs_function_definition_storage<1> k_hs_fn_achievements_enable_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_achievements_skip_validation_checks_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_debug_spawning_influencers_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_debug_spawning_respawn_zones_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_debug_spawning_proximity_forbid_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_debug_spawning_moving_vehicle_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_debug_spawning_weapon_influences_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_debug_spawning_dangerous_projectiles_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_debug_spawning_deployed_equipment_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_debug_spawning_proximity_enemy_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_debug_spawning_teammates_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_debug_spawning_random_influence_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_debug_spawning_nominal_weight_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_debug_spawning_natural_weight_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_debug_spawning_target_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_debug_spawning_use_history_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_debug_initial_spawn_point_objects_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_debug_respawn_point_objects_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_game_export_variant_settings_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_game_engine_event_test_general_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_game_engine_event_test_flavor_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_game_engine_event_test_slayer_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_game_engine_event_test_ctf_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_game_engine_event_test_oddball_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_game_engine_event_test_king_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_game_engine_event_test_vip_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_game_engine_event_test_juggernaut_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_game_engine_event_test_territories_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_game_engine_event_test_assault_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_game_engine_event_test_infection_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_core_load_0 = { _hs_type_void, 0, 0, main_load_core_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_core_load_name_1 = { _hs_type_void, 0, 0, main_load_core_name_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_core_save_0 = { _hs_type_void, 0, 0, main_save_core_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_core_save_name_1 = { _hs_type_void, 0, 0, main_save_core_name_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_core_load_game_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_core_load_game_name_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_core_regular_upload_to_debug_server_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_core_set_upload_option_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_force_debugger_not_present_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_force_debugger_always_present_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_game_safe_to_save_0 = { _hs_type_boolean, 0, 0, game_safe_to_save_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_game_safe_to_speak_0 = { _hs_type_boolean, 0, 0, game_safe_to_speak_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_game_all_quiet_0 = { _hs_type_boolean, 0, 0, game_all_quiet_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_game_save_0 = { _hs_type_void, 0, 0, game_save_safe_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_game_save_cancel_0 = { _hs_type_void, 0, 0, game_save_cancel_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_game_save_no_timeout_0 = { _hs_type_void, 0, 0, game_save_no_timeout_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_game_save_immediate_0 = { _hs_type_void, 0, 0, game_save_immediate_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_game_saving_0 = { _hs_type_boolean, 0, 0, game_saving_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_game_reverted_0 = { _hs_type_boolean, 0, 0, game_state_reverted_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<8> k_hs_fn_sound_set_tag_parameter_unsafe_8 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 8, { _hs_type_string, _hs_type_string, _hs_type_long_integer, _hs_type_long_integer, _hs_type_long_integer, _hs_type_real, _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_sound_impulse_predict_1 = { _hs_type_void, 0, 0, scripted_sound_predict_evaluate, 0, 1, { _hs_type_sound } };
static const s_hs_function_definition_storage<4> k_hs_fn_sound_impulse_trigger_4 = { _hs_type_void, 0, 0, scripted_sound_trigger_evaluate, 0, 4, { _hs_type_sound, _hs_type_object, _hs_type_real, _hs_type_long_integer } };
static const s_hs_function_definition_storage<3> k_hs_fn_sound_impulse_start_3 = { _hs_type_void, 0, 0, scripted_sound_new_evaluate, 0, 3, { _hs_type_sound, _hs_type_object, _hs_type_real } };
static const s_hs_function_definition_storage<5> k_hs_fn_sound_impulse_start_cinematic_5 = { _hs_type_void, 0, 0, scripted_sound_new_cutscene_evaluate, 0, 5, { _hs_type_sound, _hs_type_object, _hs_type_real, _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<4> k_hs_fn_sound_impulse_start_effect_4 = { _hs_type_void, 0, 0, scripted_sound_new_with_effect_evaluate, 0, 4, { _hs_type_sound, _hs_type_object, _hs_type_real, _hs_type_string_id } };
static const s_hs_function_definition_storage<5> k_hs_fn_sound_impulse_start_with_subtitle_5 = { _hs_type_void, 0, 0, scripted_sound_new_with_subtitle_evaluate, 0, 5, { _hs_type_sound, _hs_type_object, _hs_type_real, _hs_type_string_id, _hs_type_string_id } };
static const s_hs_function_definition_storage<1> k_hs_fn_sound_impulse_time_1 = { _hs_type_long_integer, 0, 0, scripted_sound_time_legacy_do_not_use_evaluate, 0, 1, { _hs_type_sound } };
static const s_hs_function_definition_storage<2> k_hs_fn_sound_impulse_time_2 = { _hs_type_long_integer, 0, 0, scripted_sound_time_explicit_hs_ticks_evaluate, 0, 2, { _hs_type_sound, _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_sound_impulse_language_time_1 = { _hs_type_long_integer, 0, 0, scripted_sound_language_time_explicit_hs_ticks_evaluate, 0, 1, { _hs_type_sound } };
static const s_hs_function_definition_storage<1> k_hs_fn_sound_impulse_stop_1 = { _hs_type_void, 0, 0, scripted_sound_stop_evaluate, 0, 1, { _hs_type_sound } };
static const s_hs_function_definition_storage<3> k_hs_fn_sound_impulse_start_3d_3 = { _hs_type_void, 0, 0, scripted_sound_new_3d_evaluate, 0, 3, { _hs_type_sound, _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_sound_impulse_mark_as_outro_1 = { _hs_type_void, 0, 0, scripted_sound_mark_as_outro_evaluate, 0, 1, { _hs_type_sound } };
static const s_hs_function_definition_storage<3> k_hs_fn_sound_impulse_start_naked_3 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 3, { _hs_type_sound, _hs_type_string_id, _hs_type_string_id } };
static const s_hs_function_definition_storage<1> k_hs_fn_sound_looping_predict_1 = { _hs_type_void, 0, 0, scripted_foley_predict_evaluate, 0, 1, { _hs_type_looping_sound } };
static const s_hs_function_definition_storage<3> k_hs_fn_sound_looping_start_3 = { _hs_type_void, 0, 0, scripted_looping_sound_start_evaluate, 0, 3, { _hs_type_looping_sound, _hs_type_object, _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_sound_looping_stop_1 = { _hs_type_void, 0, 0, scripted_looping_sound_stop_evaluate, 0, 1, { _hs_type_looping_sound } };
static const s_hs_function_definition_storage<1> k_hs_fn_sound_looping_stop_immediately_1 = { _hs_type_void, 0, 0, scripted_looping_sound_stop_immediately_evaluate, 0, 1, { _hs_type_looping_sound } };
static const s_hs_function_definition_storage<2> k_hs_fn_sound_looping_set_scale_2 = { _hs_type_void, 0, 0, scripted_looping_sound_set_scale_evaluate, 0, 2, { _hs_type_looping_sound, _hs_type_real } };
static const s_hs_function_definition_storage<2> k_hs_fn_sound_looping_set_alternate_2 = { _hs_type_void, 0, 0, scripted_looping_sound_set_alternate_evaluate, 0, 2, { _hs_type_looping_sound, _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_sound_loop_spam_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<2> k_hs_fn_sound_class_show_channel_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_string, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_sound_class_debug_sound_start_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_string, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_debug_sounds_enable_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_string, _hs_type_boolean } };
static const s_hs_function_definition_storage<3> k_hs_fn_sound_class_set_gain_3 = { _hs_type_void, 0, 0, scripting_sound_class_set_gain_evaluate, 0, 3, { _hs_type_string, _hs_type_real, _hs_type_short_integer } };
static const s_hs_function_definition_storage<3> k_hs_fn_sound_class_set_gain_db_3 = { _hs_type_void, 0, 0, scripting_sound_class_set_gain_db_evaluate, 0, 3, { _hs_type_string, _hs_type_real, _hs_type_short_integer } };
static const s_hs_function_definition_storage<2> k_hs_fn_sound_class_enable_ducker_2 = { _hs_type_void, 0, 0, scripting_sound_class_enable_ducker_evaluate, 0, 2, { _hs_type_string, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_debug_sound_environment_parameter_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_long_integer, _hs_type_real } };
static const s_hs_function_definition_storage<2> k_hs_fn_sound_set_global_effect_2 = { _hs_type_void, 0, 0, scripted_game_sound_player_effects_set_global_effect_evaluate, 0, 2, { _hs_type_string_id, _hs_type_real } };
static const s_hs_function_definition_storage<2> k_hs_fn_sound_set_global_effect_scale_2 = { _hs_type_void, 0, 0, scripted_game_sound_player_effects_set_global_effect_scale_evaluate, 0, 2, { _hs_type_string_id, _hs_type_real } };
static const s_hs_function_definition_storage<5> k_hs_fn_vehicle_auto_turret_5 = { _hs_type_void, 0, 0, vehicle_set_auto_turret_evaluate, 0, 5, { _hs_type_vehicle, _hs_type_trigger_volume, _hs_type_real, _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<2> k_hs_fn_vehicle_hover_2 = { _hs_type_void, 0, 0, vehicle_hover_evaluate, 0, 2, { _hs_type_vehicle, _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_vehicle_count_bipeds_killed_1 = { _hs_type_long_integer, 0, 0, vehicle_count_bipeds_killed_evaluate, 0, 1, { _hs_type_vehicle } };
static const s_hs_function_definition_storage<1> k_hs_fn_biped_ragdoll_1 = { _hs_type_void, 0, 0, biped_ragdoll_evaluate, 0, 1, { _hs_type_unit } };
static const s_hs_function_definition_storage<1> k_hs_fn_water_float_reset_1 = { _hs_type_void, 0, 0, water_physics_object_float_reset_evaluate, 0, 1, { _hs_type_object } };
static const s_hs_function_definition_storage<1> k_hs_fn_hud_show_training_text_1 = { _hs_type_void, 0, 0, player_training_show_scripted_training_text_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_hud_set_training_text_1 = { _hs_type_void, 0, 0, player_training_set_scripted_training_text_evaluate, 0, 1, { _hs_type_string_id } };
static const s_hs_function_definition_storage<1> k_hs_fn_hud_enable_training_1 = { _hs_type_void, 0, 0, player_training_enable_scripted_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_player_training_activate_flashlight_0 = { _hs_type_void, 0, 0, player_training_activate_flashlight_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_player_training_activate_crouch_0 = { _hs_type_void, 0, 0, player_training_activate_crouch_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_player_training_activate_stealth_0 = { _hs_type_void, 0, 0, player_training_activate_stealth_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_player_training_activate_equipment_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_player_training_activate_jump_0 = { _hs_type_void, 0, 0, player_training_activate_jump_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<3> k_hs_fn_hud_activate_team_nav_point_flag_3 = { _hs_type_void, 0, 0, chud_activate_team_nav_point_with_flag_evaluate, 0, 3, { _hs_type_enum_team, _hs_type_cutscene_flag, _hs_type_real } };
static const s_hs_function_definition_storage<2> k_hs_fn_hud_deactivate_team_nav_point_flag_2 = { _hs_type_void, 0, 0, chud_deactivate_team_nav_point_with_flag_evaluate, 0, 2, { _hs_type_enum_team, _hs_type_cutscene_flag } };
static const s_hs_function_definition_storage<3> k_hs_fn_chud_cortana_suck_3 = { _hs_type_void, 0, 0, hs_print_evaluate, 0, 3, { _hs_type_object, _hs_type_string_id, _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_chud_texture_cam_1 = { _hs_type_void, 0, 0, chud_texture_cam_set_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_chud_cortana_set_range_multiplier_1 = { _hs_type_void, 0, 0, hs_print_evaluate, 0, 1, { _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_play_cortana_effect_1 = { _hs_type_void, 0, 0, cortana_effect_play_evaluate, 0, 1, { _hs_type_string_id } };
static const s_hs_function_definition_storage<1> k_hs_fn_chud_show_1 = { _hs_type_void, 0, 0, chud_scripting_show_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_chud_show_weapon_stats_1 = { _hs_type_void, 0, 0, chud_scripting_show_weapon_stats_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_chud_show_crosshair_1 = { _hs_type_void, 0, 0, chud_scripting_show_crosshair_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_chud_show_shield_1 = { _hs_type_void, 0, 0, chud_scripting_show_shield_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_chud_show_grenades_1 = { _hs_type_void, 0, 0, chud_scripting_show_grenades_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_chud_show_messages_1 = { _hs_type_void, 0, 0, chud_scripting_show_messages_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_chud_show_motion_sensor_1 = { _hs_type_void, 0, 0, chud_scripting_show_motion_sensor_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_chud_show_spike_grenades_1 = { _hs_type_void, 0, 0, chud_scripting_show_spike_grenades_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_chud_show_fire_grenades_1 = { _hs_type_void, 0, 0, chud_scripting_show_fire_grenades_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_chud_cinematic_fade_2 = { _hs_type_void, 0, 0, chud_scripting_set_fade_evaluate, 0, 2, { _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_cls_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_events_spam_suppression_enable_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_error_geometry_show_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_error_geometry_hide_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_error_geometry_show_all_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_error_geometry_hide_all_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_error_geometry_list_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<3> k_hs_fn_player_effect_set_max_translation_3 = { _hs_type_void, 0, 0, scripted_player_effect_set_translation_evaluate, 0, 3, { _hs_type_real, _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<3> k_hs_fn_player_effect_set_max_rotation_3 = { _hs_type_void, 0, 0, scripted_player_effect_set_rotation_evaluate, 0, 3, { _hs_type_real, _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<2> k_hs_fn_player_effect_set_max_rumble_2 = { _hs_type_void, 0, 0, scripted_player_effect_set_rumble_evaluate, 0, 2, { _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<2> k_hs_fn_player_effect_start_2 = { _hs_type_void, 0, 0, scripted_player_effect_start_evaluate, 0, 2, { _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_player_effect_stop_1 = { _hs_type_void, 0, 0, scripted_player_effect_stop_evaluate, 0, 1, { _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_time_code_show_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_time_code_start_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_time_code_reset_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<2> k_hs_fn_script_screen_effect_set_value_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_short_integer, _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_cinematic_screen_effect_start_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_cinematic_screen_effect_set_crossfade_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_real } };
static const s_hs_function_definition_storage<2> k_hs_fn_cinematic_screen_effect_set_crossfade2_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_cinematic_screen_effect_stop_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_cinematic_set_near_clip_distance_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_cinematic_set_far_clip_distance_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_render_atmosphere_fog_1 = { _hs_type_void, 0, 0, rasterizer_game_state_set_atmosphere_fog_enable_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_motion_blur_1 = { _hs_type_void, 0, 0, rasterizer_game_state_set_motion_blur_enable_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_render_weather_1 = { _hs_type_void, 0, 0, rasterizer_game_state_set_weather_enable_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_render_patchy_fog_1 = { _hs_type_void, 0, 0, rasterizer_game_state_set_patchy_fog_enable_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<3> k_hs_fn_cinematic_set_environment_map_attenuation_3 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 3, { _hs_type_real, _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_cinematic_set_environment_map_bitmap_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_bitmap } };
static const s_hs_function_definition_storage<1> k_hs_fn_cinematic_reset_environment_map_bitmap_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<8> k_hs_fn_cinematic_set_environment_map_tint_8 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 8, { _hs_type_real, _hs_type_real, _hs_type_real, _hs_type_real, _hs_type_real, _hs_type_real, _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_cinematic_reset_environment_map_tint_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<3> k_hs_fn_cinematic_layer_3 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 3, { _hs_type_long_integer, _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_player_has_skills_0 = { _hs_type_boolean, 0, 0, ai_scripting_pathfinding_generate_all_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_player_has_mad_secret_skills_1 = { _hs_type_void, 0, 0, hs_print_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_controller_invert_look_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_controller_look_speed_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_short_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_controller_set_look_invert_1 = { _hs_type_void, 0, 0, player0_controller_set_look_invert_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_controller_get_look_invert_0 = { _hs_type_boolean, 0, 0, player0_controller_get_look_invert_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_user_interface_controller_get_last_level_played_1 = { _hs_type_long_integer, 0, 0, hs_user_interface_controller_get_last_level_played_evaluate, 0, 1, { _hs_type_short_integer } };
static const s_hs_function_definition_storage<2> k_hs_fn_controller_set_look_inverted_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_enum_controller, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_controller_set_vibration_enabled_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_enum_controller, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_controller_set_flight_stick_aircraft_controls_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_enum_controller, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_controller_set_auto_center_look_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_enum_controller, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_controller_set_crouch_lock_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_enum_controller, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_controller_set_button_preset_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_enum_controller, _hs_type_enum_button_preset } };
static const s_hs_function_definition_storage<2> k_hs_fn_controller_set_joystick_preset_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_enum_controller, _hs_type_enum_joystick_preset } };
static const s_hs_function_definition_storage<2> k_hs_fn_controller_set_look_sensitivity_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_enum_controller, _hs_type_short_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_controller_unlock_single_player_levels_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_enum_controller } };
static const s_hs_function_definition_storage<1> k_hs_fn_controller_lock_single_player_levels_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_enum_controller } };
static const s_hs_function_definition_storage<1> k_hs_fn_controller_unlock_skulls_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_enum_controller } };
static const s_hs_function_definition_storage<1> k_hs_fn_controller_lock_skulls_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_enum_controller } };
static const s_hs_function_definition_storage<1> k_hs_fn_controller_unlock_models_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_enum_controller } };
static const s_hs_function_definition_storage<1> k_hs_fn_controller_lock_models_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_enum_controller } };
static const s_hs_function_definition_storage<5> k_hs_fn_controller_set_single_player_level_completed_5 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 5, { _hs_type_enum_controller, _hs_type_long_integer, _hs_type_boolean, _hs_type_enum_game_difficulty, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_controller_set_primary_change_color_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_enum_controller, _hs_type_enum_player_color } };
static const s_hs_function_definition_storage<2> k_hs_fn_controller_set_secondary_change_color_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_enum_controller, _hs_type_enum_player_color } };
static const s_hs_function_definition_storage<2> k_hs_fn_controller_set_tertiary_change_color_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_enum_controller, _hs_type_enum_player_color } };
static const s_hs_function_definition_storage<2> k_hs_fn_controller_set_primary_emblem_color_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_enum_controller, _hs_type_enum_player_color } };
static const s_hs_function_definition_storage<2> k_hs_fn_controller_set_secondary_emblem_color_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_enum_controller, _hs_type_enum_player_color } };
static const s_hs_function_definition_storage<2> k_hs_fn_controller_set_background_emblem_color_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_enum_controller, _hs_type_enum_player_color } };
static const s_hs_function_definition_storage<2> k_hs_fn_controller_set_player_character_type_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_enum_controller, _hs_type_enum_player_character_type } };
static const s_hs_function_definition_storage<3> k_hs_fn_controller_set_emblem_info_3 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 3, { _hs_type_enum_controller, _hs_type_short_integer, _hs_type_short_integer } };
static const s_hs_function_definition_storage<2> k_hs_fn_controller_set_voice_output_setting_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_enum_controller, _hs_type_enum_voice_output_setting } };
static const s_hs_function_definition_storage<2> k_hs_fn_controller_set_voice_mask_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_enum_controller, _hs_type_enum_voice_mask } };
static const s_hs_function_definition_storage<2> k_hs_fn_controller_set_subtitle_setting_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_enum_controller, _hs_type_enum_subtitle_setting } };
static const s_hs_function_definition_storage<2> k_hs_fn_controller_set_unsignedin_user_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_enum_controller, _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_controller_display_storage_device_selection_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_enum_controller } };
static const s_hs_function_definition_storage<1> k_hs_fn_font_cache_bitmap_save_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_ui_debug_load_main_menu_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_ui_debug_text_bounds_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_ui_debug_text_font_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_ui_debug_show_title_safe_bounds_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_ui_debug_element_bounds_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_ui_memory_dump_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_ui_time_scale_step_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_xoverlapped_debug_render_1 = { _hs_type_void, 0, 0, overlapped_task_toggle_debug_rendering_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_gui_load_screen_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string_id } };
static const s_hs_function_definition_storage<1> k_hs_fn_gui_reset_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_gui_start_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_gui_stop_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<3> k_hs_fn_gui_error_post_3 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 3, { _hs_type_string_id, _hs_type_long_integer, _hs_type_boolean } };
static const s_hs_function_definition_storage<3> k_hs_fn_gui_error_post_toast_3 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 3, { _hs_type_string_id, _hs_type_long_integer, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_gui_error_resolve_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_string_id, _hs_type_long_integer } };
static const s_hs_function_definition_storage<2> k_hs_fn_gui_error_clear_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_string_id, _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_gui_dialog_show_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string_id } };
static const s_hs_function_definition_storage<1> k_hs_fn_gui_spartan_milestone_show_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_short_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_gui_spartan_rank_show_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_short_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_gui_print_active_screens_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_gui_print_active_screen_strings_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<3> k_hs_fn_gui_debug_screen_name_3 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 3, { _hs_type_string_id, _hs_type_boolean, _hs_type_boolean } };
static const s_hs_function_definition_storage<3> k_hs_fn_gui_debug_screen_animation_3 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 3, { _hs_type_string_id, _hs_type_boolean, _hs_type_boolean } };
static const s_hs_function_definition_storage<3> k_hs_fn_gui_debug_screen_bounds_3 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 3, { _hs_type_string_id, _hs_type_boolean, _hs_type_boolean } };
static const s_hs_function_definition_storage<3> k_hs_fn_gui_debug_screen_rotation_3 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 3, { _hs_type_string_id, _hs_type_boolean, _hs_type_boolean } };
static const s_hs_function_definition_storage<3> k_hs_fn_gui_debug_group_name_3 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 3, { _hs_type_string_id, _hs_type_boolean, _hs_type_boolean } };
static const s_hs_function_definition_storage<3> k_hs_fn_gui_debug_group_animation_3 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 3, { _hs_type_string_id, _hs_type_boolean, _hs_type_boolean } };
static const s_hs_function_definition_storage<3> k_hs_fn_gui_debug_group_bounds_3 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 3, { _hs_type_string_id, _hs_type_boolean, _hs_type_boolean } };
static const s_hs_function_definition_storage<3> k_hs_fn_gui_debug_group_rotation_3 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 3, { _hs_type_string_id, _hs_type_boolean, _hs_type_boolean } };
static const s_hs_function_definition_storage<3> k_hs_fn_gui_debug_list_name_3 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 3, { _hs_type_string_id, _hs_type_boolean, _hs_type_boolean } };
static const s_hs_function_definition_storage<3> k_hs_fn_gui_debug_list_animation_3 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 3, { _hs_type_string_id, _hs_type_boolean, _hs_type_boolean } };
static const s_hs_function_definition_storage<3> k_hs_fn_gui_debug_list_bounds_3 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 3, { _hs_type_string_id, _hs_type_boolean, _hs_type_boolean } };
static const s_hs_function_definition_storage<3> k_hs_fn_gui_debug_list_rotation_3 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 3, { _hs_type_string_id, _hs_type_boolean, _hs_type_boolean } };
static const s_hs_function_definition_storage<3> k_hs_fn_gui_debug_list_item_name_3 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 3, { _hs_type_string_id, _hs_type_boolean, _hs_type_boolean } };
static const s_hs_function_definition_storage<3> k_hs_fn_gui_debug_list_item_animation_3 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 3, { _hs_type_string_id, _hs_type_boolean, _hs_type_boolean } };
static const s_hs_function_definition_storage<3> k_hs_fn_gui_debug_list_item_bounds_3 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 3, { _hs_type_string_id, _hs_type_boolean, _hs_type_boolean } };
static const s_hs_function_definition_storage<3> k_hs_fn_gui_debug_list_item_rotation_3 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 3, { _hs_type_string_id, _hs_type_boolean, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_gui_debug_text_name_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_string_id, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_gui_debug_text_animation_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_string_id, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_gui_debug_text_bounds_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_string_id, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_gui_debug_text_rotation_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_string_id, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_gui_debug_bitmap_name_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_string_id, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_gui_debug_bitmap_animation_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_string_id, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_gui_debug_bitmap_bounds_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_string_id, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_gui_debug_bitmap_rotation_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_string_id, _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_gui_debug_music_state_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_cc_enable_1 = { _hs_type_void, 0, 0, closed_caption_enable_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_cc_test_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_objectives_clear_0 = { _hs_type_void, 0, 0, user_interface_objectives_clear_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_objectives_show_up_to_1 = { _hs_type_void, 0, 0, user_interface_primary_objectives_show_up_to_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_objectives_finish_up_to_1 = { _hs_type_void, 0, 0, user_interface_primary_objectives_finish_up_to_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_objectives_secondary_show_1 = { _hs_type_void, 0, 0, user_interface_secondary_objective_show_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_objectives_secondary_finish_1 = { _hs_type_void, 0, 0, user_interface_secondary_objective_finish_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_objectives_secondary_unavailable_1 = { _hs_type_void, 0, 0, user_interface_secondary_objective_make_unavailable_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_input_suppress_rumble_1 = { _hs_type_void, 0, 0, input_feedback_suppress_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_input_disable_claw_button_combos_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_update_remote_camera_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_net_build_network_config_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_net_build_game_variant_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_net_verify_game_variant_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_net_load_and_use_game_variant_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_net_use_hopper_directory_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_net_quality_dump_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_net_quality_clear_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<2> k_hs_fn_net_quality_set_connection_badness_history_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_boolean, _hs_type_short_integer } };
static const s_hs_function_definition_storage<2> k_hs_fn_net_quality_set_squad_host_badness_history_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_boolean, _hs_type_short_integer } };
static const s_hs_function_definition_storage<2> k_hs_fn_net_quality_set_squad_client_badness_history_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_boolean, _hs_type_short_integer } };
static const s_hs_function_definition_storage<2> k_hs_fn_net_quality_set_group_host_badness_history_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_boolean, _hs_type_short_integer } };
static const s_hs_function_definition_storage<2> k_hs_fn_net_quality_set_group_client_badness_history_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_boolean, _hs_type_short_integer } };
static const s_hs_function_definition_storage<2> k_hs_fn_net_quality_set_estimated_bandwidth_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_boolean, _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_net_join_friend_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_net_join_squad_to_friend_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_net_join_sessionid_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_net_join_squad_to_sessionid_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_net_enable_join_friend_loop_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_net_set_maximum_player_count_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_net_status_filter_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_net_sim_reset_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_net_sim_spike_now_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_net_sim_dropspike_now_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_net_test_ping_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_net_test_channel_delete_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_net_test_delegate_host_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_net_test_delegate_leader_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_net_test_map_name_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_net_test_variant_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_net_test_campaign_difficulty_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_short_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_net_test_player_color_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_net_test_reset_objects_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_net_test_fatal_error_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_net_set_machine_name_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_events_enabled_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_events_disable_suppression_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_event_global_display_category_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_enum_event } };
static const s_hs_function_definition_storage<1> k_hs_fn_event_global_log_category_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_enum_event } };
static const s_hs_function_definition_storage<1> k_hs_fn_event_global_remote_log_category_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_enum_event } };
static const s_hs_function_definition_storage<2> k_hs_fn_event_display_category_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_string, _hs_type_enum_event } };
static const s_hs_function_definition_storage<2> k_hs_fn_event_force_display_category_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_string, _hs_type_enum_event } };
static const s_hs_function_definition_storage<2> k_hs_fn_event_log_category_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_string, _hs_type_enum_event } };
static const s_hs_function_definition_storage<2> k_hs_fn_event_remote_log_category_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_string, _hs_type_enum_event } };
static const s_hs_function_definition_storage<2> k_hs_fn_event_debugger_break_category_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_string, _hs_type_enum_event } };
static const s_hs_function_definition_storage<2> k_hs_fn_event_halt_category_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_string, _hs_type_enum_event } };
static const s_hs_function_definition_storage<1> k_hs_fn_event_list_categories_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_events_suppress_console_display_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_play_bink_movie_1 = { _hs_type_void, 0, 0, play_bink_movie_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_play_bink_movie_from_tag_1 = { _hs_type_void, 0, 0, play_bink_movie_from_tag_evaluate, 0, 1, { _hs_type_bink_definition } };
static const s_hs_function_definition_storage<1> k_hs_fn_play_credits_skip_to_menu_0 = { _hs_type_void, 0, 0, play_credits_movie_skippable_to_main_menu_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_bink_time_0 = { _hs_type_long_integer, 0, 0, bink_playback_time_left_hs_ticks_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_set_global_doppler_factor_1 = { _hs_type_void, 0, 0, hs_print_evaluate, 0, 1, { _hs_type_real } };
static const s_hs_function_definition_storage<2> k_hs_fn_set_global_mixbin_headroom_2 = { _hs_type_void, 0, 0, hs_print_evaluate, 0, 2, { _hs_type_long_integer, _hs_type_long_integer } };
static const s_hs_function_definition_storage<2> k_hs_fn_debug_sound_environment_source_parameter_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_long_integer, _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_data_mine_set_mission_segment_1 = { _hs_type_void, 0, 0, hs_print_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_data_mine_insert_1 = { _hs_type_void, 0, 0, hs_print_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_data_mine_upload_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_data_mine_enable_1 = { _hs_type_void, 0, 0, hs_print_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_data_mine_flush_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_data_mine_debug_menu_setting_1 = { _hs_type_void, 0, 0, hs_print_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_data_mine_open_debug_menu_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_data_mine_set_display_mission_segment_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<5> k_hs_fn_test_memory_allocators_5 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 5, { _hs_type_long_integer, _hs_type_short_integer, _hs_type_short_integer, _hs_type_short_integer, _hs_type_long_integer } };
static const s_hs_function_definition_storage<6> k_hs_fn_test_memory_allocators_6 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 6, { _hs_type_long_integer, _hs_type_short_integer, _hs_type_short_integer, _hs_type_short_integer, _hs_type_long_integer, _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_display_video_standard_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_test_xcr_monkey_enable_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_test_show_guide_status_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_test_show_users_xuids_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<2> k_hs_fn_test_show_are_users_friends_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_long_integer, _hs_type_string } };
static const s_hs_function_definition_storage<2> k_hs_fn_test_invite_friend_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_long_integer, _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_test_get_squad_session_id_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_test_auto_get_screens_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<2> k_hs_fn_test_auto_get_screen_widgets_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_long_integer, _hs_type_long_integer } };
static const s_hs_function_definition_storage<2> k_hs_fn_test_auto_screen_get_datasources_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_long_integer, _hs_type_long_integer } };
static const s_hs_function_definition_storage<3> k_hs_fn_test_auto_screen_get_data_columns_3 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 3, { _hs_type_long_integer, _hs_type_long_integer, _hs_type_string_id } };
static const s_hs_function_definition_storage<4> k_hs_fn_test_auto_screen_get_data_4 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 4, { _hs_type_long_integer, _hs_type_long_integer, _hs_type_string_id, _hs_type_string_id } };
static const s_hs_function_definition_storage<5> k_hs_fn_test_auto_screen_invoke_list_item_by_name_5 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 5, { _hs_type_long_integer, _hs_type_long_integer, _hs_type_string_id, _hs_type_string_id, _hs_type_string_id } };
static const s_hs_function_definition_storage<5> k_hs_fn_test_auto_screen_invoke_list_item_by_text_5 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 5, { _hs_type_long_integer, _hs_type_long_integer, _hs_type_string_id, _hs_type_string_id, _hs_type_string } };
static const s_hs_function_definition_storage<4> k_hs_fn_test_auto_screen_invoke_list_item_by_handle_4 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 4, { _hs_type_long_integer, _hs_type_long_integer, _hs_type_string_id, _hs_type_long_integer } };
static const s_hs_function_definition_storage<3> k_hs_fn_test_auto_screen_send_button_press_3 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 3, { _hs_type_long_integer, _hs_type_long_integer, _hs_type_string } };
static const s_hs_function_definition_storage<2> k_hs_fn_test_download_storage_file_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_string, _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_test_game_results_save_to_file_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_test_game_results_load_from_file_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_test_roster_save_to_file_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_test_roster_load_from_file_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<3> k_hs_fn_test_fragment_utility_drive_3 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 3, { _hs_type_long_integer, _hs_type_long_integer, _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_clear_webcache_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_force_manifest_redownload_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_online_files_retry_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<2> k_hs_fn_online_files_upload_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_string, _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_online_files_throttle_bandwidth_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_online_marketplace_refresh_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_webstats_disable_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_webstats_test_submit_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_webstats_test_submit_multiplayer_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_webstats_test_submit_campaign_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_webstats_throttle_bandwidth_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_netdebug_prefer_internet_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_flag_new_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_string, _hs_type_string } };
static const s_hs_function_definition_storage<2> k_hs_fn_flag_new_at_look_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_string, _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_flags_clear_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_flags_default_name_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_flags_default_comment_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_flags_set_filter_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_bug_now_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_bug_now_lite_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_bug_now_auto_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_object_list_children_2 = { _hs_type_object_list, 0, 0, object_list_children_by_definition_evaluate, 0, 2, { _hs_type_object, _hs_type_object_definition } };
static const s_hs_function_definition_storage<2> k_hs_fn_voice_set_outgoing_channel_count_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_long_integer, _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_voice_set_voice_repeater_peer_index_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<3> k_hs_fn_voice_set_mute_3 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 3, { _hs_type_long_integer, _hs_type_long_integer, _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_net_leaderboard_clear_hopper_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_net_leaderboard_clear_global_arbitrated_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_net_leaderboard_clear_global_unarbitrated_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_net_leaderboard_refresh_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_dump_loaded_tags_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<3> k_hs_fn_interpolator_start_3 = { _hs_type_long_integer, 0, 0, hs_interpolator_start_evaluate, 0, 3, { _hs_type_string_id, _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<3> k_hs_fn_interpolator_start_smooth_3 = { _hs_type_long_integer, 0, 0, hs_interpolator_start_smooth_evaluate, 0, 3, { _hs_type_string_id, _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_interpolator_stop_1 = { _hs_type_long_integer, 0, 0, hs_interpolator_stop_evaluate, 0, 1, { _hs_type_string_id } };
static const s_hs_function_definition_storage<1> k_hs_fn_interpolator_restart_1 = { _hs_type_long_integer, 0, 0, hs_interpolator_restart_evaluate, 0, 1, { _hs_type_string_id } };
static const s_hs_function_definition_storage<1> k_hs_fn_interpolator_is_active_1 = { _hs_type_boolean, 0, 0, hs_interpolator_is_active_evaluate, 0, 1, { _hs_type_string_id } };
static const s_hs_function_definition_storage<1> k_hs_fn_interpolator_is_finished_1 = { _hs_type_boolean, 0, 0, hs_interpolator_is_finished_evaluate, 0, 1, { _hs_type_string_id } };
static const s_hs_function_definition_storage<2> k_hs_fn_interpolator_set_current_value_2 = { _hs_type_long_integer, 0, 0, hs_interpolator_set_current_value_evaluate, 0, 2, { _hs_type_string_id, _hs_type_real } };
static const s_hs_function_definition_storage<2> k_hs_fn_interpolator_get_current_value_2 = { _hs_type_real, 0, 0, hs_interpolator_get_current_value_evaluate, 0, 2, { _hs_type_string_id, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_interpolator_get_start_value_2 = { _hs_type_real, 0, 0, hs_interpolator_get_start_value_evaluate, 0, 2, { _hs_type_string_id, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_interpolator_get_final_value_2 = { _hs_type_real, 0, 0, hs_interpolator_get_final_value_evaluate, 0, 2, { _hs_type_string_id, _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_interpolator_get_current_phase_1 = { _hs_type_real, 0, 0, hs_interpolator_get_current_phase_evaluate, 0, 1, { _hs_type_string_id } };
static const s_hs_function_definition_storage<1> k_hs_fn_interpolator_get_current_time_fraction_1 = { _hs_type_real, 0, 0, hs_interpolator_get_current_time_fraction_evaluate, 0, 1, { _hs_type_string_id } };
static const s_hs_function_definition_storage<1> k_hs_fn_interpolator_get_start_time_1 = { _hs_type_real, 0, 0, hs_interpolator_get_start_time_evaluate, 0, 1, { _hs_type_string_id } };
static const s_hs_function_definition_storage<1> k_hs_fn_interpolator_get_final_time_1 = { _hs_type_real, 0, 0, hs_interpolator_get_final_time_evaluate, 0, 1, { _hs_type_string_id } };
static const s_hs_function_definition_storage<3> k_hs_fn_interpolator_evaluate_at_3 = { _hs_type_real, 0, 0, hs_interpolator_evaluate_at_evaluate, 0, 3, { _hs_type_string_id, _hs_type_real, _hs_type_boolean } };
static const s_hs_function_definition_storage<3> k_hs_fn_interpolator_evaluate_at_time_fraction_3 = { _hs_type_real, 0, 0, hs_interpolator_evaluate_at_time_fraction_evaluate, 0, 3, { _hs_type_string_id, _hs_type_real, _hs_type_boolean } };
static const s_hs_function_definition_storage<3> k_hs_fn_interpolator_evaluate_at_time_3 = { _hs_type_real, 0, 0, hs_interpolator_evaluate_at_time_evaluate, 0, 3, { _hs_type_string_id, _hs_type_real, _hs_type_boolean } };
static const s_hs_function_definition_storage<3> k_hs_fn_interpolator_evaluate_at_time_delta_3 = { _hs_type_real, 0, 0, hs_interpolator_evaluate_at_time_delta_evaluate, 0, 3, { _hs_type_string_id, _hs_type_real, _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_interpolator_stop_all_0 = { _hs_type_void, 0, 0, hs_interpolator_stop_all_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_interpolator_restart_all_0 = { _hs_type_void, 0, 0, hs_interpolator_restart_all_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_interpolator_flip_0 = { _hs_type_void, 0, 0, hs_interpolator_flip_last_interpolator_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_set_pc_runtime_language_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_animation_cache_stats_reset_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<3> k_hs_fn_cinematic_clone_players_weapon_3 = { _hs_type_void, 0, 0, cinematic_create_and_attach_players_weapon_evaluate, 0, 3, { _hs_type_object, _hs_type_string_id, _hs_type_string_id } };
static const s_hs_function_definition_storage<4> k_hs_fn_cinematic_move_attached_objects_4 = { _hs_type_void, 0, 0, cinematic_move_attached_objects_evaluate, 0, 4, { _hs_type_object, _hs_type_string_id, _hs_type_string_id, _hs_type_string_id } };
static const s_hs_function_definition_storage<1> k_hs_fn_vehicle_enable_ghost_effects_1 = { _hs_type_void, 0, 0, vehicle_enable_ghost_effects_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<6> k_hs_fn_set_global_sound_environment_6 = { _hs_type_void, 0, 0, scripting_game_sound_set_global_environment_evaluate, 0, 6, { _hs_type_real, _hs_type_real, _hs_type_real, _hs_type_real, _hs_type_long_integer, _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_reset_dsp_image_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_game_save_cinematic_skip_0 = { _hs_type_void, 0, 0, game_save_cinematic_skip_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_cinematic_outro_start_0 = { _hs_type_void, 0, 0, cinematic_outro_start_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_cinematic_enable_ambience_details_1 = { _hs_type_void, 0, 0, scripting_game_sound_enable_ambience_details_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_rasterizer_bloom_override_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_rasterizer_bloom_override_reset_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_rasterizer_bloom_override_blur_amount_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_rasterizer_bloom_override_threshold_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_rasterizer_bloom_override_brightness_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_rasterizer_bloom_override_box_factor_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_rasterizer_bloom_override_max_factor_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_rasterizer_bloom_override_silver_bullet_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_rasterizer_bloom_override_only_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_rasterizer_bloom_override_high_res_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_rasterizer_bloom_override_brightness_alpha_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_rasterizer_bloom_override_max_factor_alpha_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_cache_block_for_one_frame_0 = { _hs_type_void, 0, 0, observer_block_for_one_frame_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_sound_suppress_ambience_update_on_revert_0 = { _hs_type_void, 0, 0, scripting_game_sound_suppress_ambience_update_on_revert_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_render_autoexposure_enable_1 = { _hs_type_void, 0, 0, render_enable_autoexposure_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<5> k_hs_fn_render_exposure_full_5 = { _hs_type_void, 0, 0, render_animate_exposure_full_evaluate, 0, 5, { _hs_type_real, _hs_type_real, _hs_type_real, _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<2> k_hs_fn_render_exposure_fade_in_2 = { _hs_type_void, 0, 0, render_animate_exposure_evaluate, 0, 2, { _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_render_exposure_fade_out_1 = { _hs_type_void, 0, 0, render_animate_exposure_fade_out_evaluate, 0, 1, { _hs_type_real } };
static const s_hs_function_definition_storage<2> k_hs_fn_render_exposure_2 = { _hs_type_void, 0, 0, render_animate_exposure_evaluate, 0, 2, { _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_render_autoexposure_instant_1 = { _hs_type_void, 0, 0, render_autoexposure_instant_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_render_exposure_set_environment_darken_1 = { _hs_type_void, 0, 0, render_exposure_set_environment_darken_evaluate, 0, 1, { _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_render_depth_of_field_enable_1 = { _hs_type_void, 0, 0, render_enable_depth_of_field_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<4> k_hs_fn_render_depth_of_field_4 = { _hs_type_void, 0, 0, render_animate_depth_of_field_evaluate, 0, 4, { _hs_type_real, _hs_type_real, _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_render_dof_focus_depth_1 = { _hs_type_void, 0, 0, render_set_depth_of_field_evaluate, 0, 1, { _hs_type_real } };
static const s_hs_function_definition_storage<2> k_hs_fn_render_dof_blur_animate_2 = { _hs_type_void, 0, 0, render_animate_depth_of_field_blur_evaluate, 0, 2, { _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_render_debug_video_mode_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_cinematic_lightmap_shadow_disable_0 = { _hs_type_void, 0, 0, hs_disable_cinematic_lightmap_shadow_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_cinematic_lightmap_shadow_enable_0 = { _hs_type_void, 0, 0, hs_enable_cinematic_lightmap_shadow_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<2> k_hs_fn_predict_animation_2 = { _hs_type_void, 0, 0, hs_print_evaluate, 0, 2, { _hs_type_animation_graph, _hs_type_string_id } };
static const s_hs_function_definition_storage<1> k_hs_fn_mp_players_by_team_1 = { _hs_type_object_list, 0, 0, game_engine_players_by_team_evaluate, 0, 1, { _hs_type_enum_mp_team } };
static const s_hs_function_definition_storage<1> k_hs_fn_mp_active_player_count_by_team_1 = { _hs_type_long_integer, 0, 0, game_engine_active_player_count_by_team_evaluate, 0, 1, { _hs_type_enum_mp_team } };
static const s_hs_function_definition_storage<1> k_hs_fn_deterministic_end_game_0 = { _hs_type_void, 0, 0, game_engine_finish_game_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_mp_game_won_1 = { _hs_type_void, 0, 0, game_engine_game_won_evaluate, 0, 1, { _hs_type_enum_mp_team } };
static const s_hs_function_definition_storage<1> k_hs_fn_mp_respawn_override_timers_1 = { _hs_type_void, 0, 0, game_engine_respawn_override_timers_evaluate, 0, 1, { _hs_type_enum_mp_team } };
static const s_hs_function_definition_storage<2> k_hs_fn_mp_ai_allegiance_2 = { _hs_type_void, 0, 0, game_engine_ai_scripting_allegiance_evaluate, 0, 2, { _hs_type_enum_team, _hs_type_enum_mp_team } };
static const s_hs_function_definition_storage<2> k_hs_fn_mp_allegiance_2 = { _hs_type_void, 0, 0, game_engine_mp_team_allegiance_evaluate, 0, 2, { _hs_type_enum_mp_team, _hs_type_enum_mp_team } };
static const s_hs_function_definition_storage<1> k_hs_fn_mp_round_started_0 = { _hs_type_boolean, 0, 0, game_engine_in_round_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_give_medal_1 = { _hs_type_void, 0, 0, game_engine_debug_award_medal_evaluate, 0, 1, { _hs_type_short_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_mp_scripts_reset_0 = { _hs_type_void, 0, 0, hs_reset_scripts_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_mp_ai_place_1 = { _hs_type_void, 0, 0, ai_scripting_place_multiplayer_cinematic_evaluate, 0, 1, { _hs_type_ai } };
static const s_hs_function_definition_storage<2> k_hs_fn_mp_ai_place_2 = { _hs_type_void, 0, 0, ai_scripting_place2_multiplayer_cinematic_evaluate, 0, 2, { _hs_type_ai, _hs_type_short_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_mp_ai_kill_1 = { _hs_type_void, 0, 0, ai_scripting_kill_multiplayer_cinematic_evaluate, 0, 1, { _hs_type_ai } };
static const s_hs_function_definition_storage<1> k_hs_fn_mp_ai_kill_silent_1 = { _hs_type_void, 0, 0, ai_scripting_kill_silent_multiplayer_cinematic_evaluate, 0, 1, { _hs_type_ai } };
static const s_hs_function_definition_storage<1> k_hs_fn_mp_object_create_1 = { _hs_type_void, 0, 0, hs_object_create_multiplayer_cinematic_evaluate, 0, 1, { _hs_type_object_name } };
static const s_hs_function_definition_storage<1> k_hs_fn_mp_object_create_clone_1 = { _hs_type_void, 0, 0, hs_object_create_clone_multiplayer_cinematic_evaluate, 0, 1, { _hs_type_object_name } };
static const s_hs_function_definition_storage<1> k_hs_fn_mp_object_create_anew_1 = { _hs_type_void, 0, 0, hs_object_create_anew_multiplayer_cinematic_evaluate, 0, 1, { _hs_type_object_name } };
static const s_hs_function_definition_storage<1> k_hs_fn_mp_object_destroy_1 = { _hs_type_void, 0, 0, hs_object_destroy_evaluate, 0, 1, { _hs_type_object } };
static const s_hs_function_definition_storage<1> k_hs_fn_tag_file_set_backend_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<2> k_hs_fn_mp_object_belongs_to_team_2 = { _hs_type_void, 0, 0, game_engine_give_object_ownership_to_team_evaluate, 0, 2, { _hs_type_object, _hs_type_enum_mp_team } };
static const s_hs_function_definition_storage<2> k_hs_fn_mp_weapon_belongs_to_team_2 = { _hs_type_void, 0, 0, game_engine_give_object_ownership_to_team_evaluate, 0, 2, { _hs_type_object, _hs_type_enum_mp_team } };
static const s_hs_function_definition_storage<1> k_hs_fn_mp_debug_goal_object_boundary_geometry_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_mp_dump_candy_monitor_state_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<2> k_hs_fn_set_camera_third_person_2 = { _hs_type_void, 0, 0, director_set_camera_third_person_evaluate, 0, 2, { _hs_type_long_integer, _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_get_camera_third_person_1 = { _hs_type_boolean, 0, 0, director_get_camera_third_person_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_determinism_debug_manager_enable_logging_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_determinism_debug_manager_set_trace_flags_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_determinism_debug_manager_enable_game_state_checksum_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_determinism_debug_manager_enable_trace_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_determinism_debug_manager_set_consumer_sample_level_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_string, _hs_type_long_integer } };
static const s_hs_function_definition_storage<2> k_hs_fn_saved_film_play_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_enum_controller, _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_saved_film_play_last_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_saved_film_toggle_debug_saving_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_saved_films_delete_on_level_load_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_saved_films_show_timestamp_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_saved_film_manager_should_record_film_default_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_mover_set_program_2 = { _hs_type_boolean, 0, 0, mover_scripting_set_program_evaluate, 0, 2, { _hs_type_object, _hs_type_short_integer } };
static const s_hs_function_definition_storage<2> k_hs_fn_determinism_log_compare_log_files_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_string, _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_floating_point_exceptions_enable_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_determinism_debug_manager_enable_log_file_comparision_on_oos_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_event_logs_snapshot_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_tag_reload_force_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_tag_unload_force_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_tag_load_force_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_predict_bink_movie_1 = { _hs_type_void, 0, 0, predict_bink_movie_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_predict_bink_movie_from_tag_1 = { _hs_type_void, 0, 0, predict_bink_movie_from_tag_evaluate, 0, 1, { _hs_type_bink_definition } };
static const s_hs_function_definition_storage<1> k_hs_fn_profiler_dump_history_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<2> k_hs_fn_camera_set_mode_2 = { _hs_type_void, 0, 0, hs_director_set_camera_mode_evaluate, 0, 2, { _hs_type_long_integer, _hs_type_long_integer } };
static const s_hs_function_definition_storage<2> k_hs_fn_camera_set_flying_cam_at_point_2 = { _hs_type_void, 0, 0, director_setup_flying_camera_at_scenario_point_evaluate, 0, 2, { _hs_type_long_integer, _hs_type_cutscene_camera_point } };
static const s_hs_function_definition_storage<1> k_hs_fn_game_coop_player_count_0 = { _hs_type_long_integer, 0, 0, game_coop_player_count_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_player_force_mode_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string_id } };
static const s_hs_function_definition_storage<1> k_hs_fn_profiler_output_pulse_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_string_id_name_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_find_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<3> k_hs_fn_add_recycling_volume_3 = { _hs_type_void, 0, 0, object_recycling_system_add_volume_evaluate, 0, 3, { _hs_type_trigger_volume, _hs_type_long_integer, _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_tag_resources_set_per_frame_publish_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_object_recycling_clear_history_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_dump_cinematics_script_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_global_preferences_clear_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_network_storage_set_storage_subdirectory_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_network_storage_set_storage_user_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_status_line_dump_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_game_tick_get_0 = { _hs_type_long_integer, 0, 0, game_time_get_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_loop_it_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_loop_clear_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_status_lines_enable_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_status_lines_disable_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_on_target_platform_0 = { _hs_type_boolean, 0, 0, runtime_platform_on_target_platform_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_profile_activate_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_profile_deactivate_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<2> k_hs_fn_net_game_set_player_standing_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_string, _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_net_get_game_id_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_generate_rsa_2048_key_pair_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_create_secure_test_file_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_net_test_matchmaking_hopper_list_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_net_test_matchmaking_hopper_game_list_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_net_test_matchmaking_hopper_set_game_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_saved_film_set_pending_playback_game_speed_1 = { _hs_type_void, 0, 0, saved_film_manager_set_playback_game_speed_evaluate, 0, 1, { _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_noguchis_mystery_tour_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_designer_zone_sync_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_dump_designer_zone_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_designer_zone } };
static const s_hs_function_definition_storage<1> k_hs_fn_designer_zone_activate_1 = { _hs_type_void, 0, 0, main_activate_designer_zone_evaluate, 0, 1, { _hs_type_designer_zone } };
static const s_hs_function_definition_storage<1> k_hs_fn_designer_zone_deactivate_1 = { _hs_type_void, 0, 0, main_deactivate_designer_zone_evaluate, 0, 1, { _hs_type_designer_zone } };
static const s_hs_function_definition_storage<2> k_hs_fn_object_set_always_active_2 = { _hs_type_void, 0, 0, object_set_always_active_evaluate, 0, 2, { _hs_type_object, _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_saved_film_seek_to_film_tick_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_tag_is_active_1 = { _hs_type_boolean, 0, 0, scenario_active_zone_is_tag_available_evaluate, 0, 1, { _hs_type_any_tag_not_resolving } };
static const s_hs_function_definition_storage<1> k_hs_fn_tag_resources_set_incremental_publish_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_tag_resources_enable_optional_caching_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_dump_active_resources_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<2> k_hs_fn_object_set_persistent_2 = { _hs_type_void, 0, 0, object_set_invalid_for_recycling_evaluate, 0, 2, { _hs_type_object, _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_display_zone_size_estimates_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_report_zone_size_estimates_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_net_test_disconnect_squad_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_net_test_disconnect_group_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_net_test_clear_squad_session_parameter_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_net_test_clear_group_session_parameter_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<2> k_hs_fn_net_test_life_cycle_pause_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_string, _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_net_test_life_cycle_display_states_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_overlapped_display_task_descriptions_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<2> k_hs_fn_overlapped_task_inject_error_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_string, _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_net_leaderboard_clear_hopper_all_users_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_net_leaderboard_clear_global_arbitrated_all_users_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_net_leaderboard_clear_global_unarbitrated_all_users_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_test_sapien_crash_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<2> k_hs_fn_decorators_split_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_long_integer, _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_bandwidth_profiler_enable_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_bandwidth_profiler_set_context_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_overlapped_task_pause_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_string, _hs_type_boolean } };
static const s_hs_function_definition_storage<3> k_hs_fn_net_banhammer_set_controller_cheat_flags_3 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 3, { _hs_type_enum_controller, _hs_type_string, _hs_type_boolean } };
static const s_hs_function_definition_storage<4> k_hs_fn_net_banhammer_set_controller_ban_flags_4 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 4, { _hs_type_enum_controller, _hs_type_string, _hs_type_long_integer, _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_net_banhammer_dump_strings_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_net_banhammer_dump_repeated_play_list_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<6> k_hs_fn_net_leaderboard_set_user_stats_6 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 6, { _hs_type_long_integer, _hs_type_real, _hs_type_real, _hs_type_long_integer, _hs_type_long_integer, _hs_type_long_integer } };
static const s_hs_function_definition_storage<5> k_hs_fn_net_leaderboard_set_user_game_stats_5 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 5, { _hs_type_long_integer, _hs_type_long_integer, _hs_type_long_integer, _hs_type_long_integer, _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_net_build_map_variant_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_net_verify_map_variant_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_string } };
static const s_hs_function_definition_storage<1> k_hs_fn_async_set_work_delay_milliseconds_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<4> k_hs_fn_sound_looping_start_with_effect_4 = { _hs_type_void, 0, 0, scripted_looping_sound_start_with_effect_evaluate, 0, 4, { _hs_type_looping_sound, _hs_type_object, _hs_type_real, _hs_type_string_id } };
static const s_hs_function_definition_storage<1> k_hs_fn_tag_resources_set_demand_throttle_to_io_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_tag_resources_flush_optional_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<3> k_hs_fn_set_performance_throttle_3 = { _hs_type_void, 0, 0, set_performance_throttle_evaluate, 0, 3, { _hs_type_string, _hs_type_long_integer, _hs_type_real } };
static const s_hs_function_definition_storage<2> k_hs_fn_get_performance_throttle_2 = { _hs_type_real, 0, 0, get_performance_throttle_evaluate, 0, 2, { _hs_type_string, _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_sound_set_voice_gain_1 = { _hs_type_void, 0, 0, sound_set_voice_gain_evaluate, 0, 1, { _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_cinematic_zone_activate_1 = { _hs_type_void, 0, 0, main_activate_cinematic_zone_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_cinematic_zone_deactivate_1 = { _hs_type_void, 0, 0, main_deactivate_cinematic_zone_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_cinematic_zone_activate_from_editor_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_any_tag } };
static const s_hs_function_definition_storage<1> k_hs_fn_cinematic_zone_deactivate_from_editor_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_any_tag } };
static const s_hs_function_definition_storage<1> k_hs_fn_tiling_current_0 = { _hs_type_long_integer, 0, 0, rasterizer_get_current_tiling_configuration_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<2> k_hs_fn_unit_limit_lipsync_to_mouth_only_2 = { _hs_type_void, 0, 0, unit_scripting_limit_lipsync_to_mouth_only_evaluate, 0, 2, { _hs_type_unit, _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_dump_active_zone_tags_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_calculate_tag_prediction_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_any_tag } };
static const s_hs_function_definition_storage<1> k_hs_fn_tag_resources_enable_fast_prediction_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<4> k_hs_fn_unit_start_first_person_custom_animation_4 = { _hs_type_boolean, 0, 0, first_person_setup_custom_animation_on_unit_evaluate, 0, 4, { _hs_type_unit, _hs_type_animation_graph, _hs_type_string_id, _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_unit_is_playing_custom_first_person_animation_1 = { _hs_type_boolean, 0, 0, first_person_custom_animation_running_on_unit_evaluate, 0, 1, { _hs_type_unit } };
static const s_hs_function_definition_storage<1> k_hs_fn_unit_stop_first_person_custom_animation_1 = { _hs_type_void, 0, 0, first_person_end_custom_animation_on_unit_evaluate, 0, 1, { _hs_type_unit } };
static const s_hs_function_definition_storage<1> k_hs_fn_prepare_to_switch_to_zone_set_1 = { _hs_type_void, 0, 0, main_prepare_for_switch_zone_set_evaluate, 0, 1, { _hs_type_zone_set } };
static const s_hs_function_definition_storage<1> k_hs_fn_cinematic_zone_activate_for_debugging_1 = { _hs_type_void, 0, 0, main_activate_cinematic_zone_for_debugging_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_unit_play_random_ping_1 = { _hs_type_void, 0, 0, unit_play_random_ping_evaluate, 0, 1, { _hs_type_unit } };
static const s_hs_function_definition_storage<1> k_hs_fn_player_control_fade_out_all_input_1 = { _hs_type_void, 0, 0, player_control_fade_out_all_input_evaluate, 0, 1, { _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_player_control_fade_in_all_input_1 = { _hs_type_void, 0, 0, player_control_fade_in_all_input_evaluate, 0, 1, { _hs_type_real } };
static const s_hs_function_definition_storage<3> k_hs_fn_player_control_lock_gaze_3 = { _hs_type_void, 0, 0, unit_scripting_player_lock_gaze_evaluate, 0, 3, { _hs_type_unit, _hs_type_point_ref, _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_player_control_unlock_gaze_1 = { _hs_type_void, 0, 0, unit_scripting_player_unlock_gaze_evaluate, 0, 1, { _hs_type_unit } };
static const s_hs_function_definition_storage<2> k_hs_fn_player_control_scale_all_input_2 = { _hs_type_void, 0, 0, player_control_scale_all_input_evaluate, 0, 2, { _hs_type_real, _hs_type_real } };
static const s_hs_function_definition_storage<1> k_hs_fn_run_like_dvd_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_profiler_auto_core_save_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_run_no_hdd_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_cinematic_tag_reference_get_bink_1 = { _hs_type_bink_definition, 0, 0, cinematic_tag_reference_get_bink_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<4> k_hs_fn_voice_set_force_match_configurations_4 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 4, { _hs_type_long_integer, _hs_type_long_integer, _hs_type_long_integer, _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_voice_set_force_hud_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_long_integer, _hs_type_long_integer } };
static const s_hs_function_definition_storage<2> k_hs_fn_object_set_custom_animation_speed_2 = { _hs_type_void, 0, 0, object_set_custom_animation_speed_evaluate, 0, 2, { _hs_type_object, _hs_type_real } };
static const s_hs_function_definition_storage<4> k_hs_fn_scenery_animation_start_at_frame_loop_4 = { _hs_type_void, 0, 0, scenery_animation_start_at_frame_loop_evaluate, 0, 4, { _hs_type_scenery, _hs_type_animation_graph, _hs_type_string_id, _hs_type_short_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_saved_film_set_repro_mode_1 = { _hs_type_void, 0, 0, saved_film_manager_set_reproduction_enabled_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_chud_show_arbiter_ai_navpoint_1 = { _hs_type_void, 0, 0, chud_show_arbiter_ai_navpoint_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_cortana_tag_reference_get_scene_1 = { _hs_type_cinematic_scene_definition, 0, 0, cortana_tag_reference_get_scene_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<2> k_hs_fn_net_banhammer_force_download_2 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 2, { _hs_type_boolean, _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_font_set_emergency_0 = { _hs_type_void, 0, 0, font_initialize_emergency_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<2> k_hs_fn_biped_force_ground_fitting_on_2 = { _hs_type_void, 0, 0, biped_force_ground_fitting_on_evaluate, 0, 2, { _hs_type_unit, _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_cinematic_set_chud_objective_1 = { _hs_type_void, 0, 0, cinematic_set_chud_objective_evaluate, 0, 1, { _hs_type_cutscene_title } };
static const s_hs_function_definition_storage<1> k_hs_fn_terminal_is_being_read_0 = { _hs_type_boolean, 0, 0, terminal_is_being_read_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_terminal_was_accessed_1 = { _hs_type_boolean, 0, 0, terminal_was_accessed_evaluate, 0, 1, { _hs_type_object } };
static const s_hs_function_definition_storage<1> k_hs_fn_terminal_was_completed_1 = { _hs_type_boolean, 0, 0, terminal_was_completed_evaluate, 0, 1, { _hs_type_object } };
static const s_hs_function_definition_storage<1> k_hs_fn_unit_get_primary_weapon_1 = { _hs_type_weapon, 0, 0, unit_get_current_primary_weapon_evaluate, 0, 1, { _hs_type_unit } };
static const s_hs_function_definition_storage<1> k_hs_fn_dump_cortana_script_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_budget_resource_get_animation_graph_1 = { _hs_type_animation_graph, 0, 0, scenario_budget_resource_get_model_animation_graph_reference_evaluate, 0, 1, { _hs_type_budget_reference_animation_graph } };
static const s_hs_function_definition_storage<1> k_hs_fn_game_award_level_complete_achievements_0 = { _hs_type_void, 0, 0, game_award_level_complete_achievements_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_budget_resource_get_looping_sound_1 = { _hs_type_looping_sound, 0, 0, scenario_budget_resource_get_model_animation_graph_reference_evaluate, 0, 1, { _hs_type_budget_reference_looping_sound } };
static const s_hs_function_definition_storage<1> k_hs_fn_game_safe_to_respawn_1 = { _hs_type_void, 0, 0, players_set_safe_to_respawn_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_cortana_effect_kill_0 = { _hs_type_void, 0, 0, cortana_effect_kill_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_test_create_content_item_slayer_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_test_create_content_item_screenshot_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_cinematic_scripting_destroy_cortana_effect_cinematic_0 = { _hs_type_void, 0, 0, cinematic_scripting_destroy_cortana_effect_cinematic_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<2> k_hs_fn_ai_migrate_infanty_2 = { _hs_type_void, 0, 0, ai_scripting_migrate_infantry_evaluate, 0, 2, { _hs_type_ai, _hs_type_ai } };
static const s_hs_function_definition_storage<1> k_hs_fn_render_cinematic_motion_blur_1 = { _hs_type_void, 0, 0, rasterizer_game_state_set_cinematic_motion_blur_enable_evaluate, 0, 1, { _hs_type_boolean } };
static const s_hs_function_definition_storage<2> k_hs_fn_ai_dont_do_avoidance_2 = { _hs_type_void, 0, 0, ai_scripting_dont_do_avoidance_evaluate, 0, 2, { _hs_type_ai, _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_cinematic_scripting_clean_up_1 = { _hs_type_void, 0, 0, main_deactivate_cinematic_zone_evaluate, 0, 1, { _hs_type_long_integer } };
static const s_hs_function_definition_storage<2> k_hs_fn_ai_erase_inactive_2 = { _hs_type_void, 0, 0, ai_scripting_erase_inactive_evaluate, 0, 2, { _hs_type_ai, _hs_type_short_integer } };
static const s_hs_function_definition_storage<1> k_hs_fn_stop_bink_movie_0 = { _hs_type_void, 0, 0, bink_playback_stop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_play_credits_unskippable_0 = { _hs_type_void, 0, 0, play_credits_movie_unskippable_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_budget_resource_get_sound_1 = { _hs_type_sound, 0, 0, scenario_budget_resource_get_model_animation_graph_reference_evaluate, 0, 1, { _hs_type_budget_reference_sound } };
static const s_hs_function_definition_storage<3> k_hs_fn_controller_set_single_player_level_unlocked_3 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 3, { _hs_type_enum_controller, _hs_type_short_integer, _hs_type_boolean } };
static const s_hs_function_definition_storage<1> k_hs_fn_physical_memory_dump_0 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 0, { 0 } };
static const s_hs_function_definition_storage<1> k_hs_fn_tag_resources_validate_all_pages_1 = { _hs_type_void, 0, 0, main_noop_evaluate, 0, 1, { _hs_type_boolean } };

const hs_function_definition *hs_function_table[] = {
    (const hs_function_definition *)&k_hs_fn_begin, (const hs_function_definition *)&k_hs_fn_begin_random, (const hs_function_definition *)&k_hs_fn_if,
    (const hs_function_definition *)&k_hs_fn_cond, (const hs_function_definition *)&k_hs_fn_set, (const hs_function_definition *)&k_hs_fn_and,
    (const hs_function_definition *)&k_hs_fn_or, (const hs_function_definition *)&k_hs_fn_add, (const hs_function_definition *)&k_hs_fn_subtract,
    (const hs_function_definition *)&k_hs_fn_multiply, (const hs_function_definition *)&k_hs_fn_divide, (const hs_function_definition *)&k_hs_fn_min,
    (const hs_function_definition *)&k_hs_fn_max, (const hs_function_definition *)&k_hs_fn_equal, (const hs_function_definition *)&k_hs_fn_not_equal,
    (const hs_function_definition *)&k_hs_fn_gt, (const hs_function_definition *)&k_hs_fn_lt, (const hs_function_definition *)&k_hs_fn_gte,
    (const hs_function_definition *)&k_hs_fn_lte, (const hs_function_definition *)&k_hs_fn_sleep, (const hs_function_definition *)&k_hs_fn_sleep_forever,
    (const hs_function_definition *)&k_hs_fn_sleep_until, (const hs_function_definition *)&k_hs_fn_wake, (const hs_function_definition *)&k_hs_fn_inspect,
    (const hs_function_definition *)&k_hs_fn_object_to_unit, (const hs_function_definition *)&k_hs_fn_not_1, (const hs_function_definition *)&k_hs_fn_pin_3,
    (const hs_function_definition *)&k_hs_fn_print_1, (const hs_function_definition *)&k_hs_fn_log_print_1, (const hs_function_definition *)&k_hs_fn_debug_scripting_show_thread_2,
    (const hs_function_definition *)&k_hs_fn_debug_script_thread_2, (const hs_function_definition *)&k_hs_fn_debug_scripting_1, (const hs_function_definition *)&k_hs_fn_debug_scripting_globals_1,
    (const hs_function_definition *)&k_hs_fn_breakpoint_1, (const hs_function_definition *)&k_hs_fn_kill_active_scripts_0, (const hs_function_definition *)&k_hs_fn_get_executing_running_thread_0,
    (const hs_function_definition *)&k_hs_fn_kill_thread_1, (const hs_function_definition *)&k_hs_fn_script_started_1, (const hs_function_definition *)&k_hs_fn_script_finished_1,
    (const hs_function_definition *)&k_hs_fn_players_0, (const hs_function_definition *)&k_hs_fn_kill_volume_enable_1, (const hs_function_definition *)&k_hs_fn_kill_volume_disable_1,
    (const hs_function_definition *)&k_hs_fn_volume_teleport_players_not_inside_2, (const hs_function_definition *)&k_hs_fn_volume_test_object_2, (const hs_function_definition *)&k_hs_fn_volume_test_objects_2,
    (const hs_function_definition *)&k_hs_fn_volume_test_objects_all_2, (const hs_function_definition *)&k_hs_fn_volume_test_players_1, (const hs_function_definition *)&k_hs_fn_volume_test_players_all_1,
    (const hs_function_definition *)&k_hs_fn_volume_return_objects_1, (const hs_function_definition *)&k_hs_fn_volume_return_objects_by_type_2, (const hs_function_definition *)&k_hs_fn_zone_set_trigger_volume_enable_2,
    (const hs_function_definition *)&k_hs_fn_list_get_2, (const hs_function_definition *)&k_hs_fn_list_count_1, (const hs_function_definition *)&k_hs_fn_list_count_not_dead_1,
    (const hs_function_definition *)&k_hs_fn_effect_new_2, (const hs_function_definition *)&k_hs_fn_effect_new_random_2, (const hs_function_definition *)&k_hs_fn_effect_new_at_ai_point_2,
    (const hs_function_definition *)&k_hs_fn_effect_new_on_object_marker_3, (const hs_function_definition *)&k_hs_fn_effect_new_on_ground_2, (const hs_function_definition *)&k_hs_fn_damage_new_2,
    (const hs_function_definition *)&k_hs_fn_damage_object_effect_2, (const hs_function_definition *)&k_hs_fn_damage_objects_effect_2, (const hs_function_definition *)&k_hs_fn_damage_object_3,
    (const hs_function_definition *)&k_hs_fn_damage_objects_3, (const hs_function_definition *)&k_hs_fn_damage_players_1, (const hs_function_definition *)&k_hs_fn_soft_ceiling_enable_2,
    (const hs_function_definition *)&k_hs_fn_object_create_1, (const hs_function_definition *)&k_hs_fn_object_create_clone_1, (const hs_function_definition *)&k_hs_fn_object_create_anew_1,
    (const hs_function_definition *)&k_hs_fn_object_create_if_necessary_1, (const hs_function_definition *)&k_hs_fn_object_create_containing_1, (const hs_function_definition *)&k_hs_fn_object_create_clone_containing_1,
    (const hs_function_definition *)&k_hs_fn_object_create_anew_containing_1, (const hs_function_definition *)&k_hs_fn_object_create_folder_1, (const hs_function_definition *)&k_hs_fn_object_destroy_1,
    (const hs_function_definition *)&k_hs_fn_object_destroy_containing_1, (const hs_function_definition *)&k_hs_fn_object_destroy_all_0, (const hs_function_definition *)&k_hs_fn_object_destroy_type_mask_1,
    (const hs_function_definition *)&k_hs_fn_objects_delete_by_definition_1, (const hs_function_definition *)&k_hs_fn_object_destroy_folder_1, (const hs_function_definition *)&k_hs_fn_object_hide_2,
    (const hs_function_definition *)&k_hs_fn_object_set_shadowless_2, (const hs_function_definition *)&k_hs_fn_object_buckling_magnitude_get_1, (const hs_function_definition *)&k_hs_fn_object_function_set_2,
    (const hs_function_definition *)&k_hs_fn_object_set_function_variable_4, (const hs_function_definition *)&k_hs_fn_object_clear_function_variable_2, (const hs_function_definition *)&k_hs_fn_object_clear_all_function_variables_1,
    (const hs_function_definition *)&k_hs_fn_object_dynamic_simulation_disable_2, (const hs_function_definition *)&k_hs_fn_object_set_phantom_power_2, (const hs_function_definition *)&k_hs_fn_object_wake_physics_1,
    (const hs_function_definition *)&k_hs_fn_object_set_ranged_attack_inhibited_2, (const hs_function_definition *)&k_hs_fn_object_set_melee_attack_inhibited_2, (const hs_function_definition *)&k_hs_fn_objects_dump_memory_0,
    (const hs_function_definition *)&k_hs_fn_object_get_health_1, (const hs_function_definition *)&k_hs_fn_object_get_shield_1, (const hs_function_definition *)&k_hs_fn_object_set_shield_effect_3,
    (const hs_function_definition *)&k_hs_fn_object_set_physics_2, (const hs_function_definition *)&k_hs_fn_object_get_parent_1, (const hs_function_definition *)&k_hs_fn_objects_attach_4,
    (const hs_function_definition *)&k_hs_fn_object_at_marker_2, (const hs_function_definition *)&k_hs_fn_objects_detach_2, (const hs_function_definition *)&k_hs_fn_object_set_scale_3,
    (const hs_function_definition *)&k_hs_fn_object_set_velocity_2, (const hs_function_definition *)&k_hs_fn_object_set_inertia_tensor_scale_2, (const hs_function_definition *)&k_hs_fn_object_set_collision_damage_armor_scale_2,
    (const hs_function_definition *)&k_hs_fn_object_set_velocity_4, (const hs_function_definition *)&k_hs_fn_object_set_deleted_when_deactivated_1, (const hs_function_definition *)&k_hs_fn_object_copy_player_appearance_2,
    (const hs_function_definition *)&k_hs_fn_object_model_target_destroyed_2, (const hs_function_definition *)&k_hs_fn_object_model_targets_destroyed_2, (const hs_function_definition *)&k_hs_fn_object_damage_damage_section_3,
    (const hs_function_definition *)&k_hs_fn_object_cannot_die_2, (const hs_function_definition *)&k_hs_fn_object_vitality_pinned_1, (const hs_function_definition *)&k_hs_fn_garbage_collect_now_0,
    (const hs_function_definition *)&k_hs_fn_garbage_collect_unsafe_0, (const hs_function_definition *)&k_hs_fn_garbage_collect_multiplayer_0, (const hs_function_definition *)&k_hs_fn_object_cannot_take_damage_1,
    (const hs_function_definition *)&k_hs_fn_object_can_take_damage_1, (const hs_function_definition *)&k_hs_fn_object_cinematic_lod_2, (const hs_function_definition *)&k_hs_fn_object_cinematic_collision_2,
    (const hs_function_definition *)&k_hs_fn_object_cinematic_visibility_2, (const hs_function_definition *)&k_hs_fn_objects_predict_1, (const hs_function_definition *)&k_hs_fn_objects_predict_high_1,
    (const hs_function_definition *)&k_hs_fn_objects_predict_low_1, (const hs_function_definition *)&k_hs_fn_object_type_predict_high_1, (const hs_function_definition *)&k_hs_fn_object_type_predict_low_1,
    (const hs_function_definition *)&k_hs_fn_object_type_predict_1, (const hs_function_definition *)&k_hs_fn_object_teleport_2, (const hs_function_definition *)&k_hs_fn_object_teleport_to_ai_point_2,
    (const hs_function_definition *)&k_hs_fn_object_set_facing_2, (const hs_function_definition *)&k_hs_fn_object_set_shield_2, (const hs_function_definition *)&k_hs_fn_object_set_shield_stun_2,
    (const hs_function_definition *)&k_hs_fn_object_set_shield_stun_infinite_1, (const hs_function_definition *)&k_hs_fn_object_set_permutation_3, (const hs_function_definition *)&k_hs_fn_object_set_region_state_3,
    (const hs_function_definition *)&k_hs_fn_objects_can_see_object_3, (const hs_function_definition *)&k_hs_fn_objects_can_see_flag_3, (const hs_function_definition *)&k_hs_fn_objects_distance_to_object_2,
    (const hs_function_definition *)&k_hs_fn_objects_distance_to_flag_2, (const hs_function_definition *)&k_hs_fn_map_info_0, (const hs_function_definition *)&k_hs_fn_position_predict_3,
    (const hs_function_definition *)&k_hs_fn_shader_predict_1, (const hs_function_definition *)&k_hs_fn_bitmap_predict_1, (const hs_function_definition *)&k_hs_fn_script_recompile_0,
    (const hs_function_definition *)&k_hs_fn_script_doc_0, (const hs_function_definition *)&k_hs_fn_help_1, (const hs_function_definition *)&k_hs_fn_game_engine_objects_0,
    (const hs_function_definition *)&k_hs_fn_random_range_2, (const hs_function_definition *)&k_hs_fn_real_random_range_2, (const hs_function_definition *)&k_hs_fn_physics_constants_reset_0,
    (const hs_function_definition *)&k_hs_fn_physics_set_gravity_1, (const hs_function_definition *)&k_hs_fn_physics_set_velocity_frame_3, (const hs_function_definition *)&k_hs_fn_physics_disable_character_ground_adhesion_forces_1,
    (const hs_function_definition *)&k_hs_fn_havok_debug_start_0, (const hs_function_definition *)&k_hs_fn_havok_dump_world_2, (const hs_function_definition *)&k_hs_fn_havok_dump_world_close_movie_0,
    (const hs_function_definition *)&k_hs_fn_havok_profile_start_0, (const hs_function_definition *)&k_hs_fn_havok_profile_stop_0, (const hs_function_definition *)&k_hs_fn_havok_profile_range_2,
    (const hs_function_definition *)&k_hs_fn_havok_reset_allocated_state_0, (const hs_function_definition *)&k_hs_fn_breakable_surfaces_enable_1, (const hs_function_definition *)&k_hs_fn_breakable_surfaces_reset_0,
    (const hs_function_definition *)&k_hs_fn_recording_play_2, (const hs_function_definition *)&k_hs_fn_recording_play_and_delete_2, (const hs_function_definition *)&k_hs_fn_recording_play_and_hover_2,
    (const hs_function_definition *)&k_hs_fn_recording_kill_1, (const hs_function_definition *)&k_hs_fn_recording_time_1, (const hs_function_definition *)&k_hs_fn_render_lights_1,
    (const hs_function_definition *)&k_hs_fn_print_light_state_0, (const hs_function_definition *)&k_hs_fn_render_lights_enable_cinematic_shadow_4, (const hs_function_definition *)&k_hs_fn_texture_camera_set_object_marker_3,
    (const hs_function_definition *)&k_hs_fn_texture_camera_set_position_3, (const hs_function_definition *)&k_hs_fn_texture_camera_set_target_3, (const hs_function_definition *)&k_hs_fn_texture_camera_attach_to_object_2,
    (const hs_function_definition *)&k_hs_fn_texture_camera_target_object_2, (const hs_function_definition *)&k_hs_fn_texture_camera_position_world_offset_3, (const hs_function_definition *)&k_hs_fn_texture_camera_on_0,
    (const hs_function_definition *)&k_hs_fn_texture_camera_bink_0, (const hs_function_definition *)&k_hs_fn_texture_camera_off_0, (const hs_function_definition *)&k_hs_fn_texture_camera_set_aspect_ratio_1,
    (const hs_function_definition *)&k_hs_fn_texture_camera_set_resolution_2, (const hs_function_definition *)&k_hs_fn_texture_camera_render_mode_1, (const hs_function_definition *)&k_hs_fn_texture_camera_set_fov_1,
    (const hs_function_definition *)&k_hs_fn_texture_camera_set_fov_frame_target_1, (const hs_function_definition *)&k_hs_fn_texture_camera_enable_dynamic_lights_1, (const hs_function_definition *)&k_hs_fn_render_debug_texture_camera_1,
    (const hs_function_definition *)&k_hs_fn_debug_structure_cluster_2, (const hs_function_definition *)&k_hs_fn_render_debug_structure_cluster_fog_1, (const hs_function_definition *)&k_hs_fn_render_debug_structure_fog_plane_1,
    (const hs_function_definition *)&k_hs_fn_render_debug_structure_fog_plane_infinite_extent_1, (const hs_function_definition *)&k_hs_fn_render_debug_structure_fog_zone_1, (const hs_function_definition *)&k_hs_fn_render_debug_structure_fog_zone_floodfill_1,
    (const hs_function_definition *)&k_hs_fn_render_debug_structure_all_fog_planes_1, (const hs_function_definition *)&k_hs_fn_render_debug_structure_all_cluster_errors_1, (const hs_function_definition *)&k_hs_fn_render_debug_structure_line_opacity_4,
    (const hs_function_definition *)&k_hs_fn_render_debug_structure_text_opacity_4, (const hs_function_definition *)&k_hs_fn_render_debug_structure_opacity_4, (const hs_function_definition *)&k_hs_fn_render_debug_structure_non_occluded_fog_planes_1,
    (const hs_function_definition *)&k_hs_fn_render_debug_query_object_bitmaps_1, (const hs_function_definition *)&k_hs_fn_render_debug_query_bsp_resources_2, (const hs_function_definition *)&k_hs_fn_render_debug_query_all_object_resources_0,
    (const hs_function_definition *)&k_hs_fn_render_debug_query_d3d_resources_0, (const hs_function_definition *)&k_hs_fn_render_debug_text_using_simple_font_1, (const hs_function_definition *)&k_hs_fn_render_postprocess_color_tweaking_reset_0,
    (const hs_function_definition *)&k_hs_fn_scenery_animation_start_3, (const hs_function_definition *)&k_hs_fn_scenery_animation_start_loop_3, (const hs_function_definition *)&k_hs_fn_scenery_animation_start_relative_4,
    (const hs_function_definition *)&k_hs_fn_scenery_animation_start_relative_loop_4, (const hs_function_definition *)&k_hs_fn_scenery_animation_start_at_frame_4, (const hs_function_definition *)&k_hs_fn_scenery_animation_start_relative_at_frame_5,
    (const hs_function_definition *)&k_hs_fn_scenery_animation_idle_1, (const hs_function_definition *)&k_hs_fn_scenery_get_animation_time_1, (const hs_function_definition *)&k_hs_fn_unit_can_blink_2,
    (const hs_function_definition *)&k_hs_fn_unit_set_active_camo_3, (const hs_function_definition *)&k_hs_fn_unit_open_1, (const hs_function_definition *)&k_hs_fn_unit_close_1,
    (const hs_function_definition *)&k_hs_fn_unit_kill_1, (const hs_function_definition *)&k_hs_fn_unit_kill_silent_1, (const hs_function_definition *)&k_hs_fn_unit_is_emitting_1,
    (const hs_function_definition *)&k_hs_fn_unit_get_custom_animation_time_1, (const hs_function_definition *)&k_hs_fn_unit_stop_custom_animation_1, (const hs_function_definition *)&k_hs_fn_custom_animation_4,
    (const hs_function_definition *)&k_hs_fn_custom_animation_loop_4, (const hs_function_definition *)&k_hs_fn_custom_animation_relative_5, (const hs_function_definition *)&k_hs_fn_custom_animation_relative_loop_5,
    (const hs_function_definition *)&k_hs_fn_custom_animation_list_4, (const hs_function_definition *)&k_hs_fn_unit_custom_animation_at_frame_5, (const hs_function_definition *)&k_hs_fn_unit_custom_animation_relative_at_frame_6,
    (const hs_function_definition *)&k_hs_fn_unit_is_playing_custom_animation_1, (const hs_function_definition *)&k_hs_fn_object_set_custom_animations_hold_on_last_frame_1, (const hs_function_definition *)&k_hs_fn_object_set_custom_animations_prevent_lipsync_head_movement_1,
    (const hs_function_definition *)&k_hs_fn_preferred_animation_list_add_2, (const hs_function_definition *)&k_hs_fn_preferred_animation_list_clear_0, (const hs_function_definition *)&k_hs_fn_unit_set_actively_controlled_2,
    (const hs_function_definition *)&k_hs_fn_unit_get_team_index_1, (const hs_function_definition *)&k_hs_fn_unit_aim_without_turning_2, (const hs_function_definition *)&k_hs_fn_unit_set_enterable_by_player_2,
    (const hs_function_definition *)&k_hs_fn_unit_get_enterable_by_player_1, (const hs_function_definition *)&k_hs_fn_unit_only_takes_damage_from_players_team_2, (const hs_function_definition *)&k_hs_fn_unit_enter_vehicle_3,
    (const hs_function_definition *)&k_hs_fn_unit_falling_damage_disable_2, (const hs_function_definition *)&k_hs_fn_object_get_turret_count_1, (const hs_function_definition *)&k_hs_fn_object_get_turret_2,
    (const hs_function_definition *)&k_hs_fn_unit_board_vehicle_2, (const hs_function_definition *)&k_hs_fn_unit_set_emotion_4, (const hs_function_definition *)&k_hs_fn_unit_set_emotion_by_name_4,
    (const hs_function_definition *)&k_hs_fn_unit_enable_eye_tracking_2, (const hs_function_definition *)&k_hs_fn_unit_set_integrated_flashlight_2, (const hs_function_definition *)&k_hs_fn_unit_in_vehicle_1,
    (const hs_function_definition *)&k_hs_fn_vehicle_test_seat_list_3, (const hs_function_definition *)&k_hs_fn_vehicle_test_seat_3, (const hs_function_definition *)&k_hs_fn_unit_set_prefer_tight_camera_track_2,
    (const hs_function_definition *)&k_hs_fn_unit_exit_vehicle_1, (const hs_function_definition *)&k_hs_fn_unit_exit_vehicle_2, (const hs_function_definition *)&k_hs_fn_unit_set_maximum_vitality_3,
    (const hs_function_definition *)&k_hs_fn_units_set_maximum_vitality_3, (const hs_function_definition *)&k_hs_fn_unit_set_current_vitality_3, (const hs_function_definition *)&k_hs_fn_units_set_current_vitality_3,
    (const hs_function_definition *)&k_hs_fn_vehicle_load_magic_3, (const hs_function_definition *)&k_hs_fn_vehicle_unload_2, (const hs_function_definition *)&k_hs_fn_unit_set_animation_mode_2,
    (const hs_function_definition *)&k_hs_fn_magic_melee_attack_0, (const hs_function_definition *)&k_hs_fn_vehicle_riders_1, (const hs_function_definition *)&k_hs_fn_vehicle_driver_1,
    (const hs_function_definition *)&k_hs_fn_vehicle_gunner_1, (const hs_function_definition *)&k_hs_fn_unit_get_health_1, (const hs_function_definition *)&k_hs_fn_unit_get_shield_1,
    (const hs_function_definition *)&k_hs_fn_unit_get_total_grenade_count_1, (const hs_function_definition *)&k_hs_fn_unit_has_weapon_2, (const hs_function_definition *)&k_hs_fn_unit_has_weapon_readied_2,
    (const hs_function_definition *)&k_hs_fn_unit_has_any_equipment_1, (const hs_function_definition *)&k_hs_fn_unit_has_equipment_2, (const hs_function_definition *)&k_hs_fn_unit_lower_weapon_2,
    (const hs_function_definition *)&k_hs_fn_unit_raise_weapon_2, (const hs_function_definition *)&k_hs_fn_unit_drop_support_weapon_1, (const hs_function_definition *)&k_hs_fn_unit_spew_action_1,
    (const hs_function_definition *)&k_hs_fn_unit_animation_forced_seat_1, (const hs_function_definition *)&k_hs_fn_unit_doesnt_drop_items_1, (const hs_function_definition *)&k_hs_fn_unit_impervious_2,
    (const hs_function_definition *)&k_hs_fn_unit_suspended_2, (const hs_function_definition *)&k_hs_fn_unit_add_equipment_4, (const hs_function_definition *)&k_hs_fn_weapon_hold_trigger_3,
    (const hs_function_definition *)&k_hs_fn_weapon_enable_warthog_chaingun_light_1, (const hs_function_definition *)&k_hs_fn_device_set_never_appears_locked_2, (const hs_function_definition *)&k_hs_fn_device_set_power_2,
    (const hs_function_definition *)&k_hs_fn_device_get_power_1, (const hs_function_definition *)&k_hs_fn_device_set_position_2, (const hs_function_definition *)&k_hs_fn_device_get_position_1,
    (const hs_function_definition *)&k_hs_fn_device_set_position_immediate_2, (const hs_function_definition *)&k_hs_fn_device_group_get_1, (const hs_function_definition *)&k_hs_fn_device_group_set_3,
    (const hs_function_definition *)&k_hs_fn_device_group_set_immediate_2, (const hs_function_definition *)&k_hs_fn_device_one_sided_set_2, (const hs_function_definition *)&k_hs_fn_device_ignore_player_set_2,
    (const hs_function_definition *)&k_hs_fn_device_operates_automatically_set_2, (const hs_function_definition *)&k_hs_fn_device_closes_automatically_set_2, (const hs_function_definition *)&k_hs_fn_device_group_change_only_once_more_set_2,
    (const hs_function_definition *)&k_hs_fn_device_set_position_track_3, (const hs_function_definition *)&k_hs_fn_device_set_overlay_track_2, (const hs_function_definition *)&k_hs_fn_device_animate_position_6,
    (const hs_function_definition *)&k_hs_fn_device_animate_overlay_5, (const hs_function_definition *)&k_hs_fn_cheat_all_powerups_0, (const hs_function_definition *)&k_hs_fn_cheat_all_weapons_0,
    (const hs_function_definition *)&k_hs_fn_cheat_all_vehicles_0, (const hs_function_definition *)&k_hs_fn_cheat_teleport_to_camera_0, (const hs_function_definition *)&k_hs_fn_cheat_active_camouflage_1,
    (const hs_function_definition *)&k_hs_fn_cheat_active_camouflage_by_player_2, (const hs_function_definition *)&k_hs_fn_cheats_load_0, (const hs_function_definition *)&k_hs_fn_drop_safe_1,
    (const hs_function_definition *)&k_hs_fn_drop_1, (const hs_function_definition *)&k_hs_fn_ai_enable_1, (const hs_function_definition *)&k_hs_fn_ai_enabled_0,
    (const hs_function_definition *)&k_hs_fn_ai_grenades_1, (const hs_function_definition *)&k_hs_fn_ai_dialogue_enable_1, (const hs_function_definition *)&k_hs_fn_ai_infection_suppress_1,
    (const hs_function_definition *)&k_hs_fn_ai_dialogue_log_reset_0, (const hs_function_definition *)&k_hs_fn_ai_dialogue_log_dump_1, (const hs_function_definition *)&k_hs_fn_ai_get_object_1,
    (const hs_function_definition *)&k_hs_fn_ai_get_unit_1, (const hs_function_definition *)&k_hs_fn_ai_get_squad_1, (const hs_function_definition *)&k_hs_fn_ai_get_turret_ai_2,
    (const hs_function_definition *)&k_hs_fn_ai_random_smart_point_4, (const hs_function_definition *)&k_hs_fn_ai_nearest_point_2, (const hs_function_definition *)&k_hs_fn_ai_get_point_count_1,
    (const hs_function_definition *)&k_hs_fn_ai_point_set_get_point_2, (const hs_function_definition *)&k_hs_fn_ai_attach_2, (const hs_function_definition *)&k_hs_fn_ai_attach_units_2,
    (const hs_function_definition *)&k_hs_fn_ai_detach_1, (const hs_function_definition *)&k_hs_fn_ai_detach_units_1, (const hs_function_definition *)&k_hs_fn_ai_place_1,
    (const hs_function_definition *)&k_hs_fn_ai_place_2, (const hs_function_definition *)&k_hs_fn_ai_place_in_vehicle_2, (const hs_function_definition *)&k_hs_fn_ai_cannot_die_2,
    (const hs_function_definition *)&k_hs_fn_ai_vitality_pinned_1, (const hs_function_definition *)&k_hs_fn_ai_resurrect_1, (const hs_function_definition *)&k_hs_fn_ai_kill_1,
    (const hs_function_definition *)&k_hs_fn_ai_kill_silent_1, (const hs_function_definition *)&k_hs_fn_ai_erase_1, (const hs_function_definition *)&k_hs_fn_ai_erase_all_0,
    (const hs_function_definition *)&k_hs_fn_ai_disposable_2, (const hs_function_definition *)&k_hs_fn_ai_select_1, (const hs_function_definition *)&k_hs_fn_ai_deselect_0,
    (const hs_function_definition *)&k_hs_fn_ai_set_deaf_2, (const hs_function_definition *)&k_hs_fn_ai_set_blind_2, (const hs_function_definition *)&k_hs_fn_ai_set_weapon_up_2,
    (const hs_function_definition *)&k_hs_fn_ai_flood_disperse_2, (const hs_function_definition *)&k_hs_fn_ai_magically_see_2, (const hs_function_definition *)&k_hs_fn_ai_magically_see_object_2,
    (const hs_function_definition *)&k_hs_fn_ai_set_active_camo_2, (const hs_function_definition *)&k_hs_fn_ai_suppress_combat_2, (const hs_function_definition *)&k_hs_fn_ai_migrate_2,
    (const hs_function_definition *)&k_hs_fn_ai_allegiance_2, (const hs_function_definition *)&k_hs_fn_ai_allegiance_remove_2, (const hs_function_definition *)&k_hs_fn_ai_allegiance_break_2,
    (const hs_function_definition *)&k_hs_fn_ai_braindead_2, (const hs_function_definition *)&k_hs_fn_ai_braindead_by_unit_2, (const hs_function_definition *)&k_hs_fn_ai_disregard_2,
    (const hs_function_definition *)&k_hs_fn_ai_prefer_target_2, (const hs_function_definition *)&k_hs_fn_ai_prefer_target_team_2, (const hs_function_definition *)&k_hs_fn_ai_prefer_target_ai_3,
    (const hs_function_definition *)&k_hs_fn_ai_set_targeting_group_2, (const hs_function_definition *)&k_hs_fn_ai_set_targeting_group_3, (const hs_function_definition *)&k_hs_fn_ai_teleport_to_starting_location_if_outside_bsp_1,
    (const hs_function_definition *)&k_hs_fn_ai_teleport_2, (const hs_function_definition *)&k_hs_fn_ai_bring_forward_2, (const hs_function_definition *)&k_hs_fn_ai_migrate_form_3,
    (const hs_function_definition *)&k_hs_fn_ai_morph_2, (const hs_function_definition *)&k_hs_fn_biped_morph_1, (const hs_function_definition *)&k_hs_fn_ai_renew_1,
    (const hs_function_definition *)&k_hs_fn_ai_force_active_2, (const hs_function_definition *)&k_hs_fn_ai_force_active_by_unit_2, (const hs_function_definition *)&k_hs_fn_ai_playfight_2,
    (const hs_function_definition *)&k_hs_fn_ai_reconnect_0, (const hs_function_definition *)&k_hs_fn_ai_berserk_2, (const hs_function_definition *)&k_hs_fn_ai_set_team_2,
    (const hs_function_definition *)&k_hs_fn_ai_allow_dormant_2, (const hs_function_definition *)&k_hs_fn_ai_is_attacking_1, (const hs_function_definition *)&k_hs_fn_ai_fighting_count_1,
    (const hs_function_definition *)&k_hs_fn_ai_living_count_1, (const hs_function_definition *)&k_hs_fn_ai_living_fraction_1, (const hs_function_definition *)&k_hs_fn_ai_in_vehicle_count_1,
    (const hs_function_definition *)&k_hs_fn_ai_body_count_1, (const hs_function_definition *)&k_hs_fn_ai_strength_1, (const hs_function_definition *)&k_hs_fn_ai_swarm_count_1,
    (const hs_function_definition *)&k_hs_fn_ai_nonswarm_count_1, (const hs_function_definition *)&k_hs_fn_ai_actors_1, (const hs_function_definition *)&k_hs_fn_ai_allegiance_broken_2,
    (const hs_function_definition *)&k_hs_fn_ai_spawn_count_1, (const hs_function_definition *)&k_hs_fn_object_get_ai_1, (const hs_function_definition *)&k_hs_fn_ai_rotate_scenario_4,
    (const hs_function_definition *)&k_hs_fn_ai_translate_scenario_3, (const hs_function_definition *)&k_hs_fn_ai_set_task_3, (const hs_function_definition *)&k_hs_fn_ai_set_objective_2,
    (const hs_function_definition *)&k_hs_fn_ai_task_status_1, (const hs_function_definition *)&k_hs_fn_ai_set_task_condition_2, (const hs_function_definition *)&k_hs_fn_ai_leadership_1,
    (const hs_function_definition *)&k_hs_fn_ai_leadership_all_1, (const hs_function_definition *)&k_hs_fn_ai_task_count_1, (const hs_function_definition *)&k_hs_fn_generate_pathfinding_0,
    (const hs_function_definition *)&k_hs_fn_ai_render_paths_all_0, (const hs_function_definition *)&k_hs_fn_ai_activity_set_2, (const hs_function_definition *)&k_hs_fn_ai_activity_abort_1,
    (const hs_function_definition *)&k_hs_fn_ai_vehicle_get_1, (const hs_function_definition *)&k_hs_fn_ai_vehicle_get_from_starting_location_1, (const hs_function_definition *)&k_hs_fn_ai_vehicle_reserve_seat_3,
    (const hs_function_definition *)&k_hs_fn_ai_vehicle_reserve_2, (const hs_function_definition *)&k_hs_fn_ai_player_get_vehicle_squad_1, (const hs_function_definition *)&k_hs_fn_ai_vehicle_count_1,
    (const hs_function_definition *)&k_hs_fn_ai_carrying_player_1, (const hs_function_definition *)&k_hs_fn_player_in_vehicle_1, (const hs_function_definition *)&k_hs_fn_ai_player_needs_vehicle_1,
    (const hs_function_definition *)&k_hs_fn_ai_player_any_needs_vehicle_0, (const hs_function_definition *)&k_hs_fn_ai_vehicle_enter_3, (const hs_function_definition *)&k_hs_fn_ai_vehicle_enter_2,
    (const hs_function_definition *)&k_hs_fn_ai_vehicle_enter_immediate_3, (const hs_function_definition *)&k_hs_fn_ai_vehicle_enter_immediate_2, (const hs_function_definition *)&k_hs_fn_ai_enter_squad_vehicles_1,
    (const hs_function_definition *)&k_hs_fn_ai_vehicle_exit_2, (const hs_function_definition *)&k_hs_fn_ai_vehicle_exit_1, (const hs_function_definition *)&k_hs_fn_vehicle_overturned_1,
    (const hs_function_definition *)&k_hs_fn_vehicle_flip_1, (const hs_function_definition *)&k_hs_fn_ai_combat_status_1, (const hs_function_definition *)&k_hs_fn_flock_start_1,
    (const hs_function_definition *)&k_hs_fn_flock_stop_1, (const hs_function_definition *)&k_hs_fn_flock_create_1, (const hs_function_definition *)&k_hs_fn_flock_delete_1,
    (const hs_function_definition *)&k_hs_fn_flock_definition_set_2, (const hs_function_definition *)&k_hs_fn_flock_unperch_1, (const hs_function_definition *)&k_hs_fn_drop_ai_2,
    (const hs_function_definition *)&k_hs_fn_ai_verify_tags_0, (const hs_function_definition *)&k_hs_fn_ai_wall_lean_1, (const hs_function_definition *)&k_hs_fn_ai_play_line_2,
    (const hs_function_definition *)&k_hs_fn_ai_play_line_at_player_2, (const hs_function_definition *)&k_hs_fn_ai_play_line_on_object_2, (const hs_function_definition *)&k_hs_fn_ai_play_line_on_object_for_team_3,
    (const hs_function_definition *)&k_hs_fn_ai_play_line_on_point_set_3, (const hs_function_definition *)&k_hs_fn_ai_play_line_on_point_set_4, (const hs_function_definition *)&k_hs_fn_campaign_metagame_time_pause_1,
    (const hs_function_definition *)&k_hs_fn_campaign_metagame_award_points_2, (const hs_function_definition *)&k_hs_fn_campaign_metagame_award_primary_skull_2, (const hs_function_definition *)&k_hs_fn_campaign_metagame_award_secondary_skull_2,
    (const hs_function_definition *)&k_hs_fn_campaign_metagame_enabled_0, (const hs_function_definition *)&k_hs_fn_campaign_is_finished_easy_0, (const hs_function_definition *)&k_hs_fn_campaign_is_finished_normal_0,
    (const hs_function_definition *)&k_hs_fn_campaign_is_finished_heroic_0, (const hs_function_definition *)&k_hs_fn_campaign_is_finished_legendary_0, (const hs_function_definition *)&k_hs_fn_cs_run_command_script_2,
    (const hs_function_definition *)&k_hs_fn_cs_queue_command_script_2, (const hs_function_definition *)&k_hs_fn_cs_stack_command_script_2, (const hs_function_definition *)&k_hs_fn_vs_reserve_thread_2,
    (const hs_function_definition *)&k_hs_fn_vs_reserve_thread_3, (const hs_function_definition *)&k_hs_fn_vs_cast_1, (const hs_function_definition *)&k_hs_fn_vs_cast_2,
    (const hs_function_definition *)&k_hs_fn_vs_cast_3, (const hs_function_definition *)&k_hs_fn_vs_cast_4, (const hs_function_definition *)&k_hs_fn_vs_cast_5,
    (const hs_function_definition *)&k_hs_fn_vs_cast_6, (const hs_function_definition *)&k_hs_fn_vs_cast_7, (const hs_function_definition *)&k_hs_fn_vs_role_1,
    (const hs_function_definition *)&k_hs_fn_vs_abort_on_alert_thread_1, (const hs_function_definition *)&k_hs_fn_vs_abort_on_damage_thread_1, (const hs_function_definition *)&k_hs_fn_vs_abort_on_combat_status_thread_1,
    (const hs_function_definition *)&k_hs_fn_vs_abort_on_vehicle_exit_thread_1, (const hs_function_definition *)&k_hs_fn_cs_abort_on_alert_thread_1, (const hs_function_definition *)&k_hs_fn_cs_abort_on_damage_thread_1,
    (const hs_function_definition *)&k_hs_fn_cs_abort_on_combat_status_thread_1, (const hs_function_definition *)&k_hs_fn_cs_abort_on_vehicle_exit_thread_1, (const hs_function_definition *)&k_hs_fn_cs_abort_on_alert_1,
    (const hs_function_definition *)&k_hs_fn_vs_abort_on_alert_1, (const hs_function_definition *)&k_hs_fn_cs_abort_on_damage_1, (const hs_function_definition *)&k_hs_fn_vs_abort_on_damage_1,
    (const hs_function_definition *)&k_hs_fn_cs_abort_on_combat_status_1, (const hs_function_definition *)&k_hs_fn_vs_abort_on_combat_status_1, (const hs_function_definition *)&k_hs_fn_cs_abort_on_vehicle_exit_1,
    (const hs_function_definition *)&k_hs_fn_vs_abort_on_vehicle_exit_1, (const hs_function_definition *)&k_hs_fn_vs_set_cleanup_script_thread_1, (const hs_function_definition *)&k_hs_fn_vs_release_thread_1,
    (const hs_function_definition *)&k_hs_fn_vs_release_all_thread_0, (const hs_function_definition *)&k_hs_fn_cs_command_script_running_2, (const hs_function_definition *)&k_hs_fn_cs_command_script_queued_2,
    (const hs_function_definition *)&k_hs_fn_cs_number_queued_1, (const hs_function_definition *)&k_hs_fn_cs_cs_moving_0, (const hs_function_definition *)&k_hs_fn_vs_cs_moving_0,
    (const hs_function_definition *)&k_hs_fn_vs_running_atom_1, (const hs_function_definition *)&k_hs_fn_vs_running_atom_movement_1, (const hs_function_definition *)&k_hs_fn_vs_running_atom_action_1,
    (const hs_function_definition *)&k_hs_fn_vs_running_atom_dialogue_1, (const hs_function_definition *)&k_hs_fn_cs_fly_to_1, (const hs_function_definition *)&k_hs_fn_vs_fly_to_1,
    (const hs_function_definition *)&k_hs_fn_cs_fly_to_2, (const hs_function_definition *)&k_hs_fn_vs_fly_to_2, (const hs_function_definition *)&k_hs_fn_cs_fly_to_and_face_2,
    (const hs_function_definition *)&k_hs_fn_vs_fly_to_and_face_2, (const hs_function_definition *)&k_hs_fn_cs_fly_to_and_face_3, (const hs_function_definition *)&k_hs_fn_vs_fly_to_and_face_3,
    (const hs_function_definition *)&k_hs_fn_cs_fly_by_1, (const hs_function_definition *)&k_hs_fn_vs_fly_by_1, (const hs_function_definition *)&k_hs_fn_cs_fly_by_2,
    (const hs_function_definition *)&k_hs_fn_vs_fly_by_2, (const hs_function_definition *)&k_hs_fn_cs_go_to_1, (const hs_function_definition *)&k_hs_fn_vs_go_to_1,
    (const hs_function_definition *)&k_hs_fn_cs_go_to_2, (const hs_function_definition *)&k_hs_fn_vs_go_to_2, (const hs_function_definition *)&k_hs_fn_cs_go_by_2,
    (const hs_function_definition *)&k_hs_fn_vs_go_by_2, (const hs_function_definition *)&k_hs_fn_cs_go_by_3, (const hs_function_definition *)&k_hs_fn_vs_go_by_3,
    (const hs_function_definition *)&k_hs_fn_cs_go_to_and_face_2, (const hs_function_definition *)&k_hs_fn_vs_go_to_and_face_2, (const hs_function_definition *)&k_hs_fn_cs_go_to_and_posture_2,
    (const hs_function_definition *)&k_hs_fn_vs_go_to_and_posture_2, (const hs_function_definition *)&k_hs_fn_cs_go_to_nearest_1, (const hs_function_definition *)&k_hs_fn_vs_go_to_nearest_1,
    (const hs_function_definition *)&k_hs_fn_cs_move_in_direction_3, (const hs_function_definition *)&k_hs_fn_vs_move_in_direction_3, (const hs_function_definition *)&k_hs_fn_cs_move_towards_1,
    (const hs_function_definition *)&k_hs_fn_vs_move_towards_1, (const hs_function_definition *)&k_hs_fn_cs_move_towards_2, (const hs_function_definition *)&k_hs_fn_vs_move_towards_2,
    (const hs_function_definition *)&k_hs_fn_cs_swarm_to_2, (const hs_function_definition *)&k_hs_fn_vs_swarm_to_2, (const hs_function_definition *)&k_hs_fn_cs_swarm_from_2,
    (const hs_function_definition *)&k_hs_fn_vs_swarm_from_2, (const hs_function_definition *)&k_hs_fn_cs_pause_1, (const hs_function_definition *)&k_hs_fn_vs_pause_1,
    (const hs_function_definition *)&k_hs_fn_cs_grenade_2, (const hs_function_definition *)&k_hs_fn_vs_grenade_2, (const hs_function_definition *)&k_hs_fn_cs_equipment_1,
    (const hs_function_definition *)&k_hs_fn_vs_equipment_1, (const hs_function_definition *)&k_hs_fn_cs_jump_2, (const hs_function_definition *)&k_hs_fn_vs_jump_2,
    (const hs_function_definition *)&k_hs_fn_cs_jump_to_point_2, (const hs_function_definition *)&k_hs_fn_vs_jump_to_point_2, (const hs_function_definition *)&k_hs_fn_cs_vocalize_1,
    (const hs_function_definition *)&k_hs_fn_vs_vocalize_1, (const hs_function_definition *)&k_hs_fn_cs_play_sound_1, (const hs_function_definition *)&k_hs_fn_vs_play_sound_1,
    (const hs_function_definition *)&k_hs_fn_cs_play_sound_2, (const hs_function_definition *)&k_hs_fn_vs_play_sound_2, (const hs_function_definition *)&k_hs_fn_cs_play_sound_3,
    (const hs_function_definition *)&k_hs_fn_vs_play_sound_3, (const hs_function_definition *)&k_hs_fn_cs_action_2, (const hs_function_definition *)&k_hs_fn_vs_action_2,
    (const hs_function_definition *)&k_hs_fn_cs_action_at_object_2, (const hs_function_definition *)&k_hs_fn_vs_action_at_object_2, (const hs_function_definition *)&k_hs_fn_cs_action_at_player_1,
    (const hs_function_definition *)&k_hs_fn_vs_action_at_player_1, (const hs_function_definition *)&k_hs_fn_cs_custom_animation_3, (const hs_function_definition *)&k_hs_fn_vs_custom_animation_3,
    (const hs_function_definition *)&k_hs_fn_cs_custom_animation_4, (const hs_function_definition *)&k_hs_fn_vs_custom_animation_4, (const hs_function_definition *)&k_hs_fn_cs_custom_animation_death_3,
    (const hs_function_definition *)&k_hs_fn_vs_custom_animation_death_3, (const hs_function_definition *)&k_hs_fn_cs_custom_animation_death_4, (const hs_function_definition *)&k_hs_fn_vs_custom_animation_death_4,
    (const hs_function_definition *)&k_hs_fn_cs_custom_animation_loop_3, (const hs_function_definition *)&k_hs_fn_vs_custom_animation_loop_3, (const hs_function_definition *)&k_hs_fn_cs_custom_animation_loop_4,
    (const hs_function_definition *)&k_hs_fn_vs_custom_animation_loop_4, (const hs_function_definition *)&k_hs_fn_cs_play_line_1, (const hs_function_definition *)&k_hs_fn_vs_play_line_1,
    (const hs_function_definition *)&k_hs_fn_cs_die_1, (const hs_function_definition *)&k_hs_fn_vs_die_1, (const hs_function_definition *)&k_hs_fn_cs_deploy_turret_1,
    (const hs_function_definition *)&k_hs_fn_vs_deploy_turret_1, (const hs_function_definition *)&k_hs_fn_cs_approach_4, (const hs_function_definition *)&k_hs_fn_vs_approach_4,
    (const hs_function_definition *)&k_hs_fn_cs_approach_player_3, (const hs_function_definition *)&k_hs_fn_vs_approach_player_3, (const hs_function_definition *)&k_hs_fn_cs_go_to_vehicle_1,
    (const hs_function_definition *)&k_hs_fn_vs_go_to_vehicle_1, (const hs_function_definition *)&k_hs_fn_cs_go_to_vehicle_2, (const hs_function_definition *)&k_hs_fn_vs_go_to_vehicle_2,
    (const hs_function_definition *)&k_hs_fn_cs_set_style_1, (const hs_function_definition *)&k_hs_fn_vs_set_style_1, (const hs_function_definition *)&k_hs_fn_cs_force_combat_status_1,
    (const hs_function_definition *)&k_hs_fn_vs_force_combat_status_1, (const hs_function_definition *)&k_hs_fn_cs_enable_targeting_1, (const hs_function_definition *)&k_hs_fn_vs_enable_targeting_1,
    (const hs_function_definition *)&k_hs_fn_cs_enable_looking_1, (const hs_function_definition *)&k_hs_fn_vs_enable_looking_1, (const hs_function_definition *)&k_hs_fn_cs_enable_moving_1,
    (const hs_function_definition *)&k_hs_fn_vs_enable_moving_1, (const hs_function_definition *)&k_hs_fn_cs_enable_dialogue_1, (const hs_function_definition *)&k_hs_fn_vs_enable_dialogue_1,
    (const hs_function_definition *)&k_hs_fn_cs_suppress_activity_termination_1, (const hs_function_definition *)&k_hs_fn_vs_suppress_activity_termination_1, (const hs_function_definition *)&k_hs_fn_cs_suppress_dialogue_global_1,
    (const hs_function_definition *)&k_hs_fn_vs_suppress_dialogue_global_1, (const hs_function_definition *)&k_hs_fn_cs_look_2, (const hs_function_definition *)&k_hs_fn_vs_look_2,
    (const hs_function_definition *)&k_hs_fn_cs_look_player_1, (const hs_function_definition *)&k_hs_fn_vs_look_player_1, (const hs_function_definition *)&k_hs_fn_cs_look_object_2,
    (const hs_function_definition *)&k_hs_fn_vs_look_object_2, (const hs_function_definition *)&k_hs_fn_cs_aim_2, (const hs_function_definition *)&k_hs_fn_vs_aim_2,
    (const hs_function_definition *)&k_hs_fn_cs_aim_player_1, (const hs_function_definition *)&k_hs_fn_vs_aim_player_1, (const hs_function_definition *)&k_hs_fn_cs_aim_object_2,
    (const hs_function_definition *)&k_hs_fn_vs_aim_object_2, (const hs_function_definition *)&k_hs_fn_cs_face_2, (const hs_function_definition *)&k_hs_fn_vs_face_2,
    (const hs_function_definition *)&k_hs_fn_cs_face_player_1, (const hs_function_definition *)&k_hs_fn_vs_face_player_1, (const hs_function_definition *)&k_hs_fn_cs_face_object_2,
    (const hs_function_definition *)&k_hs_fn_vs_face_object_2, (const hs_function_definition *)&k_hs_fn_cs_shoot_1, (const hs_function_definition *)&k_hs_fn_vs_shoot_1,
    (const hs_function_definition *)&k_hs_fn_cs_shoot_2, (const hs_function_definition *)&k_hs_fn_vs_shoot_2, (const hs_function_definition *)&k_hs_fn_cs_shoot_point_2,
    (const hs_function_definition *)&k_hs_fn_vs_shoot_point_2, (const hs_function_definition *)&k_hs_fn_cs_shoot_secondary_trigger_1, (const hs_function_definition *)&k_hs_fn_vs_shoot_secondary_trigger_1,
    (const hs_function_definition *)&k_hs_fn_cs_lower_weapon_1, (const hs_function_definition *)&k_hs_fn_vs_lower_weapon_1, (const hs_function_definition *)&k_hs_fn_cs_vehicle_speed_1,
    (const hs_function_definition *)&k_hs_fn_vs_vehicle_speed_1, (const hs_function_definition *)&k_hs_fn_cs_vehicle_speed_instantaneous_1, (const hs_function_definition *)&k_hs_fn_vs_vehicle_speed_instantaneous_1,
    (const hs_function_definition *)&k_hs_fn_cs_vehicle_boost_1, (const hs_function_definition *)&k_hs_fn_vs_vehicle_boost_1, (const hs_function_definition *)&k_hs_fn_cs_turn_sharpness_2,
    (const hs_function_definition *)&k_hs_fn_vs_turn_sharpness_2, (const hs_function_definition *)&k_hs_fn_cs_enable_pathfinding_failsafe_1, (const hs_function_definition *)&k_hs_fn_vs_enable_pathfinding_failsafe_1,
    (const hs_function_definition *)&k_hs_fn_cs_set_pathfinding_radius_1, (const hs_function_definition *)&k_hs_fn_vs_set_pathfinding_radius_1, (const hs_function_definition *)&k_hs_fn_cs_ignore_obstacles_1,
    (const hs_function_definition *)&k_hs_fn_vs_ignore_obstacles_1, (const hs_function_definition *)&k_hs_fn_cs_approach_stop_0, (const hs_function_definition *)&k_hs_fn_vs_approach_stop_0,
    (const hs_function_definition *)&k_hs_fn_cs_movement_mode_1, (const hs_function_definition *)&k_hs_fn_vs_movement_mode_1, (const hs_function_definition *)&k_hs_fn_cs_crouch_1,
    (const hs_function_definition *)&k_hs_fn_vs_crouch_1, (const hs_function_definition *)&k_hs_fn_cs_crouch_2, (const hs_function_definition *)&k_hs_fn_vs_crouch_2,
    (const hs_function_definition *)&k_hs_fn_cs_walk_1, (const hs_function_definition *)&k_hs_fn_vs_walk_1, (const hs_function_definition *)&k_hs_fn_cs_posture_set_2,
    (const hs_function_definition *)&k_hs_fn_vs_posture_set_2, (const hs_function_definition *)&k_hs_fn_cs_posture_exit_0, (const hs_function_definition *)&k_hs_fn_vs_posture_exit_0,
    (const hs_function_definition *)&k_hs_fn_cs_stow_0, (const hs_function_definition *)&k_hs_fn_vs_stow_0, (const hs_function_definition *)&k_hs_fn_cs_draw_0,
    (const hs_function_definition *)&k_hs_fn_vs_draw_0, (const hs_function_definition *)&k_hs_fn_cs_teleport_2, (const hs_function_definition *)&k_hs_fn_vs_teleport_2,
    (const hs_function_definition *)&k_hs_fn_cs_stop_custom_animation_0, (const hs_function_definition *)&k_hs_fn_vs_stop_custom_animation_0, (const hs_function_definition *)&k_hs_fn_cs_stop_sound_1,
    (const hs_function_definition *)&k_hs_fn_vs_stop_sound_1, (const hs_function_definition *)&k_hs_fn_cs_player_melee_1, (const hs_function_definition *)&k_hs_fn_vs_player_melee_1,
    (const hs_function_definition *)&k_hs_fn_cs_melee_direction_1, (const hs_function_definition *)&k_hs_fn_vs_melee_direction_1, (const hs_function_definition *)&k_hs_fn_cs_smash_direction_1,
    (const hs_function_definition *)&k_hs_fn_vs_smash_direction_1, (const hs_function_definition *)&k_hs_fn_camera_control_1, (const hs_function_definition *)&k_hs_fn_camera_set_2,
    (const hs_function_definition *)&k_hs_fn_camera_set_relative_3, (const hs_function_definition *)&k_hs_fn_camera_set_animation_2, (const hs_function_definition *)&k_hs_fn_camera_set_animation_relative_4,
    (const hs_function_definition *)&k_hs_fn_camera_set_animation_with_speed_3, (const hs_function_definition *)&k_hs_fn_camera_set_animation_relative_with_speed_5, (const hs_function_definition *)&k_hs_fn_camera_set_animation_relative_with_speed_loop_6,
    (const hs_function_definition *)&k_hs_fn_camera_set_animation_relative_with_speed_loop_offset_7, (const hs_function_definition *)&k_hs_fn_camera_predict_resources_at_frame_5, (const hs_function_definition *)&k_hs_fn_camera_predict_resources_at_point_1,
    (const hs_function_definition *)&k_hs_fn_camera_set_first_person_1, (const hs_function_definition *)&k_hs_fn_camera_set_cinematic_0, (const hs_function_definition *)&k_hs_fn_camera_set_cinematic_scene_3,
    (const hs_function_definition *)&k_hs_fn_camera_place_relative_1, (const hs_function_definition *)&k_hs_fn_camera_place_worldspace_0, (const hs_function_definition *)&k_hs_fn_camera_time_0,
    (const hs_function_definition *)&k_hs_fn_camera_set_field_of_view_2, (const hs_function_definition *)&k_hs_fn_cinematic_camera_set_easing_in_6, (const hs_function_definition *)&k_hs_fn_cinematic_camera_set_easing_out_1,
    (const hs_function_definition *)&k_hs_fn_cinematic_print_1, (const hs_function_definition *)&k_hs_fn_camera_set_pan_2, (const hs_function_definition *)&k_hs_fn_camera_pan_7,
    (const hs_function_definition *)&k_hs_fn_debug_camera_save_0, (const hs_function_definition *)&k_hs_fn_debug_camera_load_0, (const hs_function_definition *)&k_hs_fn_debug_camera_save_name_1,
    (const hs_function_definition *)&k_hs_fn_debug_camera_load_name_1, (const hs_function_definition *)&k_hs_fn_director_debug_camera_1, (const hs_function_definition *)&k_hs_fn_game_difficulty_get_0,
    (const hs_function_definition *)&k_hs_fn_game_difficulty_get_real_0, (const hs_function_definition *)&k_hs_fn_game_insertion_point_get_0, (const hs_function_definition *)&k_hs_fn_game_insertion_point_set_1,
    (const hs_function_definition *)&k_hs_fn_pvs_set_object_1, (const hs_function_definition *)&k_hs_fn_pvs_set_camera_1, (const hs_function_definition *)&k_hs_fn_pvs_clear_0,
    (const hs_function_definition *)&k_hs_fn_pvs_reset_0, (const hs_function_definition *)&k_hs_fn_players_unzoom_all_0, (const hs_function_definition *)&k_hs_fn_player_enable_input_1,
    (const hs_function_definition *)&k_hs_fn_player_disable_movement_1, (const hs_function_definition *)&k_hs_fn_player_disable_weapon_pickup_1, (const hs_function_definition *)&k_hs_fn_player_flashlight_on_0,
    (const hs_function_definition *)&k_hs_fn_player_active_camouflage_on_0, (const hs_function_definition *)&k_hs_fn_player_camera_control_1, (const hs_function_definition *)&k_hs_fn_player_action_test_reset_0,
    (const hs_function_definition *)&k_hs_fn_player_action_test_jump_0, (const hs_function_definition *)&k_hs_fn_player_action_test_primary_trigger_0, (const hs_function_definition *)&k_hs_fn_player_action_test_grenade_trigger_0,
    (const hs_function_definition *)&k_hs_fn_player_action_test_vision_trigger_0, (const hs_function_definition *)&k_hs_fn_player_action_test_zoom_0, (const hs_function_definition *)&k_hs_fn_player_action_test_rotate_weapons_0,
    (const hs_function_definition *)&k_hs_fn_player_action_test_rotate_grenades_0, (const hs_function_definition *)&k_hs_fn_player_action_test_melee_0, (const hs_function_definition *)&k_hs_fn_player_action_test_action_0,
    (const hs_function_definition *)&k_hs_fn_player_action_test_accept_0, (const hs_function_definition *)&k_hs_fn_player_action_test_cancel_0, (const hs_function_definition *)&k_hs_fn_player_action_test_look_relative_up_0,
    (const hs_function_definition *)&k_hs_fn_player_action_test_look_relative_down_0, (const hs_function_definition *)&k_hs_fn_player_action_test_look_relative_left_0, (const hs_function_definition *)&k_hs_fn_player_action_test_look_relative_right_0,
    (const hs_function_definition *)&k_hs_fn_player_action_test_look_relative_all_directions_0, (const hs_function_definition *)&k_hs_fn_player_action_test_move_relative_all_directions_0, (const hs_function_definition *)&k_hs_fn_player_action_test_cinematic_skip_0,
    (const hs_function_definition *)&k_hs_fn_player_action_test_start_0, (const hs_function_definition *)&k_hs_fn_player_action_test_back_0, (const hs_function_definition *)&k_hs_fn_player0_looking_up_0,
    (const hs_function_definition *)&k_hs_fn_player0_looking_down_0, (const hs_function_definition *)&k_hs_fn_player0_set_pitch_2, (const hs_function_definition *)&k_hs_fn_player1_set_pitch_2,
    (const hs_function_definition *)&k_hs_fn_player2_set_pitch_2, (const hs_function_definition *)&k_hs_fn_player3_set_pitch_2, (const hs_function_definition *)&k_hs_fn_player_action_test_look_up_begin_2,
    (const hs_function_definition *)&k_hs_fn_player_action_test_look_down_begin_2, (const hs_function_definition *)&k_hs_fn_player_action_test_look_pitch_end_0, (const hs_function_definition *)&k_hs_fn_player_action_test_lookstick_forward_0,
    (const hs_function_definition *)&k_hs_fn_player_action_test_lookstick_backward_0, (const hs_function_definition *)&k_hs_fn_debug_teleport_player_2, (const hs_function_definition *)&k_hs_fn_map_reset_0,
    (const hs_function_definition *)&k_hs_fn_map_reset_random_0, (const hs_function_definition *)&k_hs_fn_switch_bsp_1, (const hs_function_definition *)&k_hs_fn_switch_zone_set_1,
    (const hs_function_definition *)&k_hs_fn_current_zone_set_0, (const hs_function_definition *)&k_hs_fn_current_zone_set_fully_active_0, (const hs_function_definition *)&k_hs_fn_switch_map_and_zone_set_2,
    (const hs_function_definition *)&k_hs_fn_crash_1, (const hs_function_definition *)&k_hs_fn_version_0, (const hs_function_definition *)&k_hs_fn_status_0,
    (const hs_function_definition *)&k_hs_fn_record_movie_4, (const hs_function_definition *)&k_hs_fn_record_movie_distributed_5, (const hs_function_definition *)&k_hs_fn_screenshot_1,
    (const hs_function_definition *)&k_hs_fn_screenshot_debug_0, (const hs_function_definition *)&k_hs_fn_screenshot_big_2, (const hs_function_definition *)&k_hs_fn_screenshot_big_raw_2,
    (const hs_function_definition *)&k_hs_fn_screenshot_size_3, (const hs_function_definition *)&k_hs_fn_screenshot_simple_1, (const hs_function_definition *)&k_hs_fn_screenshot_cubemap_1,
    (const hs_function_definition *)&k_hs_fn_screenshot_webmap_1, (const hs_function_definition *)&k_hs_fn_cubemap_dynamic_generate_0, (const hs_function_definition *)&k_hs_fn_main_menu_0,
    (const hs_function_definition *)&k_hs_fn_main_halt_0, (const hs_function_definition *)&k_hs_fn_map_name_1, (const hs_function_definition *)&k_hs_fn_game_multiplayer_1,
    (const hs_function_definition *)&k_hs_fn_game_splitscreen_1, (const hs_function_definition *)&k_hs_fn_game_difficulty_1, (const hs_function_definition *)&k_hs_fn_game_active_primary_skulls_1,
    (const hs_function_definition *)&k_hs_fn_game_active_secondary_skulls_1, (const hs_function_definition *)&k_hs_fn_game_coop_players_1, (const hs_function_definition *)&k_hs_fn_game_initial_zone_set_1,
    (const hs_function_definition *)&k_hs_fn_game_tick_rate_1, (const hs_function_definition *)&k_hs_fn_game_start_1, (const hs_function_definition *)&k_hs_fn_game_start_when_ready_0,
    (const hs_function_definition *)&k_hs_fn_game_start_when_joined_1, (const hs_function_definition *)&k_hs_fn_game_rate_3, (const hs_function_definition *)&k_hs_fn_texture_cache_flush_0,
    (const hs_function_definition *)&k_hs_fn_geometry_cache_flush_0, (const hs_function_definition *)&k_hs_fn_sound_cache_flush_0, (const hs_function_definition *)&k_hs_fn_animation_cache_flush_0,
    (const hs_function_definition *)&k_hs_fn_font_cache_flush_0, (const hs_function_definition *)&k_hs_fn_language_set_1, (const hs_function_definition *)&k_hs_fn_texture_cache_test_malloc_0,
    (const hs_function_definition *)&k_hs_fn_debug_memory_0, (const hs_function_definition *)&k_hs_fn_debug_memory_by_file_0, (const hs_function_definition *)&k_hs_fn_debug_memory_for_file_1,
    (const hs_function_definition *)&k_hs_fn_debug_tags_0, (const hs_function_definition *)&k_hs_fn_tags_verify_all_0, (const hs_function_definition *)&k_hs_fn_profiler_enable_1,
    (const hs_function_definition *)&k_hs_fn_profiler_set_thread_1, (const hs_function_definition *)&k_hs_fn_profiler_set_sort_method_1, (const hs_function_definition *)&k_hs_fn_profiler_set_range_1,
    (const hs_function_definition *)&k_hs_fn_profiler_set_attribute_1, (const hs_function_definition *)&k_hs_fn_trace_next_frame_1, (const hs_function_definition *)&k_hs_fn_trace_next_frame_to_file_2,
    (const hs_function_definition *)&k_hs_fn_trace_tick_1, (const hs_function_definition *)&k_hs_fn_collision_log_enable_1, (const hs_function_definition *)&k_hs_fn_damage_control_get_1,
    (const hs_function_definition *)&k_hs_fn_damage_control_set_2, (const hs_function_definition *)&k_hs_fn_ai_lines_0, (const hs_function_definition *)&k_hs_fn_ai_dialogue_break_on_vocalization_1,
    (const hs_function_definition *)&k_hs_fn_fade_in_4, (const hs_function_definition *)&k_hs_fn_fade_out_4, (const hs_function_definition *)&k_hs_fn_cinematic_start_0,
    (const hs_function_definition *)&k_hs_fn_cinematic_stop_0, (const hs_function_definition *)&k_hs_fn_cinematic_skip_start_internal_0, (const hs_function_definition *)&k_hs_fn_cinematic_skip_stop_internal_0,
    (const hs_function_definition *)&k_hs_fn_cinematic_show_letterbox_1, (const hs_function_definition *)&k_hs_fn_cinematic_show_letterbox_immediate_1, (const hs_function_definition *)&k_hs_fn_cinematic_set_title_1,
    (const hs_function_definition *)&k_hs_fn_cinematic_set_title_delayed_2, (const hs_function_definition *)&k_hs_fn_cinematic_suppress_bsp_object_creation_1, (const hs_function_definition *)&k_hs_fn_cinematic_subtitle_2,
    (const hs_function_definition *)&k_hs_fn_cinematic_set_1, (const hs_function_definition *)&k_hs_fn_cinematic_set_shot_2, (const hs_function_definition *)&k_hs_fn_cinematic_get_shot_0,
    (const hs_function_definition *)&k_hs_fn_cinematic_set_early_exit_1, (const hs_function_definition *)&k_hs_fn_cinematic_get_early_exit_0, (const hs_function_definition *)&k_hs_fn_cinematic_set_active_camera_1,
    (const hs_function_definition *)&k_hs_fn_cinematic_object_create_1, (const hs_function_definition *)&k_hs_fn_cinematic_object_create_cinematic_anchor_2, (const hs_function_definition *)&k_hs_fn_cinematic_object_destroy_1,
    (const hs_function_definition *)&k_hs_fn_cinematic_destroy_0, (const hs_function_definition *)&k_hs_fn_cinematic_clips_initialize_for_shot_1, (const hs_function_definition *)&k_hs_fn_cinematic_clips_destroy_0,
    (const hs_function_definition *)&k_hs_fn_cinematic_lights_initialize_for_shot_1, (const hs_function_definition *)&k_hs_fn_cinematic_lights_destroy_0, (const hs_function_definition *)&k_hs_fn_cinematic_light_object_4,
    (const hs_function_definition *)&k_hs_fn_cinematic_light_object_off_1, (const hs_function_definition *)&k_hs_fn_cinematic_lighting_rebuild_all_0, (const hs_function_definition *)&k_hs_fn_cinematic_object_get_1,
    (const hs_function_definition *)&k_hs_fn_cinematic_object_get_unit_1, (const hs_function_definition *)&k_hs_fn_cinematic_object_get_scenery_1, (const hs_function_definition *)&k_hs_fn_cinematic_object_get_effect_scenery_1,
    (const hs_function_definition *)&k_hs_fn_cinematic_reset_0, (const hs_function_definition *)&k_hs_fn_camera_set_briefing_1, (const hs_function_definition *)&k_hs_fn_cinematic_tag_reference_get_cinematic_1,
    (const hs_function_definition *)&k_hs_fn_cinematic_tag_reference_get_scene_2, (const hs_function_definition *)&k_hs_fn_cinematic_tag_reference_get_effect_4, (const hs_function_definition *)&k_hs_fn_cinematic_tag_reference_get_dialogue_4,
    (const hs_function_definition *)&k_hs_fn_cinematic_tag_reference_get_music_4, (const hs_function_definition *)&k_hs_fn_cinematic_tag_reference_get_music_looping_4, (const hs_function_definition *)&k_hs_fn_cinematic_tag_reference_get_animation_3,
    (const hs_function_definition *)&k_hs_fn_cinematic_scripting_object_coop_flags_valid_3, (const hs_function_definition *)&k_hs_fn_cinematic_scripting_fade_out_4, (const hs_function_definition *)&k_hs_fn_cinematic_scripting_create_object_4,
    (const hs_function_definition *)&k_hs_fn_cinematic_scripting_create_cinematic_object_3, (const hs_function_definition *)&k_hs_fn_cinematic_scripting_start_animation_5, (const hs_function_definition *)&k_hs_fn_cinematic_scripting_destroy_object_4,
    (const hs_function_definition *)&k_hs_fn_cinematic_scripting_start_effect_5, (const hs_function_definition *)&k_hs_fn_cinematic_scripting_start_music_4, (const hs_function_definition *)&k_hs_fn_cinematic_scripting_start_dialogue_5,
    (const hs_function_definition *)&k_hs_fn_cinematic_scripting_stop_music_4, (const hs_function_definition *)&k_hs_fn_cinematic_scripting_create_and_animate_object_7, (const hs_function_definition *)&k_hs_fn_cinematic_scripting_create_and_animate_cinematic_object_6,
    (const hs_function_definition *)&k_hs_fn_cinematic_scripting_create_and_animate_object_no_animation_6, (const hs_function_definition *)&k_hs_fn_cinematic_scripting_create_and_animate_cinematic_object_no_animation_5, (const hs_function_definition *)&k_hs_fn_cinematic_scripting_play_cortana_effect_4,
    (const hs_function_definition *)&k_hs_fn_attract_mode_start_0, (const hs_function_definition *)&k_hs_fn_attract_mode_set_seconds_1, (const hs_function_definition *)&k_hs_fn_game_won_0,
    (const hs_function_definition *)&k_hs_fn_game_lost_1, (const hs_function_definition *)&k_hs_fn_game_revert_0, (const hs_function_definition *)&k_hs_fn_game_is_cooperative_0,
    (const hs_function_definition *)&k_hs_fn_game_is_playtest_0, (const hs_function_definition *)&k_hs_fn_game_can_use_flashlights_1, (const hs_function_definition *)&k_hs_fn_game_save_and_quit_0,
    (const hs_function_definition *)&k_hs_fn_game_save_unsafe_0, (const hs_function_definition *)&k_hs_fn_game_insertion_point_unlock_1, (const hs_function_definition *)&k_hs_fn_game_insertion_point_lock_1,
    (const hs_function_definition *)&k_hs_fn_saved_games_enumerate_1, (const hs_function_definition *)&k_hs_fn_saved_games_delete_campaign_save_1, (const hs_function_definition *)&k_hs_fn_saved_games_save_last_film_1,
    (const hs_function_definition *)&k_hs_fn_saved_games_autosave_free_up_space_0, (const hs_function_definition *)&k_hs_fn_content_catalogue_display_status_3, (const hs_function_definition *)&k_hs_fn_achievement_was_earned_by_player_2,
    (const hs_function_definition *)&k_hs_fn_achievement_grant_to_player_2, (const hs_function_definition *)&k_hs_fn_achievements_enable_1, (const hs_function_definition *)&k_hs_fn_achievements_skip_validation_checks_1,
    (const hs_function_definition *)&k_hs_fn_debug_spawning_influencers_1, (const hs_function_definition *)&k_hs_fn_debug_spawning_respawn_zones_1, (const hs_function_definition *)&k_hs_fn_debug_spawning_proximity_forbid_1,
    (const hs_function_definition *)&k_hs_fn_debug_spawning_moving_vehicle_1, (const hs_function_definition *)&k_hs_fn_debug_spawning_weapon_influences_1, (const hs_function_definition *)&k_hs_fn_debug_spawning_dangerous_projectiles_1,
    (const hs_function_definition *)&k_hs_fn_debug_spawning_deployed_equipment_1, (const hs_function_definition *)&k_hs_fn_debug_spawning_proximity_enemy_1, (const hs_function_definition *)&k_hs_fn_debug_spawning_teammates_1,
    (const hs_function_definition *)&k_hs_fn_debug_spawning_random_influence_1, (const hs_function_definition *)&k_hs_fn_debug_spawning_nominal_weight_1, (const hs_function_definition *)&k_hs_fn_debug_spawning_natural_weight_1,
    (const hs_function_definition *)&k_hs_fn_debug_spawning_target_1, (const hs_function_definition *)&k_hs_fn_debug_spawning_use_history_1, (const hs_function_definition *)&k_hs_fn_debug_initial_spawn_point_objects_1,
    (const hs_function_definition *)&k_hs_fn_debug_respawn_point_objects_1, (const hs_function_definition *)&k_hs_fn_game_export_variant_settings_1, (const hs_function_definition *)&k_hs_fn_game_engine_event_test_general_1,
    (const hs_function_definition *)&k_hs_fn_game_engine_event_test_flavor_1, (const hs_function_definition *)&k_hs_fn_game_engine_event_test_slayer_1, (const hs_function_definition *)&k_hs_fn_game_engine_event_test_ctf_1,
    (const hs_function_definition *)&k_hs_fn_game_engine_event_test_oddball_1, (const hs_function_definition *)&k_hs_fn_game_engine_event_test_king_1, (const hs_function_definition *)&k_hs_fn_game_engine_event_test_vip_1,
    (const hs_function_definition *)&k_hs_fn_game_engine_event_test_juggernaut_1, (const hs_function_definition *)&k_hs_fn_game_engine_event_test_territories_1, (const hs_function_definition *)&k_hs_fn_game_engine_event_test_assault_1,
    (const hs_function_definition *)&k_hs_fn_game_engine_event_test_infection_1, (const hs_function_definition *)&k_hs_fn_core_load_0, (const hs_function_definition *)&k_hs_fn_core_load_name_1,
    (const hs_function_definition *)&k_hs_fn_core_save_0, (const hs_function_definition *)&k_hs_fn_core_save_name_1, (const hs_function_definition *)&k_hs_fn_core_load_game_0,
    (const hs_function_definition *)&k_hs_fn_core_load_game_name_1, (const hs_function_definition *)&k_hs_fn_core_regular_upload_to_debug_server_1, (const hs_function_definition *)&k_hs_fn_core_set_upload_option_1,
    (const hs_function_definition *)&k_hs_fn_force_debugger_not_present_1, (const hs_function_definition *)&k_hs_fn_force_debugger_always_present_1, (const hs_function_definition *)&k_hs_fn_game_safe_to_save_0,
    (const hs_function_definition *)&k_hs_fn_game_safe_to_speak_0, (const hs_function_definition *)&k_hs_fn_game_all_quiet_0, (const hs_function_definition *)&k_hs_fn_game_save_0,
    (const hs_function_definition *)&k_hs_fn_game_save_cancel_0, (const hs_function_definition *)&k_hs_fn_game_save_no_timeout_0, (const hs_function_definition *)&k_hs_fn_game_save_immediate_0,
    (const hs_function_definition *)&k_hs_fn_game_saving_0, (const hs_function_definition *)&k_hs_fn_game_reverted_0, (const hs_function_definition *)&k_hs_fn_sound_set_tag_parameter_unsafe_8,
    (const hs_function_definition *)&k_hs_fn_sound_impulse_predict_1, (const hs_function_definition *)&k_hs_fn_sound_impulse_trigger_4, (const hs_function_definition *)&k_hs_fn_sound_impulse_start_3,
    (const hs_function_definition *)&k_hs_fn_sound_impulse_start_cinematic_5, (const hs_function_definition *)&k_hs_fn_sound_impulse_start_effect_4, (const hs_function_definition *)&k_hs_fn_sound_impulse_start_with_subtitle_5,
    (const hs_function_definition *)&k_hs_fn_sound_impulse_time_1, (const hs_function_definition *)&k_hs_fn_sound_impulse_time_2, (const hs_function_definition *)&k_hs_fn_sound_impulse_language_time_1,
    (const hs_function_definition *)&k_hs_fn_sound_impulse_stop_1, (const hs_function_definition *)&k_hs_fn_sound_impulse_start_3d_3, (const hs_function_definition *)&k_hs_fn_sound_impulse_mark_as_outro_1,
    (const hs_function_definition *)&k_hs_fn_sound_impulse_start_naked_3, (const hs_function_definition *)&k_hs_fn_sound_looping_predict_1, (const hs_function_definition *)&k_hs_fn_sound_looping_start_3,
    (const hs_function_definition *)&k_hs_fn_sound_looping_stop_1, (const hs_function_definition *)&k_hs_fn_sound_looping_stop_immediately_1, (const hs_function_definition *)&k_hs_fn_sound_looping_set_scale_2,
    (const hs_function_definition *)&k_hs_fn_sound_looping_set_alternate_2, (const hs_function_definition *)&k_hs_fn_sound_loop_spam_0, (const hs_function_definition *)&k_hs_fn_sound_class_show_channel_2,
    (const hs_function_definition *)&k_hs_fn_sound_class_debug_sound_start_2, (const hs_function_definition *)&k_hs_fn_debug_sounds_enable_2, (const hs_function_definition *)&k_hs_fn_sound_class_set_gain_3,
    (const hs_function_definition *)&k_hs_fn_sound_class_set_gain_db_3, (const hs_function_definition *)&k_hs_fn_sound_class_enable_ducker_2, (const hs_function_definition *)&k_hs_fn_debug_sound_environment_parameter_2,
    (const hs_function_definition *)&k_hs_fn_sound_set_global_effect_2, (const hs_function_definition *)&k_hs_fn_sound_set_global_effect_scale_2, (const hs_function_definition *)&k_hs_fn_vehicle_auto_turret_5,
    (const hs_function_definition *)&k_hs_fn_vehicle_hover_2, (const hs_function_definition *)&k_hs_fn_vehicle_count_bipeds_killed_1, (const hs_function_definition *)&k_hs_fn_biped_ragdoll_1,
    (const hs_function_definition *)&k_hs_fn_water_float_reset_1, (const hs_function_definition *)&k_hs_fn_hud_show_training_text_1, (const hs_function_definition *)&k_hs_fn_hud_set_training_text_1,
    (const hs_function_definition *)&k_hs_fn_hud_enable_training_1, (const hs_function_definition *)&k_hs_fn_player_training_activate_flashlight_0, (const hs_function_definition *)&k_hs_fn_player_training_activate_crouch_0,
    (const hs_function_definition *)&k_hs_fn_player_training_activate_stealth_0, (const hs_function_definition *)&k_hs_fn_player_training_activate_equipment_0, (const hs_function_definition *)&k_hs_fn_player_training_activate_jump_0,
    (const hs_function_definition *)&k_hs_fn_hud_activate_team_nav_point_flag_3, (const hs_function_definition *)&k_hs_fn_hud_deactivate_team_nav_point_flag_2, (const hs_function_definition *)&k_hs_fn_chud_cortana_suck_3,
    (const hs_function_definition *)&k_hs_fn_chud_texture_cam_1, (const hs_function_definition *)&k_hs_fn_chud_cortana_set_range_multiplier_1, (const hs_function_definition *)&k_hs_fn_play_cortana_effect_1,
    (const hs_function_definition *)&k_hs_fn_chud_show_1, (const hs_function_definition *)&k_hs_fn_chud_show_weapon_stats_1, (const hs_function_definition *)&k_hs_fn_chud_show_crosshair_1,
    (const hs_function_definition *)&k_hs_fn_chud_show_shield_1, (const hs_function_definition *)&k_hs_fn_chud_show_grenades_1, (const hs_function_definition *)&k_hs_fn_chud_show_messages_1,
    (const hs_function_definition *)&k_hs_fn_chud_show_motion_sensor_1, (const hs_function_definition *)&k_hs_fn_chud_show_spike_grenades_1, (const hs_function_definition *)&k_hs_fn_chud_show_fire_grenades_1,
    (const hs_function_definition *)&k_hs_fn_chud_cinematic_fade_2, (const hs_function_definition *)&k_hs_fn_cls_0, (const hs_function_definition *)&k_hs_fn_events_spam_suppression_enable_1,
    (const hs_function_definition *)&k_hs_fn_error_geometry_show_1, (const hs_function_definition *)&k_hs_fn_error_geometry_hide_1, (const hs_function_definition *)&k_hs_fn_error_geometry_show_all_0,
    (const hs_function_definition *)&k_hs_fn_error_geometry_hide_all_0, (const hs_function_definition *)&k_hs_fn_error_geometry_list_0, (const hs_function_definition *)&k_hs_fn_player_effect_set_max_translation_3,
    (const hs_function_definition *)&k_hs_fn_player_effect_set_max_rotation_3, (const hs_function_definition *)&k_hs_fn_player_effect_set_max_rumble_2, (const hs_function_definition *)&k_hs_fn_player_effect_start_2,
    (const hs_function_definition *)&k_hs_fn_player_effect_stop_1, (const hs_function_definition *)&k_hs_fn_time_code_show_1, (const hs_function_definition *)&k_hs_fn_time_code_start_1,
    (const hs_function_definition *)&k_hs_fn_time_code_reset_0, (const hs_function_definition *)&k_hs_fn_script_screen_effect_set_value_2, (const hs_function_definition *)&k_hs_fn_cinematic_screen_effect_start_1,
    (const hs_function_definition *)&k_hs_fn_cinematic_screen_effect_set_crossfade_1, (const hs_function_definition *)&k_hs_fn_cinematic_screen_effect_set_crossfade2_2, (const hs_function_definition *)&k_hs_fn_cinematic_screen_effect_stop_0,
    (const hs_function_definition *)&k_hs_fn_cinematic_set_near_clip_distance_1, (const hs_function_definition *)&k_hs_fn_cinematic_set_far_clip_distance_1, (const hs_function_definition *)&k_hs_fn_render_atmosphere_fog_1,
    (const hs_function_definition *)&k_hs_fn_motion_blur_1, (const hs_function_definition *)&k_hs_fn_render_weather_1, (const hs_function_definition *)&k_hs_fn_render_patchy_fog_1,
    (const hs_function_definition *)&k_hs_fn_cinematic_set_environment_map_attenuation_3, (const hs_function_definition *)&k_hs_fn_cinematic_set_environment_map_bitmap_1, (const hs_function_definition *)&k_hs_fn_cinematic_reset_environment_map_bitmap_0,
    (const hs_function_definition *)&k_hs_fn_cinematic_set_environment_map_tint_8, (const hs_function_definition *)&k_hs_fn_cinematic_reset_environment_map_tint_0, (const hs_function_definition *)&k_hs_fn_cinematic_layer_3,
    (const hs_function_definition *)&k_hs_fn_player_has_skills_0, (const hs_function_definition *)&k_hs_fn_player_has_mad_secret_skills_1, (const hs_function_definition *)&k_hs_fn_controller_invert_look_0,
    (const hs_function_definition *)&k_hs_fn_controller_look_speed_1, (const hs_function_definition *)&k_hs_fn_controller_set_look_invert_1, (const hs_function_definition *)&k_hs_fn_controller_get_look_invert_0,
    (const hs_function_definition *)&k_hs_fn_user_interface_controller_get_last_level_played_1, (const hs_function_definition *)&k_hs_fn_controller_set_look_inverted_2, (const hs_function_definition *)&k_hs_fn_controller_set_vibration_enabled_2,
    (const hs_function_definition *)&k_hs_fn_controller_set_flight_stick_aircraft_controls_2, (const hs_function_definition *)&k_hs_fn_controller_set_auto_center_look_2, (const hs_function_definition *)&k_hs_fn_controller_set_crouch_lock_2,
    (const hs_function_definition *)&k_hs_fn_controller_set_button_preset_2, (const hs_function_definition *)&k_hs_fn_controller_set_joystick_preset_2, (const hs_function_definition *)&k_hs_fn_controller_set_look_sensitivity_2,
    (const hs_function_definition *)&k_hs_fn_controller_unlock_single_player_levels_1, (const hs_function_definition *)&k_hs_fn_controller_lock_single_player_levels_1, (const hs_function_definition *)&k_hs_fn_controller_unlock_skulls_1,
    (const hs_function_definition *)&k_hs_fn_controller_lock_skulls_1, (const hs_function_definition *)&k_hs_fn_controller_unlock_models_1, (const hs_function_definition *)&k_hs_fn_controller_lock_models_1,
    (const hs_function_definition *)&k_hs_fn_controller_set_single_player_level_completed_5, (const hs_function_definition *)&k_hs_fn_controller_set_primary_change_color_2, (const hs_function_definition *)&k_hs_fn_controller_set_secondary_change_color_2,
    (const hs_function_definition *)&k_hs_fn_controller_set_tertiary_change_color_2, (const hs_function_definition *)&k_hs_fn_controller_set_primary_emblem_color_2, (const hs_function_definition *)&k_hs_fn_controller_set_secondary_emblem_color_2,
    (const hs_function_definition *)&k_hs_fn_controller_set_background_emblem_color_2, (const hs_function_definition *)&k_hs_fn_controller_set_player_character_type_2, (const hs_function_definition *)&k_hs_fn_controller_set_emblem_info_3,
    (const hs_function_definition *)&k_hs_fn_controller_set_voice_output_setting_2, (const hs_function_definition *)&k_hs_fn_controller_set_voice_mask_2, (const hs_function_definition *)&k_hs_fn_controller_set_subtitle_setting_2,
    (const hs_function_definition *)&k_hs_fn_controller_set_unsignedin_user_2, (const hs_function_definition *)&k_hs_fn_controller_display_storage_device_selection_1, (const hs_function_definition *)&k_hs_fn_font_cache_bitmap_save_1,
    (const hs_function_definition *)&k_hs_fn_ui_debug_load_main_menu_0, (const hs_function_definition *)&k_hs_fn_ui_debug_text_bounds_1, (const hs_function_definition *)&k_hs_fn_ui_debug_text_font_1,
    (const hs_function_definition *)&k_hs_fn_ui_debug_show_title_safe_bounds_1, (const hs_function_definition *)&k_hs_fn_ui_debug_element_bounds_1, (const hs_function_definition *)&k_hs_fn_ui_memory_dump_1,
    (const hs_function_definition *)&k_hs_fn_ui_time_scale_step_1, (const hs_function_definition *)&k_hs_fn_xoverlapped_debug_render_1, (const hs_function_definition *)&k_hs_fn_gui_load_screen_1,
    (const hs_function_definition *)&k_hs_fn_gui_reset_0, (const hs_function_definition *)&k_hs_fn_gui_start_0, (const hs_function_definition *)&k_hs_fn_gui_stop_0,
    (const hs_function_definition *)&k_hs_fn_gui_error_post_3, (const hs_function_definition *)&k_hs_fn_gui_error_post_toast_3, (const hs_function_definition *)&k_hs_fn_gui_error_resolve_2,
    (const hs_function_definition *)&k_hs_fn_gui_error_clear_2, (const hs_function_definition *)&k_hs_fn_gui_dialog_show_1, (const hs_function_definition *)&k_hs_fn_gui_spartan_milestone_show_1,
    (const hs_function_definition *)&k_hs_fn_gui_spartan_rank_show_1, (const hs_function_definition *)&k_hs_fn_gui_print_active_screens_0, (const hs_function_definition *)&k_hs_fn_gui_print_active_screen_strings_0,
    (const hs_function_definition *)&k_hs_fn_gui_debug_screen_name_3, (const hs_function_definition *)&k_hs_fn_gui_debug_screen_animation_3, (const hs_function_definition *)&k_hs_fn_gui_debug_screen_bounds_3,
    (const hs_function_definition *)&k_hs_fn_gui_debug_screen_rotation_3, (const hs_function_definition *)&k_hs_fn_gui_debug_group_name_3, (const hs_function_definition *)&k_hs_fn_gui_debug_group_animation_3,
    (const hs_function_definition *)&k_hs_fn_gui_debug_group_bounds_3, (const hs_function_definition *)&k_hs_fn_gui_debug_group_rotation_3, (const hs_function_definition *)&k_hs_fn_gui_debug_list_name_3,
    (const hs_function_definition *)&k_hs_fn_gui_debug_list_animation_3, (const hs_function_definition *)&k_hs_fn_gui_debug_list_bounds_3, (const hs_function_definition *)&k_hs_fn_gui_debug_list_rotation_3,
    (const hs_function_definition *)&k_hs_fn_gui_debug_list_item_name_3, (const hs_function_definition *)&k_hs_fn_gui_debug_list_item_animation_3, (const hs_function_definition *)&k_hs_fn_gui_debug_list_item_bounds_3,
    (const hs_function_definition *)&k_hs_fn_gui_debug_list_item_rotation_3, (const hs_function_definition *)&k_hs_fn_gui_debug_text_name_2, (const hs_function_definition *)&k_hs_fn_gui_debug_text_animation_2,
    (const hs_function_definition *)&k_hs_fn_gui_debug_text_bounds_2, (const hs_function_definition *)&k_hs_fn_gui_debug_text_rotation_2, (const hs_function_definition *)&k_hs_fn_gui_debug_bitmap_name_2,
    (const hs_function_definition *)&k_hs_fn_gui_debug_bitmap_animation_2, (const hs_function_definition *)&k_hs_fn_gui_debug_bitmap_bounds_2, (const hs_function_definition *)&k_hs_fn_gui_debug_bitmap_rotation_2,
    (const hs_function_definition *)&k_hs_fn_gui_debug_music_state_1, (const hs_function_definition *)&k_hs_fn_cc_enable_1, (const hs_function_definition *)&k_hs_fn_cc_test_1,
    (const hs_function_definition *)&k_hs_fn_objectives_clear_0, (const hs_function_definition *)&k_hs_fn_objectives_show_up_to_1, (const hs_function_definition *)&k_hs_fn_objectives_finish_up_to_1,
    (const hs_function_definition *)&k_hs_fn_objectives_secondary_show_1, (const hs_function_definition *)&k_hs_fn_objectives_secondary_finish_1, (const hs_function_definition *)&k_hs_fn_objectives_secondary_unavailable_1,
    (const hs_function_definition *)&k_hs_fn_input_suppress_rumble_1, (const hs_function_definition *)&k_hs_fn_input_disable_claw_button_combos_1, (const hs_function_definition *)&k_hs_fn_update_remote_camera_0,
    (const hs_function_definition *)&k_hs_fn_net_build_network_config_0, (const hs_function_definition *)&k_hs_fn_net_build_game_variant_1, (const hs_function_definition *)&k_hs_fn_net_verify_game_variant_1,
    (const hs_function_definition *)&k_hs_fn_net_load_and_use_game_variant_1, (const hs_function_definition *)&k_hs_fn_net_use_hopper_directory_1, (const hs_function_definition *)&k_hs_fn_net_quality_dump_0,
    (const hs_function_definition *)&k_hs_fn_net_quality_clear_0, (const hs_function_definition *)&k_hs_fn_net_quality_set_connection_badness_history_2, (const hs_function_definition *)&k_hs_fn_net_quality_set_squad_host_badness_history_2,
    (const hs_function_definition *)&k_hs_fn_net_quality_set_squad_client_badness_history_2, (const hs_function_definition *)&k_hs_fn_net_quality_set_group_host_badness_history_2, (const hs_function_definition *)&k_hs_fn_net_quality_set_group_client_badness_history_2,
    (const hs_function_definition *)&k_hs_fn_net_quality_set_estimated_bandwidth_2, (const hs_function_definition *)&k_hs_fn_net_join_friend_1, (const hs_function_definition *)&k_hs_fn_net_join_squad_to_friend_1,
    (const hs_function_definition *)&k_hs_fn_net_join_sessionid_1, (const hs_function_definition *)&k_hs_fn_net_join_squad_to_sessionid_1, (const hs_function_definition *)&k_hs_fn_net_enable_join_friend_loop_1,
    (const hs_function_definition *)&k_hs_fn_net_set_maximum_player_count_1, (const hs_function_definition *)&k_hs_fn_net_status_filter_1, (const hs_function_definition *)&k_hs_fn_net_sim_reset_0,
    (const hs_function_definition *)&k_hs_fn_net_sim_spike_now_0, (const hs_function_definition *)&k_hs_fn_net_sim_dropspike_now_0, (const hs_function_definition *)&k_hs_fn_net_test_ping_0,
    (const hs_function_definition *)&k_hs_fn_net_test_channel_delete_0, (const hs_function_definition *)&k_hs_fn_net_test_delegate_host_1, (const hs_function_definition *)&k_hs_fn_net_test_delegate_leader_1,
    (const hs_function_definition *)&k_hs_fn_net_test_map_name_1, (const hs_function_definition *)&k_hs_fn_net_test_variant_1, (const hs_function_definition *)&k_hs_fn_net_test_campaign_difficulty_1,
    (const hs_function_definition *)&k_hs_fn_net_test_player_color_1, (const hs_function_definition *)&k_hs_fn_net_test_reset_objects_0, (const hs_function_definition *)&k_hs_fn_net_test_fatal_error_0,
    (const hs_function_definition *)&k_hs_fn_net_set_machine_name_1, (const hs_function_definition *)&k_hs_fn_events_enabled_1, (const hs_function_definition *)&k_hs_fn_events_disable_suppression_1,
    (const hs_function_definition *)&k_hs_fn_event_global_display_category_1, (const hs_function_definition *)&k_hs_fn_event_global_log_category_1, (const hs_function_definition *)&k_hs_fn_event_global_remote_log_category_1,
    (const hs_function_definition *)&k_hs_fn_event_display_category_2, (const hs_function_definition *)&k_hs_fn_event_force_display_category_2, (const hs_function_definition *)&k_hs_fn_event_log_category_2,
    (const hs_function_definition *)&k_hs_fn_event_remote_log_category_2, (const hs_function_definition *)&k_hs_fn_event_debugger_break_category_2, (const hs_function_definition *)&k_hs_fn_event_halt_category_2,
    (const hs_function_definition *)&k_hs_fn_event_list_categories_1, (const hs_function_definition *)&k_hs_fn_events_suppress_console_display_1, (const hs_function_definition *)&k_hs_fn_play_bink_movie_1,
    (const hs_function_definition *)&k_hs_fn_play_bink_movie_from_tag_1, (const hs_function_definition *)&k_hs_fn_play_credits_skip_to_menu_0, (const hs_function_definition *)&k_hs_fn_bink_time_0,
    (const hs_function_definition *)&k_hs_fn_set_global_doppler_factor_1, (const hs_function_definition *)&k_hs_fn_set_global_mixbin_headroom_2, (const hs_function_definition *)&k_hs_fn_debug_sound_environment_source_parameter_2,
    (const hs_function_definition *)&k_hs_fn_data_mine_set_mission_segment_1, (const hs_function_definition *)&k_hs_fn_data_mine_insert_1, (const hs_function_definition *)&k_hs_fn_data_mine_upload_0,
    (const hs_function_definition *)&k_hs_fn_data_mine_enable_1, (const hs_function_definition *)&k_hs_fn_data_mine_flush_0, (const hs_function_definition *)&k_hs_fn_data_mine_debug_menu_setting_1,
    (const hs_function_definition *)&k_hs_fn_data_mine_open_debug_menu_0, (const hs_function_definition *)&k_hs_fn_data_mine_set_display_mission_segment_1, (const hs_function_definition *)&k_hs_fn_test_memory_allocators_5,
    (const hs_function_definition *)&k_hs_fn_test_memory_allocators_6, (const hs_function_definition *)&k_hs_fn_display_video_standard_0, (const hs_function_definition *)&k_hs_fn_test_xcr_monkey_enable_1,
    (const hs_function_definition *)&k_hs_fn_test_show_guide_status_0, (const hs_function_definition *)&k_hs_fn_test_show_users_xuids_0, (const hs_function_definition *)&k_hs_fn_test_show_are_users_friends_2,
    (const hs_function_definition *)&k_hs_fn_test_invite_friend_2, (const hs_function_definition *)&k_hs_fn_test_get_squad_session_id_0, (const hs_function_definition *)&k_hs_fn_test_auto_get_screens_1,
    (const hs_function_definition *)&k_hs_fn_test_auto_get_screen_widgets_2, (const hs_function_definition *)&k_hs_fn_test_auto_screen_get_datasources_2, (const hs_function_definition *)&k_hs_fn_test_auto_screen_get_data_columns_3,
    (const hs_function_definition *)&k_hs_fn_test_auto_screen_get_data_4, (const hs_function_definition *)&k_hs_fn_test_auto_screen_invoke_list_item_by_name_5, (const hs_function_definition *)&k_hs_fn_test_auto_screen_invoke_list_item_by_text_5,
    (const hs_function_definition *)&k_hs_fn_test_auto_screen_invoke_list_item_by_handle_4, (const hs_function_definition *)&k_hs_fn_test_auto_screen_send_button_press_3, (const hs_function_definition *)&k_hs_fn_test_download_storage_file_2,
    (const hs_function_definition *)&k_hs_fn_test_game_results_save_to_file_1, (const hs_function_definition *)&k_hs_fn_test_game_results_load_from_file_1, (const hs_function_definition *)&k_hs_fn_test_roster_save_to_file_1,
    (const hs_function_definition *)&k_hs_fn_test_roster_load_from_file_1, (const hs_function_definition *)&k_hs_fn_test_fragment_utility_drive_3, (const hs_function_definition *)&k_hs_fn_clear_webcache_0,
    (const hs_function_definition *)&k_hs_fn_force_manifest_redownload_0, (const hs_function_definition *)&k_hs_fn_online_files_retry_0, (const hs_function_definition *)&k_hs_fn_online_files_upload_2,
    (const hs_function_definition *)&k_hs_fn_online_files_throttle_bandwidth_1, (const hs_function_definition *)&k_hs_fn_online_marketplace_refresh_0, (const hs_function_definition *)&k_hs_fn_webstats_disable_1,
    (const hs_function_definition *)&k_hs_fn_webstats_test_submit_1, (const hs_function_definition *)&k_hs_fn_webstats_test_submit_multiplayer_0, (const hs_function_definition *)&k_hs_fn_webstats_test_submit_campaign_0,
    (const hs_function_definition *)&k_hs_fn_webstats_throttle_bandwidth_1, (const hs_function_definition *)&k_hs_fn_netdebug_prefer_internet_1, (const hs_function_definition *)&k_hs_fn_flag_new_2,
    (const hs_function_definition *)&k_hs_fn_flag_new_at_look_2, (const hs_function_definition *)&k_hs_fn_flags_clear_0, (const hs_function_definition *)&k_hs_fn_flags_default_name_1,
    (const hs_function_definition *)&k_hs_fn_flags_default_comment_1, (const hs_function_definition *)&k_hs_fn_flags_set_filter_1, (const hs_function_definition *)&k_hs_fn_bug_now_1,
    (const hs_function_definition *)&k_hs_fn_bug_now_lite_1, (const hs_function_definition *)&k_hs_fn_bug_now_auto_1, (const hs_function_definition *)&k_hs_fn_object_list_children_2,
    (const hs_function_definition *)&k_hs_fn_voice_set_outgoing_channel_count_2, (const hs_function_definition *)&k_hs_fn_voice_set_voice_repeater_peer_index_1, (const hs_function_definition *)&k_hs_fn_voice_set_mute_3,
    (const hs_function_definition *)&k_hs_fn_net_leaderboard_clear_hopper_1, (const hs_function_definition *)&k_hs_fn_net_leaderboard_clear_global_arbitrated_1, (const hs_function_definition *)&k_hs_fn_net_leaderboard_clear_global_unarbitrated_1,
    (const hs_function_definition *)&k_hs_fn_net_leaderboard_refresh_0, (const hs_function_definition *)&k_hs_fn_dump_loaded_tags_0, (const hs_function_definition *)&k_hs_fn_interpolator_start_3,
    (const hs_function_definition *)&k_hs_fn_interpolator_start_smooth_3, (const hs_function_definition *)&k_hs_fn_interpolator_stop_1, (const hs_function_definition *)&k_hs_fn_interpolator_restart_1,
    (const hs_function_definition *)&k_hs_fn_interpolator_is_active_1, (const hs_function_definition *)&k_hs_fn_interpolator_is_finished_1, (const hs_function_definition *)&k_hs_fn_interpolator_set_current_value_2,
    (const hs_function_definition *)&k_hs_fn_interpolator_get_current_value_2, (const hs_function_definition *)&k_hs_fn_interpolator_get_start_value_2, (const hs_function_definition *)&k_hs_fn_interpolator_get_final_value_2,
    (const hs_function_definition *)&k_hs_fn_interpolator_get_current_phase_1, (const hs_function_definition *)&k_hs_fn_interpolator_get_current_time_fraction_1, (const hs_function_definition *)&k_hs_fn_interpolator_get_start_time_1,
    (const hs_function_definition *)&k_hs_fn_interpolator_get_final_time_1, (const hs_function_definition *)&k_hs_fn_interpolator_evaluate_at_3, (const hs_function_definition *)&k_hs_fn_interpolator_evaluate_at_time_fraction_3,
    (const hs_function_definition *)&k_hs_fn_interpolator_evaluate_at_time_3, (const hs_function_definition *)&k_hs_fn_interpolator_evaluate_at_time_delta_3, (const hs_function_definition *)&k_hs_fn_interpolator_stop_all_0,
    (const hs_function_definition *)&k_hs_fn_interpolator_restart_all_0, (const hs_function_definition *)&k_hs_fn_interpolator_flip_0, (const hs_function_definition *)&k_hs_fn_set_pc_runtime_language_1,
    (const hs_function_definition *)&k_hs_fn_animation_cache_stats_reset_0, (const hs_function_definition *)&k_hs_fn_cinematic_clone_players_weapon_3, (const hs_function_definition *)&k_hs_fn_cinematic_move_attached_objects_4,
    (const hs_function_definition *)&k_hs_fn_vehicle_enable_ghost_effects_1, (const hs_function_definition *)&k_hs_fn_set_global_sound_environment_6, (const hs_function_definition *)&k_hs_fn_reset_dsp_image_0,
    (const hs_function_definition *)&k_hs_fn_game_save_cinematic_skip_0, (const hs_function_definition *)&k_hs_fn_cinematic_outro_start_0, (const hs_function_definition *)&k_hs_fn_cinematic_enable_ambience_details_1,
    (const hs_function_definition *)&k_hs_fn_rasterizer_bloom_override_1, (const hs_function_definition *)&k_hs_fn_rasterizer_bloom_override_reset_1, (const hs_function_definition *)&k_hs_fn_rasterizer_bloom_override_blur_amount_1,
    (const hs_function_definition *)&k_hs_fn_rasterizer_bloom_override_threshold_1, (const hs_function_definition *)&k_hs_fn_rasterizer_bloom_override_brightness_1, (const hs_function_definition *)&k_hs_fn_rasterizer_bloom_override_box_factor_1,
    (const hs_function_definition *)&k_hs_fn_rasterizer_bloom_override_max_factor_1, (const hs_function_definition *)&k_hs_fn_rasterizer_bloom_override_silver_bullet_1, (const hs_function_definition *)&k_hs_fn_rasterizer_bloom_override_only_1,
    (const hs_function_definition *)&k_hs_fn_rasterizer_bloom_override_high_res_1, (const hs_function_definition *)&k_hs_fn_rasterizer_bloom_override_brightness_alpha_1, (const hs_function_definition *)&k_hs_fn_rasterizer_bloom_override_max_factor_alpha_1,
    (const hs_function_definition *)&k_hs_fn_cache_block_for_one_frame_0, (const hs_function_definition *)&k_hs_fn_sound_suppress_ambience_update_on_revert_0, (const hs_function_definition *)&k_hs_fn_render_autoexposure_enable_1,
    (const hs_function_definition *)&k_hs_fn_render_exposure_full_5, (const hs_function_definition *)&k_hs_fn_render_exposure_fade_in_2, (const hs_function_definition *)&k_hs_fn_render_exposure_fade_out_1,
    (const hs_function_definition *)&k_hs_fn_render_exposure_2, (const hs_function_definition *)&k_hs_fn_render_autoexposure_instant_1, (const hs_function_definition *)&k_hs_fn_render_exposure_set_environment_darken_1,
    (const hs_function_definition *)&k_hs_fn_render_depth_of_field_enable_1, (const hs_function_definition *)&k_hs_fn_render_depth_of_field_4, (const hs_function_definition *)&k_hs_fn_render_dof_focus_depth_1,
    (const hs_function_definition *)&k_hs_fn_render_dof_blur_animate_2, (const hs_function_definition *)&k_hs_fn_render_debug_video_mode_0, (const hs_function_definition *)&k_hs_fn_cinematic_lightmap_shadow_disable_0,
    (const hs_function_definition *)&k_hs_fn_cinematic_lightmap_shadow_enable_0, (const hs_function_definition *)&k_hs_fn_predict_animation_2, (const hs_function_definition *)&k_hs_fn_mp_players_by_team_1,
    (const hs_function_definition *)&k_hs_fn_mp_active_player_count_by_team_1, (const hs_function_definition *)&k_hs_fn_deterministic_end_game_0, (const hs_function_definition *)&k_hs_fn_mp_game_won_1,
    (const hs_function_definition *)&k_hs_fn_mp_respawn_override_timers_1, (const hs_function_definition *)&k_hs_fn_mp_ai_allegiance_2, (const hs_function_definition *)&k_hs_fn_mp_allegiance_2,
    (const hs_function_definition *)&k_hs_fn_mp_round_started_0, (const hs_function_definition *)&k_hs_fn_give_medal_1, (const hs_function_definition *)&k_hs_fn_mp_scripts_reset_0,
    (const hs_function_definition *)&k_hs_fn_mp_ai_place_1, (const hs_function_definition *)&k_hs_fn_mp_ai_place_2, (const hs_function_definition *)&k_hs_fn_mp_ai_kill_1,
    (const hs_function_definition *)&k_hs_fn_mp_ai_kill_silent_1, (const hs_function_definition *)&k_hs_fn_mp_object_create_1, (const hs_function_definition *)&k_hs_fn_mp_object_create_clone_1,
    (const hs_function_definition *)&k_hs_fn_mp_object_create_anew_1, (const hs_function_definition *)&k_hs_fn_mp_object_destroy_1, (const hs_function_definition *)&k_hs_fn_tag_file_set_backend_1,
    (const hs_function_definition *)&k_hs_fn_mp_object_belongs_to_team_2, (const hs_function_definition *)&k_hs_fn_mp_weapon_belongs_to_team_2, (const hs_function_definition *)&k_hs_fn_mp_debug_goal_object_boundary_geometry_1,
    (const hs_function_definition *)&k_hs_fn_mp_dump_candy_monitor_state_0, (const hs_function_definition *)&k_hs_fn_set_camera_third_person_2, (const hs_function_definition *)&k_hs_fn_get_camera_third_person_1,
    (const hs_function_definition *)&k_hs_fn_determinism_debug_manager_enable_logging_1, (const hs_function_definition *)&k_hs_fn_determinism_debug_manager_set_trace_flags_1, (const hs_function_definition *)&k_hs_fn_determinism_debug_manager_enable_game_state_checksum_1,
    (const hs_function_definition *)&k_hs_fn_determinism_debug_manager_enable_trace_1, (const hs_function_definition *)&k_hs_fn_determinism_debug_manager_set_consumer_sample_level_2, (const hs_function_definition *)&k_hs_fn_saved_film_play_2,
    (const hs_function_definition *)&k_hs_fn_saved_film_play_last_0, (const hs_function_definition *)&k_hs_fn_saved_film_toggle_debug_saving_1, (const hs_function_definition *)&k_hs_fn_saved_films_delete_on_level_load_1,
    (const hs_function_definition *)&k_hs_fn_saved_films_show_timestamp_1, (const hs_function_definition *)&k_hs_fn_saved_film_manager_should_record_film_default_1, (const hs_function_definition *)&k_hs_fn_mover_set_program_2,
    (const hs_function_definition *)&k_hs_fn_determinism_log_compare_log_files_2, (const hs_function_definition *)&k_hs_fn_floating_point_exceptions_enable_1, (const hs_function_definition *)&k_hs_fn_determinism_debug_manager_enable_log_file_comparision_on_oos_1,
    (const hs_function_definition *)&k_hs_fn_event_logs_snapshot_0, (const hs_function_definition *)&k_hs_fn_tag_reload_force_1, (const hs_function_definition *)&k_hs_fn_tag_unload_force_1,
    (const hs_function_definition *)&k_hs_fn_tag_load_force_1, (const hs_function_definition *)&k_hs_fn_predict_bink_movie_1, (const hs_function_definition *)&k_hs_fn_predict_bink_movie_from_tag_1,
    (const hs_function_definition *)&k_hs_fn_profiler_dump_history_0, (const hs_function_definition *)&k_hs_fn_camera_set_mode_2, (const hs_function_definition *)&k_hs_fn_camera_set_flying_cam_at_point_2,
    (const hs_function_definition *)&k_hs_fn_game_coop_player_count_0, (const hs_function_definition *)&k_hs_fn_player_force_mode_1, (const hs_function_definition *)&k_hs_fn_profiler_output_pulse_0,
    (const hs_function_definition *)&k_hs_fn_string_id_name_1, (const hs_function_definition *)&k_hs_fn_find_1, (const hs_function_definition *)&k_hs_fn_add_recycling_volume_3,
    (const hs_function_definition *)&k_hs_fn_tag_resources_set_per_frame_publish_1, (const hs_function_definition *)&k_hs_fn_object_recycling_clear_history_0, (const hs_function_definition *)&k_hs_fn_dump_cinematics_script_0,
    (const hs_function_definition *)&k_hs_fn_global_preferences_clear_0, (const hs_function_definition *)&k_hs_fn_network_storage_set_storage_subdirectory_1, (const hs_function_definition *)&k_hs_fn_network_storage_set_storage_user_1,
    (const hs_function_definition *)&k_hs_fn_status_line_dump_0, (const hs_function_definition *)&k_hs_fn_game_tick_get_0, (const hs_function_definition *)&k_hs_fn_loop_it_1,
    (const hs_function_definition *)&k_hs_fn_loop_clear_0, (const hs_function_definition *)&k_hs_fn_status_lines_enable_1, (const hs_function_definition *)&k_hs_fn_status_lines_disable_1,
    (const hs_function_definition *)&k_hs_fn_on_target_platform_0, (const hs_function_definition *)&k_hs_fn_profile_activate_1, (const hs_function_definition *)&k_hs_fn_profile_deactivate_1,
    (const hs_function_definition *)&k_hs_fn_net_game_set_player_standing_2, (const hs_function_definition *)&k_hs_fn_net_get_game_id_0, (const hs_function_definition *)&k_hs_fn_generate_rsa_2048_key_pair_0,
    (const hs_function_definition *)&k_hs_fn_create_secure_test_file_0, (const hs_function_definition *)&k_hs_fn_net_test_matchmaking_hopper_list_0, (const hs_function_definition *)&k_hs_fn_net_test_matchmaking_hopper_game_list_0,
    (const hs_function_definition *)&k_hs_fn_net_test_matchmaking_hopper_set_game_1, (const hs_function_definition *)&k_hs_fn_saved_film_set_pending_playback_game_speed_1, (const hs_function_definition *)&k_hs_fn_noguchis_mystery_tour_1,
    (const hs_function_definition *)&k_hs_fn_designer_zone_sync_0, (const hs_function_definition *)&k_hs_fn_dump_designer_zone_1, (const hs_function_definition *)&k_hs_fn_designer_zone_activate_1,
    (const hs_function_definition *)&k_hs_fn_designer_zone_deactivate_1, (const hs_function_definition *)&k_hs_fn_object_set_always_active_2, (const hs_function_definition *)&k_hs_fn_saved_film_seek_to_film_tick_1,
    (const hs_function_definition *)&k_hs_fn_tag_is_active_1, (const hs_function_definition *)&k_hs_fn_tag_resources_set_incremental_publish_1, (const hs_function_definition *)&k_hs_fn_tag_resources_enable_optional_caching_1,
    (const hs_function_definition *)&k_hs_fn_dump_active_resources_0, (const hs_function_definition *)&k_hs_fn_object_set_persistent_2, (const hs_function_definition *)&k_hs_fn_display_zone_size_estimates_1,
    (const hs_function_definition *)&k_hs_fn_report_zone_size_estimates_0, (const hs_function_definition *)&k_hs_fn_net_test_disconnect_squad_0, (const hs_function_definition *)&k_hs_fn_net_test_disconnect_group_0,
    (const hs_function_definition *)&k_hs_fn_net_test_clear_squad_session_parameter_1, (const hs_function_definition *)&k_hs_fn_net_test_clear_group_session_parameter_1, (const hs_function_definition *)&k_hs_fn_net_test_life_cycle_pause_2,
    (const hs_function_definition *)&k_hs_fn_net_test_life_cycle_display_states_0, (const hs_function_definition *)&k_hs_fn_overlapped_display_task_descriptions_0, (const hs_function_definition *)&k_hs_fn_overlapped_task_inject_error_2,
    (const hs_function_definition *)&k_hs_fn_net_leaderboard_clear_hopper_all_users_1, (const hs_function_definition *)&k_hs_fn_net_leaderboard_clear_global_arbitrated_all_users_1, (const hs_function_definition *)&k_hs_fn_net_leaderboard_clear_global_unarbitrated_all_users_1,
    (const hs_function_definition *)&k_hs_fn_test_sapien_crash_0, (const hs_function_definition *)&k_hs_fn_decorators_split_2, (const hs_function_definition *)&k_hs_fn_bandwidth_profiler_enable_1,
    (const hs_function_definition *)&k_hs_fn_bandwidth_profiler_set_context_1, (const hs_function_definition *)&k_hs_fn_overlapped_task_pause_2, (const hs_function_definition *)&k_hs_fn_net_banhammer_set_controller_cheat_flags_3,
    (const hs_function_definition *)&k_hs_fn_net_banhammer_set_controller_ban_flags_4, (const hs_function_definition *)&k_hs_fn_net_banhammer_dump_strings_0, (const hs_function_definition *)&k_hs_fn_net_banhammer_dump_repeated_play_list_0,
    (const hs_function_definition *)&k_hs_fn_net_leaderboard_set_user_stats_6, (const hs_function_definition *)&k_hs_fn_net_leaderboard_set_user_game_stats_5, (const hs_function_definition *)&k_hs_fn_net_build_map_variant_1,
    (const hs_function_definition *)&k_hs_fn_net_verify_map_variant_1, (const hs_function_definition *)&k_hs_fn_async_set_work_delay_milliseconds_1, (const hs_function_definition *)&k_hs_fn_sound_looping_start_with_effect_4,
    (const hs_function_definition *)&k_hs_fn_tag_resources_set_demand_throttle_to_io_1, (const hs_function_definition *)&k_hs_fn_tag_resources_flush_optional_0, (const hs_function_definition *)&k_hs_fn_set_performance_throttle_3,
    (const hs_function_definition *)&k_hs_fn_get_performance_throttle_2, (const hs_function_definition *)&k_hs_fn_sound_set_voice_gain_1, (const hs_function_definition *)&k_hs_fn_cinematic_zone_activate_1,
    (const hs_function_definition *)&k_hs_fn_cinematic_zone_deactivate_1, (const hs_function_definition *)&k_hs_fn_cinematic_zone_activate_from_editor_1, (const hs_function_definition *)&k_hs_fn_cinematic_zone_deactivate_from_editor_1,
    (const hs_function_definition *)&k_hs_fn_tiling_current_0, (const hs_function_definition *)&k_hs_fn_unit_limit_lipsync_to_mouth_only_2, (const hs_function_definition *)&k_hs_fn_dump_active_zone_tags_0,
    (const hs_function_definition *)&k_hs_fn_calculate_tag_prediction_1, (const hs_function_definition *)&k_hs_fn_tag_resources_enable_fast_prediction_1, (const hs_function_definition *)&k_hs_fn_unit_start_first_person_custom_animation_4,
    (const hs_function_definition *)&k_hs_fn_unit_is_playing_custom_first_person_animation_1, (const hs_function_definition *)&k_hs_fn_unit_stop_first_person_custom_animation_1, (const hs_function_definition *)&k_hs_fn_prepare_to_switch_to_zone_set_1,
    (const hs_function_definition *)&k_hs_fn_cinematic_zone_activate_for_debugging_1, (const hs_function_definition *)&k_hs_fn_unit_play_random_ping_1, (const hs_function_definition *)&k_hs_fn_player_control_fade_out_all_input_1,
    (const hs_function_definition *)&k_hs_fn_player_control_fade_in_all_input_1, (const hs_function_definition *)&k_hs_fn_player_control_lock_gaze_3, (const hs_function_definition *)&k_hs_fn_player_control_unlock_gaze_1,
    (const hs_function_definition *)&k_hs_fn_player_control_scale_all_input_2, (const hs_function_definition *)&k_hs_fn_run_like_dvd_0, (const hs_function_definition *)&k_hs_fn_profiler_auto_core_save_1,
    (const hs_function_definition *)&k_hs_fn_run_no_hdd_0, (const hs_function_definition *)&k_hs_fn_cinematic_tag_reference_get_bink_1, (const hs_function_definition *)&k_hs_fn_voice_set_force_match_configurations_4,
    (const hs_function_definition *)&k_hs_fn_voice_set_force_hud_2, (const hs_function_definition *)&k_hs_fn_object_set_custom_animation_speed_2, (const hs_function_definition *)&k_hs_fn_scenery_animation_start_at_frame_loop_4,
    (const hs_function_definition *)&k_hs_fn_saved_film_set_repro_mode_1, (const hs_function_definition *)&k_hs_fn_chud_show_arbiter_ai_navpoint_1, (const hs_function_definition *)&k_hs_fn_cortana_tag_reference_get_scene_1,
    (const hs_function_definition *)&k_hs_fn_net_banhammer_force_download_2, (const hs_function_definition *)&k_hs_fn_font_set_emergency_0, (const hs_function_definition *)&k_hs_fn_biped_force_ground_fitting_on_2,
    (const hs_function_definition *)&k_hs_fn_cinematic_set_chud_objective_1, (const hs_function_definition *)&k_hs_fn_terminal_is_being_read_0, (const hs_function_definition *)&k_hs_fn_terminal_was_accessed_1,
    (const hs_function_definition *)&k_hs_fn_terminal_was_completed_1, (const hs_function_definition *)&k_hs_fn_unit_get_primary_weapon_1, (const hs_function_definition *)&k_hs_fn_dump_cortana_script_0,
    (const hs_function_definition *)&k_hs_fn_budget_resource_get_animation_graph_1, (const hs_function_definition *)&k_hs_fn_game_award_level_complete_achievements_0, (const hs_function_definition *)&k_hs_fn_budget_resource_get_looping_sound_1,
    (const hs_function_definition *)&k_hs_fn_game_safe_to_respawn_1, (const hs_function_definition *)&k_hs_fn_cortana_effect_kill_0, (const hs_function_definition *)&k_hs_fn_test_create_content_item_slayer_0,
    (const hs_function_definition *)&k_hs_fn_test_create_content_item_screenshot_0, (const hs_function_definition *)&k_hs_fn_cinematic_scripting_destroy_cortana_effect_cinematic_0, (const hs_function_definition *)&k_hs_fn_ai_migrate_infanty_2,
    (const hs_function_definition *)&k_hs_fn_render_cinematic_motion_blur_1, (const hs_function_definition *)&k_hs_fn_ai_dont_do_avoidance_2, (const hs_function_definition *)&k_hs_fn_cinematic_scripting_clean_up_1,
    (const hs_function_definition *)&k_hs_fn_ai_erase_inactive_2, (const hs_function_definition *)&k_hs_fn_stop_bink_movie_0, (const hs_function_definition *)&k_hs_fn_play_credits_unskippable_0,
    (const hs_function_definition *)&k_hs_fn_budget_resource_get_sound_1, (const hs_function_definition *)&k_hs_fn_controller_set_single_player_level_unlocked_3, (const hs_function_definition *)&k_hs_fn_physical_memory_dump_0,
    (const hs_function_definition *)&k_hs_fn_tag_resources_validate_all_pages_1,
};

// A predicted campaign game (networking/simulation_campaign_state.h): what a mission's scripts do that the distributed
// simulation does not replicate. The host runs the scripts and sends its calls to these to the clients, who make them
// too. Left out: what only the host may decide (AI, damage, saves, reverts, teleports, the units', weapons', vehicles'
// and devices' own state, which replicates), what returns a value the script reads, and the zone sets, which
// main_switch_zone_set sends because the players' triggers switch them as well.
#include "networking/simulation_campaign_state.h"
const s_campaign_relay_function k_campaign_relay_functions[] = {
    { hs_effect_new_evaluate, _campaign_relay_transient },
    { hs_effect_new_random_evaluate, _campaign_relay_transient },
    { hs_effect_new_at_ai_point_evaluate, _campaign_relay_transient },
    { hs_effect_new_from_object_marker_evaluate, _campaign_relay_transient },
    { hs_effect_new_on_ground_evaluate, _campaign_relay_transient },
    { hs_object_create_evaluate, _campaign_relay_state },
    { hs_object_create_clone_evaluate, _campaign_relay_state },
    { hs_object_create_anew_evaluate, _campaign_relay_state },
    { hs_object_create_if_necessary_evaluate, _campaign_relay_state },
    { hs_object_create_containing_evaluate, _campaign_relay_state },
    { hs_object_create_clone_containing_evaluate, _campaign_relay_state },
    { hs_object_create_anew_containing_evaluate, _campaign_relay_state },
    { hs_object_create_folder_evaluate, _campaign_relay_state },
    { hs_object_destroy_evaluate, _campaign_relay_local },
    { hs_object_destroy_containing_evaluate, _campaign_relay_state },
    { hs_objects_delete_by_definition_evaluate, _campaign_relay_state },
    { hs_object_destroy_folder_evaluate, _campaign_relay_state },
    { hs_object_hide_evaluate, _campaign_relay_deferred },
    { hs_object_set_shadowless_evaluate, _campaign_relay_deferred },
    { scripted_object_function_set_evaluate, _campaign_relay_deferred },
    { object_scripting_set_function_variable_evaluate, _campaign_relay_state },
    { object_scripting_clear_function_variable_evaluate, _campaign_relay_state },
    { object_scripting_clear_all_function_variables_evaluate, _campaign_relay_state },
    { object_scripting_dynamic_simulation_disable_evaluate, _campaign_relay_state },
    { object_scripting_set_phantom_power_evaluate, _campaign_relay_state },
    { object_scripting_set_shield_effect_evaluate, _campaign_relay_state },
    { object_scripting_set_physics_evaluate, _campaign_relay_state },
    { objects_scripting_attach_evaluate, _campaign_relay_state },
    { objects_scripting_detach_evaluate, _campaign_relay_state },
    { objects_scripting_set_scale_evaluate, _campaign_relay_state },
    { object_cinematic_lod_evaluate, _campaign_relay_deferred },
    { object_cinematic_collision_evaluate, _campaign_relay_deferred },
    { object_cinematic_visibility_evaluate, _campaign_relay_deferred },
    { hs_object_teleport_evaluate, _campaign_relay_local },
    { hs_object_teleport_ai_evaluate, _campaign_relay_local },
    { hs_object_set_facing_evaluate, _campaign_relay_local },
    { hs_object_set_permutation_evaluate, _campaign_relay_state },
    { hs_object_set_region_state_evaluate, _campaign_relay_state },
    { object_set_always_active_evaluate, _campaign_relay_deferred },
    { objects_enable_warthog_chaingun_light_evaluate, _campaign_relay_state },
    { scenario_soft_ceiling_enable_evaluate, _campaign_relay_state },
    { physics_constants_reset_evaluate, _campaign_relay_state },
    { physics_constants_set_gravity_halo_relative_evaluate, _campaign_relay_state },
    { global_physics_velocity_frame_set_evaluate, _campaign_relay_state },
    { disable_character_ground_adhesion_forces_evaluate, _campaign_relay_state },
    { breakable_surfaces_enable_evaluate, _campaign_relay_state },
    { breakable_surfaces_reset_evaluate, _campaign_relay_state },
    { lights_enable_evaluate, _campaign_relay_state },
    { game_time_set_rate_scale_evaluate, _campaign_relay_state },
    { main_activate_designer_zone_evaluate, _campaign_relay_state },
    { main_deactivate_designer_zone_evaluate, _campaign_relay_state },
    { main_activate_cinematic_zone_evaluate, _campaign_relay_state },
    { main_deactivate_cinematic_zone_evaluate, _campaign_relay_state },
    { main_activate_cinematic_zone_for_debugging_evaluate, _campaign_relay_state },
    { scenery_animation_start_evaluate, _campaign_relay_state },
    { scenery_animation_start_loop_evaluate, _campaign_relay_state },
    { scenery_animation_start_relative_evaluate, _campaign_relay_state },
    { scenery_animation_start_relative_loop_evaluate, _campaign_relay_state },
    { scenery_animation_start_at_frame_evaluate, _campaign_relay_state },
    { scenery_animation_start_at_frame_loop_evaluate, _campaign_relay_state },
    { scenery_animation_start_relative_at_frame_evaluate, _campaign_relay_state },
    { scenery_animation_start_idle_evaluate, _campaign_relay_state },
    { unit_scripting_can_blink_evaluate, _campaign_relay_state },
    { unit_scripting_open_evaluate, _campaign_relay_state },
    { unit_scripting_close_evaluate, _campaign_relay_state },
    { unit_scripting_stop_custom_animation_evaluate, _campaign_relay_state },
    { unit_start_user_animation_evaluate, _campaign_relay_state },
    { unit_start_user_animation_loop_evaluate, _campaign_relay_state },
    { unit_start_user_animation_relative_evaluate, _campaign_relay_state },
    { unit_start_user_animation_relative_loop_evaluate, _campaign_relay_state },
    { unit_custom_animation_at_frame_evaluate, _campaign_relay_state },
    { unit_custom_animation_relative_at_frame_evaluate, _campaign_relay_state },
    { object_set_custom_animations_hold_on_last_frame_evaluate, _campaign_relay_state },
    { object_set_custom_animations_prevent_lipsync_head_movement_evaluate, _campaign_relay_state },
    { object_set_custom_animation_speed_evaluate, _campaign_relay_state },
    { unit_scripting_set_emotion_evaluate, _campaign_relay_state },
    { unit_scripting_set_emotion_by_name_evaluate, _campaign_relay_state },
    { unit_enable_eye_tracking_evaluate, _campaign_relay_state },
    { unit_scripting_set_integrated_flashlight_evaluate, _campaign_relay_state },
    { unit_scripting_lower_weapon_evaluate, _campaign_relay_state },
    { unit_scripting_raise_weapon_evaluate, _campaign_relay_state },
    { unit_set_prefer_tight_camera_track_evaluate, _campaign_relay_state },
    { first_person_setup_custom_animation_on_unit_evaluate, _campaign_relay_state },
    { first_person_end_custom_animation_on_unit_evaluate, _campaign_relay_state },
    { device_set_position_track_evaluate, _campaign_relay_state },
    { device_set_overlay_track_evaluate, _campaign_relay_state },
    { device_animate_position_evaluate, _campaign_relay_state },
    { device_animate_overlay_evaluate, _campaign_relay_state },
    { flock_start_evaluate, _campaign_relay_state },
    { flock_stop_evaluate, _campaign_relay_state },
    { ai_scripting_flock_create_evaluate, _campaign_relay_state },
    { render_texture_camera_set_object_marker_evaluate, _campaign_relay_state },
    { render_texture_camera_set_position_evaluate, _campaign_relay_state },
    { render_texture_camera_set_target_evaluate, _campaign_relay_state },
    { render_texture_camera_attach_to_object_evaluate, _campaign_relay_state },
    { render_texture_camera_target_object_evaluate, _campaign_relay_state },
    { render_texture_camera_position_world_offset_evaluate, _campaign_relay_state },
    { render_texture_camera_on_evaluate, _campaign_relay_state },
    { render_texture_camera_bink_evaluate, _campaign_relay_state },
    { render_texture_camera_off_evaluate, _campaign_relay_state },
    { render_texture_camera_set_aspect_ratio_evaluate, _campaign_relay_state },
    { render_texture_camera_set_resolution_evaluate, _campaign_relay_state },
    { render_texture_camera_render_mode_evaluate, _campaign_relay_state },
    { render_texture_camera_set_fov_evaluate, _campaign_relay_state },
    { render_texture_camera_set_fov_frame_target_evaluate, _campaign_relay_state },
    { render_texture_camera_enable_dynamic_lights_evaluate, _campaign_relay_state },
    { render_postprocess_reset_color_tweaking_evaluate, _campaign_relay_state },
    { director_script_camera_evaluate, _campaign_relay_state },
    { scripted_camera_set_absolute_evaluate, _campaign_relay_state },
    { scripted_camera_set_evaluate, _campaign_relay_state },
    { scripted_camera_set_animation_evaluate, _campaign_relay_state },
    { scripted_camera_set_animation_relative_evaluate, _campaign_relay_state },
    { scripted_camera_set_animation_with_speed_evaluate, _campaign_relay_state },
    { scripted_camera_set_animation_relative_with_speed_evaluate, _campaign_relay_state },
    { scripted_camera_set_animation_relative_with_speed_loop_evaluate, _campaign_relay_state },
    { scripted_camera_set_animation_relative_with_speed_loop_offset_evaluate, _campaign_relay_state },
    { cinematic_scripting_create_object_evaluate, _campaign_relay_state },
    { scripted_camera_set_first_person_evaluate, _campaign_relay_state },
    { scripted_camera_set_cinematic_evaluate, _campaign_relay_state },
    { scripted_camera_set_cinematic_scene_evaluate, _campaign_relay_state },
    { scripted_camera_set_field_of_view_evaluate, _campaign_relay_state },
    { cinematic_camera_set_easing_in_evaluate, _campaign_relay_state },
    { cinematic_camera_set_easing_out_evaluate, _campaign_relay_state },
    { scripted_camera_set_pan_evaluate, _campaign_relay_state },
    { scripted_camera_pan_evaluate, _campaign_relay_state },
    { observer_block_for_one_frame_evaluate, _campaign_relay_transient },
    { camera_render_main_camera_to_texture_camera_evaluate, _campaign_relay_state },
    { game_pvs_scripted_set_object_evaluate, _campaign_relay_state },
    { game_pvs_scripted_set_camera_point_evaluate, _campaign_relay_state },
    { game_pvs_scripted_clear_evaluate, _campaign_relay_state },
    { player_control_unzoom_all_evaluate, _campaign_relay_transient },
    { player_input_enable_evaluate, _campaign_relay_state },
    { player_input_mostly_inhibit_evaluate, _campaign_relay_state },
    { player_weapon_pickup_inhibit_evaluate, _campaign_relay_state },
    { players_set_safe_to_respawn_evaluate, _campaign_relay_state },
    { scripted_player_control_set_camera_control_evaluate, _campaign_relay_state },
    { player0_set_pitch_evaluate, _campaign_relay_transient },
    { player1_set_pitch_evaluate, _campaign_relay_transient },
    { player2_set_pitch_evaluate, _campaign_relay_transient },
    { player3_set_pitch_evaluate, _campaign_relay_transient },
    { player_control_action_test_look_up_begin_evaluate, _campaign_relay_state },
    { player_control_action_test_look_down_begin_evaluate, _campaign_relay_state },
    { player_control_action_test_look_pitch_end_evaluate, _campaign_relay_state },
    { player_control_fade_out_all_input_evaluate, _campaign_relay_state },
    { player_control_fade_in_all_input_evaluate, _campaign_relay_state },
    { player_control_scale_all_input_evaluate, _campaign_relay_state },
    { unit_scripting_player_lock_gaze_evaluate, _campaign_relay_state },
    { unit_scripting_player_unlock_gaze_evaluate, _campaign_relay_state },
    { game_can_use_flashlights_set_evaluate, _campaign_relay_state },
    { saved_film_manager_set_reproduction_enabled_evaluate, _campaign_relay_state },
    { player_training_show_scripted_training_text_evaluate, _campaign_relay_state },
    { player_training_set_scripted_training_text_evaluate, _campaign_relay_state },
    { player_training_enable_scripted_evaluate, _campaign_relay_state },
    { player_training_activate_flashlight_evaluate, _campaign_relay_transient },
    { player_training_activate_crouch_evaluate, _campaign_relay_transient },
    { player_training_activate_stealth_evaluate, _campaign_relay_transient },
    { player_training_activate_jump_evaluate, _campaign_relay_transient },
    { input_feedback_suppress_evaluate, _campaign_relay_state },
    { scripted_player_effect_screen_fade_in_evaluate, _campaign_relay_state },
    { scripted_player_effect_screen_fade_out_evaluate, _campaign_relay_state },
    { scripted_player_effect_set_translation_evaluate, _campaign_relay_state },
    { scripted_player_effect_set_rotation_evaluate, _campaign_relay_state },
    { scripted_player_effect_set_rumble_evaluate, _campaign_relay_state },
    { scripted_player_effect_start_evaluate, _campaign_relay_state },
    { scripted_player_effect_stop_evaluate, _campaign_relay_state },
    { cinematic_start_evaluate, _campaign_relay_state },
    { cinematic_stop_evaluate, _campaign_relay_state },
    { cinematic_skip_start_evaluate, _campaign_relay_state },
    { cinematic_skip_stop_evaluate, _campaign_relay_state },
    { cinematic_show_letterbox_evaluate, _campaign_relay_state },
    { cinematic_show_letterbox_immediate_evaluate, _campaign_relay_state },
    { cinematic_set_title_evaluate, _campaign_relay_transient },
    { cinematic_set_title_delayed_evaluate, _campaign_relay_transient },
    { cinematic_set_chud_objective_evaluate, _campaign_relay_transient },
    { cinematic_scripting_suppress_bsp_object_creation_evaluate, _campaign_relay_state },
    { hs_subtitle_evaluate, _campaign_relay_transient },
    { cinematic_set_evaluate, _campaign_relay_state },
    { cinematic_set_shot_evaluate, _campaign_relay_state },
    { cinematic_set_early_exit_evaluate, _campaign_relay_state },
    { cinematic_set_active_camera_evaluate, _campaign_relay_state },
    { cinematic_object_create_cinematic_anchor_evaluate, _campaign_relay_state }, // a cutscene's anchor object
    { cinematic_object_create_from_cinematic_scene_evaluate, _campaign_relay_state },
    { cinematic_object_destroy_evaluate, _campaign_relay_state },
    { cinematic_destroy_evaluate, _campaign_relay_state },
    { cinematic_clips_initialize_for_shot_evaluate, _campaign_relay_state },
    { cinematic_clips_destroy_evaluate, _campaign_relay_state },
    { cinematic_lights_initialize_for_shot_evaluate, _campaign_relay_state },
    { cinematic_lights_destroy_evaluate, _campaign_relay_state },
    { cinematic_light_object_evaluate, _campaign_relay_state },
    { cinematic_light_object_off_evaluate, _campaign_relay_state },
    { cinematic_lighting_rebuild_all_evaluate, _campaign_relay_state },
    { cinematic_scripting_fade_out_evaluate, _campaign_relay_state },
    { cinematic_scripting_create_cinematic_object_evaluate, _campaign_relay_state },
    { cinematic_scripting_start_animation_evaluate, _campaign_relay_state },
    { cinematic_scripting_destroy_object_evaluate, _campaign_relay_state },
    { cinematic_scripting_start_effect_evaluate, _campaign_relay_transient },
    { cinematic_scripting_start_music_evaluate, _campaign_relay_transient },
    { cinematic_scripting_start_dialogue_evaluate, _campaign_relay_transient },
    { ai_play_line_on_object_evaluate, _campaign_relay_transient },
    { cinematic_scripting_create_and_animate_object_evaluate, _campaign_relay_state },
    { cinematic_scripting_create_and_animate_cinematic_object_evaluate, _campaign_relay_state },
    { cinematic_scripting_create_and_animate_object_no_animation_evaluate, _campaign_relay_state },
    { cinematic_scripting_create_and_animate_cinematic_object_no_animation_evaluate, _campaign_relay_state },
    { cinematic_scripting_play_cortana_effect_evaluate, _campaign_relay_state },
    { cinematic_create_and_attach_players_weapon_evaluate, _campaign_relay_state },
    { cinematic_move_attached_objects_evaluate, _campaign_relay_state },
    { cinematic_outro_start_evaluate, _campaign_relay_state },
    { cinematic_scripting_destroy_cortana_effect_cinematic_evaluate, _campaign_relay_state },
    { game_insertion_point_unlock_evaluate, _campaign_relay_state },
    { game_insertion_point_lock_evaluate, _campaign_relay_state },
    { game_award_level_complete_achievements_evaluate, _campaign_relay_state },
    { scripting_grant_achievement_by_name_evaluate, _campaign_relay_transient },
    { campaign_metagame_award_primary_skull_evaluate, _campaign_relay_transient },
    { campaign_metagame_time_pause_evaluate, _campaign_relay_state },
    { user_interface_objectives_clear_evaluate, _campaign_relay_state },
    { user_interface_primary_objectives_show_up_to_evaluate, _campaign_relay_state },
    { user_interface_primary_objectives_finish_up_to_evaluate, _campaign_relay_state },
    { user_interface_secondary_objective_show_evaluate, _campaign_relay_state },
    { user_interface_secondary_objective_finish_evaluate, _campaign_relay_state },
    { user_interface_secondary_objective_make_unavailable_evaluate, _campaign_relay_state },
    { scripted_sound_trigger_evaluate, _campaign_relay_transient },
    { scripted_sound_new_evaluate, _campaign_relay_transient },
    { scripted_sound_new_cutscene_evaluate, _campaign_relay_transient },
    { scripted_sound_new_with_effect_evaluate, _campaign_relay_transient },
    { scripted_sound_new_with_subtitle_evaluate, _campaign_relay_transient },
    { scripted_sound_stop_evaluate, _campaign_relay_state },
    { cinematic_scripting_stop_music_evaluate, _campaign_relay_state },
    { scripting_game_sound_suppress_ambience_update_on_revert_evaluate, _campaign_relay_state },
    { scripted_sound_new_3d_evaluate, _campaign_relay_transient },
    { scripted_sound_mark_as_outro_evaluate, _campaign_relay_transient },
    { scripted_looping_sound_start_evaluate, _campaign_relay_state },
    { scripted_looping_sound_start_with_effect_evaluate, _campaign_relay_state },
    { scripted_looping_sound_stop_evaluate, _campaign_relay_state },
    { scripted_looping_sound_stop_immediately_evaluate, _campaign_relay_state },
    { scripted_looping_sound_set_scale_evaluate, _campaign_relay_state },
    { scripted_looping_sound_set_alternate_evaluate, _campaign_relay_state },
    { scripting_sound_class_set_gain_evaluate, _campaign_relay_state },
    { scripting_sound_class_set_gain_db_evaluate, _campaign_relay_state },
    { scripting_sound_class_enable_ducker_evaluate, _campaign_relay_state },
    { scripted_game_sound_player_effects_set_global_effect_evaluate, _campaign_relay_state },
    { scripted_game_sound_player_effects_set_global_effect_scale_evaluate, _campaign_relay_state },
    { scripting_game_sound_set_global_environment_evaluate, _campaign_relay_state },
    { scripting_game_sound_enable_ambience_details_evaluate, _campaign_relay_state },
    { sound_set_voice_gain_evaluate, _campaign_relay_state },
    { chud_activate_team_nav_point_with_flag_evaluate, _campaign_relay_state },
    { chud_deactivate_team_nav_point_with_flag_evaluate, _campaign_relay_state },
    { chud_texture_cam_set_evaluate, _campaign_relay_state },
    { cortana_effect_play_evaluate, _campaign_relay_transient },
    { cortana_effect_kill_evaluate, _campaign_relay_state },
    { chud_show_arbiter_ai_navpoint_evaluate, _campaign_relay_state },
    { chud_scripting_show_evaluate, _campaign_relay_state },
    { chud_scripting_show_weapon_stats_evaluate, _campaign_relay_state },
    { chud_scripting_show_crosshair_evaluate, _campaign_relay_state },
    { chud_scripting_show_shield_evaluate, _campaign_relay_state },
    { chud_scripting_show_grenades_evaluate, _campaign_relay_state },
    { chud_scripting_show_messages_evaluate, _campaign_relay_state },
    { chud_scripting_show_motion_sensor_evaluate, _campaign_relay_state },
    { chud_scripting_show_spike_grenades_evaluate, _campaign_relay_state },
    { chud_scripting_show_fire_grenades_evaluate, _campaign_relay_state },
    { chud_scripting_set_fade_evaluate, _campaign_relay_state },
    { play_bink_movie_evaluate, _campaign_relay_transient },
    { play_bink_movie_from_tag_evaluate, _campaign_relay_transient },
    { play_credits_movie_unskippable_evaluate, _campaign_relay_transient },
    { play_credits_movie_skippable_to_main_menu_evaluate, _campaign_relay_transient },
    { predict_bink_movie_from_tag_evaluate, _campaign_relay_transient },
    { bink_playback_stop_evaluate, _campaign_relay_state },
    { rasterizer_game_state_set_atmosphere_fog_enable_evaluate, _campaign_relay_state },
    { rasterizer_game_state_set_motion_blur_enable_evaluate, _campaign_relay_state },
    { rasterizer_game_state_set_weather_enable_evaluate, _campaign_relay_state },
    { rasterizer_game_state_set_patchy_fog_enable_evaluate, _campaign_relay_state },
    { rasterizer_game_state_set_cinematic_motion_blur_enable_evaluate, _campaign_relay_state },
    { vehicle_enable_ghost_effects_evaluate, _campaign_relay_state },
    { hs_interpolator_start_evaluate, _campaign_relay_state },
    { hs_interpolator_start_smooth_evaluate, _campaign_relay_state },
    { hs_interpolator_stop_evaluate, _campaign_relay_state },
    { hs_interpolator_restart_evaluate, _campaign_relay_state },
    { hs_interpolator_set_current_value_evaluate, _campaign_relay_state },
    { hs_interpolator_stop_all_evaluate, _campaign_relay_state },
    { hs_interpolator_restart_all_evaluate, _campaign_relay_state },
    { hs_interpolator_flip_last_interpolator_evaluate, _campaign_relay_state },
    { render_enable_autoexposure_evaluate, _campaign_relay_state },
    { render_animate_exposure_full_evaluate, _campaign_relay_state },
    { render_animate_exposure_evaluate, _campaign_relay_state },
    { render_animate_exposure_fade_out_evaluate, _campaign_relay_state },
    { render_autoexposure_instant_evaluate, _campaign_relay_state },
    { render_exposure_set_environment_darken_evaluate, _campaign_relay_state },
    { render_enable_depth_of_field_evaluate, _campaign_relay_state },
    { render_animate_depth_of_field_evaluate, _campaign_relay_state },
    { render_set_depth_of_field_evaluate, _campaign_relay_state },
    { render_animate_depth_of_field_blur_evaluate, _campaign_relay_state },
    { hs_disable_cinematic_lightmap_shadow_evaluate, _campaign_relay_state },
    { hs_enable_cinematic_lightmap_shadow_evaluate, _campaign_relay_state },
    { 0, 0 }
};
const long k_campaign_relay_function_table_count = sizeof(hs_function_table) / sizeof(hs_function_table[0]);

#endif
