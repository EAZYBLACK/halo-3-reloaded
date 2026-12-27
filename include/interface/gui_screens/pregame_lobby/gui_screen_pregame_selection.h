#ifndef INTERFACE_GUI_SCREENS_PREGAME_LOBBY_GUI_SCREEN_PREGAME_SELECTION_H
#define INTERFACE_GUI_SCREENS_PREGAME_LOBBY_GUI_SCREEN_PREGAME_SELECTION_H

#include "interface/c_gui_screen_widget.h"
#include "multithreading/synchronized_value.h"
#include "tag_files/file_reference.h"

class c_virtual_keyboard_task;
enum e_gui_selected_item_type;

// Functions defined in tu/interfacelibxbox/gui_screen_pregame_selection.cpp.

class c_gui_screen_pregame_selection;
class c_gui_selected_item;
enum e_controller_index;
extern "C" void gui_screen_pregame_selection_handle_x_button_press_on_autosave_queue_file(c_gui_screen_pregame_selection *screen,
    e_controller_index controller_index, const c_gui_selected_item *selected_item);

bool parse_xml_hopper_maximum_party_size(void *screen, wchar_t *buffer, long buffer_length);
extern "C" void gui_screen_pregame_selection_update_subitem(c_gui_screen_pregame_selection *screen);
extern "C" void gui_screen_pregame_selection_update_async_tasks(c_gui_screen_pregame_selection *screen);


class c_gui_screen_pregame_selection : public c_gui_screen_widget {
public:
    friend void gui_screen_pregame_selection_handle_x_button_press_on_autosave_queue_file(c_gui_screen_pregame_selection *screen,
        e_controller_index transfer_controller, const c_gui_selected_item *transfer_item);
    c_gui_screen_pregame_selection(long name);
    friend void gui_screen_pregame_selection_update_subitem(c_gui_screen_pregame_selection *screen);
    friend void gui_screen_pregame_selection_update_async_tasks(c_gui_screen_pregame_selection *screen);
    __forceinline void set_selection_type(e_gui_selected_item_type selection_type) { m_selection_type = selection_type; }
    virtual void initialize();
    virtual void update(unsigned long current_milliseconds);
    virtual void post_initialize();
    virtual void dispose();
    virtual void reconstruct();
    virtual void update_render_state(unsigned long current_milliseconds);
    virtual c_gui_bitmap_widget *create_bitmap_widget(const s_runtime_bitmap_widget_definition *definition);
    virtual bool handle_controller_input_message(const c_controller_input_message *message);
    virtual bool handle_list_item_chosen(
        const c_controller_input_message *message, long list_name, class c_gui_list_item_widget *list_item_widget, class c_gui_data *datasource);
    virtual void initialize_datasource();
    virtual bool handle_dialog_result(const c_dialog_result_message *dialog_result_message);
    void begin_selected_item_text_edit(e_controller_index controller_index, bool edit_title, bool edit_description);
    void begin_saved_game_file_save_changes(e_controller_index controller_index, const wchar_t *new_title, const wchar_t *new_description);
    void post_error_for_save_game_item_failure();
    void dispose_progress_ui(bool immediate);
    void restore_focus_to_selected_category();
    void begin_deletion_of_selected_item(e_controller_index controller_index);
private:
    void set_initial_focused_category();
    void shift_subitem_menu();
    void offset_widget_recursive(c_gui_widget *widget, float offset_x, float offset_y);
    void update_map_image();
    long get_current_category_element_handle();
    bool is_current_category_recent_items_list();
    __forceinline bool asynchronous_operation_in_progress() const
    {
        return m_delete_file_async_task_id != -1 || m_save_file_async_task_id != -1 || m_edit_title_in_progress || m_edit_description_in_progress;
    }
    long m_selection_type;
    long m_selected_category_element_handle;
    c_gui_data *m_subitem_datasource;
    long m_asynchronous_operation_controller;
    long m_delete_file_async_task_id;
    long m_save_file_async_task_id;
    long m_copy_to_autosave_task;
    long m_autosave_queue_metadata_file_type;
    c_synchronized_long m_async_task_signal;
    c_synchronized_long m_async_task_success;
    c_synchronized_long m_async_task_result;
    long m_created_content_item_index;
    long m_async_saved_game_file_operation_result;
    long m_progress_dialog_start_time_milliseconds;
    unsigned long m_progress_dialog_show_time_milliseconds;
    long m_progress_title;
    long m_progress_message;
    s_file_reference m_autosave_queue_source_file;
    c_virtual_keyboard_task *m_keyboard_task;
    union {
        short m_keyboard_text_length;
        wchar_t m_virtual_keyboard_results_buffer[256];
    };
    bool m_edit_title_in_progress;
    bool m_edit_description_in_progress;
    long m_edit_title_game_content_type;
    bool m_last_was_enumerating;
    void set_current_category(c_gui_data *data, long category_element_handle);
};

typedef char gui_screen_pregame_selection_size[(sizeof(void *) != 4 || ((sizeof(c_gui_screen_pregame_selection) == 0x1df0))) ? 1 : -1];

#endif // INTERFACE_GUI_SCREENS_PREGAME_LOBBY_GUI_SCREEN_PREGAME_SELECTION_H
