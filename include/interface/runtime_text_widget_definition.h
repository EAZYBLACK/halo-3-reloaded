#ifndef INTERFACE_RUNTIME_TEXT_WIDGET_DEFINITION_H
#define INTERFACE_RUNTIME_TEXT_WIDGET_DEFINITION_H

#include "interface/core_widget_definition.h"
#include "text/font_id_types.h"

struct s_runtime_text_widget_definition
{
    s_runtime_core_widget_definition core;
    long value_override_list;
    long value_identifier;
    real_argb_color text_color;
    long font;
    __forceinline s_runtime_text_widget_definition() : value_override_list(0), value_identifier(0), text_color(), font(_terminal_font)
    {
        text_color.alpha = 0.0f;
        text_color.rgb.red = 0.0f;
        text_color.rgb.green = 0.0f;
        text_color.rgb.blue = 0.0f;
    }
};

typedef char runtime_text_widget_definition_size[(sizeof(s_runtime_text_widget_definition) == 0x50) ? 1 : -1];

#endif
