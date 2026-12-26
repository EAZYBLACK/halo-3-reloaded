// interfacelibxbox/user_interface_error_manager.obj: from the records 0x8c580 0x8ced8 0x8d1f0 0x8d360 0x8d7f8 0x95e28 0x95ea0 0x494598 0x494650 0x494790 0x494920 0x494990 0x4c0e18
// @flags /TP /O2 /Oc
#include "memory/static_arrays.h"
#include "interface/user_interface_clock.h"
#include "interface/controller_inline.h"
#include "memory/tls_globals.h"
#include "multithreading/synchronized_value.h"
#include <string.h>
#include "tag_files/tag_groups.h"
#include "tag_files/string_ids.h"
#include "shell/shell.h"
#include "game/game_options.h"
#include "game/game_globals_storage.h"
#include "interface/gui_widget.h"
#include "interface/user_interface_messages.h"
// @address 0x1cfcc8 ?set@?$c_static_wchar_string@$0BAA@@@QAAXPB_W@Z
#include <ppcintrinsics.h>
#include <stdlib.h>
#include "interface/gui_screens/scoreboard/gui_screen_scoreboard.h"
#include "interface/user_interface.h"
#include "interface/user_interface_memory.h"
#include "interface/user_interface_window_manager.h"
#include "game/players.h"
#include "interface/user_interface_error_manager.h"
#include "interface/controller_types.h"
#include "interface/window_manager_screen_header_types.h"
#include "interface/c_gui_screen_widget.h"
#include "interface/c_window_manager.h"
#include "interface/user_interface_shared_globals.h"
#include "interface/gui_screens/alert/gui_screen_alert.h"
#include "game/game_state_accessors.h"
#include <new>

enum e_alert_display_mode { _alert_display_mode_popup, _alert_display_mode_toast, _alert_display_mode_in_render_window };

struct s_error_to_display
{
    c_gui_queued_error *queued_error;
    long error_ui_type;
};

// 0x95e28: the first queued error that matches, or null
// @address 0xa5bd8 gui_error_manager_get_error
extern "C" c_gui_queued_error *gui_error_manager_get_error(
    c_gui_queued_error *errors, e_controller_index controller_index, long error_name, const wchar_t *custom_message)
{
    c_gui_queued_error *result = 0;
    for (unsigned int index = 0; index < 32; index++)
    {
        if (gui_queued_error_match(&errors[index], controller_index, error_name, custom_message))
        {
            result = &errors[index];
            break;
        }
    }
    return result;
}

// @address 0xa5c50 gui_queued_error_match
bool gui_queued_error_match(const c_gui_queued_error *error, e_controller_index controller_index, long error_name, const wchar_t *custom_message)
{
    bool result = false;
    if (error->is_valid() && error->error_name == error_name && (controller_index == k_any_controller || error->controller_index == controller_index))
    {
        if (error->custom_message.length() <= 0 && (custom_message == 0 || wcslen(custom_message) == 0))
            result = true;
        else
            result = custom_message != 0 && wcsncmp(error->custom_message.get_string(), custom_message, 256) == 0;
    }
    return result;
}

// @address 0x4ab878 ?set@c_gui_queued_error@@QAAXPAUs_gui_alert_description@@PB_W1W4e_controller_index@@J_N3@Z
void c_gui_queued_error::set(s_gui_alert_description *alert_description, const wchar_t *custom_title_text, const wchar_t *custom_message_text,
    e_controller_index controller_index, long posted_time, bool requires_resolution, bool blocking)
{
    this->error_name = alert_description->error_name;
    this->m_error_category = alert_description->error_category;
    this->m_error_icon = alert_description->error_icon;
    this->m_title_string = alert_description->title_string;
    this->m_message_string = alert_description->message_string;
    this->controller_index = controller_index;
    this->m_allow_auto_dismissal = (alert_description->flags & FLAG(s_gui_alert_description::_gui_alert_description_flag_allow_auto_dismissal)) != 0;
    this->uses_spinner = (alert_description->flags & FLAG(s_gui_alert_description::_gui_alert_description_flag_show_spinner)) != 0;
    this->custom_title.set(custom_title_text ? custom_title_text : L"");
    this->custom_message.set(custom_message_text ? custom_message_text : L"");
    this->valid = true;
    this->requires_resolution = requires_resolution;
    this->blocking = blocking;
    this->posted_time = posted_time;
}

