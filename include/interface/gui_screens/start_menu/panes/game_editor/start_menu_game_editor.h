#ifndef INTERFACE_GUI_SCREENS_START_MENU_PANES_GAME_EDITOR_START_MENU_GAME_EDITOR_H
#define INTERFACE_GUI_SCREENS_START_MENU_PANES_GAME_EDITOR_START_MENU_GAME_EDITOR_H

#include "interface/gui_pregame_setup_types.h"
#include "game/game_types.h"
#include "game/player_identifier_types.h"
#include "shell/shell.h"

// Functions defined in tu/interfacelibxbox/start_menu_game_editor.cpp.

#include "interface/gui_screens/start_menu/start_menu_pane_screen_widget.h"
#include "multithreading/synchronized_value.h"
#include "saved_games/saved_game_variant_file_types.h"
#include <stddef.h>

class c_virtual_keyboard_task;
struct s_file_reference;

class c_start_menu_game_editor : public c_start_menu_pane_screen_widget
{
    friend class c_gui_map_subitem_selectable_item_datasource;
public:
    // values of c_start_menu_game_editor::m_confirmation_action
    enum e_variant_save_options_dialog_result
    {
        _invalid_result = -1,
        _save,
        _save_as_new,
        _cancel,
        k_number_of_variant_save_options_dialog_results
    };

    // values of c_start_menu_game_editor::m_asynchronous_operation
    enum e_asynchronous_operation
    {
        _operation_none = 0,
        _operation_save,
        _operation_save_as_new,
        k_number_of_variant_desired_operations
    };

    // values of c_start_menu_game_editor::m_confirmation_result
    enum e_destructive_action_confirmation_result
    {
        _result_indeterminate = 0,
        _result_confirmation,
        _result_cancellation
    };

    c_start_menu_game_editor(long name);
    virtual ~c_start_menu_game_editor() {}
    virtual void initialize();
    virtual void update(unsigned long current_milliseconds); // slot 23
    virtual void initialize_datasource(); // slot 35
    virtual bool handle_list_item_chosen(const c_controller_input_message *message, long list_name, c_gui_list_item_widget *list_item_widget, c_gui_data *datasource);
    virtual bool handle_dialog_result(const c_dialog_result_message *dialog_result_message);
    virtual void submenu_invoked(c_gui_list_widget *submenu_widget);
protected:
    virtual bool controller_event_should_go_to_parent(const c_controller_input_message *) { return true; }

public:
    long m_asynchronous_operation;
    long m_confirmation_action;
    long m_confirmation_result;
    s_blffile_map_variant m_variant_on_disk;
    e_controller_index m_asynchronous_operation_controller;
    c_virtual_keyboard_task *m_keyboard_task;
    wchar_t m_virtual_keyboard_results_buffer[256];
    s_gui_game_setup_storage::s_mapeditor_settings m_multiplayer_setup;
    long m_create_new_variant_task;
    long m_write_new_variant_task;
    long m_write_variant_task;
    c_synchronized_long m_async_success;
    c_synchronized_long m_async_complete;
    c_synchronized_long m_content_item_index;
    long m_progress_dialog_start_time_milliseconds;
    friend class c_gui_screen_game_options;
    protected:

    public:
};

typedef char game_editor_operation_offset[(sizeof(void *) != 4 || ((offsetof(c_start_menu_game_editor, m_asynchronous_operation) == 0x1b08))) ? 1 : -1];
typedef char game_editor_variant_file_offset[(sizeof(void *) != 4 || ((offsetof(c_start_menu_game_editor, m_variant_on_disk) == 0x1b18))) ? 1 : -1];
typedef char game_editor_operation_controller_offset[
    (sizeof(void *) != 4 || ((offsetof(c_start_menu_game_editor, m_asynchronous_operation_controller) == 0xfd08))) ? 1 : -1];
typedef char game_editor_screen_size[(sizeof(void *) != 4 || ((sizeof(c_start_menu_game_editor) == 0x1e0d8))) ? 1 : -1];
typedef char game_editor_progress_message_time_offset[
    (sizeof(void *) != 4 || ((offsetof(c_start_menu_game_editor, m_progress_dialog_start_time_milliseconds) == 0x1e0d0))) ? 1 : -1];

extern "C" void start_menu_game_editor_begin_save_current_edited_variant(c_start_menu_game_editor *editor, int controller_index);
extern "C" void start_menu_game_editor_update_save_operation(c_start_menu_game_editor *screen);
extern "C" void start_menu_game_editor_update_save_as_new_operation(c_start_menu_game_editor *screen);
extern "C" void start_menu_game_editor_begin_save_as_current_edited_variant(c_start_menu_game_editor *screen, e_controller_index controller_index);

class c_map_variant;

extern "C" void start_menu_game_editor_load_progress_ui(c_start_menu_game_editor *editor, e_controller_index controller_index);
extern "C" void start_menu_game_editor_setup_map_variant_for_write(c_start_menu_game_editor *screen,
    s_blffile_map_variant *variant_on_disk, const wchar_t *map_name, const wchar_t *map_description,
    e_map_id map_id, const c_map_variant *map_variant);


class c_controller_input_message;
extern "C" void start_menu_game_editor_post_save_map(c_start_menu_game_editor *screen, const c_controller_input_message *message);

#endif // INTERFACE_GUI_SCREENS_START_MENU_PANES_GAME_EDITOR_START_MENU_GAME_EDITOR_H
