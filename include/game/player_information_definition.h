#ifndef GAME_PLAYER_INFORMATION_DEFINITION_H
#define GAME_PLAYER_INFORMATION_DEFINITION_H

#include <stddef.h>
#include "tag_files/tag_types.h"
#include "math/real_math_types.h"

// Element of the globals tag's player information block. Field names follow the tag layout
// (https://github.com/TheGuardians/TagTool/blob/master/TagTool/Tags/Definitions/Globals.cs).
struct s_game_globals_player_information
{
    float walking_speed;
    float run_forward_speed;
    float run_backward_speed;
    float run_sideways_speed;
    float run_acceleration;
    float sneak_forward_speed;
    float sneak_backward_speed;
    float sneak_sideways_speed;
    float sneak_acceleration;
    float airborne_acceleration;
    real_point3d grenade_origin;
    float stun_movement_penalty;
    float stun_turning_penalty;
    float stun_jumping_penalty;
    float minimum_stun_time;
    float maximum_stun_time;
    real_bounds first_person_idle_time;
    float first_person_idle_skip_fraction;
    s_tag_reference coop_countdown_sound;
    s_tag_reference coop_respawn_sound;
    s_tag_reference coop_respawn_effect;
    long binoculars_zoom_level_count;
    float binoculars_zoom_level_min;
    float binoculars_zoom_level_max;
    s_tag_reference unit_sounds[2];
    s_tag_reference default_damage_response;
};

typedef char player_information_run_forward_offset[
    (offsetof(s_game_globals_player_information, run_forward_speed) == 4) ? 1 : -1];
typedef char player_information_grenade_origin_offset[
    (offsetof(s_game_globals_player_information, grenade_origin) == 0x28) ? 1 : -1];
typedef char player_information_stun_movement_offset[
    (offsetof(s_game_globals_player_information, stun_movement_penalty) == 0x34) ? 1 : -1];
typedef char player_information_stun_turning_offset[
    (offsetof(s_game_globals_player_information, stun_turning_penalty) == 0x38) ? 1 : -1];

typedef char player_information_countdown_offset[
    (offsetof(s_game_globals_player_information, coop_countdown_sound) + offsetof(s_tag_reference, index) == 0x60) ? 1 : -1];
typedef char player_information_final_offset[
    (offsetof(s_game_globals_player_information, coop_respawn_sound) + offsetof(s_tag_reference, index) == 0x70) ? 1 : -1];
typedef char player_information_effect_offset[
    (offsetof(s_game_globals_player_information, coop_respawn_effect) + offsetof(s_tag_reference, index) == 0x80) ? 1 : -1];
typedef char player_information_damage_response_offset[
    (offsetof(s_game_globals_player_information, default_damage_response) + offsetof(s_tag_reference, index) == 0xbc) ? 1 : -1];
typedef char player_information_size[(sizeof(s_game_globals_player_information) == 0xc0) ? 1 : -1];

typedef char player_information_stun_minimum_offset[
    (offsetof(s_game_globals_player_information, minimum_stun_time) == 0x40) ? 1 : -1];
typedef char player_information_stun_maximum_offset[
    (offsetof(s_game_globals_player_information, maximum_stun_time) == 0x44) ? 1 : -1];
typedef char player_information_zoom_offset[
    (offsetof(s_game_globals_player_information, binoculars_zoom_level_count) == 0x84) ? 1 : -1];

typedef char player_information_camouflage_sound_offset[
    (offsetof(s_game_globals_player_information, unit_sounds) + offsetof(s_tag_reference, index) == 0x9c) ? 1 : -1];

#endif // GAME_PLAYER_INFORMATION_DEFINITION_H
