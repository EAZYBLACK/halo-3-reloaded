// interfacelibxbox/gui_screen_take_screenshot.obj: from the records 0x4df578 0x4df6a8 0x4df940 0x4dfa78 0x4dfbf0 0x4dfcc8 0x4e05a0 0x4e0718 0x4e08d8 0x4e0a70 0x4e0f58 0x4e0f60 0x4e1040 0x4e1048 0x4e1080
// @flags /TP /O2 /Oc
#include "interface/gui_custom_bitmap_storage_manager.h"
#include "cseries/crt_xdk.h"
#include "scenario/scenario.h"
#include "tag_files/tag_types.h"
#include <stddef.h>
#include "shell/shell.h"
#include "interface/c_gui_list_item_widget.h"
#include "interface/gui_widget.h"
#include "memory/static_arrays.h"
#include "main/levels_globals.h"
#include "interface/user_interface_clock.h"
#include "saved_games/content_catalogue_types.h"
// @address 0x4f7a20 gui_screen_take_screenshot_parse_campaign_difficulty

#include <ppcintrinsics.h>
#include "interface/gui_screens/scoreboard/gui_screen_scoreboard.h"
#include "interface/user_interface.h"
#include "interface/user_interface_memory.h"
#include "text/unicode.h"
#include "cseries/async_xoverlapped.h"
#include "interface/user_interface_text.h"
#include "interface/user_interface_text_parser.h"
#include "rasterizer/rasterizer_main.h"
#include "game/game.h"
#include "interface/user_interface_utilities.h"
#include "saved_games/saved_film.h"
#include "saved_games/saved_game_files.h"
#include "game/game_globals.h"
#include "interface/gui_screens/director/gui_screen_take_screenshot.h"
#include "interface/game_tag_parser.h"
#include "interface/user_interface_error_manager.h"
#include "tag_files/file_reference.h"
#include "game/game_variant.h"
#include "game/game_globals_storage.h"
#include "memory/tls_globals.h"
#include "interface/user_interface_shared_globals.h"
#include "scenario/scenario_tag.h"
#include "rasterizer/rasterizer_video_mode_types.h"
#include "shell/shell_types.h"
#include "memory/data_types.h"
#include "saved_games/saved_game_item_metadata.h"
#include "input/input_abstraction_types.h"
#include "interface/ui_allocation_marker_types.h"
#include "input/input_abstraction.h"
#include "interface/screenshot_capture_storage_types.h"
#include "interface/user_interface_allocation.h"

#include "interface/user_interface_messages.h"
#include "game/game_variant_inline.h"
#include "interface/gui_screens/saved_film/gui_screen_saved_film_control_pad.h"
#include <new>

#include "interface/gui_screen_take_screenshot_externs.h"
#include "saved_games/saved_screenshot.h"
#include "networking/online/online_globals_types.h"
#include "cseries/async.h"
#include "saved_games/saved_film_globals.h"
#include "tag_files/string_ids.h"
// @address 0x970410 saved_film_manager_globals




extern "C" {


// @address 0xf24dc4 g_saved_film_scratch_memory


// @address 0x508c4 k_magic_string_difficulty
// @address 0x5099c k_game_details_tag_campaign_name
// @address 0x509dc k_magic_string_map_name
// @tu0-rdata 0x82055d04..0x82055d28
// @address 0x56b04 k_magic_string_date
const wchar_t k_magic_string_date[] = {
    '<', 't', 'i', 'm', 'e', 's', 't', 'a', 'm', 'p', '-', 'i', 'n', 'f', 'o', 0, 0, 0
};
// @rdata-end


}

s_screenshot_capture_storage c_saved_film_take_screenshot::m_screenshot_storage;


#include "interface/c_gui_screen_widget.h"
#include "interface/gui_data.h"

#include "cseries/async_xoverlapped_types.h"
#include "interface/virtual_keyboard_task.h"
#include "interface/user_interface_window_manager.h"

#include "saved_games/saved_film_playback.h"
#include "cseries/async_helpers.h"

struct s_create_and_copy_to_content_item_task
{
    long state;
    e_controller_index controller_index;
    wchar_t *display_name;
    const void *source_buffer;
    unsigned long source_buffer_count;
    s_file_reference *destination_file;
    long *content_item_index;
    c_synchronized_long *success;
#ifdef HALO3_64BIT
    char remaining[512];
#else
    char remaining[256];
#endif
};


