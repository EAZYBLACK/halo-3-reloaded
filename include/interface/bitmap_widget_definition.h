#ifndef INTERFACE_BITMAP_WIDGET_DEFINITION_H
#define INTERFACE_BITMAP_WIDGET_DEFINITION_H

#include "interface/core_widget_definition.h"
#include <stddef.h>

// Tag references at +0x2c and +0x3c; March constructor 0x8369c1b8.
struct s_bitmap_widget_definition
{
    s_bitmap_widget_definition();

    s_core_widget_definition core;
    s_gui_tag_reference bitmap_reference;
    s_tag_reference explicit_shader_reference;
    unsigned short render_blend_mode;
    unsigned short initial_sprite_sequence;
    unsigned short initial_sprite_frame;
    short pad52;
    long value_override_list;
    long value_identifier;
};

struct s_bitmap_widget_block
{
    s_bitmap_widget_block();

    s_gui_tag_reference widget_template_reference;
    s_bitmap_widget_definition override_definition;
};

typedef char bitmap_widget_definition_size[(sizeof(s_bitmap_widget_definition) == 0x5c) ? 1 : -1];
typedef char bitmap_reference_widget_definition_bitmap_reference_offset[(offsetof(s_bitmap_widget_definition, bitmap_reference) == 0x2c) ? 1 : -1];
typedef char bitmap_widget_definition_explicit_shader_reference_offset[(offsetof(s_bitmap_widget_definition, explicit_shader_reference) == 0x3c) ? 1 : -1];
typedef char bitmap_widget_block_override_definition_offset[(offsetof(s_bitmap_widget_block, override_definition) == 0x10) ? 1 : -1];

#endif
