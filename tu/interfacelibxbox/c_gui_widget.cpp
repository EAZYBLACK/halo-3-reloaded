// interfacelibxbox/c_gui_widget.obj: from the records 0x1981e8 0x482a48 0x482ad8 0x483540 0x485ee8 0x485fb0 0x489570 0x489610 0x4896b0 0x489738 0x489840 0x4898b8 0x4898c0 0x489948 0x489a40 0x489af0 0x489b58 0x489ba8 0x489bf8 0x489f08 0x48a150 0x48a288 0x48a3b0 0x48a410 0x48a510 0x48a580 0x48a608 0x48a6d8 0x48a820 0x48ac58 0x48acd0 0x48ade8 0x48ae38 0x48aeb8 0x48af38 0x48af88 0x48afd8 0x48b028 0x48b098 0x48b228 0x48b298 0x48b310 0x48b390 0x48b420 0x48b540 0x48b648 0x48b6d0 0x48b738 0x48b7a0 0x48b808 0x48b870 0x48b8d8 0x48b9f8 0x48baf0 0x48bb58 0x48bbc0 0x48bc60 0x48bce8 0x48bd90 0x48bdc8 0x48bdf8 0x48be98 0x48bf08 0x48bfa0 0x48c0c8 0x48c120 0x48c178 0x48c1e8 0x48c258 0x48c2c8 0x48c890 0x48c970 0x48cb08 0x48cc38 0x48ce38 0x48cf68 0x48d128 0x48d4c0 0x48d528 0x48d538 0x48d6c0 0x48d7b8 0x48d940 0x48da38 0x48dbe8 0x48dbf0 0x48dd88 0x48de58 0x48df28 0x48e050 0x48e0a8 0x48e160 0x4ae6d8 0x4e32e0 0x4e4c10 0x4e7d38 0x4e87a0 0x57f558
// @flags /TP /O2 /Oc
#include "interface/gui_widget_tree.h"
#include "interface/gui_list_widget_queries.h"
#include "interface/user_interface_clock.h"
#include "text/font_cache_lock.h"
#include "text/font_id_types.h"
#include "interface/gui_widget.h"
#include "interface/gui_data.h"
#include "interface/c_gui_screen_widget.h"
#include "interface/c_gui_list_widget.h"
#if !defined(_XBOX) || defined(__clang__)
#include "game/extended_player_colors.h"
#include "interface/gui_screens/start_menu/start_menu_string_ids.h"
#endif
#include "interface/gui_screens/start_menu/start_menu_pane_screen_widget.h"
#include "interface/gui_screens/start_menu/panes/hq_service_record/gui_start_menu_hq_service_record.h"
#include "interface/core_widget_definition.h"
#include "interface/bitmap_widget_definition.h"
#include "math/real_math_types.h"
#include <string.h>
#include "memory/static_arrays.h"
#include "tag_files/tag_groups.h"
#include "cseries/cseries.h"
#include "tag_files/string_ids.h"
#include "interface/gui_screens/start_menu/start_menu_string_ids.h"
#include "game/game_time_types.h"
#include "shell/shell.h"
// @address 0x4a18b8 ?get_ambient_state@c_gui_widget@@MAA?AW4e_animation_state@@XZ
// @address 0x4a0e28 ?get_element_handle@c_gui_widget@@UAAJXZ
// @address 0x4a0e78 ?get_datasource_index@c_gui_widget@@UAAJXZ
// @address 0x4a0b90 ?set_enabled@c_gui_widget@@UAAX_N@Z
// @address 0x4a2ab8 ?get_unprojected_bounds@c_gui_widget@@QAAPATgui_real_rectangle2d@@PAT2@_N11@Z
// @address 0x4a2bd8 ?get_container_current_bounds@c_gui_widget@@UAAPATreal_rectangle2d@@PAT2@@Z
// @address 0x4a2f70 ?should_render@c_gui_widget@@UAA_NPA_N@Z
// @address 0x4a2fd8 ?within_focus_chain@c_gui_widget@@UAA_NXZ
// @address 0x4a2cd0 ?handle_tab@c_gui_widget@@UAA_NPBVc_controller_input_message@@@Z
// @address 0x4a2d38 ?handle_alt_tab@c_gui_widget@@UAA_NPBVc_controller_input_message@@@Z
// @address 0x4a2208 ?set_animated_state_baseline@c_gui_widget@@UAAXPAUs_animation_transform@@@Z
#include <ppcintrinsics.h>
#include <stdlib.h>
#include <math.h>
#include "cseries/crt_xdk.h"
#include "interface/user_interface_memory.h"
#include "text/unicode.h"
#include "interface/interface_constants.h"
#if !defined(_XBOX) || defined(__clang__)
#include "rasterizer/rasterizer_main.h"
#include "rasterizer/rasterizer_video_mode_types.h"
#endif
#include "interface/user_interface_text.h"
#include "interface/user_interface_text_parser.h"
#include "interface/c_gui_bitmap_widget.h"
#include "interface/gui_screens/scoreboard/gui_screen_scoreboard.h"
#include "interface/c_gui_list_item_widget.h"
#include "interface/gui_model_widget_types.h"
#include "interface/controller_types.h"
#include "interface/controller_inline.h"
#include "cseries/bit_operations.h"
#include "interface/c_gui_group_widget.h"
#include "interface/c_gui_button_key_widget.h"
#include "interface/gui_widget_types.h"
#include "interface/c_gui_widget.h"
// @address 0x57248 ??_7c_gui_model_widget@@6B@
// @address 0x4a91a8 ??_Ec_gui_model_widget@@UAAPAXI@Z
// @address 0x4f1b0 ??_7?$c_gui_sized_text_widget@$0EAA@@@6B@
// @address 0x4f258 ??_7?$c_gui_sized_text_widget@$0BAA@@@6B@
// @address 0x4f300 ??_7?$c_gui_sized_text_widget@$0DA@@@6B@
// @address 0x4a4ef8 ??_G?$c_gui_sized_text_widget@$0DA@@@UAAPAXI@Z
// @address 0x56d90 ??_7c_gui_group_widget@@6B@
// @address 0x56e18 ??_7c_gui_button_key_widget@@6B@
// @address 0x11bccf8 ?frame_period@?1??c_gui_widget_verify_animation_period@@YA_NJ@Z@4MB
#include "interface/list_widget_definition.h"
#include "math/function_definitions.h"
#include "text/font_cache_types.h"
#include "text/draw_string_types.h"
#include "interface/text_widget_definition.h"
#include "interface/runtime_text_widget_definition.h"
#include "interface/c_gui_text_widget.h"
#include "interface/c_gui_list_item_widget.h"
#include "interface/user_interface_messages.h"
#include "interface/gui_screens/gui_screen_in_progress.h"
#include <new>
#include "interface/gui_custom_bitmap_widget.h"
#include "interface/user_interface_text_render.h"
#include "math/real_constant_pool_access.h"
#include "math/real_math_constants.h"
#include "interface/user_interface_text_types.h"
#include "interface/user_interface_message_inlines.h"
#include "math/integer_math_templates.h"
#include "interface/user_interface_shared_constants.h"
#include "interface/gui_widget_keyframes.h"
#include "rasterizer/rasterizer.h"
struct s_gui_skin_definition {
    long pad0;
    s_tag_block text_blocks;
    s_tag_block bitmap_blocks;
};

class c_font_cache_base;

class c_font_cache_base;
class c_gui_text_widget;
class c_gui_button_key_widget;
class c_controller_input_message;
struct s_group_widget_definition;
struct s_button_key_definition;
struct s_model_widget_block;


template<long k_maximum_count> class c_sized_user_interface_text : public c_user_interface_text {
public:
    c_sized_user_interface_text();
    virtual void set_string(const wchar_t *string, bool parse, long parameter);
    virtual const wchar_t *get_string() { return m_string.get_string(); }
    virtual void update(long user_index);
    c_static_wchar_string<k_maximum_count> m_string;
    c_static_wchar_string<k_maximum_count> m_text;
};

template<long k_maximum_count> class c_gui_sized_text_widget : public c_gui_text_widget {
public:
    virtual unsigned int get_text_buffer_size() const { return k_maximum_count; }
private:
    virtual c_user_interface_text *get_text_internal() { return &m_text; }
    c_sized_user_interface_text<k_maximum_count> m_text;
};



struct s_widget_animation_definition
{
    long name;
    long flags;
    s_tag_reference color_animation;
    s_tag_reference position_animation;
    s_tag_reference rotation_animation;
    s_tag_reference scale_animation;
    s_tag_reference texture_coordinate_animation;
    s_tag_reference sprite_animation;
    s_tag_reference font_animation;
};

struct s_keyframe_block_base
{
    long time_offset_milliseconds;
    short anchoring;
};

struct s_widget_component_animation_definition
{
    long flags;
    long keyframe_count;
    TAG_POINTER(const char) keyframes;
    long keyframes_definition;
    c_function_definition default_transition_function;

    __forceinline const s_keyframe_block_base *get_keyframe(long index, long keyframe_block_element_stride) const
    {
        return (index >= 0 && index < keyframe_count) ? (const s_keyframe_block_base *)(keyframes + index * keyframe_block_element_stride) : NULL;
    }
};



inline bool c_gui_widget::should_render(bool *add_to_render_list)
{
    e_gui_widget_type type = m_type;
    bool visible = m_visible;
    if (add_to_render_list)
        *add_to_render_list = type == _gui_text || type == _gui_bitmap || type == _gui_model;
    return visible;
}
// @address 0x49c140 ?user_interface_malloc_tracked@@YAPAXIPBDJ@Z
// @address 0x5000a8 ??0c_gui_bitmap_widget@@QAA@XZ
// @address 0x4a9128 ??0c_gui_custom_bitmap_widget@@QAA@XZ



extern "C" {
 
 
 
}
// @address 0x4a5340 ??0s_core_widget_definition@@QAA@XZ
#if defined(_XBOX) && !defined(__clang__)
inline s_core_widget_definition::s_core_widget_definition() : flags(0), widget_identifier(0), scaled_anchoring(0), render_depth_bias(0), bounds()
#else
s_core_widget_definition::s_core_widget_definition() : flags(0), widget_identifier(0), scaled_anchoring(_anchor_UNUSED), render_depth_bias(0), bounds()
#endif
{
    rectangle2d zero = {0};
    for (long rectangle = 0; rectangle < 2; rectangle++)
        bounds[rectangle] = zero;
    animation_collection_reference = gui_widget_empty_tag_reference('wacd');
}
__forceinline s_text_widget_definition::s_text_widget_definition() : value_override_list(0), value_identifier(0), text_color_preset(0), font(_terminal_font), pad3a(0) {}
inline s_bitmap_widget_definition::s_bitmap_widget_definition() :
    bitmap_reference(), render_blend_mode(c_rasterizer::_alpha_blend_opaque), initial_sprite_sequence(0), initial_sprite_frame(0), pad52(0), value_override_list(0), value_identifier(0)
{
    bitmap_reference.index = -1;
    explicit_shader_reference.index = -1;
}
// @address 0x4a53e0 ??0s_text_widget_block@@QAA@XZ
// TU2 (12070): out of line (TU0 inlined it); the message-of-the-day screen builds text blocks too.
#if defined(_XBOX) && !defined(__clang__)
inline s_text_widget_block::s_text_widget_block()
#else
s_text_widget_block::s_text_widget_block()
#endif
{
    widget_template_reference = gui_widget_empty_tag_reference('txt3');
}
// @address 0x4a5288 ??0s_bitmap_widget_block@@QAA@XZ
#if defined(_XBOX) && !defined(__clang__)
inline s_bitmap_widget_block::s_bitmap_widget_block()
#else
s_bitmap_widget_block::s_bitmap_widget_block()
#endif
{
    widget_template_reference = gui_widget_empty_tag_reference('bmp3');
}






template<long k_maximum_count> long c_static_wchar_string<k_maximum_count>::length() const
{
    unsigned int length;

    for (length = 0; length < k_maximum_count; length++) {
        if (m_string[length] == 0)
            break;
    }
    return length;
}
template long c_static_wchar_string<256>::length() const;

static __forceinline bool c_gui_widget_robust_values_consistent(void *const *values)
{
    return values[0] == values[1] && values[0] == values[2];
}

static __forceinline void c_gui_widget_robust_pointer_store(c_robust_void_pointer *pointer, void *value)
{
    do {
        pointer->m_value[0] = value;
        pointer->m_value[1] = value;
        pointer->m_value[2] = value;
    } while (!pointer->internally_consistent());
}

