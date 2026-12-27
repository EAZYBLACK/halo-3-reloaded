// interfacelibxbox/c_gui_text_widget.obj: from the records 0x4e4cb0 0x4e4d70 0x4e4e08 0x4e5518 0x4e55b8 0x4e5638 0x4e56c0 0x4e5910 0x4e5db8 0x4e5f40 0x4e5fb0 0x4e61a0 0x4e61e0 0x4e6228 0x4e62a0
// @flags /TP /O2 /Oc
#include "interface/c_gui_text_widget.h"
#include "interface/gui_widget.h"
#include "interface/core_widget_definition.h"
#include "interface/c_gui_screen_widget.h"
#if defined(HALO3_64BIT)
#include "interface/gui_screens/main_menu/gui_screen_main_menu.h"
#endif
#include "math/real_math_types.h"
#include <string.h>
#include "math/real_math.h"
#include "memory/static_arrays.h"
#include "tag_files/tag_groups.h"
#include "tag_files/string_ids.h"
#include "shell/shell.h"
#include "interface/gui_animation_transform.h"
#include "interface/user_interface.h"
#include "text/unicode.h"
#include "rasterizer/rasterizer_main.h"
#include "interface/user_interface_utilities.h"
#include "text/text_group.h"
#include "interface/c_gui_list_widget.h"
#include "rasterizer/rasterizer_video_mode_types.h"
#include "rasterizer/rasterizer.h"
#include "rasterizer/rasterizer_render_globals_types.h"
#include "interface/gui_data.h"
#include "interface/c_gui_list_item_widget.h"
#include "interface/user_interface_shared_globals.h"
#include "interface/gui_widget_hierarchy.h"
#include "math/color_math.h"
#include "memory/datum_index.h"
#include "cseries/global_real_argb_colors.h"
// @address 0x4fe8c0 ??0c_gui_text_widget@@QAA@XZ
// @address 0x4fe980 ?initialize@c_gui_text_widget@@UAAXPBUs_text_widget_block@@@Z
// @address 0x4ff128 ?set_string_from_string_id@c_gui_text_widget@@AAA_NPAV?$c_static_wchar_string@$0EAA@@@PAVc_gui_widget@@J_N@Z
// @address 0x4ff1c8 ?update_render_state@c_gui_text_widget@@UAAXK@Z
// @address 0x4ff248 ?set_animated_state_baseline@c_gui_text_widget@@UAAXPAUs_animation_transform@@@Z
// @address 0x4ffa28 ?add_definition_fields@c_gui_text_widget@@SAXPBUs_text_widget_definition@@PAUs_runtime_text_widget_definition@@PATreal_rectangle2d@@_N@Z
// @address 0x4ffc20 ?set_text_internal@c_gui_text_widget@@AAAXPB_WPBUs_text_source_data@1@_N@Z
// @address 0x4ffe10 ?get_text@c_gui_text_widget@@UAAPB_WXZ
// @address 0x4ffe50 ?set_text@c_gui_text_widget@@UAAXPB_W@Z
// @address 0x4ffe98 ?set_text_from_string_id@c_gui_text_widget@@UAAXPAVc_gui_screen_widget@@J@Z


#include "interface/gui_text_widget_colors.h"
// @address 0x3b290 global_real_argb_colors

// @address 0x3b2c0 k_argb_red
// @rdata 0x8203b2c0..0x8203b2d0
static const real_argb_color k_argb_red = { 1.0f, 1.0f, 0.0f, 0.0f };
// @rdata-end

// @address 0x3b300 k_argb_yellow
// @rdata 0x8203b300..0x8203b310
static const real_argb_color k_argb_yellow = { 1.0f, 1.0f, 1.0f, 0.0f };
// @rdata-end

// @address 0x76b788 g_gui_text_widget_color_1
const real_argb_color *g_gui_text_widget_color_1 = &k_argb_red;
// @address 0x76b798 g_gui_text_widget_color_6
const real_argb_color *g_gui_text_widget_color_6 = &k_argb_yellow;