static __forceinline void take_screenshot_global_string_get(long string_id, c_static_wchar_string<1024> *string)
{
    string->clear();
    const s_user_interface_shared_globals *globals = ::user_interface_shared_tag_globals_try_and_get();
    if (globals && globals->ui_string_list.index != -1) {
        string_list_get_interface_string(globals->ui_string_list.index, string_id, string);
    }
}

// 0x4df578
bool gui_screen_take_screenshot_parse_campaign_difficulty(void *context, wchar_t *buffer, long buffer_length)
{
    bool result = false;
    c_static_wchar_string<1024> string;
    short difficulty = tls_game_globals()->options.campaign_difficulty;
    switch (difficulty)
    {
    case _campaign_difficulty_level_easy:
        take_screenshot_global_string_get(_string_id_global__easy, &string);
        break;
    case _campaign_difficulty_level_normal:
        take_screenshot_global_string_get(_string_id_global__normal, &string);
        break;
    case _campaign_difficulty_level_hard:
        take_screenshot_global_string_get(_string_id_global__heroic, &string);
        break;
    case _campaign_difficulty_level_impossible:
        take_screenshot_global_string_get(_string_id_global__legendary, &string);
        break;
    default:
        take_screenshot_global_string_get(_string_id_global__normal, &string);
        break;
    }
    if (string.length() > 0)
    {
        ustrnzcpy(buffer, string.m_string, buffer_length);
        result = true;
    }
    return result;
}

// @address 0x4f7b50 parse_xml_game_engine_type
bool parse_xml_game_engine_type(void *context, wchar_t *buffer, long buffer_length)
{
    bool result = false;
    c_static_wchar_string<1024> string;
    string.clear();
    if (tls_game_globals()->options.game_mode == _game_mode_campaign)
    {
        take_screenshot_global_string_get(_string_id_gui__coop, &string);
    }
    else if (tls_game_globals()->options.game_mode == _game_mode_multiplayer)
    {
        const c_game_variant *variant = current_game_variant();
        switch (variant->m_game_engine_index)
        {
        case _game_engine_type_ctf:
            take_screenshot_global_string_get(_string_id_global__capture_the_flag, &string);
            break;
        case _game_engine_type_slayer:
            take_screenshot_global_string_get(_string_id_global__slayer, &string);
            break;
        case _game_engine_type_oddball:
            take_screenshot_global_string_get(_string_id_global__oddball, &string);
            break;
        case _game_engine_type_king:
            take_screenshot_global_string_get(_string_id_global__king_of_the_hill, &string);
            break;
        case _game_engine_type_sandbox:
            take_screenshot_global_string_get(_string_id_global__sandbox, &string);
            break;
        case _game_engine_type_vip:
            take_screenshot_global_string_get(_string_id_global__vip, &string);
            break;
        case _game_engine_type_juggernaut:
            take_screenshot_global_string_get(_string_id_global__juggernaut, &string);
            break;
        case _game_engine_type_territories:
            take_screenshot_global_string_get(_string_id_global__territories, &string);
            break;
        case _game_engine_type_assault:
            take_screenshot_global_string_get(_string_id_global__assault, &string);
            break;
        case _game_engine_type_infection:
            take_screenshot_global_string_get(_string_id_global__infection, &string);
            break;
        default:
            take_screenshot_global_string_get(_string_id_global__unknown, &string);
            break;
        }
    }
    if (string.length() > 0)
    {
        ustrnzcpy(buffer, string.m_string, buffer_length);
        result = true;
    }
    return result;
}

// @address 0x4f7de8 gui_screen_take_screenshot_parse_map_name
bool gui_screen_take_screenshot_parse_map_name(void *context, wchar_t *buffer, long buffer_length)
{
    bool result = false;
    c_static_wchar_string<1024> string;
    string.clear();
    s_level_datum level;
    scenario *sc = global_scenario;
    int map_id;
    s_data_array *data;
    if ((tls_game_globals()->options.game_mode == _game_mode_campaign
        && (map_id = sc->map_id, data = g_level_globals.campaign_levels, levels_try_and_get_by_map_id(data, map_id, &level))) ||
        (tls_game_globals()->options.game_mode == _game_mode_multiplayer
        && (map_id = sc->map_id, data = g_level_globals.multiplayer_levels, levels_try_and_get_by_map_id(data, map_id, &level))))
    {
        string.set(level.name);
    }
    if (string.length() > 0)
    {
        ustrnzcpy(buffer, string.m_string, buffer_length);
        result = true;
    }
    return result;
}

