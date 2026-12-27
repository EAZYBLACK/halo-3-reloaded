#ifndef SCENARIO_SCENARIO_TAG_H
#define SCENARIO_SCENARIO_TAG_H

#include "tag_files/tag_types.h"
#include "scenario/scenario_spawn_data.h"
#include <stddef.h>

struct s_player_spawn_influence;
struct s_netgame_goal_spawn_influence;
struct s_weapon_spawn_influence;
struct s_vehicle_spawn_influence;
struct s_projectile_spawn_influence;
struct s_equipment_spawn_influence;
struct scenario_cutscene_flag;

struct s_scenario_soft_surface_sink_depths
{
    float maximum_sink_depth[6];
};
typedef char scenario_soft_surface_sink_depths_size[(sizeof(s_scenario_soft_surface_sink_depths) == 0x18) ? 1 : -1];

// scenario cinematic_lighting block element.
struct s_scenario_cinematic_lighting_palette_entry
{
    long name;
    s_tag_reference cinematic_lighting_reference;
};
typedef char scenario_cinematic_lighting_size[(sizeof(s_scenario_cinematic_lighting_palette_entry) == 0x14) ? 1 : -1];

// bits of scenario::flags
enum
{
    _scenario_cortana_hack_bit = 0,
    _scenario_always_draw_sky_bit,
    _scenario_dont_strip_pathfinding_bit,
    _scenario_symmetrical_multiplayer_map_bit,
    _scenario_quick_load_bit,
    _scenario_characters_use_weapons_from_previous_mission_bit,
    _scenario_lightmaps_smooth_palettes_with_neighbor_clusters_bit,
    _scenario_snap_to_white_bit,
    _scenario_override_globals_bit,
    _scenario_big_vehicle_use_center_light_sampling_bit,
    _scenario_dont_use_campaign_sharing_bit
};