#include "interface/user_interface_text_types.h"

#include "interface/text_widget_definition.h"

#include "interface/user_interface_text_render.h"
#include "text/draw_string.h"
#include "text/font_id_types.h"


static __forceinline real_rgb_color *c_gui_text_widget_set_real_rgb_color(real_rgb_color *color, float red, float green, float blue)
{
    color->red = red;
    color->green = green;
    color->blue = blue;
    return color;
}
static __forceinline real_argb_color *c_gui_text_widget_set_real_argb_color(real_argb_color *color, float alpha, float red, float green, float blue)
{
    color->alpha = alpha;
    c_gui_text_widget_set_real_rgb_color(&color->rgb, red, green, blue);
    return color;
}
static __forceinline void c_gui_text_widget_set_animated_state_baseline_base(s_animation_transform *baseline)
{
    c_gui_text_widget_set_real_argb_color(&baseline->color, 1.0f, 1.0f, 1.0f, 1.0f);
    set_real_point3d(&baseline->position, 0.0f, 0.0f, 0.0f);
    set_real_vector2d(&baseline->scale, 1.0f, 1.0f);
    set_real_point2d(&baseline->local_scale_origin, 0.0f, 0.0f);
    baseline->rotation_angle_radians = 0.0f;
    baseline->sine_rotation_angle = 0.0f;
    baseline->cosine_rotation_angle = 1.0f;
    set_real_point2d(&baseline->local_rotation_origin, 0.0f, 0.0f);
    set_real_point2d(&baseline->texture_uv, 0.0f, 0.0f);
    baseline->bitmap_sprite_sequence = 0;
    baseline->bitmap_sprite_frame = 0;
    baseline->font = _terminal_font;
}

class c_font_cache_base;


c_gui_text_widget::c_gui_text_widget() : c_gui_widget(_gui_text)
{
}

void c_gui_text_widget::initialize(const struct s_text_widget_block *template_and_override_block)
{
    if (template_and_override_block != 0)
    {
        const s_text_widget_block *block = template_and_override_block;
        real_rectangle2d parent_bounds;
        m_parent.get_value()->get_authored_bounds(&parent_bounds);
        s_runtime_text_widget_definition *definition = &this->definition;
        bool replace = false;
        if (block->widget_template_reference.index != -1)
        {
            long template_index = datum_index_to_absolute_index(block->widget_template_reference.index);
            add_definition_fields((const s_text_widget_definition *)global_tag_instances[template_index].definition, definition, &parent_bounds,
                replace);
            replace = true;
        }
        add_definition_fields(&block->override_definition, definition, &parent_bounds, replace);
        user_interface_precache_common_characters(this->definition.font);
    }
    m_name = this->definition.core.widget_identifier;
    c_gui_widget::initialize();
}

bool c_gui_text_widget::set_string_from_string_id(c_static_wchar_string<1024> *static_wchar_string, c_gui_widget *string_list_owner, long value_name, bool forcibly_set_text)
{
    bool result = false;
    s_text_source_data source_data;
    if (value_name != -1 && value_name != 0)
    {
        if (string_list_owner->get_string_by_string_id(value_name, static_wchar_string))
        {
            source_data.type = c_gui_text_widget::s_text_source_data::_source_string_id;
            source_data.name = value_name;
            set_text_internal(static_wchar_string->get_string(), &source_data, forcibly_set_text);
            result = true;
        }
    }
    return result;
}

void c_gui_text_widget::update_render_state(unsigned long current_milliseconds)
{
    c_gui_widget::update_render_state(current_milliseconds);
    c_gui_screen_widget *parent_screen = get_parent_screen();
    if (parent_screen != 0 && !parent_screen->transitioning_out())
    {
        get_text_internal()->update(-1);
    }
}

void c_gui_text_widget::set_animated_state_baseline(s_animation_transform *transform)
{
    c_gui_text_widget_set_animated_state_baseline_base(transform);
    c_gui_text_widget_set_real_argb_color(&transform->color, 1.0f, 1.0f, 1.0f, 1.0f);
    transform->font = definition.font;
}

