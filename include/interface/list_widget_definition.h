#ifndef INTERFACE_LIST_WIDGET_DEFINITION_H
#define INTERFACE_LIST_WIDGET_DEFINITION_H

#include "interface/core_widget_definition.h"
#include "tag_files/tag_types.h"
#include <stddef.h>

struct s_list_item_widget_block
{
    s_core_widget_definition core;
    long item_text_identifier;
};

struct s_list_widget_definition
{
    enum
    {
        _submenu_list_bit = 3,
        _horizontal_list_bit,
        _list_wraps_bit,
        _list_selection_visible_without_focus_bit,
        _non_interactive_bit
    };

    s_core_widget_definition core;
    long datasource_name;
    s_tag_reference gui_skin_reference;
    long rows;
    s_tag_block list_items;
    s_tag_reference previous_indicator_bitmap_reference;
    s_tag_reference next_indicator_bitmap_reference;

    __forceinline s_list_widget_definition()
        : datasource_name(0), gui_skin_reference(), rows(0), list_items(), previous_indicator_bitmap_reference(), next_indicator_bitmap_reference()
    {
        gui_skin_reference.index = -1;
        list_items.count = 0;
        list_items.address = 0;
        previous_indicator_bitmap_reference.index = -1;
        next_indicator_bitmap_reference.index = -1;
    }
};

struct s_list_widget_block
{
    s_tag_reference widget_template_reference;
    s_list_widget_definition override_definition;

    s_list_widget_block();
};

typedef char list_item_widget_block_size[(sizeof(s_list_item_widget_block) == 0x30) ? 1 : -1];
typedef char list_item_widget_label_offset[(offsetof(s_list_item_widget_block, item_text_identifier) == 0x2c) ? 1 : -1];
typedef char list_widget_definition_size[(sizeof(s_list_widget_definition) == 0x70) ? 1 : -1];
typedef char list_widget_datasource_name_offset[(offsetof(s_list_widget_definition, datasource_name) == 0x2c) ? 1 : -1];
typedef char list_widget_gui_skin_reference_offset[(offsetof(s_list_widget_definition, gui_skin_reference) == 0x30) ? 1 : -1];
typedef char list_widget_rows_offset[(offsetof(s_list_widget_definition, rows) == 0x40) ? 1 : -1];
typedef char list_widget_list_items_offset[(offsetof(s_list_widget_definition, list_items) == 0x44) ? 1 : -1];
typedef char list_widget_previous_indicator_bitmap_reference_offset[(offsetof(s_list_widget_definition, previous_indicator_bitmap_reference) == 0x50) ? 1 : -1];
typedef char list_widget_next_indicator_bitmap_reference_offset[(offsetof(s_list_widget_definition, next_indicator_bitmap_reference) == 0x60) ? 1 : -1];
typedef char list_widget_block_size[(sizeof(s_list_widget_block) == 0x80) ? 1 : -1];
typedef char list_widget_block_override_definition_offset[(offsetof(s_list_widget_block, override_definition) == 0x10) ? 1 : -1];

#endif // INTERFACE_LIST_WIDGET_DEFINITION_H
