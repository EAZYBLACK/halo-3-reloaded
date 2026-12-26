// interfacelibxbox/gui_screen_alpha_motd.obj: from the records 0x4d66d8 0x4d6760 0x4d68c0 0x4d6950 0x4d6a38 0x4d6ac0 0x4d6af8 0x4d6b80
// @flags /TP /O2 /Oc
#include "shell/shell.h"
#include "memory/tls_globals.h"
#include "interface/gui_widget.h"
#include "interface/c_gui_text_widget.h"
#include "interface/user_interface_messages.h"
#include "bink/bink_playback.h"
#include "interface/gui_screens/start_menu/panes/game_editor/start_menu_game_editor.h"

#include "bink/bink_playback_types.h"

#include "interface/user_interface_window_manager.h"



#include "interface/c_gui_screen_widget.h"
#include "game/game_engine_scoring_globals.h"

#include "interface/gui_screens/alpha/gui_screen_alpha_legal.h"
#include "interface/gui_screens/dialog/gui_screen_dialog.h"
#include "interface/gui_screens/start_menu/start_menu_string_ids.h"
#include "interface/user_interface.h"
#include "tag_files/string_ids.h"

#include "interface/gui_screens/alpha/gui_screen_alpha_motd.h"


// @address 0x4eeb60 ?post_initialize@c_gui_screen_alpha_legal@@QAAXXZ
void c_gui_screen_alpha_legal::post_initialize()
{
    m_allow_dismissal_milliseconds = GetTickCount() + 2000;
    m_bink_was_active = bink_globals.initialized && bink_globals.playing;
    if (m_bink_was_active) {
        g_window_manager.m_fade_in = true;
        g_window_manager.m_fade_amount = 1.0f;
    }
}

// @address 0x4eebe8 ?update@c_gui_screen_alpha_legal@@UAAXK@Z
void c_gui_screen_alpha_legal::update(unsigned long current_milliseconds)
{
    long now = GetTickCount();
    c_gui_screen_widget::update(current_milliseconds);
    long zero = 0;
    unsigned long motion_active = bink_globals.initialized != 0 && bink_globals.playing != 0;
    if ((unsigned char)motion_active != 0) {
        m_allow_dismissal_milliseconds = now + 2000;
        m_bink_was_active = 1;
    } else if (m_bink_was_active != 0) {
        g_window_manager.m_fade_in = false;
        m_bink_was_active = zero;
    }
    if (now >= m_allow_dismissal_milliseconds) {
        c_gui_widget *spinner = get_child_widget(_gui_group, _string_id_gui__in_progress);
        if (spinner != 0)
            spinner->set_visible(false);
        gui_screen_widget_load_display_group_by_name(this, _display_group_type_button_key, _string_id_gui__default_button_key);
    } else {
        c_gui_widget *spinner = get_child_widget(_gui_group, _string_id_gui__in_progress);
        if (spinner != 0)
            spinner->set_visible(true);
        gui_screen_widget_load_display_group_by_name(this, _display_group_type_button_key, _string_id_gui__empty);
    }
    if (m_exiting != 0) {
        unsigned long scale_ready = g_window_manager.m_fade_amount == 1.0f;
        if ((unsigned char)scale_ready != 0) {
            transition_out_with_transition_type(_transition_out_normal, _screen_transition_type_normal);
            m_exiting = zero;
            g_eula_accepted = 1;
        }
    }
}

// @address 0x4eed48 ?handle_controller_input_message@c_gui_screen_alpha_legal@@UAA_NPBVc_controller_input_message@@@Z
bool c_gui_screen_alpha_legal::handle_controller_input_message(const c_controller_input_message *message)
{
    bool handled = false;
    long now = (long)GetTickCount();
    if (!m_exiting && message->get_event_type() == _event_type_button_press &&
        (unsigned long)message->get_component() < _controller_component_button_x && now >= m_allow_dismissal_milliseconds) {
        handled = true;
        g_window_manager.m_fade_in = true;
        m_exiting = true;
    }
    if (!handled)
        handled = c_gui_screen_widget::handle_controller_input_message(message);
    return handled;
}