// @address 0x4ff2d0 ?compute_text_bounds@c_gui_text_widget@@AAAXPBTrectangle2d@@Treal_point2d@@MMMMMPAT3@PATreal_rectangle2d@@3PAM@Z
void c_gui_text_widget::compute_text_bounds(const rectangle2d *window_bounds, real_point2d rotation_origin, float position_x,
    float position_y, float depth, float scale_i, float scale_j, real_point2d *out_rotation_origin, real_rectangle2d *out_transformed_text_rect, real_rectangle2d *out_transformed_clip_rect,
    float *out_glyph_scale)
{
    s_runtime_core_widget_definition *core_definition = get_core_definition();
    float origin_dx = position_x - core_definition->runtime_bounds.x0;
    float origin_dy = position_y - core_definition->runtime_bounds.y0;
    gui_real_rectangle2d bounds;
    get_unprojected_bounds(&bounds, true, true, false);
    rotation_origin.x += origin_dx;
    rotation_origin.y += origin_dy;
    real_point3d min_point;
    real_point3d max_point;
    min_point.z = depth;
    max_point.z = depth;
    float average = (scale_i + scale_j) * 0.5f;
    c_user_interface_text *text_source = get_text_internal();
    min_point.x = text_source->layout_origin.x + bounds.vertex[0].x;
    min_point.y = text_source->layout_origin.y + bounds.vertex[0].y;
    max_point.x = text_source->layout_origin.x + bounds.vertex[3].x;
    max_point.y = text_source->layout_origin.y + bounds.vertex[3].y;
    gui_real_rectangle2d::transform_real_point3d(&min_point, window_bounds);
    gui_real_rectangle2d::transform_real_point3d(&max_point, window_bounds);

    real_rectangle2d flat_bounds;
    flat_bounds.x0 = min_point.x;
    flat_bounds.x1 = max_point.x;
    flat_bounds.y0 = min_point.y;
    flat_bounds.y1 = max_point.y;
    float width = bounds.vertex[3].x - bounds.vertex[0].x;
    float scale;
    if (width > 0.0f)
        scale = (flat_bounds.x1 - flat_bounds.x0) / width;
    else
        scale = 1.0f;
    scale *= average;

    set_real_point3d(&min_point, bounds.vertex[0].x, bounds.vertex[0].y, depth);
    set_real_point3d(&max_point, bounds.vertex[3].x, bounds.vertex[3].y, depth);
    gui_real_rectangle2d::transform_real_point3d(&min_point, window_bounds);
    gui_real_rectangle2d::transform_real_point3d(&max_point, window_bounds);

    real_rectangle2d output_bounds;
    output_bounds.x0 = min_point.x;
    output_bounds.y0 = min_point.y;
    output_bounds.x1 = max_point.x;
    output_bounds.y1 = max_point.y;

    if (out_rotation_origin != 0)
        *out_rotation_origin = rotation_origin;
    if (out_transformed_text_rect != 0)
        *out_transformed_text_rect = flat_bounds;
    if (out_transformed_clip_rect != 0)
        *out_transformed_clip_rect = output_bounds;
    if (out_glyph_scale != 0)
        *out_glyph_scale = scale;
}