static __forceinline const s_user_interface_shared_globals *user_interface_error_manager_shared_tag_globals_try_and_get()
{
    const s_user_interface_shared_globals *result = 0;
    const s_user_interface_tag_globals *globals = user_interface_tag_globals_try_and_get();
    if (globals && globals->shared_globals.index != -1)
        result = (const s_user_interface_shared_globals *)tag_get('wigl', globals->shared_globals.index);
    return result;
}

// @address 0x8c3f06 g_utility_drive_was_formatted

// @address 0x4ab930 ?initialize_for_new_map@c_gui_error_manager@@QAAXXZ
void c_gui_error_manager::initialize_for_new_map()
{
    const s_user_interface_shared_globals *shared_globals = ::user_interface_shared_tag_globals_try_and_get();
    if (shared_globals)
    {
        for (unsigned int index = 0; index < 32; index++)
        {
            if (m_error_queue[index].is_valid())
            {
                for (long description_index = 0; description_index < shared_globals->gui_alert_descriptions.count; description_index++)
                {
                    s_gui_alert_description *description = &((s_gui_alert_description *)shared_globals->gui_alert_descriptions.address)[description_index];
                    if (description->error_name == m_error_queue[index].get_error_name())
                    {
                        m_error_queue[index].set(description, m_error_queue[index].get_custom_title(), m_error_queue[index].get_custom_message(),
                            m_error_queue[index].get_controller_index(), m_error_queue[index].get_posted_time(), m_error_queue[index].get_requires_resolution(),
                            m_error_queue[index].get_blocking());
                        break;
                    }
                }
            }
        }
    }
    if (!utility_drive_cleared_message_shown && g_utility_drive_was_formatted)
    {
        post_error_with_custom_message(_string_id_gui_alert__utility_drive_was_cleared, 0, 0, k_any_controller, false, true);
        utility_drive_cleared_message_shown = true;
    }
}

// @address 0x4aba70 ?post_error_with_custom_message@c_gui_error_manager@@QAAXJPB_W0W4e_controller_index@@_N2@Z
void c_gui_error_manager::post_error_with_custom_message(long error_name, const wchar_t *custom_title_text, const wchar_t *custom_message_text,
    e_controller_index controller_index, bool must_be_cleared_before_ui_dismissal, bool blocking)
{
    bool found = false;
    for (unsigned int index = 0; index < 32; index++)
    {
        if (gui_queued_error_match(&m_error_queue[index], controller_index, error_name, custom_message_text) &&
            m_error_queue[index].get_controller_index() == controller_index && m_error_queue[index].get_error_name() == error_name)
        {
            found = true;
            if (must_be_cleared_before_ui_dismissal && m_error_queue[index].get_resolved())
            {
                m_error_queue[index].set_resolved(false);
                m_error_queue[index].set_posted_time(g_user_interface_globals.m_current_milliseconds.peek());
            }
            break;
        }
    }
    if (!found)
    {
        for (unsigned int index = 0; index < 32; index++)
        {
            if (!m_error_queue[index].is_valid())
            {
                const s_user_interface_shared_globals *shared_globals = user_interface_error_manager_shared_tag_globals_try_and_get();
                if (shared_globals)
                {
                    for (long description_index = 0; description_index < shared_globals->gui_alert_descriptions.count; description_index++)
                    {
                        s_gui_alert_description *description = &((s_gui_alert_description *)shared_globals->gui_alert_descriptions.address)[description_index];
                        if (description->error_name == error_name)
                        {
                            m_error_queue[index].set(description, 0, custom_message_text, controller_index, g_user_interface_globals.m_current_milliseconds.peek(),
                                must_be_cleared_before_ui_dismissal, blocking);
                            break;
                        }
                    }
                }
                break;
            }
        }
    }
}

// @address 0x4abc00 ?clear_error@c_gui_error_manager@@QAAXJW4e_controller_index@@PB_W@Z
void c_gui_error_manager::clear_error(long error_name, e_controller_index controller_index, const wchar_t *custom_message)
{
    for (unsigned int index = 0; index < 32; index++)
    {
        if (gui_queued_error_match(&m_error_queue[index], controller_index, error_name, custom_message))
        {
            m_error_queue[index].clear();
            return;
        }
    }
}

int queued_error_sort_proc(const void *first, const void *second)
{
    const c_gui_queued_error *a = (const c_gui_queued_error *)first;
    const c_gui_queued_error *b = (const c_gui_queued_error *)second;
    int result;
    if (a->is_valid() && b->is_valid())
    {
        if (a->get_error_category() > b->get_error_category()) result = -1;
        else if (a->get_error_category() < b->get_error_category()) result = 1;
        else if (a->get_posted_time() < b->get_posted_time()) result = -1;
        else if (a->get_posted_time() > b->get_posted_time()) result = 1;
        else result = 0;
    }
    else if (a->is_valid()) result = -1;
    else if (b->is_valid()) result = 1;
    else result = 0;
    return result;
}