// @address 0x4f7f20 ?initialize@c_saved_film_take_screenshot@@UAAXXZ
void c_saved_film_take_screenshot::initialize()
{
    c_gui_screen_widget::initialize();
    add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy)
            c_magic_string_game_tag_parser(k_magic_string_difficulty, this, gui_screen_take_screenshot_parse_campaign_difficulty));
    add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy)
            c_magic_string_game_tag_parser(k_game_details_tag_campaign_name, this, parse_xml_game_engine_type));
    add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy)
            c_magic_string_game_tag_parser(k_magic_string_map_name, this, gui_screen_take_screenshot_parse_map_name));
    add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy)
            c_magic_string_game_tag_parser(k_magic_string_date, this, parse_timestamp));
}

// @address 0x4f8098 ?dispose@c_saved_film_take_screenshot@@UAAXXZ
void c_saved_film_take_screenshot::dispose()
{
    c_gui_screen_widget::dispose();
    if (c_saved_film_take_screenshot::m_screenshot_storage.slot != 0)
    {
        long count = g_saved_film_scratch_memory.m_systems[1].reference_count - 1;
        g_saved_film_scratch_memory.m_systems[1].reference_count = count;
        if (count == 0)
            g_saved_film_scratch_memory.m_systems[1].state = count;
        c_saved_film_take_screenshot::m_screenshot_storage.slot = 0;
    }
    c_saved_film_take_screenshot::m_screenshot_storage.slot_size = 0;
    c_saved_film_take_screenshot::m_screenshot_storage.buffer = 0;
    c_saved_film_take_screenshot::m_screenshot_storage.scratch_buffer = 0;
    void *memory = user_interface_malloc_tracked(sizeof(c_load_screen_message), 0, 0);
    if (memory != 0)
    {
        c_load_screen_message *message = new (memory)
            c_load_screen_message(_string_id_gui__saved_film_control_pad, k_any_controller, _console_window, get_name());
        if (message != 0)
        {
            message->set_focus_on_load_by_name(_string_id_gui__button_list, _string_id_gui__item, _string_id_gui__take_screenshot);
            user_interface_messaging_post(message);
        }
    }
}

static __forceinline void gui_screen_take_screenshot_virtual_get_string(void *screen, long string_id, wchar_t *output)
{
    static_cast<c_gui_screen_widget *>(screen)->get_string_by_string_id(
        string_id, (c_static_wchar_string<1024> *)output);
}

static __forceinline void gui_screen_take_screenshot_virtual_reset(void *screen)
{
    static_cast<c_gui_screen_widget *>(screen)->transition_out_with_transition_type(_transition_out_normal, _screen_transition_type_normal);
}

typedef char screenshot_capture_row_offset[(sizeof(void *) != 4 || ((offsetof(s_screenshot_capture_storage, row) == 0x2a) )) ? 1 : -1];
// TU2 (12070): saved_camera (0x158) moves the lock 0x34 -> 0x18c.
typedef char screenshot_capture_lock_offset[(sizeof(void *) != 4 || ((offsetof(s_screenshot_capture_storage, lock) == 0x18c) )) ? 1 : -1];
typedef char screenshot_capture_storage_size[(sizeof(void *) != 4 || ((sizeof(s_screenshot_capture_storage) == 0x190) )) ? 1 : -1];

// @address 0x8e4a18 g_screenshots_uploader
class c_content_catalogue;


static __forceinline unsigned long gui_screen_take_screenshot_milliseconds()
{
    unsigned long milliseconds = g_user_interface_globals.m_current_milliseconds.peek();
    return milliseconds;
}

static __forceinline void gui_screen_take_screenshot_copy_description(wchar_t *destination, const wchar_t *source)
{
    for (long index = 0; index <= 127; index++, source++)
    {
        if ((destination[index] = *source) == 0) break;
    }
    destination[127] = 0;
}