void c_gui_text_widget::add_definition_fields(const s_text_widget_definition *source_definition,
                  s_runtime_text_widget_definition *dest_definition,
                  real_rectangle2d *positioning_bounds, bool was_templated)
{
    const s_user_interface_shared_globals *globals = (const s_user_interface_shared_globals *)((char *)::user_interface_shared_tag_globals_try_and_get());
    c_gui_widget::add_definition_fields(_gui_text, &source_definition->core, &dest_definition->core, positioning_bounds, was_templated);
    if (source_definition->value_override_list != 0 && source_definition->value_override_list != -1)
        dest_definition->value_override_list = source_definition->value_override_list;
    if (source_definition->value_identifier != 0 && source_definition->value_identifier != -1)
        dest_definition->value_identifier = source_definition->value_identifier;
    if (globals)
    {
        real_argb_color zero = real_argb_color();
        bool color_is_zero = memcmp(&dest_definition->text_color, &zero, sizeof(zero)) == 0;
        if (source_definition->text_color_preset != 0 || color_is_zero)
        {
            if (source_definition->text_color_preset == 0 && globals->color_presets.count() > 0)
                dest_definition->text_color = globals->color_presets[0].color;
            else
            {
                for (long index = 0; index < globals->color_presets.count(); ++index)
                {
                    const s_color_preset *color = &globals->color_presets[index];
                    if (source_definition->text_color_preset == color->name)
                    {
                        dest_definition->text_color = color->color;
                        break;
                    }
                }
            }
        }
    }
    if (source_definition->font >= 0 && source_definition->font < k_public_font_id_count && source_definition->font != _terminal_font)
        dest_definition->font = source_definition->font;
}

real_argb_color *c_gui_text_widget::get_cumulative_color_tint(real_argb_color *tint)
{
    *tint = m_animated_state.color;
    tint->alpha = definition.text_color.alpha * tint->alpha;
    tint->rgb.red = definition.text_color.rgb.red * tint->rgb.red;
    tint->rgb.green = definition.text_color.rgb.green * tint->rgb.green;
    tint->rgb.blue = definition.text_color.rgb.blue * tint->rgb.blue;
    return tint;
}

void c_gui_text_widget::set_text_internal(const wchar_t *string, const s_text_source_data *source_data, bool forcibly_set)
{
    bool changed = false;
    if (source_data->type != m_text_source_data.type)
    {
        changed = true;
    }
    else
    {
        switch (source_data->type)
        {
        case -1:
            break;
        case c_gui_text_widget::s_text_source_data::_source_raw:
            changed = true;
            break;
        case c_gui_text_widget::s_text_source_data::_source_string_id:
            changed = source_data->name != m_text_source_data.name;
            break;
        case c_gui_text_widget::s_text_source_data::_source_exported_data:
            changed = source_data->name != m_text_source_data.name ||
                source_data->element_handle != m_text_source_data.element_handle ||
                wcscmp(string, get_text_internal()->get_string()) != 0;
            break;
        default:
            // match: 0x4ffc20: unreachable default lets the type switch lower to a biased jump table (addi 1, bctr) instead of cmplwi compare chains
            __assume(0);
        }
    }
    if (changed || forcibly_set)
    {
        bool overflowed = false;
        bool has_tags = false;
        c_gui_screen_widget *parent_screen = get_parent_screen();
        if (parent_screen != 0)
        {
            if (string != 0)
            {
                const wchar_t *open = wcschr(string, L'<');
                const wchar_t *close = open != 0 ? wcschr(open, L'>') : 0;
                has_tags = close != 0;
            }
            get_text_internal()->set_string(string, has_tags, parent_screen->get_screen_index());
            if (get_text_internal()->has_overflowed())
                overflowed = true;
            if (overflowed)
                definition.core.flags |= FLAG(s_text_widget_definition::_text_clipped_insufficient_buffer_size_bit);
            else
                definition.core.flags &= ~FLAG(s_text_widget_definition::_text_clipped_insufficient_buffer_size_bit);
            m_text_source_data = *source_data;
        }
    }
}

const wchar_t *c_gui_text_widget::get_text(void)
{
    return get_text_internal()->get_string();
}

void c_gui_text_widget::set_text(const wchar_t *string)
{
    if (string != 0)
    {
        s_text_source_data source_data;
        source_data.type = c_gui_text_widget::s_text_source_data::_source_raw;
        set_text_internal(string, &source_data, true);
    }
}

void c_gui_text_widget::set_text_from_string_id(c_gui_screen_widget *parent_screen, long parent_screen_string_id)
{
    c_static_wchar_string<1024> string;
    if (parent_screen != 0)
    {
        if (parent_screen->get_string_by_string_id(parent_screen_string_id, &string))
        {
            set_text(string.get_string());
        }
    }
}

