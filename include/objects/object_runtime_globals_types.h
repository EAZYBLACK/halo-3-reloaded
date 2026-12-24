#ifndef OBJECTS_OBJECT_RUNTIME_GLOBALS_TYPES_H
#define OBJECTS_OBJECT_RUNTIME_GLOBALS_TYPES_H
#include <stddef.h>
#include "render/render_lighting_types.h"
// Object runtime storage; owner: objects.cpp. The per-type name table begins at 0x24c.
struct s_object_globals {
    bool connected_to_structure_bsp;
    bool force_garbage_collection;
    unsigned char garbage_collection_unsafe;
    bool garbage_collection_cannot_run;
    long active_garbage_object_count;
    long first_garbage_object_index;
    long last_garbage_warn_time;
    long last_garbage_fail_time;
    long last_loud_noise_time;
    long object_identifier_salt;
    long object_update_absolute_index;
    render_lighting cinematic_lighting;
    float scripted_object_functions[4];
    bool custom_animations_hold_on_last_frame;
    bool custom_animations_prevent_lipsync_head_movement;
    bool warthog_chaingun_light_disabled;
    char alignment24b;
    long scenario_object_to_object_index_type_start_index[14];                  // by object type
    long scenario_object_to_object_index[5880];
};
typedef char object_globals_size[(sizeof(s_object_globals) == 0x5e64) ? 1 : -1];
typedef char object_globals_identifier_offset[(offsetof(s_object_globals, object_identifier_salt) == 0x18) ? 1 : -1];
typedef char object_globals_update_index_offset[(offsetof(s_object_globals, object_update_absolute_index) == 0x1c) ? 1 : -1];
typedef char object_globals_loud_weapon_offset[(offsetof(s_object_globals, last_loud_noise_time) == 0x14) ? 1 : -1];
typedef char object_globals_cinematic_lighting_offset[(offsetof(s_object_globals, cinematic_lighting) == 0x20) ? 1 : -1];
typedef char object_globals_shadowless_offset[(offsetof(s_object_globals, scripted_object_functions) == 0x238) ? 1 : -1];
typedef char object_globals_chaingun_offset[(offsetof(s_object_globals, warthog_chaingun_light_disabled) == 0x24a) ? 1 : -1];

// March 2007 TLS slot 0x831df6b0.
extern __declspec(thread) s_object_globals *object_globals;

#endif