// The scenario tag uses four-byte tag pointers.
struct scenario
{
    short type;
    unsigned short flags;
    long campaign_id;
    long map_id;
    float local_north;
    float sandbox_budget_limit;
    s_tag_block structure_bsp_references;
    s_tag_reference structure_seams_reference;
    s_tag_block sky_references;
    s_tag_block zone_set_pvs;
    s_tag_block zone_set_audibility;
    s_tag_block zone_sets;
    s_tag_block lighting_zone_sets;
    s_tag_block predicted_ui_resources;
    s_tag_block functions;
    s_tag_data editor_scenario_data;
    s_tag_block comments;
    s_tag_block environment_objects;
    s_tag_block object_names;
    s_tag_block scenery;
    s_tag_block scenery_palette;
    s_tag_block bipeds;
    s_tag_block biped_palette;
    s_tag_block vehicles;
    s_tag_block vehicle_palette;
    s_tag_block equipment;
    s_tag_block equipment_palette;
    s_tag_block weapons;
    s_tag_block weapon_palette;
    s_tag_block device_groups;
    s_tag_block machines;
    s_tag_block machine_palette;
    s_tag_block terminals;
    s_tag_block terminal_palette;
    s_tag_block controls;
    s_tag_block control_palette;
    s_tag_block sound_scenery;
    s_tag_block sound_scenery_palette;
    s_tag_block giants;
    s_tag_block giant_palette;
    s_tag_block effect_scenery;
    s_tag_block effect_scenery_palette;
    s_tag_block lights;
    s_tag_block lights_palette;
    s_tag_block map_variant_vehicle_palette;
    s_tag_block map_variant_weapon_palette;
    s_tag_block map_variant_equipment_palette;
    s_tag_block map_variant_scenery_palette;
    s_tag_block map_variant_teleporter_palette;
    s_tag_block map_variant_goal_palette;
    s_tag_block map_variant_spawn_objects_palette;
    s_tag_block soft_ceilings;
    s_tag_block starting_profiles;
    s_tag_block players;
    s_tag_block trigger_volumes;
    s_tag_block recorded_animations;
    s_tag_block zone_set_switch_trigger_volumes;
    c_typed_tag_block<s_player_spawn_influence> player_influences[5];
    c_typed_tag_block<s_weapon_spawn_influence> weapon_spawn_influencers;
    c_typed_tag_block<s_vehicle_spawn_influence> vehicle_spawn_influencers;
    c_typed_tag_block<s_projectile_spawn_influence> projectile_spawn_influencers;
    c_typed_tag_block<s_equipment_spawn_influence> equipment_spawn_influencers;
    c_typed_tag_block<s_netgame_goal_spawn_influence> netgame_goal_influences[8];
    s_tag_block decals;
    s_tag_block decal_palette;
    s_tag_block detail_object_collection_palette;
    s_tag_block ai_style_pallette;
    s_tag_block ai_squad_groups;
    s_tag_block ai_squads;
    s_tag_block ai_zones;
    s_tag_block ai_mission_dialogue_scenes;
    s_tag_block ai_character_palette;
    s_tag_block ai_pathfinding_data;
    s_tag_block ai_user_hints;
    s_tag_block ai_recording_references;
    s_tag_data hs_string_constants;
    s_tag_block hs_scripts;
    s_tag_block hs_globals;
    s_tag_block hs_references;
    s_tag_block hs_source_files;
    s_tag_block cs_script_data;
    c_typed_tag_block<scenario_cutscene_flag> cutscene_flags;
    s_tag_block cutscene_camera_points;
    s_tag_block cutscene_chapter_titles;
    s_tag_reference custom_object_names;
    s_tag_reference chapter_title_text;
    s_tag_block scenario_resources_block;
    s_tag_block hs_unit_seats;
    s_tag_block kill_trigger_volumes;
    s_tag_block safe_zone_trigger_volumes;
    s_tag_block hs_syntax_datums;
    s_tag_block ai_orders;
    s_tag_block ai_triggers;
    s_tag_block acoustics_palette;
    s_tag_block background_sound_palette;
    s_tag_block sound_environment_palette;
    s_tag_block weather_palette;
    s_tag_block atmosphere_palette;
    s_tag_block camera_fx_palette;
    s_tag_block cluster_palettes_unused[3];
    s_tag_block cluster_data_block;
    s_tag_block acoustic_volumes_block;
    long next_object_identifier_salts[32];
    c_typed_tag_block<s_scenario_spawn_data> spawn_data;
    s_tag_reference sound_effect_collection_reference;
    s_tag_block crates;
    s_tag_block crate_palette;
    s_tag_block ai_flock_palette;
    s_tag_block ai_flock_instances;
    s_tag_reference subtitles;
    s_tag_block creatures;
    s_tag_block creature_palette;
    s_tag_block editor_folders;
    s_tag_reference game_engine_strings;
    unsigned long initial_screen_color;
    long : 32;
    s_tag_block ai_mission_dialogue;
    s_tag_reference objectives;
    s_tag_block interpolators;
    s_tag_block shared_references;
    s_tag_block screen_effect_references;
    s_tag_block simulation_definition_table;
    s_tag_reference camera_effects;
    s_tag_reference global_screen_effect;
    s_tag_reference global_atmosphere_settings;
    s_tag_reference chocolate_mountain_settings;
    s_tag_reference new_lightmaps;
    s_tag_reference performance_throttles;
    s_tag_block ai_reference_frames;
    s_tag_block ai_objectives;
    s_tag_block designer_zones;
    s_tag_block zone_debugger_options;
    s_tag_block new_decorator_block;
    s_tag_block cinematics;
    s_tag_block cinematic_lighting_palette;
    s_tag_block lean_player_representations;
    s_tag_block campaign_metagame_scenario_block;
    c_typed_tag_block<s_scenario_soft_surface_sink_depths> soft_surfaces_block;
    s_tag_block cubemaps;
    s_tag_block cortana_effects;
};

typedef char scenario_offset_soft_surfaces_block[(offsetof(scenario, soft_surfaces_block) == 0x77c) ? 1 : -1];
typedef char scenario_atmosphere_palette_count_offset[(offsetof(scenario, atmosphere_palette.count) == 0x4f8) ? 1 : -1];
typedef char scenario_spawn_data_offset[(offsetof(scenario, spawn_data) == 0x5cc) ? 1 : -1];

