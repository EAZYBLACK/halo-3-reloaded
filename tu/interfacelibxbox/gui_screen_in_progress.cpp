// interfacelibxbox/gui_screen_in_progress.obj: from the records 0x4c1548 0x4c1598 0x4c1770 0x4c1a60 0x4c1af0 0x4c1b28 0x4c1bf8 0x4c1c80 0x4c1dc0
// @compiler xdk6130
// @flags /TP /O2 /Oc
#include <stddef.h>
#include "objects/object_change_color_types.h"
#include "interface/gui_screen_in_progress_externs.h"
#include "interface/gui_screens/gui_screen_in_progress.h"
#include "memory/static_arrays.h"
#include "shell/shell.h"
#include "interface/gui_widget_types.h"
#include "interface/c_gui_bitmap_widget.h"
#include "interface/user_interface_messages.h"
#include "interface/user_interface.h"
#include "interface/user_interface_session.h"
#include "interface/user_interface_utilities.h"
#include "interface/experience_rank_types.h"
#include "interface/experience_grade_types.h"
#include "interface/c_gui_text_widget.h"
#include "tag_files/string_ids.h"

#include "game/player_configuration.h"
#include "game/multiplayer_game_hopper.h"

class c_font_cache_base;
class c_gui_widget;
struct s_player_appearance;
struct s_player_configuration;
class c_gui_selected_item;



#include "interface/gui_data.h"



#include "interface/user_interface_shared_globals.h"

#include "interface/gui_widget.h"
#include "interface/c_gui_screen_widget.h"
#include "interface/gui_screen_widget_legacy.h"


#include "interface/user_interface_global_string_inlines.h"
#include "interface/bitmap_widget_definition.h"


// @address 0x4d9398 ?update@c_gui_screen_in_progress@@UAAXK@Z
void c_gui_screen_in_progress::update(unsigned long current_milliseconds)
{
    c_gui_screen_widget::update(current_milliseconds);
    set_text_widget_string_id(_string_id_global__title, m_title);
    set_text_widget_string_id(_string_id_gui__message, m_message);
}

// @address 0x4d93e8 ?update@c_gui_spartan_milestone@@UAAXK@Z
void c_gui_spartan_milestone::update(unsigned long current_milliseconds)
{
    c_gui_screen_widget::update(current_milliseconds);
    c_gui_data *data = 0;
    for (long index = 0; index < m_datasource_count; index++)
    {
        if (m_datasource[index]->get_name() == _string_id_gui__spartan_milestone_items)
        {
            data = m_datasource[index];
            break;
        }
    }
    if (data != 0)
    {
        long element = data->get_first_element_handle();
        if (element != -1)
        {
            long title;
            while (!data->get_integer_value(element, _string_id_global__value, &title) || title != m_player_milestone)
            {
                element = data->get_next_element_handle(element);
                if (element == -1)
                    break;
            }
            if (element != -1)
            {
                c_gui_widget *sprite = get_child_widget(_gui_bitmap, _string_id_global__image);
                if (sprite != 0)
                {
                    if (data->get_integer_value(element, _string_id_global__image, &title))
                    {
                        sprite->set_visible(true);
                        ((c_gui_bitmap_widget *)sprite)->set_sprite_frame(title);
                        // TU2 (12070): flag 0x400 draws the icon with explicit shader -2 (see c_gui_bitmap_widget::
                        // assemble_render_data); set for the first milestone, cleared for the others.
                        if (m_player_milestone == _experience_milestone_recruit)
                            ((c_gui_bitmap_widget *)sprite)->m_definition.flags |= FLAG(s_bitmap_widget_definition::_render_as_au2_playlist_rating);
                        else
                            ((c_gui_bitmap_widget *)sprite)->m_definition.flags &= ~FLAG(s_bitmap_widget_definition::_render_as_au2_playlist_rating);
                    }
                    else
                    {
                        sprite->set_visible(false);
                    }
                }
                set_text_widget_string_id_from_datasource(_string_id_global__title, _string_id_gui__spartan_milestone_items, element, _string_id_global__title);
                set_text_widget_string_id_from_datasource(_string_id_global__description, _string_id_gui__spartan_milestone_items, element, _string_id_global__description);
            }
        }
    }
    update_player_strip();
    long name;
    if (GetTickCount() > m_allow_dismiss_time)
        name = _string_id_gui__button_key_a_ok;
    else
        name = _string_id_gui__button_key_wait;
    gui_screen_widget_load_display_group_by_name(this, c_gui_screen_widget::_display_group_type_button_key, name);
}

