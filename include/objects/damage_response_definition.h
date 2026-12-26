#ifndef OBJECTS_DAMAGE_RESPONSE_DEFINITION_H
#define OBJECTS_DAMAGE_RESPONSE_DEFINITION_H
#include "effects/player_effect_types.h"
#include "math/function_definitions.h"
#include "tag_files/tag_types.h"

// The serialized response class is 192 bytes.
struct s_damage_response_rumble_frequency_definition
{
    float time_period_in_seconds;
    c_function_definition rumble_function;
};
struct s_damage_response_directional_flash_definition
{
    float duration;
    short fade_function;
    float size;
    float inner_scale;
    float outer_scale;
    real_argb_color flash_color;
};
// values of s_damage_response_class_definition::type
enum
{
    _damage_effect_player_response_type_shielded = 0,
    _damage_effect_player_response_type_unshielded,
    _damage_effect_player_response_type_all,
    k_number_of_damage_effect_player_response_types
};

struct s_damage_response_class_definition
{
    short type;
    unsigned short flags;
    s_damage_response_screen_flash_definition screen_flash;
    s_damage_response_motion_blur_definition motion_blur;
    s_damage_response_directional_flash_definition directional_flash;
    s_damage_response_rumble_frequency_definition rumble[2];
    s_damage_response_camera_impulse_definition camera_impulse;
    s_damage_response_camera_shake_definition camera_shake;
};
struct s_damage_response_definition
{
    c_typed_tag_block<s_damage_response_class_definition> classes;
};
typedef char damage_response_class_size[(sizeof(s_damage_response_class_definition) == 0xc0) ? 1 : -1];
typedef char damage_response_rumble_offset[(offsetof(s_damage_response_class_definition, rumble) == 0x5c) ? 1 : -1];
#endif
