#ifndef GAME_MULTIPLAYER_RUNTIME_GLOBALS_H
#define GAME_MULTIPLAYER_RUNTIME_GLOBALS_H

#include "tag_files/tag_types.h"
#include <stddef.h>

// Halo 3 original runtime tag layout; grenade limits are read at +0x10c/+0x110.
// Field sequence corroborated by TagTool MultiplayerGlobals.MultiplayerRuntimeBlock.
struct s_multiplayer_runtime_globals_definition
{
    s_tag_reference editor_biped_reference;
    s_tag_reference editor_helper_reference;
    s_tag_reference flag_reference;
    s_tag_reference ball_reference;
    s_tag_reference assault_bomb_reference;
    s_tag_reference vip_influence_area_reference;
    s_tag_reference multiplayer_text;
    s_tag_block multiplayer_sounds;
    s_tag_block multiplayer_looping_sounds;
    s_tag_block general_events;
    s_tag_block flavor_events;
    s_tag_block slayer_events;
    s_tag_block ctf_events;
    s_tag_block oddball_events;
    s_tag_block king_events;
    s_tag_block vip_events;
    s_tag_block juggernaut_events;
    s_tag_block territories_events;
    s_tag_block assault_events;
    s_tag_block infection_events;
    long maximum_frag_grenade_count;
    long maximum_plasma_grenade_count;
    s_tag_block multiplayer_constants;
    s_tag_block status_responses;
    s_tag_reference scoreboard_emblem_bitmap;
    s_tag_reference scoreboard_dead_emblem_bitmap;
    s_tag_reference hill_shader;
    s_tag_reference multiplayer_intro_message[11];
};

typedef char multiplayer_runtime_frag_offset[(offsetof(s_multiplayer_runtime_globals_definition, maximum_frag_grenade_count) == 0x10c) ? 1 : -1];
typedef char multiplayer_runtime_plasma_offset[(offsetof(s_multiplayer_runtime_globals_definition, maximum_plasma_grenade_count) == 0x110) ? 1 : -1];
typedef char multiplayer_runtime_size[(sizeof(s_multiplayer_runtime_globals_definition) == 0x20c) ? 1 : -1];

#endif
