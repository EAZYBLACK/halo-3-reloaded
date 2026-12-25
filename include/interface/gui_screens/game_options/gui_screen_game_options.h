#ifndef INTERFACE_GUI_SCREENS_GAME_OPTIONS_GUI_SCREEN_GAME_OPTIONS_H
#define INTERFACE_GUI_SCREENS_GAME_OPTIONS_GUI_SCREEN_GAME_OPTIONS_H

#include "main/game_preferences_game_setup.h"

#include "interface/user_interface_messages.h"
#include "game/game_variant.h"
#include "interface/gui_screens/game_options/game_engine_category_types.h"

struct s_game_options_history_stack_node
{
    long template_category;
    long interface_category;
    long focused_element_handle;
};

class c_load_game_options_screen_message : public c_load_screen_message
{
public:
    c_load_game_options_screen_message(
        long screen_name,
        e_controller_index controller_index,
        e_window_index window_index,
        long layered_position,
        const c_game_variant *edit_game_variant,
        const c_game_variant *revert_game_variant,
        e_game_engine_category template_category,
        e_game_engine_category interface_category,
        long focused_element_handle,
        s_game_options_history_stack_node *settings_history_stack,
        long history_stack_depth);
    virtual void apply_initial_state(c_gui_screen_widget *screen_widget) const;

    c_game_variant m_edit_game_variant;
    c_game_variant m_revert_game_variant;
    long m_template_category;
    long m_interface_category;
    long m_focused_element_handle;
    s_game_options_history_stack_node m_settings_history_stack[16];
    long m_history_stack_depth;
    long m_layered_position;
};

// String ids of the columns, lists and dialogs the game-options screen answers
// (mainmenu string table: value, name, description, game_options, spinner, elipsis,
// variant_save_options_dirty, variant_save_options_nonwriteable,
// pregame_selection_item_options, confirm_saved_game_delete,
// file_share_confirm_delete_from_share, save_game_settings_name,
// save_game_settings_description, game_variant_save_progress_title,
// game_variant_save_progress_message, button_key_game_options_party_leader,
// button_key_game_options_non_party_leader,
// campaign_changing_setting_will_delete_saved_game).
enum e_game_options_string_id
{
    _game_options_string_value = 0x10a,
    _game_options_string_name = 0x29c,
    _game_options_string_description = 0x29e,
    _game_options_string_game_options = 0x10384,
    _game_options_string_spinner = 0x10006,
    _game_options_string_elipsis = 0x10385,
    _game_options_string_variant_save_options_dirty = 0x30023,
    _game_options_string_variant_save_options_nonwriteable = 0x30024,
    _game_options_string_pregame_selection_item_options = 0x30025,
    _game_options_string_confirm_saved_game_delete = 0x30028,
    _game_options_string_file_share_confirm_delete_from_share = 0x3002a,
    _game_options_string_save_game_settings_name = 0x10388,
    _game_options_string_save_game_settings_description = 0x10389,
    _game_options_string_game_variant_save_progress_title = 0x100dd,
    _game_options_string_game_variant_save_progress_message = 0x100de,
    _game_options_string_button_key_game_options_party_leader = 0x10062,
    _game_options_string_button_key_game_options_non_party_leader = 0x10063,
    _game_options_string_campaign_changing_setting_will_delete_saved_game = 0x3001e,
};

// Functions defined in tu/interfacelibxbox/gui_screen_game_options.cpp.

class c_gui_screen_game_options;
class c_game_engine_base_variant;

extern "C" void gui_screen_game_options_set_variant_name(c_game_engine_base_variant *variant, const wchar_t *source);
extern "C" bool gui_screen_game_options_allow_user_to_transition(c_gui_screen_widget *screen);
bool parse_current_selected_item_nugget(void *context, long nugget_id, wchar_t *buffer, long buffer_length);
bool parse_current_selected_value(void *context, wchar_t *buffer, long buffer_length);
bool parse_current_selected_name(void *context, wchar_t *buffer, long buffer_length);

extern "C" const long k_game_engine_type_string_ids[];

class c_gui_widget;

#include "interface/gui_selected_items_game_variant.h"

#include "interface/c_gui_screen_widget.h"
#include "saved_games/saved_game_variant_file_types.h"
#include "interface/gui_pregame_setup_types.h"
#include "multithreading/synchronized_value.h"
#include "interface/c_player_profile.h"

