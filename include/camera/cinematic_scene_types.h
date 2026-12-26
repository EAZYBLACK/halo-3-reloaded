#ifndef CAMERA_CINEMATIC_SCENE_TYPES_H
#define CAMERA_CINEMATIC_SCENE_TYPES_H
#include <stddef.h>
#include "tag_files/tag_types.h"
#include "math/real_math_types.h"

enum e_scene_object_type {
    _scene_object_type_unit = 0x756e6974,
};
struct s_scene_object_attachment {
    long parent_marker_name;
    char attachment_name[32];
    long attachment_marker_name;
    s_tag_reference attachment_type;
};
// bits of s_scene_object::flags
enum e_scene_object_flags
{
    _scene_object_flags_not_created_dynamically = 0,
    _scene_object_flags_comes_from_game,
    _scene_object_flags_name_is_function_call,
    _scene_object_flags_effect_object,
    _scene_object_flags_no_lightmap_shadow,
    k_scene_object_flags_count
};

struct s_scene_object {
    char name[32];
    long identifier;
    long variant_name;
    s_tag_reference animation_graph;
    s_tag_reference tag_type;
    long flags;
    long shot_active_flags;
    unsigned long override_creation_flags;
    s_tag_data custom_override_creation_condition;
    s_tag_block attachments;
};
typedef char cinematic_scene_object_size[(sizeof(s_scene_object) == 0x74) ? 1 : -1];
typedef char cinematic_scene_object_flags_offset[(offsetof(s_scene_object, flags) == 0x48) ? 1 : -1];
typedef char cinematic_scene_object_shot_active_flags_offset[(offsetof(s_scene_object, shot_active_flags) == 0x4c) ? 1 : -1];
typedef char cinematic_scene_object_attachments_offset[(offsetof(s_scene_object, attachments) == 0x68) ? 1 : -1];
typedef char cinematic_scene_object_animation_graph_offset[(offsetof(s_scene_object, animation_graph) == 0x28) ? 1 : -1];

struct s_scene_shot_dialogue {
    s_tag_reference dialogue;
    long frame;
    float scale;
    long lipsync_actor;
    long default_sound_effect;
    long subtitle;
};
struct s_scene_shot_effect {
    s_tag_reference effect;
    long frame;
    long marker_name;
    long marker_parent;
};
struct hs_cinematic_screen_effect {
    s_tag_reference effect;
    long frame;
};
struct s_cinematics_group_source {
    real_vector3d start;
    real_vector3d end;
    long frame0;
    long frame1;
    long count;
    TAG_POINTER(long) object_indices;
    TAG_POINTER(void) object_block_definition;
};
struct s_camera_frame;
struct s_scene_shot_lighting { s_tag_reference lighting; long shot_object_index; long marker_id; };
struct s_scene_shot {
    s_tag_data header;
    unsigned long flags;
    float environment_darken;
    float forced_exposure;
    long lighting_count;
    TAG_POINTER(s_scene_shot_lighting) lighting;
    TAG_POINTER(void) lighting_definition;
    long clip_count;
    TAG_POINTER(s_cinematics_group_source) clip;
    TAG_POINTER(void) clip_definition;
    long dialogue_count;
    TAG_POINTER(s_scene_shot_dialogue) dialogue;
    TAG_POINTER(void) dialogue_definition;
    s_tag_block music;
    long effects_count;
    TAG_POINTER(s_scene_shot_effect) effects;
    TAG_POINTER(void) effects_definition;
    s_tag_block object_functions;
    long cortana_effects_count;
    TAG_POINTER(hs_cinematic_screen_effect) cortana_effects;
    TAG_POINTER(void) cortana_effects_definition;
    s_tag_block custom_script;
    s_tag_data footer;
    long frame_count;
    long frames_count;
    TAG_POINTER(s_camera_frame) frames;
    TAG_POINTER(void) frames_definition;
};
// values of s_cinematic_scene::lighting_reset
enum e_scene_reset_object_lighting
{
    _scene_reset_object_lighting_default = 0,
    _scene_reset_object_lighting_dont_reset,
    _scene_reset_object_lighting_reset,
    k_scene_reset_object_lighting_count
};

