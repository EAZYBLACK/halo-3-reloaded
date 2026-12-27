#ifndef GAME_GAME_GLOBALS_H
#define GAME_GAME_GLOBALS_H

#include <stddef.h>

#include "game/game_types.h"
#include "game/materials.h"
#include "math/real_math_types.h"

#include "ai/ai_globals_definition.h"
#include "tag_files/tag_types.h"
#include "text/language_pack.h"

enum
{
    _game_difficulty_enemy_damage_scale = 0,
    _game_difficulty_enemy_vitality_scale,
    _game_difficulty_enemy_shield_scale,
    _game_difficulty_enemy_recharge_scale,
    _game_difficulty_friend_damage_scale,
    _game_difficulty_friend_vitality_scale,
    _game_difficulty_friend_shield_scale,
    _game_difficulty_friend_recharge_scale,
    _game_difficulty_infection_form_toughness,
    _game_difficulty_health_unused6,
    _game_difficulty_rate_of_fire_scale,
    _game_difficulty_fire_projectile_error_scale,
    _game_difficulty_burst_error_scale,
    _game_difficulty_new_target_delay_scale,
    _game_difficulty_burst_separation_delay_scale,
    _game_difficulty_target_tracking_bonus,
    _game_difficulty_target_leading_bonus,
    _game_difficulty_overcharge_chance_scale,
    _game_difficulty_special_fire_delay_scale,
    _game_difficulty_projectile_guidance_vs_player_scale,
    _game_difficulty_melee_delay_bonus,
    _game_difficulty_melee_delay_scale,
    _game_difficulty_fire_unused6,
    _game_difficulty_grenade_chance_scale,
    _game_difficulty_grenade_timer_scale,
    _game_difficulty_grenade_unused1,
    _game_difficulty_grenade_unused2,
    _game_difficulty_grenade_unused3,
    _game_difficulty_major_normal_placement,
    _game_difficulty_major_few_placement,
    _game_difficulty_major_many_placement,
    _game_difficulty_ram_player_chance,
    _game_difficulty_unused2,
    _game_difficulty_unused3,
    _game_difficulty_unused4,
    NUMBER_OF_GAME_DIFFICULTY_VALUES
};

enum e_player_character_type
{
    _player_character_type_masterchief = 0,
    _player_character_type_dervish,
    _player_character_type_chief_multiplayer,
    _player_character_type_elite_multiplayer,
    _player_character_type_elite_coop,
    _player_character_type_monitor,
    k_player_character_type_count
};

struct s_sound_globals_definition;
struct s_game_globals_player_control;

// Default camera track for units without an assigned track.
struct s_game_globals_camera
{
    s_tag_reference default_unit_camera_track;
};

struct s_game_globals_grenade
{
    short maximum_count;
    s_tag_reference throwing_effect;
    char reserved[0x10];
    s_tag_reference item;
    s_tag_reference projectile;
};

typedef char grenade_definition_size[(sizeof(s_game_globals_grenade) == 0x44) ? 1 : -1];
typedef char grenade_definition_maximum_count_offset[(offsetof(s_game_globals_grenade, maximum_count) == 0) ? 1 : -1];
typedef char grenade_definition_effect_offset[((offsetof(s_game_globals_grenade, throwing_effect) + offsetof(s_tag_reference, index)) == 0x10) ? 1 : -1];
typedef char grenade_definition_item_offset[((offsetof(s_game_globals_grenade, item) + offsetof(s_tag_reference, index)) == 0x30) ? 1 : -1];
typedef char grenade_definition_projectile_offset[((offsetof(s_game_globals_grenade, projectile) + offsetof(s_tag_reference, index)) == 0x40) ? 1 : -1];
struct s_game_globals_player_information;
struct s_game_globals_player_representation
{
    s_tag_reference first_person_hands;
    s_tag_reference first_person_body;
    s_tag_reference third_person_unit;
    long third_person_unit_variant;
    s_tag_reference binoculars_zoom_in_sound;
    s_tag_reference binoculars_zoom_out_sound;
};
typedef char player_representation_size[(sizeof(s_game_globals_player_representation) == 0x54) ? 1 : -1];
struct s_global_material_definition;
struct s_campaign_metagame_globals;
// Cinematic lens settings.
struct s_cinematics_globals_definition
{
    s_tag_reference cinematics_cinematic_anchor_reference;
    float cinematics_film_aperture;
};
typedef char game_globals_cinematic_camera_size[(sizeof(s_cinematics_globals_definition) == 0x14) ? 1 : -1];
typedef char game_globals_cinematic_camera_cinematics_film_aperture_offset[(offsetof(s_cinematics_globals_definition, cinematics_film_aperture) == 0x10) ? 1 : -1];