static __forceinline void c_gui_text_widget_global_string_get(long string_id, c_static_wchar_string<1024> *string)
{
    string->m_string[0] = 0;
    const s_user_interface_shared_globals *globals = (const s_user_interface_shared_globals *)((char *)::user_interface_shared_tag_globals_try_and_get());
    if (globals != 0 && globals->ui_string_list.index != -1)
        string_list_get_interface_string(globals->ui_string_list.index, string_id, string);
}

// 0x4e4e08 (c_gui_text_widget::update)
// @address 0x4fea18 ?update@c_gui_text_widget@@UAAXK@Z
void c_gui_text_widget::update(unsigned long current_milliseconds)
{
    
    this->c_gui_widget::update(current_milliseconds);
    if (!m_visible)
        return;
    c_gui_list_item_widget *list_item = gui_widget_get_parent_list_item(this);
    c_gui_widget *list = gui_widget_get_parent_list(this);
    long *definition_flags = (long *)get_core_definition();
    bool left_justified = (*definition_flags & FLAG(s_text_widget_definition::_left_justify_text_bit)) != 0;
    bool centered = !left_justified && (*definition_flags & FLAG(s_text_widget_definition::_right_justify_text_bit)) != 0;
    bool render_uppercase = (*definition_flags & FLAG(s_text_widget_definition::_uppercase_text_bit)) != 0;
    bool use_text = (*definition_flags & FLAG(s_text_widget_definition::_attach_string_to_exported_text_bit)) != 0;
    bool use_string_id = (*definition_flags & FLAG(s_text_widget_definition::_attach_string_to_exported_string_id_bit)) != 0;
    bool use_string_list = (*definition_flags & FLAG(s_text_widget_definition::_attach_string_to_exported_global_string_id_bit)) != 0;
    bool use_integer = (*definition_flags & FLAG(s_text_widget_definition::_attach_string_to_exported_integer_bit)) != 0;
    bool use_item_label = (*definition_flags & FLAG(s_text_widget_definition::_attach_string_to_parent_list_item_label_bit)) != 0;
    bool selected = (*definition_flags & FLAG(s_text_widget_definition::_use_brackets_to_indicate_focus_bit)) != 0 && list_item != 0 && list_item->within_focus_chain() &&
        list != 0 && list->get_enabled();
    bool found = false;
    bool was_selected = (*definition_flags & FLAG(s_text_widget_definition::_brackets_added_for_focus_current_frame_bit)) != 0;
    bool wrap_horizontally = (*definition_flags & FLAG(s_text_widget_definition::_do_not_wrap_horizontally_bit)) == 0;
    long justification = left_justified ? _text_justification_left : (centered == 0) + 1;
    long drop_shadow_style = (*definition_flags & FLAG(s_text_widget_definition::_standard_drop_shadow_bit)) ? _shadow_drop :
        (*definition_flags & FLAG(s_text_widget_definition::_no_drop_shadow_bit)) ? _shadow_none : _shadow_outline;
    this->get_text_internal()->set_render_uppercase(render_uppercase);
    this->get_text_internal()->set_drop_shadow_style(drop_shadow_style);
    this->get_text_internal()->set_justification(justification);
    this->get_text_internal()->set_font(m_animated_state.font);
    this->get_text_internal()->set_wrap_horizontally(wrap_horizontally);
    if (this->m_parent.get_value() == 0)
        return;
    c_gui_widget *parent = this->m_parent.get_value();
    c_gui_widget *screen = parent->m_type == _gui_button_key ? this->m_parent.get_value() : (c_gui_widget *)this->get_parent_screen();
    if (screen == 0)
        return;
    c_gui_text_widget::s_text_source_data source_data;
    c_static_wchar_string<1024> string;
    bool force = selected || was_selected;
    if (use_item_label && list_item != 0)
        found = this->set_string_from_string_id(&string, screen, list_item->m_definition.item_text_identifier, force);
    if (!found)
    {
        c_gui_screen_widget *parent_screen = this->get_parent_screen();
        c_gui_data *data = 0;
        long element_handle = -1;
        if (list != 0)
        {
            data = ((c_gui_list_widget *)list)->get_data();
            element_handle = get_element_handle();
        }
        if (parent_screen != 0 && definition.value_override_list != _string_id_empty_string && definition.value_override_list != -1)
        {
            c_gui_widget *named_list;
            if (definition.value_override_list == _string_id_gui__focused_list)
            {
                named_list = 0;
                if (!parent_screen->m_suppress_focus && parent_screen->m_current_focused_widget != 0)
                    named_list = gui_widget_get_parent_list(parent_screen->m_current_focused_widget);
            }
            else
            {
                named_list = ((c_gui_widget *)parent_screen)->get_child_widget(_gui_list, definition.value_override_list);
            }
            if (named_list != 0)
            {
                data = ((c_gui_list_widget *)named_list)->get_data();
                element_handle = ((c_gui_list_widget *)named_list)->get_focused_element_handle();
            }
        }
        if (data != 0)
        {
            
            long name = definition.value_identifier;
            if (use_integer)
            {
                unsigned long value = 0;
                if (data->get_integer_value(element_handle, name, (long *)&value))
                {
                    source_data.type = c_gui_text_widget::s_text_source_data::_source_exported_data;
                    source_data.name = name;
                    source_data.element_handle = element_handle;
                    string.print(L"%d", value);
                    this->set_text_internal(string.get_string(), &source_data, force);
                    found = true;
                }
            }
            if (!found && use_text && data->get_text_value(element_handle, name, &string))
            {
                source_data.type = c_gui_text_widget::s_text_source_data::_source_exported_data;
                source_data.name = name;
                source_data.element_handle = element_handle;
                this->set_text_internal(string.get_string(), &source_data, force);
                found = true;
            }
            if (!found && use_string_id)
            {
                long string_id = -1;
                if (data->get_string_id_value(element_handle, name, &string_id))
                    found = this->set_string_from_string_id(&string, screen, string_id, force);
            }
            if (!found && use_string_list)
            {
                const s_user_interface_shared_globals *globals =
                    (const s_user_interface_shared_globals *)((char *)::user_interface_shared_tag_globals_try_and_get());
                if (globals != 0 && globals->ui_string_list.index != -1)
                {
                    long string_id = -1;
                    if (data->get_string_id_value(element_handle, name, &string_id) &&
                        multilingual_unicode_string_list_test_string(globals->ui_string_list.index, string_id) &&
                        string_list_get_interface_string(globals->ui_string_list.index, string_id, &string))
                    {
                        source_data.type = c_gui_text_widget::s_text_source_data::_source_string_id;
                        source_data.name = string_id;
                        this->set_text_internal(string.get_string(), &source_data, force);
                        found = true;
                    }
                }
            }
            if (!found && (use_text || use_string_id || use_string_list || use_integer))
            {
                source_data.type = c_gui_text_widget::s_text_source_data::_source_raw;
                source_data.name = name;
                this->set_text_internal(string.get_string(), &source_data, force);
                found = true;
            }
        }
    }
    if (!found)
        found = this->set_string_from_string_id(&string, screen, definition.value_identifier, force);
    if (selected && found)
    {
        c_static_wchar_string<1024> prefix;
        c_static_wchar_string<1024> decorated;
        c_gui_text_widget_global_string_get(_string_id_gui__list_selection_left_bracket, &prefix);
        decorated.append(prefix.get_string());
        decorated.append(string.get_string());
        c_gui_text_widget_global_string_get(_string_id_gui__list_selection_right_bracket, &prefix);
        decorated.append(prefix.get_string());
        this->set_text_internal(decorated.get_string(), &source_data, force);
    }
    if (selected)
        *definition_flags |= FLAG(s_text_widget_definition::_brackets_added_for_focus_current_frame_bit);
    else
        *definition_flags &= ~FLAG(s_text_widget_definition::_brackets_added_for_focus_current_frame_bit);
}


