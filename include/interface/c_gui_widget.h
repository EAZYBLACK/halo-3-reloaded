#ifndef INTERFACE_C_GUI_WIDGET_H
#define INTERFACE_C_GUI_WIDGET_H

#include "interface/gui_widget_enums.h"

// Functions defined in tu/interfacelibxbox/c_gui_widget.cpp.

class c_function_definition;
class c_gui_list_item_widget;
class c_gui_list_widget;
class c_gui_screen_widget;
class c_gui_widget;
union real_rectangle2d;
union real_vector2d;
union rectangle2d;
struct s_animation_transform;
struct s_sprite_keyframe_block;
struct s_texture_coordinate_keyframe_block;
struct s_gui_widget_render_data;
struct s_widget_animation_definition;

extern "C" void gui_widget_render(long user_index, const s_gui_widget_render_data *render_data, const rectangle2d *window_bounds, bool is_screenshot);
extern "C" c_gui_widget *gui_widget_get_parent_group(c_gui_widget *widget);
#include "interface/gui_widget_hierarchy.h"
extern "C" c_gui_list_item_widget *gui_widget_get_parent_list_item(c_gui_widget *widget);
extern "C" void gui_widget_add_child_widget(c_gui_widget *parent, c_gui_widget *child);
extern "C" bool gui_widget_leaf_node_of_widget(c_gui_widget *object, c_gui_widget *branch_widget);
#include "interface/gui_widget_navigation.h"

enum e_animated_component_type
{
    _widget_color = 0,
    _widget_position,
    _widget_scale,
    _widget_rotation,
    _widget_texture_coordinates,
    _widget_sprite_frame,
    _widget_font,
    k_number_of_animated_widget_components
};
void scale_and_position_rectangle_for_display_resolution(e_gui_widget_type widget_type, real_rectangle2d *rectangle, e_widget_anchoring anchoring);
extern "C" void *robust_pointer_resolve_majority_value(void **values);
extern "C" void gui_screen_widget_pre_update(c_gui_screen_widget *p0);
extern "C" void gui_widget_calculate_animation_transform(
    c_gui_widget *widget, e_animation_state animation_state, unsigned long start_time_milliseconds, unsigned long current_time_milliseconds,
    const s_widget_animation_definition *animation_definition, s_animation_transform *transform,
    real_vector2d *aspect_ratio_scale, bool initialize, bool combinative, bool *finished);


extern "C" void apply_texture_coordinate_animation(s_animation_transform *transform, float time, bool combinative,
    const s_texture_coordinate_keyframe_block *keyframe0, const s_texture_coordinate_keyframe_block *keyframe1, const c_function_definition *transition_function);
extern "C" void apply_sprite_animation(s_animation_transform *transform, float time, bool combinative,
    const s_sprite_keyframe_block *keyframe0, const s_sprite_keyframe_block *keyframe1, const c_function_definition *transition_function);

template<typename t_type> class c_robust_pointer;

#endif // INTERFACE_C_GUI_WIDGET_H
