#ifndef CUTSCENE_CINEMATIC_NEW_GLOBALS_TYPES_H
#define CUTSCENE_CINEMATIC_NEW_GLOBALS_TYPES_H

#include <stddef.h>
#include "math/real_math_types.h"

struct s_cinematics_name_entry { char name[32]; long object_index; unsigned long group_tag; };

struct s_cinematic_clip_global { real_vector3d plane_center; real_vector3d plane_direction; long game_start; long game_end; long clip_object_count; long clip_object_indices[24]; };
struct s_cinematic_new_globals_definition
{
    long cinematic_tag_index;
    long scene_tag_index;
    long shot_index;
    long early_exit;
    long object_count;
    s_cinematics_name_entry entries[100];
    long clip_count;
    s_cinematic_clip_global clip[32];
};
typedef char cinematic_new_globals_size[(sizeof(s_cinematic_new_globals_definition) == 0x2038) ? 1 : -1];
typedef char cinematic_new_entries_offset[(offsetof(s_cinematic_new_globals_definition, entries) == 0x14) ? 1 : -1];

// Per-thread pointer to the active cinematic state.
extern __declspec(thread) s_cinematic_new_globals_definition *cinematic_new_globals;

typedef char cinematic_new_clip_count_offset[(offsetof(s_cinematic_new_globals_definition, clip_count) == 0xfb4) ? 1 : -1];
typedef char cinematic_new_clip_offset[(offsetof(s_cinematic_new_globals_definition, clip) == 0xfb8) ? 1 : -1];
typedef char cinematic_new_group_size[(sizeof(s_cinematic_clip_global) == 0x84) ? 1 : -1];
#endif