// @address 0x4d9670 ?update_player_strip@c_gui_spartan_milestone@@AAAXXZ
void c_gui_spartan_milestone::update_player_strip()
{
    int index;
    const s_player_configuration *info;
    c_gui_widget *widget;
    int found;
    wchar_t title[256];
    wchar_t text[1024];
    wchar_t row_text[1024];
    wchar_t category_text[1024];

    index = get_driving_controller();
    if (index == -1 || index == 255 ||
        (index = ::user_interface_session_get_player_at_local_controller((e_controller_index)index)) == -1 ||
        (info = user_interface_session_get_player_data(index)) == 0)
    {
        transition_out_with_transition_type(_transition_out_normal, _screen_transition_type_normal);
        return;
    }
    // TU2 (12070): the rank, its text and the experience shown are the player's rank in their current playlist.
    long global_experience = 0;
    long global_rank = 0;
    long global_grade = 0;
    long hopper_experience = 0;
    long hopper_rank = _experience_rank_none;
    long hopper_grade = _experience_grade_one;
    multiplayer_game_hopper_compute_player_experience_rank_and_grade(info, &global_experience, &global_rank, &global_grade,
        &hopper_experience, &hopper_rank, &hopper_grade);
    widget = get_child_widget(_gui_text, _string_id_global__player_name);
    if (widget)
        ((c_gui_text_widget *)widget)->set_text(info->host.name);
    text[0] = 0;
    if (info->client.appearance.player_model_choice == _player_model_choice_elite)
        found = user_interface_global_string_get_unchecked(_string_id_global__dervish, text);
    else
        found = user_interface_global_string_get_unchecked(_string_id_global__masterchief, text);
    if ((unsigned char)found)
    {
        title[0] = 0;
        ((c_static_wchar_string<256> *)title)->print(L"%s - %s", text, info->client.appearance.service_tag);
        gui_screen_widget_set_text_widget_text(this, _string_id_gui__service_tag, title);
    }
    widget = get_child_widget(_gui_bitmap, _string_id_gui__experience);
    if (widget)
    {
        widget->set_visible(true);
        unsigned int row = hopper_rank;
        unsigned int column = hopper_grade;
        int value = -1;
        if (row <= _experience_rank_general && column <= _experience_grade_four)
            value = g_experience_rank_icon_element_handles[row][column];
        ((c_gui_bitmap_widget *)widget)->set_sprite_frame(value);
        ((c_gui_bitmap_widget *)widget)->m_definition.flags |= FLAG(s_bitmap_widget_definition::_render_as_au2_playlist_rating);
    }
    widget = get_child_widget(_gui_bitmap, _string_id_gui__skill_level);
    if (widget)
    {
        bool has_value = info->host.hopper_stats_valid;
        widget->set_visible(has_value);
        if (has_value)
            ((c_gui_bitmap_widget *)widget)->set_sprite_frame(info->host.hopper_skill_display);
    }
    widget = get_child_widget(_gui_text, _string_id_gui__player_rank_and_grade);
    if (widget)
    {
        row_text[0] = 0;
        if (user_interface_get_player_rank_and_grade_string(
                (e_experience_rank)hopper_rank, (e_experience_grade)hopper_grade, true, (c_static_wchar_string<1024> *)row_text))
        {
            widget->set_visible(true);
            ((c_gui_text_widget *)widget)->set_text(row_text);
        }
        else
        {
            widget->set_visible(false);
        }
    }
    widget = get_child_widget(_gui_text, _string_id_gui__total_xp);
    if (widget)
    {
        category_text[0] = 0;
        if (user_interface_get_player_total_xp(hopper_experience, (c_static_wchar_string<1024> *)category_text))
        {
            widget->set_visible(true);
            ((c_gui_text_widget *)widget)->set_text(category_text);
        }
        else
        {
            widget->set_visible(false);
        }
    }
}

// @address 0x4d9970 ?handle_controller_input_message@c_gui_spartan_milestone@@UAA_NPBVc_controller_input_message@@@Z
bool c_gui_spartan_milestone::handle_controller_input_message(const c_controller_input_message *message)
{
    bool handled = false;
    if (message->get_event_type() == _event_type_button_press && message->get_component() == _controller_component_button_a &&
        GetTickCount() > m_allow_dismiss_time)
    {
        transition_out_with_transition_type(_transition_out_normal, _screen_transition_type_normal);
        handled = true;
    }
    if (!handled)
        handled = c_gui_screen_widget::handle_controller_input_message(message);
    return handled;
}

// @address 0x4d9a00 ?initialize@c_gui_spartan_rank@@UAAXXZ
void c_gui_spartan_rank::initialize()
{
    c_gui_screen_widget::initialize();
    ::user_interface_play_sound(_ui_global_sound_effect_rank_up, m_definition.sound_override_reference_index);
}

