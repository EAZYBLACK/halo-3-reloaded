#ifndef SCENARIO_SCENARIO_CUTSCENE_TITLE_TYPES_H
#define SCENARIO_SCENARIO_CUTSCENE_TITLE_TYPES_H

#include <stddef.h>
#include "math/real_math_types.h"

// values of s_scenario_cutscene_title::vertical_justification
enum e_text_vertical_justification
{
    _text_vertical_justification_default = 0,
    _text_vertical_justification_top,
    _text_vertical_justification_center,
    _text_vertical_justification_bottom,
    k_text_vertical_justification_count
};

struct s_scenario_cutscene_title
{
    long name;
    rectangle2d bounds;
    short justification;
    short vertical_justification;
    short font_type;
    short pad12;
    unsigned long foreground_color;
    unsigned long shadow_color;
    float fade_in_time;
    float up_time;
    float fade_out_time;
};
typedef char scenario_cutscene_title_size[(sizeof(s_scenario_cutscene_title) == 0x28) ? 1 : -1];
typedef char scenario_cutscene_title_start_offset[(offsetof(s_scenario_cutscene_title, up_time) == 0x20) ? 1 : -1];
#endif
