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

struct s_light_sh_element {
    char spare_before_angles[4];
    real_euler_angles2d angles;
    float exponent;
    float coeff_a;
    float coeff_b;
    float coeff_c;
    float angle;
};






struct s_lights_attachment_definition {
    unsigned long flags;
    real_euler_angles2d angles;
    float offset;
    s_tag_reference light;
};

struct s_cinematic_lighting_definition {
    long sh_light_count;
    TAG_POINTER(s_light_sh_element) sh_lights;
    long sh_lights_definition;
    long attachment_count;
    TAG_POINTER(s_lights_attachment_definition) attachments;
    long attachments_definition;
    float scale;
};


extern "C" unsigned char g_light_multiple_markers_warning_issued;

#endif // OBJECTS_LIGHT_CINEMATIC_TYPES_H