// @address 0x4fff10 ?get_text_bounds@c_gui_text_widget@@QAA_NPAVc_font_cache_base@@PATrectangle2d@@@Z
bool c_gui_text_widget::get_text_bounds(c_font_cache_base *font_cache, rectangle2d *bounds)
{
    bool result = false;
    rectangle2d screen_bounds;
    XVIDEO_MODE *video_mode = rasterizer_get_is_widescreen();
    screen_bounds.y0 = 0;
    if (video_mode->fIsWideScreen != 0)
    {
        screen_bounds.x0 = 0;
        screen_bounds.x1 = (short)c_rasterizer::render_globals.k_render_resolution_x;
        screen_bounds.y1 = (short)c_rasterizer::render_globals.k_render_resolution_y;
    }
    else
    {
        screen_bounds.x0 = 0;
        screen_bounds.x1 = 640;
        screen_bounds.y1 = 480;
    }

    real_rectangle2d flat_bounds;
    compute_text_bounds(&screen_bounds, m_animated_state.local_rotation_origin, m_animated_state.position.x,
        m_animated_state.position.y, m_animated_state.position.z,
        m_animated_state.scale.i, m_animated_state.scale.j, 0, &flat_bounds, 0, 0);
    if (flat_bounds.y1 - flat_bounds.y0 > 0.0f && flat_bounds.x1 - flat_bounds.x0 > 0.0f)
    {
        rectangle2d text_rectangle;
        text_rectangle.y0 = (short)flat_bounds.y0;
        text_rectangle.x0 = (short)flat_bounds.x0;
        text_rectangle.y1 = (short)flat_bounds.y1;
        text_rectangle.x1 = (short)flat_bounds.x1;
        result = ((c_user_interface_text *)get_text_internal())
                     ->compute_text_bounds(font_cache, 0, &text_rectangle, (float)definition.core.render_depth_bias, &text_rectangle, bounds);
    }
    return result;
}