class c_virtual_keyboard_task;

class c_gui_screen_game_options : public c_gui_screen_widget
{
public:
    c_gui_screen_game_options(long name);
    virtual ~c_gui_screen_game_options() {}
#if !defined(_XBOX) || defined(__clang__)
    virtual bool get_string_by_string_id(long id, c_static_wchar_string<1024> *text);
#endif
    virtual void initialize(void);
    virtual void initialize_datasource(void);
    virtual void post_initialize(void);
    virtual void update(unsigned long current_milliseconds);
    virtual bool handle_dialog_result(const c_dialog_result_message *message);
    virtual bool handle_list_item_chosen(const c_controller_input_message *message, long list_name,
        c_gui_list_item_widget *list_item_widget, c_gui_data *data);
protected:
    void begin_save_current_edited_variant(e_controller_index controller_index);
    void begin_save_as_current_edited_variant(e_controller_index controller_index);
    bool start_create_game_variant(const wchar_t *name);
    void propagate_changes_to_variant_without_saving(e_controller_index controller);
    void propagate_changes_from_newly_created_game_variant_file(e_controller_index controller, long content_item_index);
public:
    void load_progress_ui(e_controller_index controller_index);
    void update_save_operation();
    void update_save_as_new_operation();
    void update_rename_operation();
    void apply_initial_state(
        const c_game_variant *edit_game_variant,
        const c_game_variant *revert_game_variant,
        e_game_engine_category template_category,
        e_game_engine_category interface_category,
        long focused_element_handle,
        const s_game_options_history_stack_node *settings_history_stack,
        long history_stack_depth,
        long layered_position);

    c_game_variant m_edit_game_variant;
    c_game_variant m_revert_game_variant;
    long m_editing_parameter;
    s_game_options_history_stack_node m_settings_history_stack[16];
    long m_setting_stack_depth;
    long m_layered_position;
    long m_asynchronous_operation;
    long m_confirmation_action;
    long m_confirmation_result;
    s_blffile_game_variant m_variant_on_disk;
    e_controller_index m_asynchronous_operation_controller;
    c_virtual_keyboard_task *m_keyboard_task;
    wchar_t m_virtual_keyboard_results_buffer[256];
    c_string_verify_task m_string_verify_task;
    wchar_t m_saved_game_name_buffer[128];
    wchar_t m_saved_game_description_buffer[128];
    s_gui_game_setup_storage::s_multiplayer_settings m_multiplayer_setup;
    long m_create_new_variant_task;
    long m_write_new_variant_task;
    long m_delete_edit_variant_task;
    long m_write_variant_task;
    c_synchronized_long m_async_success;
    c_synchronized_long m_async_complete;
    c_synchronized_long m_content_item_index;
    unsigned long m_progress_dialog_start_time_milliseconds;

private:
    void setup_game_variant_for_write(s_blffile_game_variant *variant_on_disk, const wchar_t *game_file_name, const c_game_variant *game_variant, bool use_generic_game_engine_name_for_description);
protected:
  bool back_out_from_current_editing_category(enum e_controller_index controller_index);
public:
  virtual bool handle_controller_input_message(class c_controller_input_message const *p0);
};

typedef char game_options_offset_m_variant_on_disk[(sizeof(void *) != 4 || ((offsetof(c_gui_screen_game_options, m_variant_on_disk) == 0x2028))) ? 1 : -1];
typedef char game_options_offset_m_string_verify_task[
    (sizeof(void *) != 4 || ((offsetof(c_gui_screen_game_options, m_string_verify_task) == 0x25ec))) ? 1 : -1];
typedef char game_options_offset_m_saved_game_name_buffer[(sizeof(void *) != 4 || ((offsetof(c_gui_screen_game_options, m_saved_game_name_buffer) == 0x2e30))) ? 1 : -1];
typedef char game_options_offset_m_create_new_variant_task[(sizeof(void *) != 4 || ((offsetof(c_gui_screen_game_options, m_create_new_variant_task) == 0x11548))) ? 1 : -1];

#endif // INTERFACE_GUI_SCREENS_GAME_OPTIONS_GUI_SCREEN_GAME_OPTIONS_H
