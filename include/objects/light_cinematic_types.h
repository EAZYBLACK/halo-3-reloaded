#ifndef OBJECTS_LIGHT_CINEMATIC_TYPES_H
#define OBJECTS_LIGHT_CINEMATIC_TYPES_H

#include "math/real_math_types.h"
#include "math/matrix_math_types.h"
#include "tag_files/tag_types.h"
#include "render/render_lighting_types.h"
#include "objects/light_sh_data_types.h"

// The lights and lighting a cutscene adds: the lights attached to objects, then the lighting placed on objects.
struct s_cinematic_light_globals {
    struct s_dynamic_light_state {
        long object_index;
        long light_datum_index;
    };

    long dynamic_light_count;
    s_dynamic_light_state dynamic_lights[16];
    long sh_light_count;
    s_sh_light_state sh_lights[64];
};

typedef char cinematic_sh_light_size[(sizeof(s_sh_light_state) == 0x2c4) ? 1 : -1];
typedef char cinematic_sh_light_count_offset[(offsetof(s_cinematic_light_globals, sh_light_count) == 0x84) ? 1 : -1];
typedef char cinematic_sh_lights_offset[(offsetof(s_cinematic_light_globals, sh_lights) == 0x88) ? 1 : -1];
typedef char cinematic_light_globals_size[(sizeof(s_cinematic_light_globals) == 0xb188) ? 1 : -1];

struct s_cinematic_sh_light {
    char spare_before_angles[4];
    real_euler_angles2d direction;
    float intensity;
    float red;
    float green;
    float blue;
    float diffusion;
};






struct s_cinematic_dynamic_light {
    // bits of s_cinematic_dynamic_light::flags
    enum e_flags
    {
        _light_debug_bit = 0,
        _follow_object_bit,
        _move_to_marker_bit,
        k_num_flags
    };

    unsigned long flags;
    real_euler_angles2d direction;
    float distance;
    s_tag_reference light_definition;
};

struct s_cinematic_lighting {
    long sh_lights_count;
    TAG_POINTER(s_cinematic_sh_light) sh_lights;
    long sh_lights_definition;
    long dynamic_lights_count;
    TAG_POINTER(s_cinematic_dynamic_light) dynamic_lights;
    long dynamic_lights_definition;
    float sampled_lighting_scale;
};


extern "C" unsigned char g_light_multiple_markers_warning_issued;

#endif // OBJECTS_LIGHT_CINEMATIC_TYPES_H