// @address 0x4d9a38 ?update@c_gui_spartan_rank@@UAAXK@Z
void c_gui_spartan_rank::update(unsigned long current_milliseconds)
{
    c_gui_screen_widget::update(current_milliseconds);
    unsigned long timeout = (unsigned long)get_constants_datasource_integer(_string_id_gui__spartan_rank_display_time);
    c_gui_widget *first_widget = get_child_widget(_gui_group, _string_id_gui__spartan_old_rank_group);
    c_gui_widget *second_widget = get_child_widget(_gui_group, _string_id_gui__spartan_new_rank_group);
    set_responds_to_controller_events(false);
    update_player_strip();
    if (first_widget != 0)
        update_medal((c_gui_group_widget *)first_widget, m_old_player_rank, m_old_player_grade);
    if (second_widget != 0)
        update_medal((c_gui_group_widget *)second_widget, m_new_player_rank, m_new_player_grade);
    if (current_milliseconds - m_creation_time_milliseconds > timeout)
        transition_out_with_transition_type(_transition_out_normal, _screen_transition_type_normal);
}

// @address 0x4d95e8 ?update_render_state@c_gui_screen_spartan_dialog@@UAAXK@Z
void c_gui_screen_spartan_dialog::update_render_state(unsigned long current_milliseconds)
{
    c_gui_widget::update_render_state(current_milliseconds);
    int result = get_driving_controller();
    if (result != -1 && result != 255)
    {
        result = ::user_interface_session_get_player_at_local_controller((e_controller_index)result);
        if (result != -1)
        {
            const s_player_configuration *configuration = user_interface_session_get_player_data(result);
            if (configuration != 0)
            {
                unsigned char team_color = (unsigned char)configuration->client.appearance.change_color_index[_object_change_color_primary];
                tint_widget_to_change_color(get_child_widget(_gui_bitmap, _string_id_gui__base_color), (signed char)team_color, false);
            }
        }
    }
}

// @address 0x4d9b08 ?update_player_strip@c_gui_spartan_rank@@AAAXXZ
void c_gui_spartan_rank::update_player_strip()
{
    int index;
    const s_player_configuration *info;
    c_gui_widget *widget;
    wchar_t title[256];
    wchar_t text[1024];
    int found;

    index = get_driving_controller();
    if (index == -1 || index == 255 ||
        (index = ::user_interface_session_get_player_at_local_controller((e_controller_index)index)) == -1 ||
        (info = user_interface_session_get_player_data(index)) == 0)
    {
        transition_out_with_transition_type(_transition_out_normal, _screen_transition_type_normal);
        return;
    }
    widget = get_child_widget(_gui_text, _string_id_global__player_name);
    if (widget)
        ((c_gui_text_widget *)widget)->set_text(info->host.name);
    text[0] = 0;
    if (info->client.appearance.player_model_choice == _player_model_choice_elite)
        found = user_interface_global_string_get_unchecked(_string_id_global__dervish, text);
    else
        found = user_interface_global_string_get_unchecked(_string_id_global__masterchief, text);
    if ((unsigned char)found)
    {
        title[0] = 0;
        ((c_static_wchar_string<256> *)title)->print(L"%s - %s", text, info->client.appearance.service_tag);
        gui_screen_widget_set_text_widget_text(this, _string_id_gui__service_tag, title);
    }
}

// @address 0x4d9c48 ?update_medal@c_gui_spartan_rank@@CAXPAVc_gui_group_widget@@W4e_experience_rank@@W4e_experience_grade@@@Z
void c_gui_spartan_rank::update_medal(c_gui_group_widget *group_widget, e_experience_rank rank, e_experience_grade grade)
{
    wchar_t text[1024];
    c_gui_widget *sprite = ((c_gui_widget *)group_widget)->get_child_widget(_gui_bitmap, _string_id_global__image);
    if (sprite != 0)
    {
        int frame = -1;
        if ((unsigned int)rank <= _experience_rank_general && (unsigned int)grade <= _experience_grade_four)
            frame = g_experience_rank_icon_element_handles[rank][grade];
        if (frame != -1)
        {
            sprite->set_visible(true);
            ((c_gui_bitmap_widget *)sprite)->set_sprite_frame(frame);
            ((c_gui_bitmap_widget *)sprite)->m_definition.flags |= FLAG(s_bitmap_widget_definition::_render_as_au2_playlist_rating);   // TU2 (12070)
        }
        else
        {
            sprite->set_visible(false);
        }
    }
    c_gui_widget *text_widget = ((c_gui_widget *)group_widget)->get_child_widget(_gui_text, _string_id_global__title);
    if (text_widget != 0)
    {
        text[0] = 0;
        if (user_interface_get_player_rank_and_grade_string(rank, grade, true, (c_static_wchar_string<1024> *)text) != 0)
        {
            text_widget->set_visible(true);
            ((c_gui_text_widget *)text_widget)->set_text(text);
            return;
        }
        text_widget->set_visible(false);
    }
}

typedef char gui_in_progress_info_category_offset[(offsetof(s_player_configuration, host.global_experience) == 0xf4) ? 1 : -1];
typedef char gui_in_progress_info_value_offset[(offsetof(s_player_configuration, host.hopper_skill_display) == 0x108) ? 1 : -1];
