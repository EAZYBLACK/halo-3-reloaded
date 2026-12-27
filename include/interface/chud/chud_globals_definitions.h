#ifndef INTERFACE_CHUD_CHUD_GLOBALS_DEFINITIONS_H
#define INTERFACE_CHUD_CHUD_GLOBALS_DEFINITIONS_H

#include "tag_files/tag_types.h"
#include "interface/chud_draw_globals.h"
#include <stddef.h>

struct s_chud_skin_info
{
    long type;
    long chud_skin_colors[28];
    long curvature_infos_count;
    TAG_POINTER(s_chud_curvature_info) curvature_infos;
    long curvature_infos_definition;
    s_tag_block warning_sounds;
    s_tag_reference banned_vehicle_entrance_sound;
    s_tag_reference grenade_switch_sounds[4];
    s_tag_reference microtexture_reference;
    s_tag_reference noise_texture_reference;
    s_tag_reference damage_arrow_reference;
    s_tag_reference navpoints_reference;
    s_tag_reference interface_references[4];
    s_tag_reference chud_text;
    s_tag_reference medals_bitmap_reference;
    s_tag_block medal_names;
    s_tag_reference medal_animation;
    s_tag_reference cortana_channel;
    s_tag_reference test_bitmap1;
    s_tag_reference test_bitmap2;
    s_tag_reference jammer_damage_response;
    s_tag_reference jammer_damage_sound;
    float grenade_anchor_offset;
    float backpack_and_equipment_vertical_offset_single_wield;
    float backpack_and_equipment_vertical_offset_dual_wield;
    float backpack_and_equipment_vertical_offset_no_wield;
    float equipment_horizontal_size;
    float scoreboard_spacing;
    float waypoint_minimum_distance_scale;
    float waypoint_maximum_distance_scale;
};
struct s_chud_shader { s_tag_reference vertex_shader; s_tag_reference pixel_shader; };
// bits of s_player_training_entry_data::flags
enum
{
    _player_training_not_in_multiplayer_bit = 0
};

struct s_player_training_entry_data
{
    long display_string;
    unsigned short maximum_display_time;
    unsigned short display_count;
    unsigned short disappear_delay;
    unsigned short redisplay_delay;
    float display_delay;
    unsigned short flags;
};

struct s_chud_globals_definition
{
    long row_count;
    TAG_POINTER(s_chud_skin_info) skins;
    long row_definition;
    long shader_count;
    TAG_POINTER(s_chud_shader) shaders;
    long shader_definition;
    s_tag_block suck_profiles;
    s_tag_block cortana_configs;
    s_tag_block player_training_data;
    s_tag_reference metagame_emblems;
    s_tag_reference metagame_medals;
    s_tag_reference metagame_medal_animation;
    float metagame_medal_scale;
    float metagame_medal_width;
    float metagame_medal_horizontal_offset;
    float metagame_medal_vertical_offset;
    float metagame_sb_primary_height;
    float metagame_sb_other_height;
    s_tag_reference directional_damage_microtexture;
    float directional_damage_microtexture_scale;
    float blip_radius_scales[3];
    float max_age_size;
    float size_power;
    float alpha_power;
    s_tag_reference blip_texture_reference;
    s_tag_reference grunt_birthday_party_effect;
    s_tag_reference cinematic_strip_resource;
    s_tag_reference flood_texture;
};
typedef char chud_globals_cortana_offset[(offsetof(s_chud_globals_definition, cortana_configs) == 0x24) ? 1 : -1];
typedef char chud_globals_death_effect_offset[(offsetof(s_chud_globals_definition, grunt_birthday_party_effect) + offsetof(s_tag_reference, index) == 0xcc) ? 1 : -1];
typedef char chud_globals_strip_bitmap_offset[
    (offsetof(s_chud_globals_definition, flood_texture) + offsetof(s_tag_reference, index) == 0xec) ? 1 : -1];

typedef char chud_table_row_string_list_offset[(offsetof(s_chud_skin_info, chud_text) + offsetof(s_tag_reference, index) == 0x168) ? 1 : -1];
typedef char chud_table_row_sequence_offset[(offsetof(s_chud_skin_info, medals_bitmap_reference) + offsetof(s_tag_reference, index) == 0x178) ? 1 : -1];
typedef char chud_table_row_sequence_values_offset[(offsetof(s_chud_skin_info, medal_names) + offsetof(s_tag_block, address) == 0x180) ? 1 : -1];

typedef char chud_waypoint_minimum_distance_scale_offset[(offsetof(s_chud_skin_info, waypoint_minimum_distance_scale) == 0x200) ? 1 : -1];
typedef char chud_waypoint_maximum_distance_scale_offset[(offsetof(s_chud_skin_info, waypoint_maximum_distance_scale) == 0x204) ? 1 : -1];
typedef char chud_table_row_size[(sizeof(s_chud_skin_info) == 0x208) ? 1 : -1];
typedef char chud_globals_definition_size[(sizeof(s_chud_globals_definition) == 0xf0) ? 1 : -1];

typedef char chud_globals_emblem_offset[(offsetof(s_chud_globals_definition, metagame_emblems) + offsetof(s_tag_reference, index) == 0x48) ? 1 : -1];
typedef char chud_globals_blip_radius_offset[(offsetof(s_chud_globals_definition, blip_radius_scales) == 0x98) ? 1 : -1];
typedef char chud_globals_blip_shape_offset[(offsetof(s_chud_globals_definition, blip_texture_reference) + offsetof(s_tag_reference, index) == 0xbc) ? 1 : -1];
typedef char chud_row_navpoint_arrow_offset[(offsetof(s_chud_skin_info, damage_arrow_reference) + offsetof(s_tag_reference, index) == 0x108) ? 1 : -1];
typedef char chud_row_navpoint_offset[(offsetof(s_chud_skin_info, navpoints_reference) + offsetof(s_tag_reference, index) == 0x118) ? 1 : -1];
typedef char chud_row_medal_names_offset[(offsetof(s_chud_skin_info, medal_names) == 0x17c) ? 1 : -1];
typedef char chud_row_medal_animation_offset[(offsetof(s_chud_skin_info, medal_animation) + offsetof(s_tag_reference, index) == 0x194) ? 1 : -1];
typedef char chud_row_anchor_spacing_offset[(offsetof(s_chud_skin_info, grenade_anchor_offset) == 0x1e8) ? 1 : -1];
typedef char chud_row_anchor_offset[(offsetof(s_chud_skin_info, scoreboard_spacing) == 0x1fc) ? 1 : -1];
typedef char chud_row_chud_skin_colors_offset[(offsetof(s_chud_skin_info, chud_skin_colors) == 4) ? 1 : -1];
typedef char chud_row_medal_bitmap_offset[(offsetof(s_chud_skin_info, medals_bitmap_reference) + offsetof(s_tag_reference, index) == 0x178) ? 1 : -1];
typedef char chud_globals_training_offset[(offsetof(s_chud_globals_definition, player_training_data) == 0x30) ? 1 : -1];
typedef char chud_grenade_switch_sounds_offset[(offsetof(s_chud_skin_info, grenade_switch_sounds) == 0x9c) ? 1 : -1];

typedef char chud_equipment_pickup_sound_offset[(offsetof(s_chud_skin_info, banned_vehicle_entrance_sound) + offsetof(s_tag_reference, index) == 0x98) ? 1 : -1];

#endif
