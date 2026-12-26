#ifndef INTERFACE_TEXT_WIDGET_DEFINITION_H
#define INTERFACE_TEXT_WIDGET_DEFINITION_H

#include "interface/core_widget_definition.h"
#include "tag_files/tag_types.h"
#include <stddef.h>

// Fields read by c_gui_text_widget::add_definition_fields.
struct s_text_widget_definition
{
    enum
    {
        _left_justify_text_bit = 3,
        _right_justify_text_bit,
        _scrollable_text_bit,
        _uppercase_text_bit,
        _attach_string_to_exported_text_bit,
        _attach_string_to_exported_string_id_bit,
        _attach_string_to_exported_global_string_id_bit,
        _attach_string_to_exported_integer_bit,
        _attach_string_to_parent_list_item_label_bit,
        _use_brackets_to_indicate_focus_bit,
        _large_text_field_bit,
        _extra_large_text_field_bit,
        _standard_drop_shadow_bit,
        _no_drop_shadow_bit,
        _allow_list_item_to_override_animation_skin,
        _do_not_wrap_horizontally_bit,
        _clickable_bit,
        _brackets_added_for_focus_current_frame_bit = 21,
        _text_clipped_insufficient_buffer_size_bit
    };

    s_text_widget_definition();
    s_core_widget_definition core;
    long value_override_list;
    long value_identifier;
    long text_color_preset;
    short font;
    short pad3a;
};

struct s_text_widget_block
{
    s_text_widget_block();
    s_tag_reference widget_template_reference;
    s_text_widget_definition override_definition;
};

typedef char text_widget_definition_size[(sizeof(s_text_widget_definition) == 0x3c) ? 1 : -1];
typedef char text_widget_block_size[(sizeof(s_text_widget_block) == 0x4c) ? 1 : -1];
typedef char text_widget_font_offset[(offsetof(s_text_widget_definition, font) == 0x38) ? 1 : -1];

#endif