// @address 0x4f8170 ?update@c_saved_film_take_screenshot@@UAAXK@Z
void c_saved_film_take_screenshot::update(unsigned long current_milliseconds)
{
    s_create_and_copy_to_content_item_task task;
    switch (m_state)
    {
    case _take_screenshot_state_idle:
        {
            c_gui_screen_widget *progress = g_window_manager.get_screen_by_name(_console_window, _string_id_gui__in_progress);
            if (progress) gui_screen_take_screenshot_virtual_reset(progress);
        }
        break;
    case _take_screenshot_state_start_screenshot:
        {
            bool captured = false;
            long width, height;
            if (rasterizer_get_is_widescreen()->fIsWideScreen)
            {
                width = 1920;
                height = 1080;
            }
            else
            {
                width = 1536;
                height = 1152;
            }
            if (gui_screen_take_screenshot_begin_capture(&c_saved_film_take_screenshot::m_screenshot_storage, (short)width, (short)height))
            {
                if (game_is_authoritative_playback()) saved_film_manager_set_playback_game_speed(0.0f);
                captured = true;
            }
            if (captured) m_state = _take_screenshot_state_getting_screenshot;
        }
        break;
    case _take_screenshot_state_getting_screenshot:
        {
            s_screenshot_capture_storage *storage = &c_saved_film_take_screenshot::m_screenshot_storage;
            bool ready = false;
            long fence = storage->lock.value;
            __lwsync();
            if (fence != 0) ready = D3DDevice_IsFencePending(fence) != 1;
            if (ready)
            {
                saved_film_take_screenshot_start_screenshot(storage);
                m_state = _take_screenshot_state_idle;
            }
        }
        break;
    case _take_screenshot_state_open_title:
        if (!m_keyboard_task->busy() && !online_guide_is_active())
        {
            c_static_wchar_string<1024> title_prompt;
            c_static_wchar_string<1024> title_help;
            if (get_string_by_string_id(_string_id_gui__screenshot_title_keyboard_name, &title_prompt) &&
                get_string_by_string_id(_string_id_gui__screenshot_title_keyboard_description, &title_help))
            {
                get_default_name();
                m_keyboard_task->set_controller_index(m_controller_index);
                m_keyboard_task->set_default_text(m_screenshot_name);
                m_keyboard_task->set_title_text(title_prompt.m_string);
                m_keyboard_task->set_description_text(title_help.m_string);
                m_keyboard_task->set_maximum_input_characters(16);
                m_keyboard_task->set_character_flags(FLAG(_virtual_keyboard_highlight_initial_text_bit));
                if (overlapped_task_start_internal(m_keyboard_task, "..\\interface\\gui_screens\\director\\gui_screen_take_screenshot.cpp", 313))
                    m_state = _take_screenshot_state_getting_title;
            }
        }
        break;
    case _take_screenshot_state_getting_title:
        if ((long)m_keyboard_task->get_controller_index() >= 0 && (long)m_keyboard_task->get_controller_index() < k_number_of_controllers &&
            !m_keyboard_task->busy())
        {
            if (m_keyboard_task->get_task_state() == _overlapped_task_state_succeeded)
            {
                c_static_wchar_string<256> name(m_keyboard_task->get_keyboard_results());
                content_catalogue_trim_whitespace(reinterpret_cast<unsigned short *>(name.m_string));
                c_content_catalogue *catalogue =
                    &content_catalogues().user_catalogues[get_any_responding_controller()];
                if (content_catalogue_has_storage_device(catalogue)
                    && content_catalogue_verify_name_or_show_error(catalogue, m_keyboard_task->get_controller_index(), name.m_string, _game_content_saved_screen_shot))
                {
                    ustrnzcpy(m_screenshot_name, name.m_string, 16);
                    m_state = _take_screenshot_state_open_description;
                }
                else m_state = _take_screenshot_state_idle;
            }
            else m_state = _take_screenshot_state_idle;
            m_keyboard_task->reset();
            m_keyboard_task->set_controller_index(k_no_controller);
        }
        break;
    case _take_screenshot_state_open_description:
        if (!m_keyboard_task->busy() && !online_guide_is_active())
        {
            c_static_wchar_string<1024> description_prompt;
            c_static_wchar_string<1024> description_help;
            if (get_string_by_string_id(_string_id_gui__screenshot_description_keyboard_name, &description_prompt) &&
                get_string_by_string_id(_string_id_gui__screenshot_description_keyboard_description, &description_help))
            {
                get_default_description();
                m_keyboard_task->set_controller_index(m_controller_index);
                m_keyboard_task->set_default_text(m_screenshot_description);
                m_keyboard_task->set_title_text(description_prompt.m_string);
                m_keyboard_task->set_description_text(description_help.m_string);
                m_keyboard_task->set_maximum_input_characters(128);
                m_keyboard_task->set_character_flags(FLAG(_virtual_keyboard_highlight_initial_text_bit));
                if (overlapped_task_start_internal(m_keyboard_task, "..\\interface\\gui_screens\\director\\gui_screen_take_screenshot.cpp", 379))
                    m_state = _take_screenshot_state_getting_description;
            }
        }
        break;
    case _take_screenshot_state_getting_description:
        if ((long)m_keyboard_task->get_controller_index() >= 0 && (long)m_keyboard_task->get_controller_index() < k_number_of_controllers &&
            !m_keyboard_task->busy())
        {
            if (m_keyboard_task->get_task_state() == _overlapped_task_state_succeeded)
            {
                gui_screen_take_screenshot_copy_description(m_screenshot_description, m_keyboard_task->get_keyboard_results());
                m_state = _take_screenshot_state_start_writing_content;
            }
            else m_state = _take_screenshot_state_open_title;
            m_keyboard_task->reset();
            m_keyboard_task->set_controller_index(k_no_controller);
        }
        break;
    case _take_screenshot_state_start_writing_content:
        if (g_screenshots_uploader->m_screenshots_uploader_task == _screenshots_uploader_task_none)
        {
            c_load_in_progress_screen_message *message = new (0, 0, _ui_allocation_marker_dummy)
                c_load_in_progress_screen_message(m_controller_index,
                    get_render_window(), _string_id_gui__screenshot_save_progress_title, _string_id_gui__screenshot_save_progress_message);
            if (message)
            {
                message->set_parent_screen_index(m_screen_index);
                user_interface_messaging_post(message);
            }
            memset(&task, 0, sizeof(task));
            task.state = 0;
            task.controller_index = m_controller_index;
            task.display_name = m_screenshot_name;
            s_screenshot_capture_storage *storage = &c_saved_film_take_screenshot::m_screenshot_storage;
            char *buffer = 0;
            if (storage->valid)
            {
                buffer = storage->scratch_buffer;
                // TU2 (12070): also passes the capture's camera data (the new 'scnc' chunk, 0x170 more bytes).
                s_blf_saved_screenshot::write_into_buffer(buffer, storage->data_size, m_controller_index, _saved_game_screen_shot, m_screenshot_name,
                    m_screenshot_description, (__int64)(long)storage->data_size, 0, &storage->saved_camera);
            }
            task.source_buffer = reinterpret_cast<const void *>(buffer);
            unsigned long buffer_size = 0;
            if (storage->valid) buffer_size = storage->data_size + 713;
            task.source_buffer_count = buffer_size;
            task.destination_file = &m_destination_file;
            task.content_item_index = &m_screenshot_content_index;
            task.success = &m_save_screenshot_success;
            m_save_screenshot_task = async_task_add_ex((e_async_priority)_async_priority_important_non_blocking,
                (s_async_task *)&task,
                (e_async_category)_async_category_saved_games,
                (e_async_completion (*)(s_async_task *))create_and_copy_to_content_item_callback,
                (c_synchronized_long *)&m_save_screenshot_complete, true);
            if (m_save_screenshot_task != -1) m_state = _take_screenshot_state_writing_content;
            else
            {
                g_gui_error_manager.post_error_with_custom_message(_string_id_gui_alert__save_screenshot_failed, 0, 0, m_controller_index, false, true);
                m_state = _take_screenshot_state_idle;
            }
        }
        break;
    case _take_screenshot_state_writing_content:
        if ((unsigned long)(gui_screen_take_screenshot_milliseconds() - m_save_screenshot_time) > 1500 && m_save_screenshot_complete.peek())
        {
            m_save_screenshot_task = -1;
            if (m_save_screenshot_success.peek())
            {
                c_content_catalogue *catalogue = &content_catalogues().user_catalogues[m_controller_index];
                if (content_catalogue_has_storage_device(catalogue))
                {
                    s_screenshot_capture_storage *storage = &c_saved_film_take_screenshot::m_screenshot_storage;
                    content_catalogue_content_item_set_saved_game_metadata(catalogue, m_screenshot_content_index,
                        &((const s_blffile_saved_game_file *)storage->scratch_buffer)->get_metadata());
                }
                screenshots_uploader_begin_screenshot_upload(g_screenshots_uploader, m_controller_index, m_screenshot_content_index, &m_destination_file,
                    tls_game_globals()->options.game_instance);
            }
            else
            {
                g_gui_error_manager.post_error_with_custom_message(_string_id_gui_alert__save_screenshot_failed, 0, 0, m_controller_index, false, true);
                m_state = _take_screenshot_state_idle;
            }
            gui_screen_take_screenshot_virtual_reset(this);
        }
        break;
    }
    c_gui_screen_widget::update(current_milliseconds);
}