struct s_game_globals_havok_cleanup_resources
{
    s_tag_reference object_culling_cleanup_effect;
};
typedef char damage_globals_cull_effect_index_offset[
    (offsetof(s_game_globals_havok_cleanup_resources, object_culling_cleanup_effect)
        + offsetof(s_tag_reference, index) == 0x0c) ? 1 : -1];

// Global game tag settings.
struct s_game_globals {
    char pad_000[0xac];
    long language; // Cache language index, validated by its readers.
    c_typed_tag_block<s_game_globals_havok_cleanup_resources> havok_cleanup_resources;
    c_typed_tag_block<s_sound_globals_definition> sound_globals;  // (64-byte elements)
    c_typed_tag_block<s_ai_globals_definition> ai_globals;  // (428-byte elements)
    s_tag_block damage_table;                              // damage_armor_table_lookup, +0xd4
    s_tag_block unused;
    c_typed_tag_block<s_tag_reference> sounds;
    c_typed_tag_block<s_game_globals_camera> camera;      // following_camera reads element 0
    c_typed_tag_block<s_game_globals_player_control> player_control;  // (132-byte elements)
    s_tag_block difficulty_information;                                 // (644-byte elements)
    c_typed_tag_block<s_game_globals_grenade> grenades;       // (68-byte elements)
    s_tag_block unused_grenade_block;
    s_tag_block interface_tag_references;
    c_typed_tag_block<s_tag_reference> weapon_list_OBSOLETE;
    c_typed_tag_block<s_tag_reference> cheat_powerups;
    c_typed_tag_block<s_game_globals_player_information> player_information;  // (388-byte elements)
    c_typed_tag_block<s_game_globals_player_representation> player_representation;
    s_tag_block falling_damage;                             // (120-byte elements)
    union {
        c_typed_tag_block<s_global_material_definition> global_materials;
        long material_count;
    };
    c_typed_tag_block<real_rgb_color> profile_colors;
    union {
        s_tag_reference multiplayer_globals;
        struct {
            unsigned long multiplayer_globals_group_tag;
            TAG_POINTER(const char) multiplayer_globals_name;
            long multiplayer_globals_name_length;
            long multiplayer_globals_index;
        };
    };
    c_typed_tag_block<s_cinematics_globals_definition> cinematics_globals;
    c_typed_tag_block<s_campaign_metagame_globals> campaign_metagame_block;
    c_language_pack language_packs[12];                     // one per e_language
    s_tag_reference rasterizer_globals_ref;
    s_tag_reference default_camera_fx_settings;
    s_tag_reference default_wind_settings;
    s_tag_reference collision_damage_effect_reference;
    s_tag_reference collision_damage_reference;
    long global_water_material_name;
    c_global_material_type global_water_material_type;
    s_tag_reference effect_globals;
};

typedef char game_globals_sounds_offset[(offsetof(s_game_globals, sounds) == 0xec) ? 1 : -1];
typedef char game_globals_weapon_list_OBSOLETE_offset[(offsetof(s_game_globals, weapon_list_OBSOLETE) == 0x140) ? 1 : -1];
typedef char game_globals_cheat_powerups_offset[(offsetof(s_game_globals, cheat_powerups) == 0x14c) ? 1 : -1];
typedef char game_globals_default_wind_settings_offset[(offsetof(s_game_globals, default_wind_settings) == 0x50c) ? 1 : -1];
typedef char game_globals_global_water_material_name_offset[(offsetof(s_game_globals, global_water_material_name) == 0x53c) ? 1 : -1];

typedef char game_globals_particle_limits_offset[(offsetof(s_game_globals, effect_globals) == 0x544) ? 1 : -1];
typedef char game_globals_default_camera_fx_settings_offset[(offsetof(s_game_globals, default_camera_fx_settings) == 0x4fc) ? 1 : -1];