// 0x8c580: how many controllers are in use (signed in, or bit 2 of their flags)
static __forceinline e_controller_index user_interface_error_manager_controller_from_index(long index)
{
    e_controller_index controller_index;
    switch (index)
    {
    case _controller0: controller_index = _controller0; break;
    case _controller1: controller_index = _controller1; break;
    case _controller2: controller_index = _controller2; break;
    case _controller3: controller_index = _controller3; break;
    default: controller_index = k_no_controller; break;
    }
    return controller_index;
}

// @address 0x9c508 user_interface_error_manager_count_active_controllers
extern "C" unsigned int user_interface_error_manager_count_active_controllers(void)
{
    unsigned int count = 0;
    for (e_controller_index controller_index = first_controller();
        controller_index != k_no_controller;
        controller_index = user_interface_error_manager_controller_from_index(controller_index + 1))
    {
        if (controller_in_use(controller_get(controller_index)))
            count++;
    }
    return count;
}

static __forceinline bool user_interface_error_manager_is_alert_dialog(long name)
{
    return name == _string_id_gui__gui_alert_nonblocking || name == _string_id_gui__gui_alert_toast
        || name == _string_id_gui__gui_alert_ingame_full || name == _string_id_gui__gui_alert_ingame_split;
}

// 0x8d1f0: how errors show (in the UI, or in game while a game runs outside the UI shell), and the controller of the
// topmost screen that is not an alert dialog
// @address 0x9d178 gui_error_manager_get_error_display_mode
extern "C" e_alert_display_mode gui_error_manager_get_error_display_mode(e_controller_index *driving_controller)
{
    e_alert_display_mode display_mode = _alert_display_mode_toast;
    c_window_manager *window_manager = &g_window_manager;
    if (driving_controller)
        *driving_controller = k_any_controller;
    if (game_in_progress_inline() && !game_is_ui_shell())
        display_mode = _alert_display_mode_in_render_window;
    for (c_gui_screen_widget *screen = window_manager->get_topmost_screen(_console_window);
        screen != 0;
        screen = window_manager->get_screen_below(_console_window, screen))
    {
        if (!user_interface_error_manager_is_alert_dialog(screen->get_name()))
        {
            display_mode = _alert_display_mode_toast;
            if (driving_controller)
                *driving_controller = screen->get_driving_controller();
            break;
        }
    }
    return display_mode;
}

// 0x8d360: drops the queued errors of controllers no longer in use, and while errors show in the UI, the errors of
// other controllers that are auto-dismissable (March c_gui_error_manager::clean_out_error_queue)
// @address 0x9d2e8 gui_error_manager_clean_out_error_queue
extern "C" void gui_error_manager_clean_out_error_queue(c_gui_error_manager *error_manager)
{
    e_controller_index controller_index;
    e_alert_display_mode display_mode = gui_error_manager_get_error_display_mode(&controller_index);
    for (unsigned int index = 0; index < 32; index++)
    {
        c_gui_queued_error *error = &error_manager->m_error_queue[index];
        if (error->is_valid() && error->get_controller_index() != k_any_controller)
        {
            if (!controller_in_use(controller_get(error->get_controller_index())))
                error->clear();
            else if (display_mode == _alert_display_mode_toast && controller_index != k_any_controller &&
                error->get_controller_index() != controller_index && error->get_auto_dismissable())
                error->clear();
        }
    }
}
// 0x8d7f8: the first valid queued error for this window, or null
// @address 0x9d780 gui_error_manager_get_current_for_window
extern "C" c_gui_queued_error *gui_error_manager_get_current_for_window(c_gui_error_manager *error_manager, e_window_index window_index)
{
    c_gui_queued_error *result = 0;
    for (unsigned int index = 0; index < 32; index++)
    {
        c_gui_queued_error *error = &error_manager->m_error_queue[index];
        if (!error->is_valid())
            continue;
        if (error->get_controller_index() == k_any_controller)
        {
            if (window_index != _console_window)
                continue;
        }
        else if (player_get_user_from_controller(error->get_controller_index()) != window_index)
            continue;
        result = &error_manager->m_error_queue[index];
        break;
    }
    return result;
}