typedef char scenario_tag_pointer_size[(sizeof(void *) != 4 || ((sizeof(void *) == 4) )) ? 1 : -1];
typedef char scenario_offset_structure_bsp_references[(offsetof(scenario, structure_bsp_references) == 0x14) ? 1 : -1];
typedef char scenario_offset_zone_set_pvs[(offsetof(scenario, zone_set_pvs) == 0x3c) ? 1 : -1];
typedef char scenario_offset_sky_references[(offsetof(scenario, sky_references) == 0x30) ? 1 : -1];
typedef char scenario_offset_zone_sets[(offsetof(scenario, zone_sets) == 0x54) ? 1 : -1];
typedef char scenario_offset_audibility[(offsetof(scenario, zone_set_audibility) == 0x48) ? 1 : -1];
typedef char scenario_offset_ai_squad_groups[(offsetof(scenario, ai_squad_groups) == 0x380) ? 1 : -1];
typedef char scenario_offset_ai_user_hints[(offsetof(scenario, ai_user_hints) == 0x3c8) ? 1 : -1];
typedef char scenario_offset_object_names[(offsetof(scenario, object_names) == 0xb0) ? 1 : -1];
typedef char scenario_offset_sound_effect_collection_reference[(offsetof(scenario, sound_effect_collection_reference) == 0x5d8) ? 1 : -1];
typedef char scenario_offset_machines[(offsetof(scenario, machines) == 0x140) ? 1 : -1];
typedef char scenario_offset_map_variant_vehicle_palette[(offsetof(scenario, map_variant_vehicle_palette) == 0x1e8) ? 1 : -1];
typedef char scenario_offset_trigger_volumes[(offsetof(scenario, trigger_volumes) == 0x260) ? 1 : -1];
typedef char scenario_offset_player_influences[(offsetof(scenario, player_influences) == 0x284) ? 1 : -1];
typedef char scenario_offset_ai_squads[(offsetof(scenario, ai_squads) == 0x38c) ? 1 : -1];
typedef char scenario_offset_ai_zones[(offsetof(scenario, ai_zones) == 0x398) ? 1 : -1];
typedef char scenario_offset_hs_scripts[(offsetof(scenario, hs_scripts) == 0x3f4) ? 1 : -1];
typedef char scenario_offset_hs_globals[(offsetof(scenario, hs_globals) == 0x400) ? 1 : -1];
typedef char scenario_offset_kill_trigger_volumes[(offsetof(scenario, kill_trigger_volumes) == 0x48c) ? 1 : -1];
typedef char scenario_offset_hs_string_constants[(offsetof(scenario, hs_string_constants) == 0x3e0) ? 1 : -1];
typedef char scenario_offset_hs_syntax_datums[(offsetof(scenario, hs_syntax_datums) == 0x4a4) ? 1 : -1];
typedef char scenario_offset_ai_mission_dialogue[(offsetof(scenario, ai_mission_dialogue) == 0x664) ? 1 : -1];
typedef char scenario_offset_interpolators[(offsetof(scenario, interpolators) == 0x680) ? 1 : -1];
typedef char scenario_offset_ai_objectives[(offsetof(scenario, ai_objectives) == 0x71c) ? 1 : -1];
typedef char scenario_offset_ai_reference_frames[(offsetof(scenario, ai_reference_frames) == 0x710) ? 1 : -1];
typedef char scenario_offset_subtitles[(offsetof(scenario, subtitles) == 0x618) ? 1 : -1];
typedef char scenario_offset_cinematics[(offsetof(scenario, cinematics) == 0x74c) ? 1 : -1];
typedef char scenario_offset_budget_references[(offsetof(scenario, cortana_effects) == 0x794) ? 1 : -1];


typedef char scenario_decal_palette_offset[(offsetof(scenario, decal_palette) == 0x35c) ? 1 : -1];
typedef char scenario_performance_throttles_offset[(offsetof(scenario, performance_throttles) == 0x700) ? 1 : -1];

typedef char scenario_camera_effects_index_offset[(offsetof(scenario, camera_effects.index) == 0x6bc) ? 1 : -1];

typedef char scenario_simulation_definition_table_offset[(offsetof(scenario, simulation_definition_table) == 0x6a4) ? 1 : -1];

typedef char scenario_acoustics_palette_offset[(offsetof(scenario, acoustics_palette) == 0x4c8) ? 1 : -1];
typedef char scenario_global_screen_effect_offset[(offsetof(scenario, global_screen_effect) == 0x6c0) ? 1 : -1];
typedef char scenario_chocolate_mountain_settings_index_offset[(offsetof(scenario, chocolate_mountain_settings.index) == 0x6ec) ? 1 : -1];