// @address 0x4f8a50 ?handle_list_item_chosen@c_saved_film_take_screenshot@@UAA_NPBVc_controller_input_message@@JPAVc_gui_list_item_widget@@PAVc_gui_data@@@Z
bool c_saved_film_take_screenshot::handle_list_item_chosen(const c_controller_input_message *message,
    long list_name, c_gui_list_item_widget *list_item_widget, c_gui_data *datasource)
{
    bool handled = false;
    if (list_name == _string_id_gui__screenshot_option_list)
    {
        long code = -1;
        if (datasource->get_string_id_value(
                list_item_widget->get_element_handle(), _string_id_gui__item, &code) != 0)
        {
            handled = true;
            if (code - 0x10000 - 0x578 != 0)
            {
                long button = code - 0x10000 - 0x578;
                if ((unsigned int)button != 1)
                {
                    if ((unsigned int)button != 2)
                    {
                        handled = false;
                    }
                    else if (m_state == _take_screenshot_state_idle)
                    {
                        gui_screen_take_screenshot_virtual_reset(this);
                        long controller = message->m_controller;
                        if (controller != -1)
                        {
                            c_abstract_button *input_state = &input_abstraction_globals.input_state[controller].abstract_gamepad_buttons[_gamepad_binary_button_a];
                            input_state->latch();
                        }
                    }
                }
                else if (m_state == _take_screenshot_state_idle)
                {
                    m_controller_index = message->m_controller;
                    get_default_name();
                    get_default_description();
                    m_state = _take_screenshot_state_start_writing_content;
                }
            }
            else if (m_state == _take_screenshot_state_idle)
            {
                m_controller_index = message->m_controller;
                m_state = _take_screenshot_state_open_title;
            }
        }
    }
    return handled;
}