typedef char game_globals_breakable_damage_offset[(offsetof(s_game_globals, collision_damage_effect_reference) == 0x51c) ? 1 : -1];
typedef char game_globals_collision_damage_reference_offset[(offsetof(s_game_globals, collision_damage_reference) == 0x52c) ? 1 : -1];

typedef char game_globals_havok_cleanup_resources_offset[(offsetof(s_game_globals, havok_cleanup_resources) == 0xb0) ? 1 : -1];

typedef char game_globals_off_language[(offsetof(s_game_globals, language) == 0xac) ? 1 : -1];
typedef char game_globals_off_sound_globals[(offsetof(s_game_globals, sound_globals) == 0xbc) ? 1 : -1];
typedef char game_globals_off_ai_globals[(offsetof(s_game_globals, ai_globals) == 0xc8) ? 1 : -1];
typedef char game_globals_off_camera[(offsetof(s_game_globals, camera) == 0xf8) ? 1 : -1];
typedef char game_globals_off_player_control[(offsetof(s_game_globals, player_control) == 0x104) ? 1 : -1];
typedef char game_globals_off_damage_table[(offsetof(s_game_globals, damage_table) == 0xd4) ? 1 : -1];

typedef char game_globals_off_difficulty_information[(offsetof(s_game_globals, difficulty_information) == 0x110) ? 1 : -1];
typedef char game_globals_off_grenades[(offsetof(s_game_globals, grenades) == 0x11c) ? 1 : -1];
typedef char game_globals_off_interface_tag_references[(offsetof(s_game_globals, interface_tag_references) == 0x134) ? 1 : -1];
typedef char game_globals_off_player_information[(offsetof(s_game_globals, player_information) == 0x158) ? 1 : -1];
typedef char game_globals_off_player_representation[(offsetof(s_game_globals, player_representation) == 0x164) ? 1 : -1];
typedef char game_globals_off_falling_damage[(offsetof(s_game_globals, falling_damage) == 0x170) ? 1 : -1];
typedef char game_globals_off_global_materials[(offsetof(s_game_globals, global_materials) == 0x17c) ? 1 : -1];
typedef char game_globals_off_mp_globals[(offsetof(s_game_globals, multiplayer_globals) == 0x194) ? 1 : -1];
typedef char game_globals_off_mp_globals_idx[(offsetof(s_game_globals, multiplayer_globals_index) == 0x1a0) ? 1 : -1];
typedef char game_globals_off_campaign_metagame_block[(offsetof(s_game_globals, campaign_metagame_block) == 0x1b0) ? 1 : -1];
typedef char game_globals_off_cinematics_globals[(offsetof(s_game_globals, cinematics_globals) == 0x1a4) ? 1 : -1];
typedef char game_globals_off_language_packs[(sizeof(void *) != 4 || (offsetof(s_game_globals, language_packs) == 0x1bc)) ? 1 : -1];
typedef char game_globals_off_rast_idx[(sizeof(void *) != 4
    || ((offsetof(s_game_globals, rasterizer_globals_ref) + offsetof(s_tag_reference, index)) == 0x4f8)) ? 1 : -1];
typedef char game_globals_size[(sizeof(void *) != 4 || (sizeof(s_game_globals) == 0x554)) ? 1 : -1];


// Functions defined in tu/blamlibxbox/game_globals.cpp that other units call.

float game_difficulty_get_value_by_difficulty(short value_type, short difficulty);
long game_get_grenade_type_index_from_item_defintion(long item_definition_index);
float game_difficulty_get_value(short value_type);
float game_difficulty_get_team_value(short value_type, e_game_team team_index);
extern "C" int player_get_character_type(long player_index);

extern "C" {
extern const short global_difficulty_friend_settings[];
}

extern s_game_globals *global_game_globals;

// game_globals.obj (March 2007 build).
inline long game_globals_get_style_index(s_game_globals *game_globals, long global_style_index)
{
    s_ai_globals_definition *ai_globals = game_globals->ai_globals.begin();
    if (global_style_index >= 0 && global_style_index < ai_globals->styles_count)
        return ai_globals->styles[global_style_index].index;
    return -1;
}

typedef char game_globals_profile_colors_offset[(offsetof(s_game_globals, profile_colors) == 0x188) ? 1 : -1];
#endif // GAME_GAME_GLOBALS_H
