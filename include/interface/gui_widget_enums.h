#ifndef INTERFACE_GUI_WIDGET_ENUMS_H
#define INTERFACE_GUI_WIDGET_ENUMS_H

enum e_gui_widget_type {
    k_gui_widget_type_invalid = -1,
    _gui_text = 0,
    _gui_bitmap = 1,
    _gui_model = 2,
    _gui_group = 3,
    _gui_button_key = 4,
    _gui_list_item = 5,
    _gui_slider = 6,
    _gui_list = 7,
    _gui_screen = 8,
    k_number_of_gui_element_types = 9
};

// Names from the March 2007 debug build's animation state string list.
enum e_animation_state {
    _focused_ambient,
    _unfocused_ambient,
    _focused_disabled_ambient,
    _unfocused_disabled_ambient,
    _alternate_focused_ambient,
    _alternate_unfocused_ambient,
    _transition_from_screen,
    _transition_to_screen,
    _transition_back_from_screen,
    _transition_back_to_screen,
    _cycle_in_previous_screen,
    _cycle_in_next_screen,
    _cycle_out_previous_screen,
    _cycle_out_next_screen,
    _list_display_group_transition_in,
    _list_display_group_transition_out,
    _control_received_focus,
    _control_lost_focus,
    _indicator_ambient_additional_items,
    _indicator_ambient_no_additional_items,
    _indicator_activated_additional_items,
    _indicator_activated_no_additional_items,
    _load_submenu_focused,
    _load_submenu_unfocused,
    _unload_submenu_focused,
    _unload_submenu_unfocused,
    _load_as_submenu,
    _unload_as_submenu,
    _child_submenu_ambient_focused,
    _child_submenu_ambient_unfocused,
    _custom_animation0,
    _custom_animation1,
    _custom_screen_transition_in0,
    _custom_screen_transition_out0,
    _custom_screen_transition_in1,
    _custom_screen_transition_out1,
    k_number_of_animation_states
};

enum e_widget_anchoring
{
    _anchor_UNUSED = 0,
    _anchor_center,
    _anchor_top,
    _anchor_bottom,
    _anchor_left,
    _anchor_right,
    _anchor_top_left,
    _anchor_top_right,
    _anchor_bottom_right,
    _anchor_bottom_left,
    k_number_of_widget_anchor_settings
};

enum e_authored_ui_aspect_ratio {
    _authored_ui_aspect_ratio_16x9 = 0,
    _authored_ui_aspect_ratio_4x3 = 1,
    k_authored_ui_aspect_ratio_count = 2
};

typedef char gui_wtypes_size_type[(sizeof(e_gui_widget_type) == 4) ? 1 : -1];
typedef char gui_wtypes_size_anim[(sizeof(e_animation_state) == 4) ? 1 : -1];
typedef char gui_wtypes_size_anchor[(sizeof(e_widget_anchoring) == 4) ? 1 : -1];
typedef char gui_wtypes_size_aspect[(sizeof(e_authored_ui_aspect_ratio) == 4) ? 1 : -1];

#endif // INTERFACE_GUI_WIDGET_ENUMS_H