// @address 0x499d20 ?get_corrected_value@c_robust_void_pointer@@QAAPAXXZ
void *c_robust_void_pointer::get_corrected_value()
{
    if (!c_gui_widget_robust_values_consistent(m_value))
        c_gui_widget_robust_pointer_store(this, robust_pointer_resolve_majority_value(m_value));
    return m_value[0];
}

// @address 0x499db0 ?internally_consistent@c_robust_void_pointer@@QBA_NXZ
bool c_robust_void_pointer::internally_consistent() const
{
    return c_gui_widget_robust_values_consistent(m_value);
}




// @tu0-address 0x483540 ?apply_initial_state@c_load_in_progress_mini_screen_message@@UBAXPAVc_gui_screen_widget@@@Z
void c_load_in_progress_mini_screen_message::apply_initial_state(c_gui_screen_widget *screen_widget) const
{
    c_gui_screen_in_progress *in_progress_screen = static_cast<c_gui_screen_in_progress *>(screen_widget);

    long title = m_title;
    long msg = m_message;

    in_progress_screen->m_title = title;
    in_progress_screen->m_message = msg;
    if (!m_blocking)
        in_progress_screen->m_responds_to_controller_events = false;
    in_progress_screen->m_loaded_manually = m_loaded_manually;
    gui_widget_set_use_alternate_ambient_state(screen_widget, m_error_state);
}

static __forceinline void c_gui_widget_offset_real_rectangle2d(real_rectangle2d *rectangle, float dx, float dy)
{
    rectangle->x0 += dx;
    rectangle->y0 += dy;
    rectangle->x1 += dx;
    rectangle->y1 += dy;
}

__forceinline void c_gui_widget::apply_relative_positioning(real_rectangle2d *bounds, const real_rectangle2d *parent_bounds)
{
    if (parent_bounds)
        c_gui_widget_offset_real_rectangle2d(bounds, parent_bounds->x0, parent_bounds->y0);
}


// @address 0x49d280 ?update@c_gui_screen_widget@@UAAXK@Z
void c_gui_screen_widget::update(unsigned long current_milliseconds)
{
    c_gui_widget *widget = this;
    widget->c_gui_widget::update(current_milliseconds);
    e_controller_index driving_controller = widget->get_driving_controller();
    if (driving_controller != k_no_controller && driving_controller != k_any_controller &&
        !controller_get(driving_controller)->in_use())
        static_cast<c_gui_screen_widget *>(widget)->transition_out_with_transition_type(_transition_out_normal, _screen_transition_type_normal);
}

// @address 0x4a0840 ??0c_gui_widget@@QAA@W4e_gui_widget_type@@@Z
c_gui_widget::c_gui_widget(e_gui_widget_type type) :
    m_type(type), m_visible(true), m_enabled(true), m_needs_disposal(false), m_use_alternate_ambient_state(false),
    m_parent(0), m_children(0), m_next(0), m_previous(0),
    m_flags(0), m_last_animated_milliseconds(0)
{
}

// 0x489610
void c_gui_widget::initialize()
{
    m_flags |= FLAG(_initializing_bit);

    s_runtime_core_widget_definition *definition = get_core_definition();
    real_rectangle2d bounds;
    get_current_bounds(&bounds);
    scale_and_position_rectangle_for_display_resolution(m_type, &bounds, (e_widget_anchoring)definition->scaled_anchoring);
    definition->runtime_bounds = bounds;
}

// @address 0x4a0980 ?post_initialize@c_gui_widget@@UAAXXZ
void c_gui_widget::post_initialize()
{
    for (c_gui_widget *child = get_children(); child != 0; child = child->get_next()) {
        if (child->m_type != _gui_screen)
            child->post_initialize();
    }
    m_flags &= ~(1ui64 << 4);
}


// @address 0x4a0a08 ?dispose@c_gui_widget@@UAAXXZ
void c_gui_widget::dispose()
{
    c_gui_screen_widget *screen = m_type == _gui_screen ? (c_gui_screen_widget *)this : get_parent_screen();
    if (screen != 0) {
    c_gui_widget *focused = screen->m_suppress_focus ? 0 : screen->m_current_focused_widget;
        if (focused == this) {
            for (c_gui_widget *ancestor = get_parent(); ancestor != 0; ancestor = ancestor->get_parent()) {
                if (ancestor->can_receive_focus()) {
                    screen->transfer_focus_without_animations(ancestor, true, true);
                    break;
                }
            }
        }
    }
    for (c_gui_widget *child = get_children(); child != 0; child = child->get_next()) {
        if (child->m_type != _gui_screen)
            child->dispose();
    }
}

// @address 0x4a0b10 ?set_visible@c_gui_widget@@QAAX_N@Z
void c_gui_widget::set_visible(bool visible)
{
    m_visible = visible;
    for (c_gui_widget *child = get_children(); child != 0; child = child->get_next()) {
        if (child->m_type != _gui_screen)
            child->set_visible(visible);
    }
}

// @address 0x4a0b88 ?get_enabled@c_gui_widget@@UBA_NXZ
bool c_gui_widget::get_enabled() const
{
    return m_enabled;
}

// March c_gui_widget.obj 0x8369c598 (/Od returns constant 0): the base string lookup never resolves.
// @address 0x1c3400 ?get_string_by_string_id@c_gui_widget@@UAA_NJPAV?$c_static_wchar_string@$0EAA@@@@Z
bool c_gui_widget::get_string_by_string_id(long string_identifier, c_static_wchar_string<1024> *buffer)
{
    return false;
}

// @address 0x4a0b90 ?set_enabled@c_gui_widget@@UAAX_N@Z
void c_gui_widget::set_enabled(bool enabled)
{
    m_enabled = enabled;
    for (c_gui_widget *child = get_children(); child != 0; child = child->get_next()) {
        if (child->m_type != _gui_screen)
            child->set_enabled(enabled);
    }
}

// @address 0x4a0c18 ?get_any_responding_controller@c_gui_widget@@QBA?AW4e_controller_index@@XZ
e_controller_index c_gui_widget::get_any_responding_controller() const
{
    long controller_mask = get_controller_mask();
    if ((controller_mask & FLAG(_responds_to_controller0_bit)) && controller_get(_controller0)->in_use())
        return _controller0;
    if ((controller_mask & FLAG(_responds_to_controller1_bit)) && controller_get(_controller1)->in_use())
        return _controller1;
    if ((controller_mask & FLAG(_responds_to_controller2_bit)) && controller_get(_controller2)->in_use())
        return _controller2;
    if ((controller_mask & FLAG(_responds_to_controller3_bit)) && controller_get(_controller3)->in_use())
        return _controller3;
    if (controller_mask & FLAG(_responds_to_controller0_bit))
        return _controller0;
    if (controller_mask & FLAG(_responds_to_controller1_bit))
        return _controller1;
    if (controller_mask & FLAG(_responds_to_controller2_bit))
        return _controller2;
    if (controller_mask & FLAG(_responds_to_controller3_bit))
        return _controller3;
    return _controller0;
}


// 0x489b58
long c_gui_widget::get_element_handle()
{
    c_gui_widget *list_item = gui_widget_get_parent_list_item(this);
    if (list_item != 0)
        return list_item->get_element_handle();
    return -1;
}

// 0x489ba8
long c_gui_widget::get_datasource_index()
{
    c_gui_widget *list = gui_widget_get_parent_list(this);
    if (list != 0)
        return list->get_datasource_index();
    return -1;
}

// 0x489bf8
static __forceinline unsigned long c_gui_widget_count_driving_bits(long value)
{
    unsigned long bits = value;
    bits = ((bits >> 1) & 0x55555555) + (bits & 0x55555555);
    bits = ((bits >> 2) & 0x33333333) + (bits & 0x33333333);
    bits = ((bits >> 4) & 0x0f0f0f0f) + (bits & 0x0f0f0f0f);
    bits = ((bits >> 8) & 0x00ff00ff) + (bits & 0x00ff00ff);
    bits = (bits >> 16) + (bits & 0xffff);
    return bits;
}

// @address 0x4a0d10 ?get_driving_controller@c_gui_widget@@QBA?AW4e_controller_index@@XZ
e_controller_index c_gui_widget::get_driving_controller() const
{
    e_controller_index result = k_no_controller;
    long controller_count = c_gui_widget_count_driving_bits(get_controller_mask());
    if (controller_count == 1)
        result = get_any_responding_controller();
    else if (controller_count == 4)
        result = k_any_controller;
    return result;
}

// @address 0x4a0dc0 ?controller_can_drive@c_gui_widget@@QAA_NW4e_controller_index@@@Z
bool c_gui_widget::controller_can_drive(e_controller_index controller_index)
{
    return controller_index == k_any_controller || get_driving_controller() == k_any_controller || get_driving_controller() == controller_index;
}

void c_gui_widget::add_definition_fields(e_gui_widget_type widget_type, const s_core_widget_definition *source_definition,
    s_runtime_core_widget_definition *dest_definition, const real_rectangle2d *parent_bounds, bool was_templated)
{
    e_authored_ui_aspect_ratio aspect_ratio = interface_get_closest_authored_ui_aspect_ratio();

    dest_definition->flags = (source_definition->flags & FLAG(s_core_widget_definition::_override_flags_field_bit)) ? source_definition->flags : dest_definition->flags | source_definition->flags;
    if (source_definition->widget_identifier != _string_id_empty_string && source_definition->widget_identifier != -1)
        dest_definition->widget_identifier = source_definition->widget_identifier;
    if (source_definition->scaled_anchoring >= 0 && source_definition->scaled_anchoring < k_number_of_widget_anchor_settings && source_definition->scaled_anchoring != _anchor_UNUSED)
        dest_definition->scaled_anchoring = source_definition->scaled_anchoring;
    if (source_definition->render_depth_bias != 0)
        dest_definition->render_depth_bias = source_definition->render_depth_bias;

    bool relative_positioning = widget_type != _gui_screen;
    rectangle2d zero_rectangle = {0};
    real_rectangle2d zero_bounds = {0};
    real_rectangle2d bounds = {0};
    if (memcmp(&zero_rectangle, &source_definition->bounds[aspect_ratio], sizeof(rectangle2d)) != 0)
    {
        bounds.x0 = (float)source_definition->bounds[aspect_ratio].x0;
        bounds.x1 = (float)source_definition->bounds[aspect_ratio].x1;
        bounds.y0 = (float)source_definition->bounds[aspect_ratio].y0;
        bounds.y1 = (float)source_definition->bounds[aspect_ratio].y1;
    }
    else
    {
        real_vector2d scaling = interface_get_authoring_aspect_conversion_scaling(aspect_ratio);
        bounds.x0 = (float)source_definition->bounds[0].x0;
        bounds.x1 = (float)source_definition->bounds[0].x1;
        bounds.y0 = (float)source_definition->bounds[0].y0;
        bounds.y1 = (float)source_definition->bounds[0].y1;
        bounds.x0 *= scaling.i;
        bounds.x1 *= scaling.i;
        bounds.y0 *= scaling.j;
        bounds.y1 *= scaling.j;
    }

    if (!was_templated || memcmp(&zero_bounds, &bounds, sizeof(real_rectangle2d)) != 0)
    {
        if (relative_positioning)
            apply_relative_positioning(&bounds, parent_bounds);
        dest_definition->runtime_bounds = bounds;
        dest_definition->authored_bounds = bounds;
    }

    if (source_definition->animation_collection_reference.index != -1 && source_definition->animation_collection_reference.index != 0)
        dest_definition->animation_collection_reference_index = source_definition->animation_collection_reference.index;
}