static __forceinline void gui_screen_alpha_motd_ascii_to_wchar(const char *source, wchar_t *destination, long maximum_count)
{
    const char *read = source;
    wchar_t *write = destination;
    long remaining = maximum_count;
    while (remaining > 0) {
        unsigned char character = (unsigned char)*read;
        if (remaining == 1)
            *write = 0;
        else if (character <= 127)
            *write = (wchar_t)(signed char)*read;
        else
            *write = 0x25a1;
        if (*read == 0)
            break;
        ++write;
        ++read;
        --remaining;
    }
}

// @address 0x4eedd8 ?post_initialize@c_gui_screen_alpha_motd@@UAAXXZ
void c_gui_screen_alpha_motd::post_initialize()
{
    c_gui_screen_widget::post_initialize();

    c_gui_text_widget *text_widget = get_child_text_widget(_string_id_gui__message);
    if (text_widget != 0) {
        wchar_t text[4096];
        text[0] = 0;
        if (m_buffer_length >= 0 && (unsigned long)m_buffer_length < 4096)
            m_buffer[m_buffer_length] = 0;
        gui_screen_alpha_motd_ascii_to_wchar(m_buffer, text, 4096);
        text_widget->set_text(text);
    }
}

// @address 0x4eeec0 ?handle_controller_input_message@c_gui_screen_alpha_motd@@UAA_NPBVc_controller_input_message@@@Z
bool c_gui_screen_alpha_motd::handle_controller_input_message(const c_controller_input_message *message)
{
    bool handled = false;
    if (message->get_event_type() == _event_type_button_press && message->get_component() == _controller_component_button_a) {
        transition_out_with_transition_type(_transition_out_normal, _screen_transition_type_normal);
        handled = true;
    }
    if (!handled)
        handled = c_gui_screen_widget::handle_controller_input_message(message);
    return handled;
}

// @address 0x4eef48 ?post_initialize@c_gui_screen_alpha_locked_down@@UAAXXZ
void c_gui_screen_alpha_locked_down::post_initialize()
{
    m_allow_dismissal_milliseconds = GetTickCount() + 2000;
}

// @address 0x4eef80 ?handle_controller_input_message@c_gui_screen_alpha_locked_down@@UAA_NPBVc_controller_input_message@@@Z
bool c_gui_screen_alpha_locked_down::handle_controller_input_message(const c_controller_input_message *message)
{
    bool handled = false;
    if (message->get_event_type() == _event_type_button_press) {
        handled = false;
        if ((unsigned long)message->get_component() < _controller_component_button_x) {
            transition_out_with_transition_type(_transition_out_normal, _screen_transition_type_normal);
            handled = true;
        }
    }
    if (!handled)
        handled = c_gui_screen_widget::handle_controller_input_message(message);
    return handled;
}



// @address 0x4ef008 ?handle_controller_input_message@c_gui_screen_forge_legal@@UAA_NPBVc_controller_input_message@@@Z
bool c_gui_screen_forge_legal::handle_controller_input_message(const c_controller_input_message *message)
{
    bool handled = false;
    if (message->get_event_type() == _event_type_button_press) {
        switch (message->get_component()) {
        case _controller_component_button_a:
            tls_game_engine_globals()->sandbox.legal_accepted = true;
            if (m_save_as) {
                c_start_menu_game_editor *editor = m_invoked_from;
                start_menu_game_editor_begin_save_as_current_edited_variant(editor, message->get_controller());
                editor->m_confirmation_action = -1;
                editor->m_confirmation_result = c_start_menu_game_editor::_result_indeterminate;
            }
            else {
                start_menu_game_editor_post_save_map(m_invoked_from, message);
            }
            transition_out_with_transition_type(_transition_out_normal, _screen_transition_type_normal);
            handled = true;
            break;
        case _controller_component_button_b:
            transition_out_with_transition_type(_transition_out_normal, _screen_transition_type_normal);
            handled = true;
            break;
        }
    }
    if (!handled)
        handled = c_gui_screen_widget::handle_controller_input_message(message);
    return handled;
}