static __forceinline void gui_screen_take_screenshot_copy_title(wchar_t *destination, const wchar_t *source)
{
    wchar_t *output = destination;
    long index = 0;
    do
    {
        wchar_t character = *source;
        output[0] = character;
        if (character == 0) break;
        ++source;
        character = *source;
        output[1] = character;
        if (character == 0) break;
        ++source;
        character = *source;
        output[2] = character;
        if (character == 0) break;
        ++source;
        character = *source;
        output[3] = character;
        if (character == 0) break;
        ++source;
        index += 4;
        output += 4;
    } while (index <= 15);
    destination[15] = 0;
}

// @address 0x4f8bc8 ?get_default_name@c_saved_film_take_screenshot@@AAAXXZ
void c_saved_film_take_screenshot::get_default_name()
{
    wchar_t text[1028];
    text[0] = 0;
    bool success = false;
    long string_id = _string_id_empty_string;
    switch (tls_game_globals()->options.game_mode)
    {
    case _game_mode_campaign:
    case _game_mode_multiplayer:
        string_id = _string_id_gui__default_title_multiplayer;
        break;
    case _game_mode_none:
        string_id = _string_id_gui__default_title_campaign;
        break;
    case _game_mode_ui_shell:
        string_id = _string_id_gui__default_title_editor;
        break;
    default:
        break;
    }
    if (string_id != _string_id_empty_string)
    {
        bool overflowed = false;
        memset(m_screenshot_name, 0, sizeof(m_screenshot_name));
        gui_screen_take_screenshot_virtual_get_string(this, string_id, text);
        if (user_interface_text_parse_xml(text, m_screenshot_name, 16, &overflowed, m_screen_index) && !overflowed &&
            string_contains_special_characters(m_screenshot_name) && user_interface_parse_string(-1, m_screenshot_name, 16))
        {
            saved_game_files_uniquify_name(m_controller_index, _saved_game_screen_shot, m_screenshot_name, 16);
            success = true;
        }
    }
    if (!success)
        gui_screen_take_screenshot_copy_title(m_screenshot_name, L"");
}

