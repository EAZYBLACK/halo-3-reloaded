#ifndef INTERFACE_CHUD_CORTANA_EFFECT_DEFINITION_H
#define INTERFACE_CHUD_CORTANA_EFFECT_DEFINITION_H
#include "tag_files/tag_types.h"
#include <stddef.h>

struct s_cortana_background_effect_params
{
    s_tag_block fov_effect;
    s_tag_block hsv_effect;
    s_tag_block color_scale_effect;
    s_tag_block rumble_effect;
    s_tag_block chud_alpha_effect;
    s_tag_block shake_effect;
};
struct s_cortana_sound_definition
{
    long start_tick;
    s_tag_reference sound_reference;
};

struct s_cortana_effect_definition
{
    long script_activation_name;
    long effect_length_ticks;
    c_typed_tag_block<s_cortana_sound_definition> sounds;
    s_tag_data header_script;
    s_tag_data footer_script;
    s_tag_reference cinematic_scene;
    long cinematic_anchor_name;
    c_typed_tag_block<s_cortana_background_effect_params> background_effect_params;
    s_tag_block texcam_effect_params;
    s_tag_block widgets;
    s_tag_block composite_effect_params;
};
typedef char cortana_effect_sound_size[(sizeof(s_cortana_sound_definition) == 0x14) ? 1 : -1];
typedef char cortana_effect_sound_reference_reference_offset[(offsetof(s_cortana_sound_definition, sound_reference.index) == 0x10) ? 1 : -1];
typedef char cortana_effect_definition_size[(sizeof(s_cortana_effect_definition) == 0x80) ? 1 : -1];
typedef char cortana_effect_background_effect_params_offset[(offsetof(s_cortana_effect_definition, background_effect_params) == 0x50) ? 1 : -1];
typedef char cortana_effect_rumble_effect_offset[(offsetof(s_cortana_background_effect_params, rumble_effect) == 0x24) ? 1 : -1];
#endif