typedef char scenario_acoustic_volumes_block_layout[(offsetof(scenario, acoustic_volumes_block) == 0x540) ? 1 : -1];
typedef char scenario_ai_pathfinding_data_layout[(offsetof(scenario, ai_pathfinding_data) == 0x3bc) ? 1 : -1];
typedef char scenario_camera_fx_palette_layout[(offsetof(scenario, camera_fx_palette) == 0x504) ? 1 : -1];
typedef char scenario_campaign_id_layout[(offsetof(scenario, campaign_id) == 0x4) ? 1 : -1];
typedef char scenario_comments_layout[(offsetof(scenario, comments) == 0x98) ? 1 : -1];
typedef char scenario_creature_palette_layout[(offsetof(scenario, creature_palette) == 0x634) ? 1 : -1];
typedef char scenario_creatures_layout[(offsetof(scenario, creatures) == 0x628) ? 1 : -1];
typedef char scenario_cubemaps_layout[(offsetof(scenario, cubemaps) == 0x788) ? 1 : -1];
typedef char scenario_custom_object_names_layout[(offsetof(scenario, custom_object_names) == 0x454) ? 1 : -1];
typedef char scenario_decals_layout[(offsetof(scenario, decals) == 0x350) ? 1 : -1];
typedef char scenario_new_decorator_block_layout[(offsetof(scenario, new_decorator_block) == 0x740) ? 1 : -1];
typedef char scenario_designer_zones_layout[(offsetof(scenario, designer_zones) == 0x728) ? 1 : -1];
typedef char scenario_detail_object_collection_palette_layout[(offsetof(scenario, detail_object_collection_palette) == 0x368) ? 1 : -1];
typedef char scenario_editor_folders_layout[(offsetof(scenario, editor_folders) == 0x640) ? 1 : -1];
typedef char scenario_editor_scenario_data_layout[(offsetof(scenario, editor_scenario_data) == 0x84) ? 1 : -1];
typedef char scenario_game_engine_strings_layout[(offsetof(scenario, game_engine_strings) == 0x64c) ? 1 : -1];
typedef char scenario_chocolate_mountain_settings_layout[(offsetof(scenario, chocolate_mountain_settings) == 0x6e0) ? 1 : -1];
typedef char scenario_lighting_zone_sets_layout[(offsetof(scenario, lighting_zone_sets) == 0x60) ? 1 : -1];
typedef char scenario_ai_mission_dialogue_scenes_layout[(offsetof(scenario, ai_mission_dialogue_scenes) == 0x3a4) ? 1 : -1];
typedef char scenario_next_object_identifier_salts_layout[(offsetof(scenario, next_object_identifier_salts) == 0x54c) ? 1 : -1];
typedef char scenario_background_sound_palette_layout[(offsetof(scenario, background_sound_palette) == 0x4d4) ? 1 : -1];
typedef char scenario_ai_orders_layout[(offsetof(scenario, ai_orders) == 0x4b0) ? 1 : -1];
typedef char scenario_lean_player_representations_layout[(offsetof(scenario, lean_player_representations) == 0x764) ? 1 : -1];
typedef char scenario_ai_recording_references_layout[(offsetof(scenario, ai_recording_references) == 0x3d4) ? 1 : -1];
typedef char scenario_cluster_data_block_layout[(offsetof(scenario, cluster_data_block) == 0x534) ? 1 : -1];
typedef char scenario_scenario_resources_block_layout[(offsetof(scenario, scenario_resources_block) == 0x474) ? 1 : -1];
typedef char scenario_screen_effect_references_layout[(offsetof(scenario, screen_effect_references) == 0x698) ? 1 : -1];
typedef char scenario_hs_references_layout[(offsetof(scenario, hs_references) == 0x40c) ? 1 : -1];
typedef char scenario_shared_references_layout[(offsetof(scenario, shared_references) == 0x68c) ? 1 : -1];
typedef char scenario_sound_environment_palette_layout[(offsetof(scenario, sound_environment_palette) == 0x4e0) ? 1 : -1];
typedef char scenario_structure_seams_reference_layout[(offsetof(scenario, structure_seams_reference) == 0x20) ? 1 : -1];
typedef char scenario_ai_style_pallette_layout[(offsetof(scenario, ai_style_pallette) == 0x374) ? 1 : -1];
typedef char scenario_ai_triggers_layout[(offsetof(scenario, ai_triggers) == 0x4bc) ? 1 : -1];
typedef char scenario_weather_palette_layout[(offsetof(scenario, weather_palette) == 0x4ec) ? 1 : -1];
typedef char scenario_zone_debugger_options_layout[(offsetof(scenario, zone_debugger_options) == 0x734) ? 1 : -1];

#endif // SCENARIO_SCENARIO_TAG_H