// @address 0x4f8d88 ?get_default_description@c_saved_film_take_screenshot@@AAAXXZ
void c_saved_film_take_screenshot::get_default_description()
{
    wchar_t text[1028];
    text[0] = 0;
    bool overflowed = true;
    long string_id = _string_id_empty_string;
    switch (tls_game_globals()->options.game_mode)
    {
    case _game_mode_campaign:
    case _game_mode_multiplayer:
        string_id = _string_id_gui__default_description_multiplayer;
        break;
    case _game_mode_none:
        string_id = _string_id_gui__default_description_campaign;
        break;
    case _game_mode_ui_shell:
        string_id = _string_id_gui__default_description_editor;
        break;
    default:
        break;
    }
    if (string_id != _string_id_empty_string)
    {
        wchar_t *buffer = m_screenshot_description;
        memset(buffer, 0, sizeof(m_screenshot_description));
        gui_screen_take_screenshot_virtual_get_string(this, string_id, text);
        user_interface_text_parse_xml(text, buffer, 128, &overflowed, m_screen_index);
        if (string_contains_special_characters(buffer) && !overflowed)
            overflowed = !user_interface_parse_string(-1, buffer, 128);
    }
    if (overflowed)
    {
        wchar_t *buffer = m_screenshot_description;
        const wchar_t *source = L"";
        wchar_t *destination = buffer;
        long index = 0;
        do
        {
            wchar_t c0 = *source;
            destination[0] = c0;
            if (c0 == 0)
                break;
            source++;
            wchar_t c1 = *source;
            destination[1] = c1;
            if (c1 == 0)
                break;
            source++;
            wchar_t c2 = *source;
            destination[2] = c2;
            if (c2 == 0)
                break;
            source++;
            wchar_t c3 = *source;
            destination[3] = c3;
            if (c3 == 0)
                break;
            source++;
            index += 4;
            destination += 4;
        } while (index <= 127);
        buffer[127] = 0;
    }
}

struct D3DBaseTexture;



// @address 0x4f8f20 gui_screen_take_screenshot_begin_capture
extern "C" bool gui_screen_take_screenshot_begin_capture(s_screenshot_capture_storage *, short width, short height)
{
    s_screenshot_capture_storage *storage = &c_saved_film_take_screenshot::m_screenshot_storage;
    bool result = false;
    if (storage->slot == 0)
    {
        storage->row = 0;
        storage->column = 0;
        storage->width = width;
        storage->height = height;
        if ((unsigned char)saved_film_manager_has_pending_global_state_change() == 0)
        {
            storage->slot = g_saved_film_scratch_memory.try_and_acquire(c_saved_film_scratch_memory::_system_screenshot);
            if (storage->slot != 0)
            {
                const c_saved_film_scratch_memory::s_system_data *slot_state = storage->slot;
                long texture_width = (width + 63) & ~63;
                long texture_height = (height + 63) & ~63;
                storage->texture_size = XGSetTextureHeader(texture_width, texture_height, 1, 4, 0x18280086, 1, 0, -1, 0, 0, 0, 0);
                storage->rows_per_block = (short)(storage->texture_size / texture_height);
                storage->aligned_texture_size = (storage->texture_size + 0xfff) & ~0xfff;
                uintptr_t slot_memory = (uintptr_t)slot_state->buffer;
                storage->slot_size = slot_state->buffer_length;
                storage->scratch_size = 0x96000;
                storage->buffer = (void *)((slot_memory + 0xfff) & ~(uintptr_t)0xfff);
                storage->scratch_buffer = (char *)storage->buffer + storage->aligned_texture_size;
                storage->secondary_size = 0xa00000;
                storage->secondary_buffer = storage->scratch_buffer + storage->scratch_size;
                __lwsync();
                _InterlockedExchange(&storage->lock.value, 0);
                // TU2 (12070): the capture also fills the storage's camera data.
                screenshot_to_memory(texture_width * 2, texture_height * 2, texture_width, texture_height, storage->buffer,
                    storage->texture_size, &storage->saved_camera, &storage->lock.value);
                result = true;
            }
        }
    }
    return result;
}