// 0x4c0e18: the queued error the alert screen shows, as the error manager still has it (null when it is gone)
// @address 0x4d8cc8 gui_alert_screen_widget_get_queued_error
extern "C" c_gui_queued_error *gui_alert_screen_widget_get_queued_error(c_gui_alert_screen_widget *alert_screen)
{
    c_gui_queued_error *result = 0;
    if (alert_screen->m_error.is_valid())
        result = gui_error_manager_get_error(g_gui_error_manager.m_error_queue, alert_screen->m_error.get_controller_index(),
            alert_screen->m_error.get_error_name(), alert_screen->m_error.get_custom_message());
    return result;
}

// @address 0x9ce60 gui_error_manager_update
extern "C" void gui_error_manager_update(c_gui_error_manager *error_manager)
{
    e_controller_index display_controller;
    e_alert_display_mode display_mode = gui_error_manager_get_error_display_mode(&display_controller);
    s_error_to_display window_alerts[5] = {0};
    gui_error_manager_clean_out_error_queue(error_manager);
    qsort(error_manager->m_error_queue, 32, sizeof(c_gui_queued_error), queued_error_sort_proc);
    if (display_mode == _alert_display_mode_toast)
    {
        c_gui_queued_error *current_error = 0;
        for (unsigned int index = 0; index < 32; ++index)
        {
            if (error_manager->m_error_queue[index].is_valid() && (display_controller == k_any_controller ||
                error_manager->m_error_queue[index].controller_index == k_any_controller ||
                error_manager->m_error_queue[index].controller_index == display_controller))
            {
                current_error = &error_manager->m_error_queue[index];
                break;
            }
        }
        window_alerts[4].queued_error = current_error;
        window_alerts[4].error_ui_type = current_error && !current_error->get_blocking() ? _string_id_gui__gui_alert_nonblocking : _string_id_gui__gui_alert_toast;
    }
    else
    {
        for (long window_index = 0; window_index < k_number_of_render_windows; ++window_index)
        {
            window_alerts[window_index].queued_error = gui_error_manager_get_current_for_window(error_manager, (e_window_index)window_index);
            if (window_index == _console_window)
            {
                c_gui_queued_error *error = window_alerts[4].queued_error;
                window_alerts[4].error_ui_type = error && !error->get_blocking() ? _string_id_gui__gui_alert_nonblocking : _string_id_gui__gui_alert_ingame_full;
            }
            else if (user_interface_error_manager_count_active_controllers() >= 2)
                window_alerts[window_index].error_ui_type = _string_id_gui__gui_alert_ingame_split;
            else
                window_alerts[window_index].error_ui_type = _string_id_gui__gui_alert_ingame_full;
        }
    }
    for (long window_index = 0; window_index < k_number_of_render_windows; ++window_index)
    {
        c_gui_queued_error *error = window_alerts[window_index].queued_error;
        c_gui_alert_screen_widget *current_screen = static_cast<c_gui_alert_screen_widget *>(gui_alert_screen_widget_get_current_alert_ui_for_window((e_window_index)window_index));
        unsigned char mode_changed = error_manager->last_error_display_mode != display_mode;
        int higher_priority_pending;
        if (error && current_screen)
        {
            int category = error->get_error_category();
            c_gui_queued_error *current_error = gui_alert_screen_widget_get_queued_error(current_screen);
            int current_category = current_error ? current_error->get_error_category() : _gui_error_category_default;
            higher_priority_pending = category > current_category ? 1 : 0;
        }
        else
            higher_priority_pending = 0;
        unsigned char refresh_required = mode_changed | higher_priority_pending;
        c_gui_screen_widget *topmost_screen = g_window_manager.get_topmost_screen((e_window_index)window_index);
        unsigned char alert_needs_update = (current_screen != topmost_screen) | refresh_required;
        if (current_screen && alert_needs_update)
            current_screen->transition_out_with_transition_type(_transition_out_normal, _screen_transition_type_normal);
        if (error && (!current_screen || alert_needs_update))
        {
            c_load_alert_screen_message *message = (c_load_alert_screen_message *)user_interface_malloc_tracked(sizeof(c_load_alert_screen_message), 0, 0);
            if (message)
            {
                new (message) c_load_alert_screen_message(window_alerts[window_index].error_ui_type,
                    error->controller_index, (e_window_index)window_index, error);
                ::user_interface_messaging_post(message);
            }
        }
    }
    error_manager->last_error_display_mode = (c_gui_error_manager::e_alert_display_mode)display_mode;
}

__forceinline c_gui_error_manager::c_gui_error_manager()
    : last_error_display_mode(_alert_display_mode_toast), utility_drive_cleared_message_shown(false)
{
}

c_gui_error_manager g_gui_error_manager;