struct s_cinematic_scene {
    long name;
    char anchor[32];
    short lighting_reset;
    short : 16;
    short type;
    short : 16;
    int : 32;
    int : 32;
    int : 32;
    int : 32;
    s_tag_block objects;
    s_tag_block shots;
    s_tag_block extra_cameras;
};
typedef char hs_cinematic_shot_environment_darken_offset[(offsetof(s_scene_shot, environment_darken) == 0x18) ? 1 : -1];
typedef char hs_cinematic_shot_lighting_offset[(offsetof(s_scene_shot, lighting) == 0x24) ? 1 : -1];
typedef char hs_cinematic_shot_frames_offset[(offsetof(s_scene_shot, frames) == 0x9c) ? 1 : -1];
typedef char hs_cinematic_shot_music_offset[(offsetof(s_scene_shot, music) == 0x44) ? 1 : -1];
typedef char hs_cinematic_shot_clip_offset[(offsetof(s_scene_shot, clip) == 0x30) ? 1 : -1];
typedef char hs_cinematic_dialogue_frame_offset[(offsetof(s_scene_shot_dialogue, frame) == 0x10) ? 1 : -1];
typedef char hs_cinematic_dialogue_size[(sizeof(s_scene_shot_dialogue) == 0x24) ? 1 : -1];
typedef char hs_cinematic_effect_size[(sizeof(s_scene_shot_effect) == 0x1c) ? 1 : -1];
typedef char hs_cinematic_screen_effect_size[(sizeof(hs_cinematic_screen_effect) == 0x14) ? 1 : -1];
typedef char hs_cinematic_shot_size[(sizeof(s_scene_shot) == 0xa4) ? 1 : -1];
typedef char hs_cinematic_shot_dialogue_offset[(offsetof(s_scene_shot, dialogue) == 0x3c) ? 1 : -1];
typedef char hs_cinematic_shot_effects_offset[(offsetof(s_scene_shot, effects) == 0x54) ? 1 : -1];
typedef char hs_cinematic_shot_cortana_effects_offset[(offsetof(s_scene_shot, cortana_effects) == 0x6c) ? 1 : -1];
typedef char hs_cinematic_shot_frames_count_offset[(offsetof(s_scene_shot, frames_count) == 0x98) ? 1 : -1];
typedef char cinematic_attachment_size[(sizeof(s_scene_object_attachment) == 0x38) ? 1 : -1];
typedef char cinematic_attachment_type_offset[(offsetof(s_scene_object_attachment, attachment_type) == 0x28) ? 1 : -1];
typedef char cinematic_tag_type_reference_offset[(offsetof(s_scene_object, tag_type) == 0x38) ? 1 : -1];
typedef char cinematic_object_script_offset[(offsetof(s_scene_object, custom_override_creation_condition) == 0x54) ? 1 : -1];
typedef char cinematic_group_source_size[(sizeof(s_cinematics_group_source) == 0x2c) ? 1 : -1];
typedef char cinematic_shot_forced_exposure_offset[(offsetof(s_scene_shot, forced_exposure) == 0x1c) ? 1 : -1];
typedef char cinematic_shot_object_functions_offset[(offsetof(s_scene_shot, object_functions) == 0x5c) ? 1 : -1];
typedef char cinematic_shot_footer_offset[(offsetof(s_scene_shot, footer) == 0x80) ? 1 : -1];
typedef char s_cinematic_scene_objects_offset[(offsetof(s_cinematic_scene, objects) == 0x3c) ? 1 : -1];
typedef char s_cinematic_scene_shots_offset[(offsetof(s_cinematic_scene, shots) == 0x48) ? 1 : -1];
typedef char s_cinematic_scene_anchor_offset[(offsetof(s_cinematic_scene, anchor) == 4) ? 1 : -1];
typedef char s_cinematic_scene_extra_cameras_offset[(offsetof(s_cinematic_scene, extra_cameras) == 0x54) ? 1 : -1];
#endif