// @address 0x4a11d8 ?create_and_add_children_from_skin_definition@c_gui_widget@@QAAXPBUs_gui_skin_definition@@JF@Z
void c_gui_widget::create_and_add_children_from_skin_definition(const s_gui_skin_definition *skin_definition, long override_animation_collection_reference_index, short render_depth_bias)
{
    for (long text_widget_index = 0; text_widget_index < skin_definition->text_blocks.count; text_widget_index++)
    {
        const s_text_widget_block *text_widget_block = &((const s_text_widget_block *)skin_definition->text_blocks.address)[text_widget_index];
        s_text_widget_block text_widget_block_copy;
        if ((text_widget_block->override_definition.core.flags & FLAG(s_text_widget_definition::_allow_list_item_to_override_animation_skin)) &&
            (override_animation_collection_reference_index != -1 || render_depth_bias != 0))
        {
            memcpy(&text_widget_block_copy, text_widget_block, sizeof(s_text_widget_block));
            text_widget_block = &text_widget_block_copy;
            if (override_animation_collection_reference_index != -1)
                text_widget_block_copy.override_definition.core.animation_collection_reference.index = override_animation_collection_reference_index;
            if (render_depth_bias != 0)
                text_widget_block_copy.override_definition.core.render_depth_bias = render_depth_bias;
        }
        create_and_add_child_text_widget(text_widget_block);
    }

    for (long bitmap_widget_index = 0; bitmap_widget_index < skin_definition->bitmap_blocks.count; bitmap_widget_index++)
    {
        const s_bitmap_widget_block *bitmap_widget_block = &((const s_bitmap_widget_block *)skin_definition->bitmap_blocks.address)[bitmap_widget_index];
        s_bitmap_widget_block bitmap_widget_block_copy;
        if ((bitmap_widget_block->override_definition.core.flags & FLAG(s_bitmap_widget_definition::_allow_list_item_to_override_animation_skin)) &&
            (override_animation_collection_reference_index != -1 || render_depth_bias != 0))
        {
            memcpy(&bitmap_widget_block_copy, bitmap_widget_block, sizeof(s_bitmap_widget_block));
            bitmap_widget_block = &bitmap_widget_block_copy;
            if (override_animation_collection_reference_index != -1)
                bitmap_widget_block_copy.override_definition.core.animation_collection_reference.index = override_animation_collection_reference_index;
            if (render_depth_bias != 0)
                bitmap_widget_block_copy.override_definition.core.render_depth_bias = render_depth_bias;
        }
        create_and_add_child_bitmap_widget(bitmap_widget_block);
    }
}

// 0x48a150
c_gui_text_widget *c_gui_widget::create_and_add_child_text_widget(const s_text_widget_block *text_widget_block)
{
    s_runtime_text_widget_definition text_widget_definition;
    real_rectangle2d parent_bounds;
    get_parent()->get_authored_bounds(&parent_bounds);

    bool was_templated = false;
    if (text_widget_block->widget_template_reference.index != -1)
    {
        const s_text_widget_definition *template_definition = (const s_text_widget_definition *)tag_get(
            'txt3', text_widget_block->widget_template_reference.index);
        c_gui_text_widget::add_definition_fields(template_definition, &text_widget_definition, &parent_bounds, was_templated);
        was_templated = true;
    }
    c_gui_text_widget::add_definition_fields(&text_widget_block->override_definition, &text_widget_definition, &parent_bounds, was_templated);

    c_gui_text_widget *text_widget = create_text_widget(&text_widget_definition);
    if (text_widget)
    {
        gui_widget_add_child_widget(this, text_widget);
        text_widget->initialize(text_widget_block);
    }
    return text_widget;
}





// @address 0x4c64b0 ?create_bitmap_widget@c_gui_start_menu_hq_service_record@@UAAPAVc_gui_bitmap_widget@@PBUs_runtime_bitmap_widget_definition@@@Z
c_gui_bitmap_widget *c_gui_start_menu_hq_service_record::create_bitmap_widget(const s_runtime_bitmap_widget_definition *definition)
{
    if (definition->widget_identifier == _string_id_gui__flavor_image)
    {
        void *memory = user_interface_malloc_tracked(sizeof(c_gui_custom_bitmap_widget), 0, 0);
        if (memory != 0)
            return new(memory) c_gui_custom_bitmap_widget();
    }
    else
    {
        void *memory = user_interface_malloc_tracked(sizeof(c_gui_bitmap_widget), 0, 0);
        if (memory != 0)
            return new(memory) c_gui_bitmap_widget();
    }
    return 0;
}

// @address 0x4a1fc8 ?create_bitmap_widget@c_gui_widget@@UAAPAVc_gui_bitmap_widget@@PBUs_runtime_bitmap_widget_definition@@@Z
c_gui_bitmap_widget *c_gui_widget::create_bitmap_widget(const s_runtime_bitmap_widget_definition *definition)
{
    void *memory = user_interface_malloc_tracked(sizeof(c_gui_bitmap_widget), 0, 0);
    return memory ? new(memory) c_gui_bitmap_widget : 0;
}



// @address 0x4a2018 ?create_group_widget@c_gui_widget@@UAAPAVc_gui_group_widget@@PBUs_group_widget_definition@@@Z
c_gui_group_widget *c_gui_widget::create_group_widget(const s_group_widget_definition *definition)
{
    void *memory = user_interface_malloc_tracked(sizeof(c_gui_group_widget), 0, 0);
    if (memory)
    {
        return new(memory) c_gui_group_widget;
    }
    return 0;
}



// @address 0x4a2098 ?create_button_key_widget@c_gui_widget@@UAAPAVc_gui_button_key_widget@@PBUs_button_key_definition@@@Z
c_gui_button_key_widget *c_gui_widget::create_button_key_widget(const s_button_key_definition *definition)
{
    void *memory = user_interface_malloc_tracked(sizeof(c_gui_button_key_widget), 0, 0);
    if (memory)
    {
        return new(memory) c_gui_button_key_widget;
    }
    return 0;
}

// @address 0x4a2118 ?create_list_widget@c_gui_widget@@UAAPAVc_gui_list_widget@@PBUs_list_widget_block@@@Z
c_gui_list_widget *c_gui_widget::create_list_widget(const s_list_widget_block *definition)
{
    void *memory = user_interface_malloc_tracked(sizeof(c_gui_list_widget), 0, 0);
    return memory ? new(memory) c_gui_list_widget : 0;
}

// @address 0x4a2168 ?create_list_item_widget@c_gui_widget@@UAAPAVc_gui_list_item_widget@@PBUs_list_item_widget_block@@@Z
c_gui_list_item_widget *c_gui_widget::create_list_item_widget(const s_list_item_widget_block *definition)
{
    void *memory = user_interface_malloc_tracked(sizeof(c_gui_list_item_widget), 0, 0);
    return memory ? new(memory) c_gui_list_item_widget : 0;
}


// @address 0x4a21b8 ?create_model_widget@c_gui_widget@@UAAPAVc_gui_model_widget@@PBUs_model_widget_block@@@Z
c_gui_model_widget *c_gui_widget::create_model_widget(const s_model_widget_block *definition)
{
    void *memory = user_interface_malloc_tracked(sizeof(c_gui_model_widget), 0, 0);
    return memory ? new(memory) c_gui_model_widget : 0;
}

// 0x48a288
c_gui_bitmap_widget *c_gui_widget::create_and_add_child_bitmap_widget(const s_bitmap_widget_block *bitmap_widget_block)
{
    s_runtime_bitmap_widget_definition bitmap_widget_definition;
    real_rectangle2d parent_bounds;
    get_parent()->get_authored_bounds(&parent_bounds);

    bool was_templated = false;
    if (bitmap_widget_block->widget_template_reference.index != -1)
    {
        const s_bitmap_widget_definition *template_definition = (const s_bitmap_widget_definition *)tag_get(
            'bmp3', bitmap_widget_block->widget_template_reference.index);
        c_gui_bitmap_widget::add_definition_fields(template_definition, &bitmap_widget_definition, &parent_bounds, was_templated);
        was_templated = true;
    }
    c_gui_bitmap_widget::add_definition_fields(&bitmap_widget_block->override_definition, &bitmap_widget_definition, &parent_bounds, was_templated);

    c_gui_bitmap_widget *bitmap_widget = create_bitmap_widget(&bitmap_widget_definition);
    if (bitmap_widget)
    {
        gui_widget_add_child_widget(this, bitmap_widget);
        bitmap_widget->initialize(bitmap_widget_block);
    }
    return bitmap_widget;
}

// @address 0x4a1590 gui_widget_create_and_add_child_list_widget
extern "C" c_gui_widget *gui_widget_create_and_add_child_list_widget(c_gui_widget *parent, const void *list_widget_block)
{
    c_gui_widget *child = parent->create_list_widget((const s_list_widget_block *)list_widget_block);
    if (child) {
        gui_widget_add_child_widget(parent, child);
        ((c_gui_bitmap_widget *)child)->initialize((const s_bitmap_widget_block *)list_widget_block);
    }
    return child;
}