void c_saved_film_snippet_screen::initialize()
{
    c_gui_screen_widget::initialize();
}

// @address 0x4f9408 ?initialize_datasource@c_saved_film_snippet_screen@@UAAXXZ
void c_saved_film_snippet_screen::initialize_datasource()
{
    c_gui_screen_widget::initialize_datasource();
}

// @address 0x4f9410 ?dispose@c_saved_film_snippet_screen@@UAAXXZ
void c_saved_film_snippet_screen::dispose()
{
    c_gui_screen_widget::dispose();
    void *memory = user_interface_malloc_tracked(sizeof(c_load_screen_message), 0, 0);
    if (memory == 0)
        return;
    c_load_screen_message *message = new (memory)
        c_load_screen_message(_string_id_gui__saved_film_control_pad, k_any_controller, _console_window, get_name());
    if (message == 0)
        return;
    long string_id;
    long state = saved_film_manager_get_snippet_state();
    if (state == _saved_film_snippet_state_previewing_waiting_for_seek || state == _saved_film_snippet_state_previewing)
        string_id = _string_id_gui__end_preview;
    else if (!(saved_film_manager_globals.playback_game_speed <= 0.0f))
        string_id = _string_id_gui__pause_film;
    else
        string_id = _string_id_gui__play_film;
    message->set_focus_on_load_by_name(_string_id_gui__button_list, _string_id_gui__item, string_id);
    user_interface_messaging_post(message);
}

// @address 0x4f94f0 ?update@c_saved_film_snippet_screen@@UAAXK@Z
void c_saved_film_snippet_screen::update(unsigned long current_milliseconds)
{
    c_gui_screen_widget::update(current_milliseconds);
}

// @address 0x4f94f8 ?handle_controller_input_message@c_saved_film_snippet_screen@@UAA_NPBVc_controller_input_message@@@Z
bool c_saved_film_snippet_screen::handle_controller_input_message(const c_controller_input_message *message)
{
    bool result = false;
    e_controller_component component = message->get_component();
    bool skip = !(component != _controller_component_button_b && component != _controller_component_button_y);
    if (!skip)
        result = c_gui_screen_widget::handle_controller_input_message(message);
    return result;
}

// @address 0x4f9530 ?handle_list_item_chosen@c_saved_film_snippet_screen@@UAA_NPBVc_controller_input_message@@JPAVc_gui_list_item_widget@@PAVc_gui_data@@@Z
bool c_saved_film_snippet_screen::handle_list_item_chosen(const c_controller_input_message *message,
    long list_name, c_gui_list_item_widget *list_item_widget, c_gui_data *datasource)
{
    bool handled = false;
    if (list_name == _string_id_gui__snippet_option_list)
    {
        long selected_name = -1;
        if (datasource->get_string_id_value(list_item_widget->get_element_handle(), _string_id_gui__item, &selected_name))
        {
            handled = true;
            switch (selected_name)
            {
            case _string_id_gui__save_as:
                saved_film_manager_commit_snippet_keyboard(message->m_controller);
                gui_screen_take_screenshot_virtual_reset(this);
                break;
            case _string_id_gui__save_auto:
                saved_film_manager_commit_snippet_autoname(message->m_controller);
                gui_screen_take_screenshot_virtual_reset(this);
                break;
            case _string_id_gui__snippet_discard:
                saved_film_manager_delete_current_snippet();
                gui_screen_take_screenshot_virtual_reset(this);
                break;
            case _string_id_gui__snippet_preview:
                if (saved_film_manager_snippets_available() && saved_film_snippet_globals.current_state == _saved_film_snippet_state_recorded_and_ready)
                {
                    if (!saved_film_snippet_preview_start())
                    {
                        s_saved_film_manager_globals *timer = &saved_film_manager_globals;
                        if (!timer->playback_aborted)
                        {
                            timer->playback_aborted = true;
                            timer->playback_abort_reason = _saved_film_playback_abort_snippet_failed_to_start_preview;
                        }
                    }
                    else
                    {
                        saved_film_manager_playback_lock_set(0.0f, 1);
                    }
                }
                gui_screen_take_screenshot_virtual_reset(this);
                break;
            default:
                handled = false;
                break;
            }
        }
    }
    return handled;
}