// @address 0x4ff520 ?assemble_render_data@c_gui_text_widget@@UAAXPAUs_gui_widget_render_data@@PBTrectangle2d@@W4e_controller_index@@_N33@Z
void c_gui_text_widget::assemble_render_data(s_gui_widget_render_data *render_data, const rectangle2d *window_bounds,
    e_controller_index local_controller_index, bool apply_translation, bool apply_scale, bool apply_rotation)
{
    c_gui_widget::assemble_render_data(render_data, window_bounds, local_controller_index, apply_translation, apply_scale, apply_rotation);
    real_argb_color color;
    bool use_debug_color = (m_flags & (1 << c_gui_widget::_debug_name_bit)) != 0;
    if (use_debug_color)
    {
        const real_argb_color *selected_color;
        switch (m_type)
        {
        case _gui_text:
            selected_color = &global_real_argb_colors[_global_color_white];
            break;
        case _gui_bitmap:
            selected_color = g_gui_text_widget_color_1;
            break;
        case _gui_model:
            selected_color = global_real_argb_green;
            break;
        case _gui_group:
        case _gui_button_key:
            selected_color = global_real_argb_blue;
            break;
        case _gui_list_item:
            selected_color = &global_real_argb_colors[_global_color_cyan];
            break;
        case _gui_slider:
            selected_color = g_gui_text_widget_color_6;
            break;
        case _gui_list:
            selected_color = global_real_argb_magenta;
            break;
        case _gui_screen:
            selected_color = global_real_argb_orange;
            break;
        default:
            selected_color = &global_real_argb_colors[_global_color_grey];
            break;
        }
        color = *selected_color;
    }
    else
    {
        get_cumulative_color_tint(&color);
    }
    real_argb_color shadow_color;
    shadow_color.alpha = 1.0f;
    shadow_color.rgb.blue = 0.0f;
    shadow_color.rgb.green = 0.0f;
    shadow_color.rgb.red = 0.0f;
    const s_user_interface_shared_globals *globals = user_interface_shared_tag_globals_try_and_get();
    if (globals != 0 && globals->default_text_shadow_color.alpha > 0.0f)
        shadow_color = globals->default_text_shadow_color;
    c_user_interface_text *text = get_text_internal();
    float shadow_alpha = 0.0f;
    if (text->get_drop_shadow_style() != _shadow_none)
        shadow_alpha = color.alpha * shadow_color.alpha;
    s_gui_text_widget_extra_large_render_data *text_render_data = static_cast<s_gui_text_widget_extra_large_render_data *>(render_data);
    text = get_text_internal();
    text_render_data->font = text->get_font();
    text = get_text_internal();
    text_render_data->style = text->get_style();
    text = get_text_internal();
    text_render_data->justification = text->get_justification();
    text = get_text_internal();
    text_render_data->drop_shadow_style = text->get_drop_shadow_style();
    text_render_data->color = real_a_rgb_color_to_pixel32(color.alpha, &color.rgb);
    text_render_data->shadow_color = real_a_rgb_color_to_pixel32(shadow_alpha, &shadow_color.rgb);
#if !defined(_XBOX) || defined(__clang__)
    // An offset black shadow doubles the strokes of black roster text.
    if ((m_name == _string_id_global__name || m_name == _string_id_gui__name_hilite || m_name == _string_id_gui__service_tag) &&
        !(text_render_data->color & 0xffffff)) {
        text_render_data->drop_shadow_style = _shadow_none;
        text_render_data->shadow_color = 0;
    }
#endif
    text = get_text_internal();
    text_render_data->wrap_horizontally = text->get_wrap_horizontally();
    text = get_text_internal();
    text_render_data->align_vertically = text->get_align_vertically();
    text_render_data->tab_stop_count = 16;
    text_render_data->rotation_angle_radians = m_animated_state.rotation_angle_radians;
    get_text_internal()->get_tab_stops(text_render_data->tab_stops, &text_render_data->tab_stop_count);
    compute_text_bounds(window_bounds, m_animated_state.local_rotation_origin, m_animated_state.position.x,
        m_animated_state.position.y, m_animated_state.position.z,
        m_animated_state.scale.i, m_animated_state.scale.j, &text_render_data->rotation_origin, &text_render_data->bounds_rect,
        &text_render_data->clip_rect, &text_render_data->glyph_scale);
    wchar_t *render_text = text_render_data->text;
    long text_length = get_text_buffer_size();
    ustrnzcpy(render_text, get_text(), text_length);
    if (get_text_internal()->get_render_uppercase())
        ustrnupr(render_text, NUMBEROF(text_render_data->text));

#if defined(HALO3_64BIT)
    // The PC Guide prompt adds a third shortcut online. Keyboard prompts can be wider than
    // the footer's background, so fit the resolved glyphs with matching side insets.
    c_gui_widget *parent = get_parent();
    if (parent && parent->m_type == _gui_button_key &&
        (m_text_source_data.name == _string_id_gui__main_menu_online ||
            m_text_source_data.name == _string_id_gui__main_menu_offline))
    {
        auto *screen = get_parent_screen();
        if (screen && screen->m_name == _string_id_gui__main_menu)
        {
            constexpr long k_main_menu_panel_background = 0x2462;
            for (auto *group = screen->get_children(); group; group = group->get_next())
            {
                c_gui_widget *panel = group->get_child_widget(_gui_bitmap, k_main_menu_panel_background);
                if (!panel)
                    continue;
                gui_real_rectangle2d panel_bounds;
                panel->get_unprojected_bounds(&panel_bounds, true, true, false);
                const float panel_z = panel->get_animated_state()->position.z;
                const auto &left = panel_bounds.vertex[0];
                const auto &right = panel_bounds.vertex[3];
                real_point3d panel_left = { left.x, left.y, panel_z };
                real_point3d panel_right = { right.x, right.y, panel_z };
                gui_real_rectangle2d::transform_real_point3d(&panel_left, window_bounds);
                gui_real_rectangle2d::transform_real_point3d(&panel_right, window_bounds);
                user_interface_text_fit_single_line(text_render_data, render_text, panel_left.x, panel_right.x);
                break;
            }
        }
    }
#endif
}