// @address 0x4a15f0 ?create_and_add_child_list_item_widgets@c_gui_widget@@QAAXPBUs_tag_block@@J@Z
void c_gui_widget::create_and_add_child_list_item_widgets(const s_tag_block *list_items_block, long gui_skin_tag_index)
{
    if (gui_skin_tag_index != -1)
    {
        const s_gui_skin_definition *gui_skin = (const s_gui_skin_definition *)tag_get('skn3', gui_skin_tag_index);
#if !defined(_XBOX) || defined(__clang__)
        long count = list_items_block->count;
        const s_list_item_widget_block *items = (const s_list_item_widget_block *)list_items_block->address;
        // Grid navigation requires complete rows.
        if (count == k_retail_swatch_rows * k_swatch_columns && items[0].core.widget_identifier == _string_id_gui__color_swatch_focus &&
            get_type() == _gui_list && ((c_gui_list_widget *)this)->m_definition.rows == k_retail_swatch_rows &&
            port_config_extended_colors()) {
            ((c_gui_list_widget *)this)->m_definition.rows++;
            count += k_swatch_columns;
        }
        for (long list_item_index = 0; list_item_index < count; list_item_index++)
        {
            const s_list_item_widget_block *list_item_block;
            s_list_item_widget_block extra;
            if (count != list_items_block->count) {
                extra = items[list_item_index % k_swatch_columns];
                extra.core.bounds[0].y0 += (list_item_index / k_swatch_columns) * k_extended_swatch_pitch;
                list_item_block = &extra;
            } else {
                list_item_block = &items[list_item_index];
            }
#else
        for (long list_item_index = 0; list_item_index < list_items_block->count; list_item_index++)
        {
            const s_list_item_widget_block *list_item_block = &((const s_list_item_widget_block *)list_items_block->address)[list_item_index];
#endif
            c_gui_screen_widget *parent_screen = get_parent_screen();
            c_gui_list_item_widget *list_item_widget = parent_screen ?
                parent_screen->create_list_item_widget(list_item_block) :
                create_list_item_widget(list_item_block);
            if (!list_item_widget)
                break;

            gui_widget_add_child_widget(this, list_item_widget);
            list_item_widget->m_list_item_index = list_item_index;
            list_item_widget->initialize(list_item_block);
            list_item_widget->create_and_add_children_from_skin_definition(gui_skin,
                list_item_widget->m_definition.animation_collection_reference_index,
                (short)list_item_widget->get_core_definition()->render_depth_bias);
        }
    }
}

// @address 0x4a16f0 ?update@c_gui_widget@@UAAXK@Z
void c_gui_widget::update(unsigned long current_milliseconds)
{
    c_gui_widget *child = get_children();
    while (child != 0) {
        c_gui_widget *next = child->get_next();
        if (child != 0 && child->m_type != _gui_screen)
            child->update(current_milliseconds);
        child = next;
    }
}

// @address 0x4a1760 ?update_render_state@c_gui_widget@@UAAXK@Z
void c_gui_widget::update_render_state(unsigned long current_milliseconds)
{
    if (m_visible) {
        for (c_gui_widget *child = get_children(); child; child = child->get_next()) {
            if (child->m_type != _gui_screen)
                child->update_render_state(current_milliseconds);
        }
    }
}

// @address 0x4a17e8 ?update_animation@c_gui_widget@@QAAXK@Z
void c_gui_widget::update_animation(unsigned long current_milliseconds)
{
    for (c_gui_widget *child = get_children(); child != 0; child = child->get_next()) {
        if (child->m_type != _gui_screen)
            child->update_animation(current_milliseconds);
    }
    animate(current_milliseconds);
    if (can_be_disposed() && can_all_children_be_disposed()) {
        if (m_type == _gui_group || m_type == _gui_button_key) {
            c_gui_group_widget *group = static_cast<c_gui_group_widget *>(this);
            group->m_dispose_as_display_group = true;
        } else if (m_type == _gui_list) {
            c_gui_list_widget *list = (c_gui_list_widget *)this;
            if (list->m_is_submenu)
                list->m_is_submenu_needs_disposal = true;
        }
    }
}


// 0x48a6d8 ?get_ambient_state@c_gui_widget@@MAA?AW4e_animation_state@@XZ
e_animation_state c_gui_widget::get_ambient_state()
{
    c_gui_list_widget *list = gui_widget_get_parent_list(this);
    if (list != 0 && list->m_submenu_item != 0) {
        int state = (within_focus_chain() == 0) + 28;
        if (state != -1)
            return (e_animation_state)state;
    }

    bool selected = within_focus_chain();
    if (!selected && m_type != _gui_list && list != 0 && (bool)(_rotl(list->m_definition.flags, 32 - s_list_widget_definition::_list_selection_visible_without_focus_bit) & 1)) {
        c_gui_widget *list_item = m_type == _gui_list_item ? this : (c_gui_widget *)gui_widget_get_parent_list_item(this);
        if (list_item != 0) {
            long focused = list->m_focused_item_index;
            long scroll = list->m_scroll_position;
            long item_index = ((c_gui_list_item_widget *)list_item)->get_list_item_index();
            selected = focused - scroll == item_index;
        }
    }

    if (get_enabled()) {
        if (m_use_alternate_ambient_state != 0)
            return (e_animation_state)((selected == 0) + 4);
        return (e_animation_state)(selected == 0);
    }
    return (e_animation_state)((selected == 0) + 2);
}

// 0x48a820
void c_gui_widget::animate(unsigned long current_milliseconds)
{
    bool ambient_animated = false;
    bool focus_animated = false;
    const __int64 ambient_states = 0x3c0000ffi64 << 6;
    const __int64 focus_states = 0x33fcfi64 << 14;
    const unsigned __int64 transient_states = 0x300c003f;

    calculate_authoring_to_target_dimensions_scaling();
    real_vector2d aspect_ratio_scale = g_interface_authoring_to_target_dimensions_scaling;

    m_animated_state.state_flags &= ~transient_states;
    m_last_animated_milliseconds = current_milliseconds;
    set_animated_state_baseline(&m_animated_state);

    unsigned __int64 animation_state_flags = m_animated_state.state_flags;
    if (animation_state_flags & ambient_states)
    {
        for (long state_index = 0; state_index < k_number_of_animation_states; state_index++)
        {
            __int64 state_bit = 1i64 << state_index;
            if ((state_bit & ambient_states) && (state_bit & animation_state_flags))
            {
                e_animation_state animation_state = (e_animation_state)state_index;
                unsigned long start_time = get_animation_state_timer(animation_state);
                const s_widget_animation_definition *animation_definition = get_widget_animation_definition(animation_state);
                bool finished = false;
                gui_widget_calculate_animation_transform(this, animation_state, start_time, current_milliseconds, animation_definition,
                    &m_animated_state, &aspect_ratio_scale, false, false, &finished);
                ambient_animated = true;
                if (finished)
                {
                    switch (state_index)
                    {
                    case _transition_from_screen:
                    case _transition_back_from_screen:
                    case _cycle_out_previous_screen:
                    case _cycle_out_next_screen:
                    case _custom_screen_transition_out0:
                    case _custom_screen_transition_out1:
                        finished = false;
                        m_needs_disposal = true;
                        break;
                    }
                    if (!finished)
                        m_animated_state.state_flags |= 1ui64 << state_index;
                    else
                        m_animated_state.state_flags &= ~(1ui64 << state_index);
                }
                break;
            }
        }
    }
    else
    {
        c_gui_screen_widget *parent_screen = get_parent_screen();
        if (parent_screen && parent_screen != this && (parent_screen->m_name == _string_id_gui__scoreboard || parent_screen->m_name == _string_id_gui__scoreboard_half))
            m_needs_disposal = parent_screen->m_needs_disposal;
    }

    s_animation_transform saved_state = m_animated_state;
    if (m_animated_state.state_flags & focus_states)
    {
        for (long state_index = 0; state_index < k_number_of_animation_states; state_index++)
        {
            __int64 state_bit = 1i64 << state_index;
            if ((state_bit & focus_states) && (state_bit & m_animated_state.state_flags))
            {
                e_animation_state animation_state = (e_animation_state)state_index;
                unsigned long start_time = get_animation_state_timer(animation_state);
                const s_widget_animation_definition *animation_definition = get_widget_animation_definition(animation_state);
                bool finished = false;
                gui_widget_calculate_animation_transform(this, animation_state, start_time, current_milliseconds, animation_definition,
                    &m_animated_state, &aspect_ratio_scale, false, ambient_animated, &finished);
                focus_animated = true;
                bool done = finished;
                if (done)
                {
                    if (state_index == _list_display_group_transition_out || state_index == _unload_as_submenu)
                    {
                        done = false;
                        m_needs_disposal = true;
                    }
                    if (!done)
                        m_animated_state.state_flags |= state_bit;
                    else
                        m_animated_state.state_flags &= ~state_bit;
                    if (!done)
                        saved_state.state_flags |= 1i64 << state_index;
                    else
                        saved_state.state_flags &= ~state_bit;
                }
                saved_state.timer_ambient_start = 0;
                m_animated_state.timer_ambient_start = 0;
            }
        }
    }

    if (!(m_animated_state.state_flags & focus_states))
    {
        unsigned long start_time = m_animated_state.timer_ambient_start;
        e_animation_state ambient_state = get_ambient_state();
        const s_widget_animation_definition *animation_definition = get_widget_animation_definition(ambient_state);
        bool finished = false;
        if (focus_animated)
            m_animated_state = saved_state;
        if (!m_animated_state.timer_ambient_start)
            m_animated_state.timer_ambient_start = current_milliseconds;
        gui_widget_calculate_animation_transform(this, ambient_state, start_time, current_milliseconds, animation_definition, &m_animated_state,
            &aspect_ratio_scale, false, ambient_animated, &finished);
        m_animated_state.state_flags |= 1ui64 << ambient_state;
    }
}

// @address 0x4a1e38 ?animate_recursively@c_gui_widget@@IAAXK@Z
void c_gui_widget::animate_recursively(unsigned long current_milliseconds)
{
    animate(current_milliseconds);
    for (c_gui_widget *child = get_children(); child != 0; child = child->get_next()) {
        if (child->m_type != _gui_screen)
            child->animate_recursively(current_milliseconds);
    }
}



static __forceinline float c_gui_widget_get_rendered_depth(c_gui_widget *widget)
{
    return widget->get_animated_state()->position.z;
}

// @address 0x4a2600 ?assemble_render_data@c_gui_widget@@UAAXPAUs_gui_widget_render_data@@PBTrectangle2d@@W4e_controller_index@@_N33@Z
void c_gui_widget::assemble_render_data(s_gui_widget_render_data *render_data, const rectangle2d *window_bounds,
    e_controller_index local_controller_index, bool apply_translation, bool apply_scale, bool apply_rotation)
{
    s_gui_widget_render_data *layout = (s_gui_widget_render_data *)render_data;
    real_rectangle2d current_bounds;
    layout->type = m_type;
    get_current_bounds(&current_bounds);
    get_unprojected_bounds((gui_real_rectangle2d *)layout->vertex, apply_translation, apply_scale, apply_rotation);
    real_point2d *corner = layout->vertex;
    unsigned int remaining = 4;
    do {
        real_point3d point = { corner->x, corner->y, c_gui_widget_get_rendered_depth(this) };
        // match: 0x4a2600: pointer __restrict qualifier prevents alias reload
        real_point2d *__restrict out = corner;
        gui_real_rectangle2d::transform_real_point3d(&point, window_bounds);
        out->x = point.x;
        out->y = point.y;
        corner++;
    } while (--remaining != 0);
    layout->local_controller_index = local_controller_index;
    layout->flags = 0;

    bool screen_flag = false;
    c_gui_screen_widget *screen = get_parent_screen();
    while (screen) {
        c_gui_screen_widget *parent = screen->get_parent_screen();
        if (parent == screen) {
            screen_flag = screen->m_render_in_screenshot;
            break;
        }
        screen = parent;
    }
    if (screen_flag)
        layout->flags |= FLAG(s_gui_widget_render_data::_render_in_screenshot_bit);
    else
        layout->flags &= ~FLAG(s_gui_widget_render_data::_render_in_screenshot_bit);
}




// @address 0x4a2720 gui_widget_render
extern "C" void gui_widget_render(long user_index, const s_gui_widget_render_data *render_data, const rectangle2d *window_bounds, bool is_screenshot)
{
    bool render = true;
    bool render_in_screenshot = ((render_data->flags >> s_gui_widget_render_data::_render_in_screenshot_bit) & 1) != 0;
    if (is_screenshot && !render_in_screenshot)
        render = false;

    if (render) {
        switch (render_data->type) {
        case _gui_text:
            user_interface_text_render((const s_user_interface_text_render_data *)render_data, window_bounds);
            break;
        case _gui_bitmap:
            render_bitmap(static_cast<const s_gui_bitmap_widget_render_data *>(render_data), window_bounds);
            break;
        case _gui_model: {
            const s_gui_model_widget_render_data *model_render_data = static_cast<const s_gui_model_widget_render_data *>(render_data);
            s_gui_bitmap_widget_render_data bitmap_render_data;
            bitmap_render_data.type = _gui_bitmap;
            bitmap_render_data.projected_bounds = model_render_data->projected_bounds;
            bitmap_render_data.local_controller_index = model_render_data->local_controller_index;
            bitmap_render_data.argb_tint = model_render_data->argb_tint;
            bitmap_render_data.flags = FLAG(s_gui_widget_render_data::_render_texture_camera_bit);
            bitmap_render_data.texture_uv_offset.y = 0.0f;
            bitmap_render_data.texture_uv_offset.x = 0.0f;
            bitmap_render_data.frame_buffer_blend_function = c_rasterizer::_alpha_blend_alpha_blend;
            bitmap_render_data.explicit_shader_index = -1;
            render_bitmap(&bitmap_render_data, window_bounds);
            break;
        }
        }
    }
}

// @address 0x4a2278 ?start_animation_at_time@c_gui_widget@@QAAXW4e_animation_state@@K_N@Z
void c_gui_widget::start_animation_at_time(e_animation_state animation_state, unsigned long animation_start_time, bool recursive)
{
    struct s_time_field {
        unsigned __int64 match_state_mask;
        unsigned __int64 clear_state_mask;
        long *timer;
    };

    unsigned long time;
    if (animation_start_time == -1) {
        time = g_user_interface_globals.m_current_milliseconds.peek();
    } else {
        time = animation_start_time;
    }
    unsigned __int64 state_mask = 1ui64 << animation_state;
    unsigned __int64 flags = m_animated_state.state_flags;
    unsigned __int64 screen_mask = 0x3c0000ffui64 << 6;
    s_time_field fields[4] = {
        { 0x3c0000ffui64 << 6, 0x3c0000ffui64 << 6, &get_animated_state()->timer_screen_transition_start },
        { 0x33f03ui64 << 14, 0x33f03ui64 << 14, &get_animated_state()->timer_widget_transition_start },
        { 0x30000, 0x30000, &get_animated_state()->timer_focus_transfer_start },
        { 0x300000, 0x300000, &get_animated_state()->timer_list_item_indicator_activated_start },
    };
    for (unsigned int i = 0; i < 4; i++) {
        if ((state_mask & fields[i].match_state_mask) != 0) {
            flags &= ~fields[i].clear_state_mask;
            if (fields[i].match_state_mask == screen_mask && m_type != _gui_screen && get_parent_screen())
                *fields[i].timer = get_parent_screen()->get_animated_state()->timer_screen_transition_start;
            else
                *fields[i].timer = time;
        }
    }
    m_animated_state.state_flags = flags | state_mask;
    if (recursive) {
        for (c_gui_widget *child = get_children(); child != 0; child = child->get_next()) {
            if (child->m_type != _gui_screen)
                child->start_animation_at_time(animation_state, animation_start_time, recursive);
        }
    }
    animate(m_last_animated_milliseconds);
}

// @address 0x4a2408 ?set_full_animation_state@c_gui_widget@@QAAXPBUs_animation_transform@@_N@Z
void c_gui_widget::set_full_animation_state(const s_animation_transform *transform, bool recursive)
{
    m_animated_state = *transform;
    if (recursive) {
        for (c_gui_widget *child = get_children(); child != 0; child = child->get_next())
            child->set_full_animation_state(transform, recursive);
    }
}

// @address 0x4a2478 ?can_be_disposed@c_gui_widget@@QAA?B_NXZ
const bool c_gui_widget::can_be_disposed()
{
    bool result = m_needs_disposal;
    if (result) {
        for (c_gui_widget *child = get_children(); child != 0; child = child->get_next())
            result = child->can_be_disposed() & result;
    }
    return result;
}

// @address 0x4a24f0 ?can_all_children_be_disposed@c_gui_widget@@QAA?B_NXZ
const bool c_gui_widget::can_all_children_be_disposed()
{
    bool result = true;
    for (c_gui_widget *child = get_children(); child != 0; child = child->get_next()) {
        if (child->m_type != _gui_screen)
            result = child->can_be_disposed() & result;
    }
    return result;
}

const s_widget_animation_definition *c_gui_widget::get_widget_animation_definition(e_animation_state animation_state)
{
    const s_widget_animation_definition *result = 0;
    const s_runtime_core_widget_definition *definition = get_core_definition();
    if (definition->animation_collection_reference_index != -1)
    {
        const s_tag_reference *animations = (const s_tag_reference *)tag_get(0x77616364, definition->animation_collection_reference_index);
        long animation_index = animations[animation_state].index;
        if (animation_index != -1)
            result = (const s_widget_animation_definition *)tag_get(0x7767616e, animation_index);
    }
    return result;
}

// @address 0x4a2828 ?get_parent_screen@c_gui_widget@@QAAPAVc_gui_screen_widget@@XZ
c_gui_screen_widget *c_gui_widget::get_parent_screen()
{
    c_gui_widget *widget = get_parent();
    while (widget != 0 && widget->m_type != _gui_screen)
        widget = widget->get_parent();
    if (widget != 0)
        return widget->m_type == _gui_screen ? (c_gui_screen_widget *)widget : 0;
    return m_type == _gui_screen ? (c_gui_screen_widget *)this : (c_gui_screen_widget *)widget;
}

// @address 0x4a28b0 gui_widget_get_parent_group
extern "C" c_gui_widget *gui_widget_get_parent_group(c_gui_widget *widget)
{
    c_gui_widget *ancestor;
    for (ancestor = widget->get_parent(); ancestor; ancestor = ancestor->get_parent()) {
        if (ancestor->m_type == _gui_group)
            return ancestor;
    }
    if (widget->m_type == _gui_group)
        ancestor = widget;
    return ancestor;
}

// @address 0x4a2918 gui_widget_get_parent_list
extern "C" c_gui_list_widget *gui_widget_get_parent_list(c_gui_widget *widget)
{
    c_gui_widget *ancestor;

    for (ancestor = widget->m_parent.get_value(); ancestor; ancestor = ancestor->m_parent.get_value()) {
        if (ancestor->m_type == _gui_list)
            return (c_gui_list_widget *)ancestor;
    }
    if (widget->m_type == _gui_list)
        ancestor = widget;
    return (c_gui_list_widget *)ancestor;
}

// @address 0x4a2980 gui_widget_get_parent_list_item
extern "C" c_gui_list_item_widget *gui_widget_get_parent_list_item(c_gui_widget *widget)
{
    c_gui_widget *ancestor;

    for (ancestor = widget->m_parent.get_value(); ancestor; ancestor = ancestor->m_parent.get_value()) {
        if (ancestor->m_type == _gui_list_item)
            return (c_gui_list_item_widget *)ancestor;
    }
    if (widget->m_type == _gui_list_item)
        ancestor = widget;
    return (c_gui_list_item_widget *)ancestor;
}

real_rectangle2d *c_gui_widget::get_authored_bounds(real_rectangle2d *unanimated_bounds) {
    s_runtime_core_widget_definition *source = get_core_definition();
    *unanimated_bounds = source->authored_bounds;
    return unanimated_bounds;
}

// @address 0x4a2a50 ?get_current_bounds@c_gui_widget@@UAAPATreal_rectangle2d@@PAT2@@Z
real_rectangle2d *c_gui_widget::get_current_bounds(real_rectangle2d *unanimated_bounds) {
    s_runtime_core_widget_definition *source = get_core_definition();
    *unanimated_bounds = source->runtime_bounds;
    return unanimated_bounds;
}

// @address 0x4a2ab8 ?get_unprojected_bounds@c_gui_widget@@QAAPATgui_real_rectangle2d@@PAT2@_N11@Z
gui_real_rectangle2d *c_gui_widget::get_unprojected_bounds(gui_real_rectangle2d *unprojected_bounds, bool apply_translation, bool apply_scale, bool apply_rotation)
{
    s_animation_transform *transform = get_animated_state();
    real_rectangle2d current;
    get_current_bounds(&current);
    unprojected_bounds->vertex[0].x = current.x0;
    unprojected_bounds->vertex[0].y = current.y0;
    unprojected_bounds->vertex[1].x = current.x0;
    unprojected_bounds->vertex[1].y = current.y1;
    unprojected_bounds->vertex[2].x = current.x1;
    unprojected_bounds->vertex[2].y = current.y0;
    unprojected_bounds->vertex[3].x = current.x1;
    unprojected_bounds->vertex[3].y = current.y1;
    if (apply_scale)
        (unprojected_bounds)
            ->scale_about_local_point(&transform->local_scale_origin, &transform->scale);
    if (apply_rotation)
        (unprojected_bounds)
            ->rotate_about_local_point(&transform->local_rotation_origin, transform->sine_rotation_angle, transform->cosine_rotation_angle);
    if (apply_translation) {
        float dy = transform->position.y;
        float dx = transform->position.x;
        for (long i = 0; i < 4; i++) {
            unprojected_bounds->vertex[i].x += dx;
            unprojected_bounds->vertex[i].y += dy;
        }
    }
    return unprojected_bounds;
}

// @address 0x4a2bd8 ?get_container_current_bounds@c_gui_widget@@UAAPATreal_rectangle2d@@PAT2@@Z
real_rectangle2d *c_gui_widget::get_container_current_bounds(real_rectangle2d *unanimated_bounds)
{
    get_current_bounds(unanimated_bounds);
    for (c_gui_widget *child = get_children(); child != 0; child = child->get_next()) {
        if (child->m_type != _gui_screen) {
            real_rectangle2d child_bounds;
            child->get_container_current_bounds(&child_bounds);
            unanimated_bounds->x0 = unanimated_bounds->x0 <= child_bounds.x0 ? unanimated_bounds->x0 : child_bounds.x0;
            unanimated_bounds->y0 = unanimated_bounds->y0 <= child_bounds.y0 ? unanimated_bounds->y0 : child_bounds.y0;
            unanimated_bounds->x1 = unanimated_bounds->x1 > child_bounds.x1 ? unanimated_bounds->x1 : child_bounds.x1;
            unanimated_bounds->y1 = unanimated_bounds->y1 > child_bounds.y1 ? unanimated_bounds->y1 : child_bounds.y1;
        }
    }
    return unanimated_bounds;
}

// @address 0x4a2cd0 ?handle_tab@c_gui_widget@@UAA_NPBVc_controller_input_message@@@Z
bool c_gui_widget::handle_tab(const c_controller_input_message *message)
{
    if (get_parent() != 0)
        return get_parent()->handle_tab(message);
    return 0;
}

// @address 0x4a2d38 ?handle_alt_tab@c_gui_widget@@UAA_NPBVc_controller_input_message@@@Z
bool c_gui_widget::handle_alt_tab(const c_controller_input_message *message)
{
    if (get_parent() != 0)
        return get_parent()->handle_alt_tab(message);
    return 0;
}

// @address 0x4a2da0 gui_widget_add_child_widget
extern "C" void gui_widget_add_child_widget(c_gui_widget *parent, c_gui_widget *child)
{
    if (parent->get_children()) {
        c_gui_widget *last = parent->get_children();
        while (last->get_next())
            last = last->get_next();
        last->set_next(child);
        child->set_previous(last);
    } else {
        parent->set_children(child);
    }
    child->set_parent(parent);
}

// match: 0x4a2e40: optimize("s") keeps the 0x70 manual-save frame (default emits __savegprlr + 0x80 frame)
#pragma optimize("s", on)
// @address 0x4a2e40 gui_widget_remove_child_widget
extern "C" void gui_widget_remove_child_widget(c_gui_widget *parent, c_gui_widget *child)
{
    c_gui_widget *previous = child->get_previous();
    c_gui_widget *next = child->get_next();
    if (previous != 0)
        previous->set_next(next);
    if (next != 0)
        next->set_previous(previous);
    if (parent->get_children() == child)
        parent->set_children(next);
    child->set_parent(0);
}
// match: 0x4a2e40: restores default optimization after the size-tuned function above
#pragma optimize("t", on)

// match: 0x4a2ec8: optimize("s") keeps the 0x70 manual-save frame (default emits __savegprlr + 0x80 frame)
#pragma optimize("s", on)
// @address 0x4a2ec8 ?delete_all_children@c_gui_widget@@QAAXXZ
void c_gui_widget::delete_all_children()
{
    c_gui_widget *child = get_children();
    set_children(0);
    while (child != 0) {
        c_gui_widget *next = child->get_next();
        child->set_parent(0);
        child->dispose();
        child->~c_gui_widget();
        user_interface_free(child);
        child = next;
    }
}
// match: 0x4a2ec8: restores default optimization after the size-tuned function above
#pragma optimize("t", on)

// @address 0x4a2fa8 ?get_cumulative_color_tint@c_gui_widget@@UAAPATreal_argb_color@@PAT2@@Z
real_argb_color *c_gui_widget::get_cumulative_color_tint(real_argb_color *tint)
{
    *tint = m_animated_state.color;
    return tint;
}



// @address 0x4a2fd8 ?within_focus_chain@c_gui_widget@@UAA_NXZ
bool c_gui_widget::within_focus_chain()
{
    bool result = false;
    c_gui_widget *screen_widget = this;
    if (m_type != _gui_screen)
        screen_widget = get_parent_screen();
    if (screen_widget != 0 && !((c_gui_screen_widget *)screen_widget)->m_suppress_focus) {
        c_gui_widget *focused = ((c_gui_screen_widget *)screen_widget)->m_current_focused_widget;
        if (focused != 0) {
            if (m_type != _gui_list_item && gui_widget_get_parent_list_item(this) != 0)
                result = gui_widget_leaf_node_of_widget(focused, (c_gui_widget *)gui_widget_get_parent_list_item(this));
            else
                result = gui_widget_leaf_node_of_widget(focused, this);
        }
    }
    return result;
}

// @address 0x4a3078 gui_widget_leaf_node_of_widget
extern "C" bool gui_widget_leaf_node_of_widget(c_gui_widget *object, c_gui_widget *branch_widget)
{
    bool result;
    if (branch_widget == object) {
        result = true;
    } else {
        result = false;
        for (c_gui_widget *parent = object->get_parent(); parent; parent = parent->get_parent()) {
            if (parent == branch_widget) {
                result = true;
                break;
            }
        }
    }
    return result;
}

// @address 0x4a30e8 ?get_deepest_widget_that_can_receive_focus@c_gui_widget@@QAAPAV1@XZ
c_gui_widget *c_gui_widget::get_deepest_widget_that_can_receive_focus()
{
    c_gui_widget *result = 0;
    for (c_gui_widget *child = get_children(); child != 0 && result == 0; child = child->get_next()) {
        if (child->m_type != _gui_screen)
            result = child->get_deepest_widget_that_can_receive_focus();
    }
    if (result == 0 && can_receive_focus())
        result = this;
    return result;
}

// @address 0x4a3180 ?get_child_widget@c_gui_widget@@QAAPAV1@W4e_gui_widget_type@@J@Z
c_gui_widget *c_gui_widget::get_child_widget(e_gui_widget_type type, long name)
{
    if (m_type == type && m_name == name)
        return this;
    c_gui_widget *result = 0;
    bool recursive = false;
    for (;;) {
        for (c_gui_widget *child = get_children(); child != 0 && result == 0; child = child->get_next()) {
            if (recursive) {
                result = child->get_child_widget(type, name);
            } else if (child->m_type == type && child->m_name == name) {
                result = child;
            }
        }
        if (result == 0 && !recursive) {
            recursive = true;
            continue;
        } else {
            break;
        }
    }
    return result;
}

// @address 0x4a32a8 gui_widget_get_previous_widget_of_type
extern "C" c_gui_widget *gui_widget_get_previous_widget_of_type(c_gui_widget *widget, e_gui_widget_type type)
{
    c_gui_widget *previous = widget->get_previous();
    while (previous != 0 && previous->m_type != type)
        previous = previous->get_previous();
    return previous;
}

// @address 0x4a3300 gui_widget_get_next_widget_of_type
extern "C" c_gui_widget *gui_widget_get_next_widget_of_type(c_gui_widget *widget, e_gui_widget_type type)
{
    c_gui_widget *next;

    for (next = widget->m_next.get_value(); next; next = next->m_next.get_value()) {
        if (next->m_type == type)
            break;
    }
    return next;
}

// @address 0x4a3358 gui_widget_get_previous_list_item_widget
extern "C" c_gui_widget *gui_widget_get_previous_list_item_widget(c_gui_widget *widget, bool only_consider_valid_items)
{
    c_gui_widget *result = gui_widget_get_previous_widget_of_type(widget, _gui_list_item);
    if (result) {
        if (!only_consider_valid_items)
            return result;
        if (result->get_element_handle() == -1)
            return 0;
    }
    return result;
}

// @address 0x4a33c8 gui_widget_get_next_list_item_widget
extern "C" c_gui_widget *gui_widget_get_next_list_item_widget(c_gui_widget *widget, bool only_consider_valid_items)
{
    c_gui_widget *result = gui_widget_get_next_widget_of_type(widget, _gui_list_item);
    if (result) {
        if (!only_consider_valid_items)
            return result;
        if (result->get_element_handle() == -1)
            return 0;
    }
    return result;
}

// @address 0x4a3438 gui_widget_set_use_alternate_ambient_state
extern "C" void gui_widget_set_use_alternate_ambient_state(c_gui_widget *widget, unsigned char value)
{
    widget->m_use_alternate_ambient_state = value;
    for (c_gui_widget *child = widget->get_children(); child != 0; child = child->get_next())
        gui_widget_set_use_alternate_ambient_state(child, value);
}

// @address 0x4a3a70 ?get_animation_state_timer@c_gui_widget@@AAAKW4e_animation_state@@@Z
unsigned long c_gui_widget::get_animation_state_timer(e_animation_state animation_state)
{
    unsigned __int64 state_mask = 1ui64 << animation_state;
    if ((state_mask & 0x300c003fui64) != 0)
        return m_animated_state.timer_ambient_start;
    if ((state_mask & (0x3c0000ffui64 << 6)) != 0) {
        c_gui_widget *widget = this;
        if (m_type != _gui_screen)
            widget = get_parent_screen();
        return widget->get_animated_state()->timer_screen_transition_start;
    }
    if ((state_mask & (0x33f03ui64 << 14)) != 0)
        return m_animated_state.timer_widget_transition_start;
    if ((state_mask & 0x30000) != 0)
        return m_animated_state.timer_focus_transfer_start;
    return m_animated_state.timer_list_item_indicator_activated_start;
}

static __forceinline void c_gui_widget_scale_real_rectangle2d_for_xenon_scaler(real_rectangle2d *rectangle)
{
    calculate_authoring_to_target_dimensions_scaling();
    rectangle->x0 *= g_interface_authoring_to_target_dimensions_scaling.i;
    rectangle->x1 *= g_interface_authoring_to_target_dimensions_scaling.i;
    rectangle->y0 *= g_interface_authoring_to_target_dimensions_scaling.j;
    rectangle->y1 *= g_interface_authoring_to_target_dimensions_scaling.j;
}

// @address 0x4a3b50 ?scale_and_position_rectangle_for_display_resolution@@YAXW4e_gui_widget_type@@PATreal_rectangle2d@@W4e_widget_anchoring@@@Z
void scale_and_position_rectangle_for_display_resolution(e_gui_widget_type widget_type, real_rectangle2d *rectangle, e_widget_anchoring anchoring)
{
    real_rectangle2d scaled_rectangle = *rectangle;
    float x_offset = 0.0f;
    float y_offset = 0.0f;

    c_gui_widget_scale_real_rectangle2d_for_xenon_scaler(&scaled_rectangle);

#if !defined(_XBOX) || defined(__clang__)
    // PC HD layouts scale about the viewport centre. The retail offsets below
    // pin edges to unscaled authored pixels, which only coincide at 1152x640.
    if (rasterizer_get_is_widescreen()->fIsWideScreen != 0)
    {
        *rectangle = scaled_rectangle;
        return;
    }
#endif

    switch (anchoring)
    {
    case _anchor_top:
        y_offset += rectangle->y0 - scaled_rectangle.y0;
        break;
    case _anchor_bottom:
        y_offset += rectangle->y1 - scaled_rectangle.y1;
        break;
    case _anchor_left:
        x_offset += rectangle->x0 - scaled_rectangle.x0;
        break;
    case _anchor_right:
        x_offset += rectangle->x1 - scaled_rectangle.x1;
        break;
    case _anchor_top_left:
        x_offset += rectangle->x0 - scaled_rectangle.x0;
        y_offset += rectangle->y0 - scaled_rectangle.y0;
        break;
    case _anchor_top_right:
        x_offset += rectangle->x1 - scaled_rectangle.x1;
        y_offset += rectangle->y0 - scaled_rectangle.y0;
        break;
    case _anchor_bottom_right:
        x_offset += rectangle->x1 - scaled_rectangle.x1;
        y_offset += rectangle->y1 - scaled_rectangle.y1;
        break;
    case _anchor_bottom_left:
        x_offset += rectangle->x0 - scaled_rectangle.x0;
        y_offset += rectangle->y1 - scaled_rectangle.y1;
        break;
    }

    c_gui_widget_offset_real_rectangle2d(&scaled_rectangle, x_offset, y_offset);
    *rectangle = scaled_rectangle;
}
// @address 0x4a3ce8 get_local_widget_coordinate_system_position_from_positioning
extern "C" void get_local_widget_coordinate_system_position_from_positioning(c_gui_widget *widget, unsigned long coordinate_system_positioning, real_point2d *position)
{
    real_rectangle2d bounds;
    widget->get_current_bounds(&bounds);
    float width = bounds.x1 - bounds.x0;
    float height = bounds.y1 - bounds.y0;
    float half_width = width * 0.5f;
    float half_height = height * 0.5f;
    switch (coordinate_system_positioning) {
    case _anchor_UNUSED: position->x = 0.0f; position->y = 0.0f; break;
    case _anchor_center: position->x = half_width; position->y = half_height; break;
    case _anchor_top: position->x = half_width; position->y = 0.0f; break;
    case _anchor_bottom: position->x = half_width; position->y = height; break;
    case _anchor_left: position->x = 0.0f; position->y = half_height; break;
    case _anchor_right: position->x = width; position->y = half_height; break;
    case _anchor_top_left: position->x = 0.0f; position->y = 0.0f; break;
    case _anchor_top_right: position->x = width; position->y = 0.0f; break;
    case _anchor_bottom_right: position->x = width; position->y = height; break;
    case _anchor_bottom_left: position->x = 0.0f; position->y = height; break;
    default: position->x = 0.0f; position->y = 0.0f; break;
    }
}

static __forceinline float gui_keyframe_transition_progress(long transition_type, const c_function_definition *custom_function,
    const c_function_definition *function, float time)
{
    if (transition_type == 1)
        function = custom_function;
    float progress = 0.0f;
    if ((const void *)function->m_data.address && function->m_data.size > 0)
        progress = function->map_to_output_range_legacy(function->evaluate_legacy(time, 1.0f));
    return progress;
}

static __forceinline void gui_keyframe_anchor_point(c_gui_widget *widget, short anchoring, const real_point2d *authored_point,
    real_point2d *point)
{
    if (anchoring >= 0 && anchoring < k_number_of_widget_anchor_settings && anchoring != _anchor_UNUSED)
        get_local_widget_coordinate_system_position_from_positioning(widget, anchoring, point);
    else
        *point = *authored_point;
}

// @address 0x4a4148 apply_scale_animation
extern "C" void apply_scale_animation(c_gui_widget *widget, s_animation_transform *transform, float time, bool combinative,
    const s_scale_keyframe_block *keyframe0, const s_scale_keyframe_block *keyframe1, const c_function_definition *transition_function)
{
    float progress = gui_keyframe_transition_progress(keyframe0->transition_type, keyframe0->transition_function, transition_function, time);

    transform->scale.i = ((keyframe1->scale.i - keyframe0->scale.i) * progress + keyframe0->scale.i) * (combinative ? transform->scale.i : 1.0f);
    transform->scale.j = ((keyframe1->scale.j - keyframe0->scale.j) * progress + keyframe0->scale.j) * (combinative ? transform->scale.j : 1.0f);

    real_point2d start_origin;
    gui_keyframe_anchor_point(widget, keyframe0->coordinate_system_positioning, &keyframe0->local_scale_origin, &start_origin);
    real_point2d end_origin;
    gui_keyframe_anchor_point(widget, keyframe1->coordinate_system_positioning, &keyframe1->local_scale_origin, &end_origin);
    transform->local_scale_origin.x =
        (end_origin.x - start_origin.x) * progress + (combinative ? transform->local_scale_origin.x : 0.0f) + start_origin.x;
    transform->local_scale_origin.y =
        (end_origin.y - start_origin.y) * progress + (combinative ? transform->local_scale_origin.y : 0.0f) + start_origin.y;
}

// @address 0x4a4018 apply_position_animation
extern "C" void apply_position_animation(s_animation_transform *transform, float time, bool combinative,
    const real_vector2d *aspect_ratio_scale, const s_position_keyframe_block *keyframe0, const s_position_keyframe_block *keyframe1,
    const c_function_definition *transition_function)
{
    float progress = gui_keyframe_transition_progress(keyframe0->transition_type, keyframe0->transition_function, transition_function, time);

    transform->position.x = (keyframe1->position.x - keyframe0->position.x) * progress + keyframe0->position.x + (combinative ? transform->position.x : 0.0f);
    transform->position.y = (keyframe1->position.y - keyframe0->position.y) * progress + keyframe0->position.y + (combinative ? transform->position.y : 0.0f);
    // match: 0x4a4018: storing z through a local pointer keeps the x and y reloads after the z store
    float *position_z = &transform->position.z;
    *position_z = (keyframe1->position.z - keyframe0->position.z) * progress + keyframe0->position.z + (combinative ? transform->position.z : 0.0f);

    // match: 0x4a4018: pointer __restrict qualifier prevents alias reload
    const real_vector2d *__restrict scale = aspect_ratio_scale;
    transform->position.x = scale->i * transform->position.x;
    transform->position.y = scale->j * transform->position.y;
}



// @rdata 0x82028bd4
static const float k_c_gui_widget_radians_to_degrees = 57.295779513f;
// @rdata 0x82025034
static const float k_c_gui_widget_degrees_to_radians = 0.017453292519943295f;
static __forceinline float c_gui_widget_rotation_progress(const s_rotation_keyframe_block *start, const c_function_definition *function, float time)
{
    if (start->transition_type == 1) function = start->transition_function;
    float progress = 0.0f;
    if ((const void *)function->m_data.address && function->m_data.size > 0)
        progress = function->map_to_output_range_legacy(function->evaluate_legacy(time, 1.0f));
    return progress;
}
// @address 0x4a4308 apply_rotation_animation
extern "C" void apply_rotation_animation(c_gui_widget *widget, s_animation_transform *transform, float time, bool combinative,
    const s_rotation_keyframe_block *keyframe0, const s_rotation_keyframe_block *keyframe1, const c_function_definition *transition_function)
{
    float progress = c_gui_widget_rotation_progress(keyframe0, transition_function, time);

    transform->rotation_angle_radians = ((keyframe1->screenspace_rotation_degrees - keyframe0->screenspace_rotation_degrees) * progress + keyframe0->screenspace_rotation_degrees +
                                    (combinative ? transform->rotation_angle_radians * k_c_gui_widget_radians_to_degrees : 0.0f)) *
        k_c_gui_widget_degrees_to_radians;
    transform->sine_rotation_angle = sinf(transform->rotation_angle_radians);
    transform->cosine_rotation_angle = cosf(transform->rotation_angle_radians);

    real_point2d start_origin;
    if (keyframe0->coordinate_system_positioning >= 0)
        if (keyframe0->coordinate_system_positioning < k_number_of_widget_anchor_settings)
            if (keyframe0->coordinate_system_positioning != _anchor_UNUSED)
                get_local_widget_coordinate_system_position_from_positioning(widget, keyframe0->coordinate_system_positioning, &start_origin);
            else
                start_origin = keyframe0->local_rotation_origin;
        else
            start_origin = keyframe0->local_rotation_origin;
    else
        start_origin = keyframe0->local_rotation_origin;
    real_point2d end_origin;
    if (keyframe1->coordinate_system_positioning >= 0 && keyframe1->coordinate_system_positioning < k_number_of_widget_anchor_settings && keyframe1->coordinate_system_positioning != _anchor_UNUSED)
        get_local_widget_coordinate_system_position_from_positioning(widget, keyframe1->coordinate_system_positioning, &end_origin);
    else
        end_origin = keyframe1->local_rotation_origin;
    transform->local_rotation_origin.x = (end_origin.x - start_origin.x) * progress + (combinative ? transform->local_rotation_origin.x : 0.0f) + start_origin.x;
    transform->local_rotation_origin.y = (end_origin.y - start_origin.y) * progress + (combinative ? transform->local_rotation_origin.y : 0.0f) + start_origin.y;
}

// @address 0x4a3e18 apply_color_animation
extern "C" void apply_color_animation(s_animation_transform *transform, float time, bool combinative,
    const s_color_keyframe_block *keyframe0, const s_color_keyframe_block *keyframe1, const c_function_definition *transition_function)
{
    if (keyframe0->transition_type == 1)
        transition_function = keyframe0->transition_function;
    float progress = 0.0f;
    if ((const void *)transition_function->m_data.address && transition_function->m_data.size > 0)
        progress = transition_function->map_to_output_range_legacy(transition_function->evaluate_legacy(time, 1.0f));

    transform->color.alpha = ((keyframe1->color.alpha - keyframe0->color.alpha) * progress + keyframe0->color.alpha) * (combinative ? transform->color.alpha : 1.0f);
    transform->color.alpha = PIN(transform->color.alpha, 0.0f, 1.0f);
    transform->color.rgb.red = ((keyframe1->color.rgb.red - keyframe0->color.rgb.red) * progress + keyframe0->color.rgb.red) * (combinative ? transform->color.rgb.red : 1.0f);
    transform->color.rgb.red = PIN(transform->color.rgb.red, 0.0f, 1.0f);
    transform->color.rgb.green = ((keyframe1->color.rgb.green - keyframe0->color.rgb.green) * progress + keyframe0->color.rgb.green) *
        (combinative ? transform->color.rgb.green : 1.0f);
    transform->color.rgb.green = PIN(transform->color.rgb.green, 0.0f, 1.0f);
    transform->color.rgb.blue = ((keyframe1->color.rgb.blue - keyframe0->color.rgb.blue) * progress + keyframe0->color.rgb.blue) *
        (combinative ? transform->color.rgb.blue : 1.0f);
    transform->color.rgb.blue = PIN(transform->color.rgb.blue, 0.0f, 1.0f);
}


static __forceinline unsigned long c_gui_widget_ustrnlen(const wchar_t *string, unsigned long maximum)
{
    unsigned long length = 0;
    while (length < maximum && string[length])
        length++;
    return length;
}




// @address 0x4a46a0 robust_pointer_initialize_to_null
extern "C" c_robust_pointer<c_gui_widget> *robust_pointer_initialize_to_null(c_robust_pointer<c_gui_widget> *pointer, c_gui_widget *value)
{
    c_gui_widget_robust_pointer_store(pointer, 0);
    pointer->set_value(0);
    return pointer;
}

// @address 0x4a4718 ?set_string@?$c_sized_user_interface_text@$0EAA@@@UAAXPB_W_NJ@Z
template<> void c_sized_user_interface_text<1024>::set_string(const wchar_t *string, bool parse, long parameter)
{
    m_flags &= ~(1 << c_user_interface_text::_has_overflowed_bit);
    m_flags &= ~(1 << c_user_interface_text::_has_special_characters_bit);
    if (string && string[0]) {
        if (parse) {
            bool truncated;
            wchar_t buffer[1024];
            user_interface_text_parse_xml(string, buffer, 1024, &truncated, parameter);
            m_text.set(buffer);
            SET_BIT(m_flags, c_user_interface_text::_has_overflowed_bit, truncated);
            SET_BIT(m_flags, c_user_interface_text::_has_special_characters_bit, string_contains_special_characters(buffer));
        } else {
            m_text.set(string);
            if (c_gui_widget_ustrnlen(string, 1024) == 1024)
                m_flags |= 1 << c_user_interface_text::_has_overflowed_bit;
#if !defined(_XBOX) || defined(__clang__)
            SET_BIT(m_flags, c_user_interface_text::_has_special_characters_bit, string_contains_special_characters(string));
#endif
        }
        m_flags |= 1 << c_user_interface_text::_string_was_set_bit;
    } else {
        m_text.m_string[0] = 0;
        m_string.m_string[0] = 0;
        m_flags &= ~(1 << c_user_interface_text::_string_was_set_bit);
    }
}

// @address 0x4a48a8 ?update@?$c_sized_user_interface_text@$0EAA@@@UAAXJ@Z
template<> void c_sized_user_interface_text<1024>::update(long user_index)
{
    if (m_text.length() > 0) {
        bool valid = true;
        wchar_t buffer[1024];
        ustrnzcpy(buffer, m_text, 1024);
        if ((long)m_flags & (1 << c_user_interface_text::_has_special_characters_bit))
            valid = valid && user_interface_parse_string(user_index, buffer, 1024);
        if (valid && wcsncmp(m_string, buffer, 1024) != 0) {
            c_hardware_draw_string draw;
            c_font_cache_base cache;
            if (draw.precache_wchar_string_for_font(&cache, buffer, (e_font_id)m_font))
                m_string.set(buffer);
        }
    }
}

// @address 0x4a49a0 ?set_string@?$c_sized_user_interface_text@$0BAA@@@UAAXPB_W_NJ@Z
template<> void c_sized_user_interface_text<256>::set_string(const wchar_t *string, bool parse, long parameter)
{
    m_flags &= ~(1 << c_user_interface_text::_has_overflowed_bit);
    m_flags &= ~(1 << c_user_interface_text::_has_special_characters_bit);
    if (string && string[0]) {
        if (parse) {
            bool truncated;
            wchar_t buffer[256];
            user_interface_text_parse_xml(string, buffer, 256, &truncated, parameter);
            m_text.set(buffer);
            SET_BIT(m_flags, c_user_interface_text::_has_overflowed_bit, truncated);
            SET_BIT(m_flags, c_user_interface_text::_has_special_characters_bit, string_contains_special_characters(buffer));
        } else {
            m_text.set(string);
            if (c_gui_widget_ustrnlen(string, 256) == 256)
                m_flags |= 1 << c_user_interface_text::_has_overflowed_bit;
#if !defined(_XBOX) || defined(__clang__)
            SET_BIT(m_flags, c_user_interface_text::_has_special_characters_bit, string_contains_special_characters(string));
#endif
        }
        m_flags |= 1 << c_user_interface_text::_string_was_set_bit;
    } else {
        m_text.m_string[0] = 0;
        m_string.m_string[0] = 0;
        m_flags &= ~(1 << c_user_interface_text::_string_was_set_bit);
    }
}



// @address 0x4a4b28 ?update@?$c_sized_user_interface_text@$0BAA@@@UAAXJ@Z
template<> void c_sized_user_interface_text<256>::update(long user_index)
{
    if (m_text.length() > 0) {
        bool valid = true;
        wchar_t buffer[256];
        ustrnzcpy(buffer, m_text, 256);
        if ((long)m_flags & (1 << c_user_interface_text::_has_special_characters_bit))
            valid = valid && user_interface_parse_string(user_index, buffer, 256);
        if (valid && wcsncmp(m_string, buffer, 256) != 0) {
            c_hardware_draw_string draw;
            c_font_cache_base cache;
            if (draw.precache_wchar_string_for_font(&cache, buffer, (e_font_id)m_font))
                m_string.set(buffer);
        }
    }
}

// @address 0x4a4c20 ?set_string@?$c_sized_user_interface_text@$0DA@@@UAAXPB_W_NJ@Z
template<> void c_sized_user_interface_text<48>::set_string(const wchar_t *string, bool parse, long parameter)
{
    m_flags &= ~(1 << c_user_interface_text::_has_overflowed_bit);
    m_flags &= ~(1 << c_user_interface_text::_has_special_characters_bit);
    if (string && string[0]) {
        if (parse) {
            bool truncated;
            wchar_t buffer[48];
            user_interface_text_parse_xml(string, buffer, 48, &truncated, parameter);
            m_text.set(buffer);
            SET_BIT(m_flags, c_user_interface_text::_has_overflowed_bit, truncated);
            SET_BIT(m_flags, c_user_interface_text::_has_special_characters_bit, string_contains_special_characters(buffer));
        } else {
            m_text.set(string);
            if (c_gui_widget_ustrnlen(string, 48) == 48)
                m_flags |= 1 << c_user_interface_text::_has_overflowed_bit;
#if !defined(_XBOX) || defined(__clang__)
            SET_BIT(m_flags, c_user_interface_text::_has_special_characters_bit, string_contains_special_characters(string));
#endif
        }
        m_flags |= 1 << c_user_interface_text::_string_was_set_bit;
    } else {
        m_text.m_string[0] = 0;
        m_string.m_string[0] = 0;
        m_flags &= ~(1 << c_user_interface_text::_string_was_set_bit);
    }
}

static __forceinline long c_gui_widget32_wchar_length(const wchar_t *string, unsigned long maximum)
{
    const wchar_t *s = string;
    unsigned long length = 0;
    do {
        if (!*s)
            break;
        length++;
        s++;
    } while (length < maximum);
    return length;
}
// @address 0x4a4dd0 ?update@?$c_sized_user_interface_text@$0DA@@@UAAXJ@Z
template<> void c_sized_user_interface_text<48>::update(long user_index)
{
    if (c_gui_widget32_wchar_length(m_text, 48) > 0) {
        bool valid = true;
        wchar_t buffer[48];
        ustrnzcpy(buffer, m_text, 48);
        if ((long)m_flags & (1 << c_user_interface_text::_has_special_characters_bit))
            valid = valid && user_interface_parse_string(user_index, buffer, 48);
        if (valid && wcsncmp(m_string, buffer, 48) != 0) {
            c_hardware_draw_string draw;
            c_font_cache_base cache;
            if (draw.precache_wchar_string_for_font(&cache, buffer, (e_font_id)m_font))
                m_string.set(buffer);
        }
    }
}

// @address 0x4a4f68 ??0?$c_sized_user_interface_text@$0EAA@@@QAA@XZ
template<> c_sized_user_interface_text<1024>::c_sized_user_interface_text()
{
    set_string(L"", false, -1);
}

// @address 0x4a5038 ??0?$c_sized_user_interface_text@$0BAA@@@QAA@XZ
template<> c_sized_user_interface_text<256>::c_sized_user_interface_text()
{
    set_string(L"", false, -1);
}

// @address 0x4a5108 ??0?$c_sized_user_interface_text@$0DA@@@QAA@XZ
template<> c_sized_user_interface_text<48>::c_sized_user_interface_text()
{
    set_string(L"", false, -1);
}


// @address 0x4a1eb0 ?create_text_widget@c_gui_widget@@UAAPAVc_gui_text_widget@@PBUs_runtime_text_widget_definition@@@Z
c_gui_text_widget *c_gui_widget::create_text_widget(const s_runtime_text_widget_definition *definition)
{
    if (definition->core.flags & FLAG(s_text_widget_definition::_extra_large_text_field_bit)) {
        void *memory = user_interface_malloc_tracked(sizeof(c_gui_sized_text_widget<1024>), 0, 0);
        if (memory)
            return new (memory) c_gui_sized_text_widget<1024>();
    } else if (definition->core.flags & FLAG(s_text_widget_definition::_large_text_field_bit)) {
        void *memory = user_interface_malloc_tracked(sizeof(c_gui_sized_text_widget<256>), 0, 0);
        if (memory)
            return new (memory) c_gui_sized_text_widget<256>();
    } else {
        void *memory = user_interface_malloc_tracked(sizeof(c_gui_sized_text_widget<48>), 0, 0);
        if (memory)
            return new (memory) c_gui_sized_text_widget<48>();
    }
    return 0;
}

// @address 0x4a5230 ?set_value@c_robust_void_pointer@@QAAXPAX@Z
void c_robust_void_pointer::set_value(void *value)
{
    c_gui_widget_robust_pointer_store(this, value);
}

// @address 0x4fceb8 gui_list_widget_try_and_get_child_list_item_widget_by_element_handle
extern "C" c_gui_widget *gui_list_widget_try_and_get_child_list_item_widget_by_element_handle(c_gui_widget *list_widget, long element_handle)
{
    c_gui_widget *result = 0;
    if (element_handle != -1) {
        for (c_gui_widget *current = gui_widget_get_first_child_widget_by_type(list_widget,
            _gui_list_item); current; current = gui_widget_get_next_list_item_widget(current, true)) {
            if (current->get_element_handle() == element_handle) {
                result = current;
                break;
            }
        }
    }
    return result;
}

// @address 0x4fe820 ??0s_animation_transform@@QAA@XZ
s_animation_transform::s_animation_transform() :
    timer_screen_transition_start(0), timer_widget_transition_start(0), timer_focus_transfer_start(0), timer_list_item_indicator_activated_start(0),
    state_flags(0),
    color(), position(), scale(), local_scale_origin(), rotation_angle_radians(0.0f), sine_rotation_angle(0.0f), cosine_rotation_angle(1.0f),
    local_rotation_origin(), texture_uv(), bitmap_sprite_sequence(0), bitmap_sprite_frame(0), font(_terminal_font)
{
    color.alpha = 1.0f;
    color.rgb.red = 1.0f;
    color.rgb.green = 1.0f;
    color.rgb.blue = 1.0f;
    scale.j = 1.0f;
    scale.i = 1.0f;
    texture_uv.y = 0.0f;
    texture_uv.x = 0.0f;
}



// @address 0x502420 ??0c_start_menu_custom_message@@QAA@W4e_message_type@0@W4e_controller_index@@W4e_window_index@@J@Z
c_start_menu_custom_message::c_start_menu_custom_message(e_message_type message_type, e_controller_index controller, e_window_index window, long) :
    c_message(_message_type_screen_custom, _string_id_gui__start_menu, controller, window), m_sub_type(message_type), m_target(-1)
{
}

// @address 0x595648 robust_pointer_resolve_majority_value
extern "C" void *robust_pointer_resolve_majority_value(void **values)
{
    void *a = values[0];
    void *b = values[1];
    if (c_gui_widget_robust_values_consistent(values) ? true : (a == b || false))
        return a;

    // no two copies agree: when every copy is null or a single bit away from null, the value was null
    void *c = values[2];
    if (b == c)
        return b;
    if (c == a)
        return c;
    return (!a || count_bits<unsigned long>(reinterpret_cast<uintptr_t>(a)) == 1)
        && (!b || count_bits<unsigned long>(reinterpret_cast<uintptr_t>(b)) == 1)
        && (!c || count_bits<unsigned long>(reinterpret_cast<uintptr_t>(c)) == 1) ? 0 : a;
}

// match: 0x5019b8: stores go through a local pointer to m_definition; direct member stores change the base register and scheduling.

// @address 0x5019b8 ??0c_gui_model_widget@@QAA@XZ
c_gui_model_widget::c_gui_model_widget() : c_gui_widget(_gui_model)
{
    s_runtime_model_widget_definition *definition;
    definition = &m_definition;
    definition->camera_settings[0].runtime_radial_transition_function = 0;
    definition->camera_settings[0].camera_fov_degrees = 0.0f;
    definition->camera_settings[0].pad28 = 0;
    definition->camera_settings[0].initial_camera_radial_offset = 0.0f;
    definition->camera_settings[0].runtime_vertical_transition_function = 0;
    definition->camera_settings[0].final_camera_radial_offset = 0.0f;
    definition->camera_settings[0].pad34 = 0;
    definition->camera_settings[0].camera_radial_step_size = 0.0f;
    definition->camera_settings[1].runtime_radial_transition_function = 0;
    definition->camera_settings[0].initial_camera_vertical_offset = 0.0f;
    definition->camera_settings[1].pad28 = 0;
    definition->camera_settings[0].final_camera_vertical_offset = 0.0f;
    definition->camera_settings[1].runtime_vertical_transition_function = 0;
    definition->camera_settings[0].camera_vertical_step_size = 0.0f;
    definition->camera_settings[1].pad34 = 0;
    definition->camera_settings[0].camera_rotational_step_size_degrees = 0.0f;
    definition->camera_settings[1].camera_fov_degrees = 0.0f;
    definition->camera_settings[1].initial_camera_radial_offset = 0.0f;
    definition->camera_settings[1].final_camera_radial_offset = 0.0f;
    definition->camera_settings[1].camera_radial_step_size = 0.0f;
    definition->camera_settings[1].initial_camera_vertical_offset = 0.0f;
    definition->camera_settings[1].final_camera_vertical_offset = 0.0f;
    definition->camera_settings[1].camera_vertical_step_size = 0.0f;
    definition->camera_settings[1].camera_rotational_step_size_degrees = 0.0f;
    memset((char *)&m_player_appearance, 0, sizeof(m_player_appearance));
    m_yaw_degrees = 0.0f;
    m_zoom_factor = 0.0f;
    m_team_index = -1;
    memset(m_definition.camera_settings, 0, sizeof(m_definition.camera_settings));
}

// @address 0x49d1b8 gui_screen_widget_pre_update
extern "C" void gui_screen_widget_pre_update(c_gui_screen_widget *p0)
{
    int i = 0;
    if (p0->m_reload_next_frame)
    {
        p0->m_reload_next_frame = false;
        p0->dispose();
        p0->reconstruct();
        p0->initialize();
        p0->post_initialize();
        p0->start_animation_at_time(_transition_to_screen, 0xffffffffu, true);
    }
    if (p0->m_datasource_count > 0)
    {
        c_gui_data **children = p0->m_datasource;
        do
        {
            children[i]->update();
            i++;
        } while (i < p0->m_datasource_count);
    }
}


static __forceinline long c_gui_widget_get_animation_period(const s_widget_component_animation_definition *component_animation, long component_keyframe_stride)
{
    long period = component_animation->keyframe_count > 1 ? *(const long *)(component_animation->keyframes + (component_animation->keyframe_count - 1) * component_keyframe_stride) : 0x7fffffff;
    return period;
}

static __forceinline bool c_gui_widget_verify_animation_period(long period)
{
    bool result = true;
    // match: 0x4a34a8: a literal divisor makes frame_period a constant; the variable divisor keeps its one-time guarded initialization (guard 0x119a564)
    const real frames_per_second = 60.0f;
    static real const frame_period = 1000.0f / frames_per_second;
    if ((float)period <= frame_period)
        result = false;
    return result;
}


// @address 0x4a34a8 gui_widget_calculate_animation_transform
extern "C" void gui_widget_calculate_animation_transform(c_gui_widget *widget, e_animation_state animation_state, unsigned long start_time_milliseconds,
    unsigned long current_time_milliseconds,
    const s_widget_animation_definition *animation_definition, s_animation_transform *transform, real_vector2d *aspect_ratio_scale,
    bool initialize, bool combinative, bool *finished)
{
    long active_components = 0;
    if (animation_definition != NULL)
    {
        for (long component_index = 0; component_index < k_number_of_animated_widget_components; component_index++)
        {
            bool component_finished = true;
            const s_widget_component_animation_definition *component;
            long keyframe_size;
            switch (component_index)
            {
            case _widget_color:
                if (animation_definition->color_animation.index != -1)
                    component = (const s_widget_component_animation_definition *)tag_get(
                        animation_definition->color_animation.group_tag, animation_definition->color_animation.index);
                else
                    component = NULL;
                keyframe_size = 32;
                break;
            case _widget_position:
                if (animation_definition->position_animation.index != -1)
                    component = (const s_widget_component_animation_definition *)tag_get(
                        animation_definition->position_animation.group_tag, animation_definition->position_animation.index);
                else
                    component = NULL;
                keyframe_size = 28;
                break;
            case _widget_scale:
                if (animation_definition->scale_animation.index != -1)
                    component = (const s_widget_component_animation_definition *)tag_get(
                        animation_definition->scale_animation.group_tag, animation_definition->scale_animation.index);
                else
                    component = NULL;
                keyframe_size = 36;
                break;
            case _widget_rotation:
                if (animation_definition->rotation_animation.index != -1)
                    component = (const s_widget_component_animation_definition *)tag_get(
                        animation_definition->rotation_animation.group_tag, animation_definition->rotation_animation.index);
                else
                    component = NULL;
                keyframe_size = 32;
                break;
            case _widget_texture_coordinates:
                if (animation_definition->texture_coordinate_animation.index != -1)
                    component = (const s_widget_component_animation_definition *)tag_get(
                        animation_definition->texture_coordinate_animation.group_tag, animation_definition->texture_coordinate_animation.index);
                else
                    component = NULL;
                keyframe_size = 24;
                break;
            case _widget_sprite_frame:
                if (animation_definition->sprite_animation.index != -1)
                    component = (const s_widget_component_animation_definition *)tag_get(
                        animation_definition->sprite_animation.group_tag, animation_definition->sprite_animation.index);
                else
                    component = NULL;
                keyframe_size = 20;
                break;
            case _widget_font:
                if (animation_definition->font_animation.index != -1)
                    component = (const s_widget_component_animation_definition *)tag_get(
                        animation_definition->font_animation.group_tag, animation_definition->font_animation.index);
                else
                    component = NULL;
                keyframe_size = 20;
                break;
            default:
                // match: 0x4a34a8: unreachable hint omits dead branch check
                __assume(0);
            }
            if (component == NULL)
                continue;

            long period = c_gui_widget_get_animation_period(component, keyframe_size);
            const c_function_definition *function = &component->default_transition_function;
            if (!c_gui_widget_verify_animation_period(period))
                continue;

            long animation_time = (long)(current_time_milliseconds - start_time_milliseconds);
            long loop_count = period > 0 ? animation_time / period : 0;
            long keyframe_count = component->keyframe_count;
            bool looping = (component->flags & 1) != 0;
            bool ping_pong = (!looping && (component->flags & 2) != 0) ? true : false;
            bool play_once = (!looping && !ping_pong) ? true : false;
            long direction = ping_pong ? ((loop_count & 1) ? -1 : 1) : 1;
            if (play_once)
                component_finished = loop_count >= 1;
            else
                component_finished = false;
            if (component_finished)
                animation_time = period;
            else
                animation_time -= loop_count * period;

            long keyframe_indices[2];
            if (keyframe_count > 1)
            {
                if (direction > 0)
                {
                    if (play_once && loop_count > 1)
                    {
                        keyframe_indices[0] = keyframe_count - 1;
                        keyframe_indices[1] = keyframe_indices[0];
                    }
                    else
                    {
                        keyframe_indices[0] = 0;
                        keyframe_indices[1] = keyframe_indices[0] + 1;
                        while (keyframe_indices[1] < keyframe_count - 1)
                        {
                            const s_keyframe_block_base *keyframe = component->get_keyframe(keyframe_indices[1], keyframe_size);
                            if (animation_time <= keyframe->time_offset_milliseconds)
                                break;
                            keyframe_indices[0]++;
                            keyframe_indices[1]++;
                        }
                    }
                }
                else
                {
                    keyframe_indices[0] = keyframe_count - 1;
                    keyframe_indices[1] = keyframe_indices[0] - 1;
                    while (keyframe_indices[1] > 0)
                    {
                        const s_keyframe_block_base *keyframe = component->get_keyframe(keyframe_indices[1], keyframe_size);
                        long remaining = period - keyframe->time_offset_milliseconds;
                        if (animation_time <= remaining)
                            break;
                        keyframe_indices[0]--;
                        keyframe_indices[1]--;
                    }
                }
            }
            else
            {
                keyframe_indices[1] = 0;
                keyframe_indices[0] = keyframe_indices[1];
            }

            const s_keyframe_block_base *keyframes[2];
            keyframes[0] = component->get_keyframe(keyframe_indices[0], keyframe_size);
            keyframes[1] = component->get_keyframe(keyframe_indices[1], keyframe_size);
            if (keyframes[0] == NULL || keyframes[1] == NULL)
                continue;

            long keyframe_delta = (keyframes[1]->time_offset_milliseconds - keyframes[0]->time_offset_milliseconds) >= 0 ? (keyframes[1]->time_offset_milliseconds - keyframes[0]->time_offset_milliseconds)
                                                                                 : -(keyframes[1]->time_offset_milliseconds - keyframes[0]->time_offset_milliseconds);
            float progress = keyframe_delta > 0 ? fabsf((float)(animation_time - keyframes[0]->time_offset_milliseconds) / (float)keyframe_delta) : 0.0f;

            switch (component_index)
            {
            case _widget_color:
                apply_color_animation(transform, progress, combinative, (const s_color_keyframe_block *)keyframes[0],
                    (const s_color_keyframe_block *)keyframes[1], function);
                break;
            case _widget_position:
                apply_position_animation(transform, progress, combinative, aspect_ratio_scale,
                    (const s_position_keyframe_block *)keyframes[0], (const s_position_keyframe_block *)keyframes[1], function);
                break;
            case _widget_scale:
                apply_scale_animation(widget, transform, progress, combinative, (const s_scale_keyframe_block *)keyframes[0],
                    (const s_scale_keyframe_block *)keyframes[1], function);
                break;
            case _widget_rotation:
                apply_rotation_animation(widget, transform, progress, combinative,
                    (const s_rotation_keyframe_block *)keyframes[0], (const s_rotation_keyframe_block *)keyframes[1], function);
                break;
            case _widget_texture_coordinates:
                apply_texture_coordinate_animation(transform, progress, combinative, (const s_texture_coordinate_keyframe_block *)keyframes[0],
                    (const s_texture_coordinate_keyframe_block *)keyframes[1], function);
                break;
            case _widget_sprite_frame:
                apply_sprite_animation(transform, progress, combinative, (const s_sprite_keyframe_block *)keyframes[0],
                    (const s_sprite_keyframe_block *)keyframes[1], function);
                break;
            case _widget_font:
                transform->font = PIN(keyframes[0]->anchoring, 0, 10);
                break;
            default:
                // match: 0x4a34a8: unreachable hint omits dead branch check
                __assume(0);
            }

            active_components |= (1 << component_index);
            *finished |= component_finished;
        }
    }
    if (active_components == 0)
        *finished = true;
}
