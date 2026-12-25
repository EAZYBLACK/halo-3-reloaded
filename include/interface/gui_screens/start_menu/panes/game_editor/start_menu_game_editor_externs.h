#ifndef INCLUDE_INTERFACE_GUI_SCREENS_START_MENU_PANES_GAME_EDITOR_START_MENU_GAME_EDITOR_EXTERNS_H
#define INCLUDE_INTERFACE_GUI_SCREENS_START_MENU_PANES_GAME_EDITOR_START_MENU_GAME_EDITOR_EXTERNS_H

#include "main/game_preferences_game_setup.h"

#include "interface/user_interface_error_manager.h"
#include "shell/shell.h"
class c_content_catalogue;
class c_map_variant;
class c_start_menu_game_editor;
struct c_synchronized_long;
struct s_content_item;

extern "C" {
s_content_item *content_catalogue_content_item_try_and_get_absolute(const c_content_catalogue *catalogue, long absolute_index);
long saved_game_files_write(long controller_index, long content_item_index, long game_file_type, const void *buffer,
    unsigned long buffer_size, c_synchronized_long *success, void *done);
#include "saved_games/content_catalogue_lookup.h"
void user_interface_offer_opportunity_to_select_storage_device(int, int, int);
void start_menu_game_multiplayer_handle_leave_game_choice(c_start_menu_game_editor *screen, long controller);
void content_catalogue_trim_whitespace(unsigned short *string);
bool content_catalogue_verify_name_or_show_error(c_content_catalogue *catalogue, e_controller_index controller, const wchar_t *display_name, long game_content_type);
long saved_game_files_create(
    int controller_index, const wchar_t *display_name, int game_file_type, c_synchronized_long *success, c_synchronized_long *complete, c_synchronized_long *new_content_item_index);
void game_engine_set_map_info_name(c_map_variant *variant, const wchar_t *name);
}

struct c_static_wchar_string_1024;
struct s_saved_game_item_metadata;
struct s_data_array;
extern "C" void string_list_get_interface_string(long tag_index, long string, c_static_wchar_string_1024 *buffer);
extern "C" bool levels_try_and_get_by_map_id(s_data_array *data_array, int map_id, void *level);

extern "C" void saved_game_item_metadata_initialize(s_saved_game_item_metadata *out, unsigned int controller_index, int file_type,
    const wchar_t *in_name, const wchar_t *in_description, unsigned __int64 unique_id, unsigned __int64 size_in_bytes);


extern "C" long _InterlockedDecrement(volatile long *);
extern "C" long _InterlockedExchange(long volatile *, long);

class c_window_manager;
class c_gui_screen_widget;
struct s_game_engine_globals;

extern "C" {

extern c_window_manager g_window_manager;
}

#endif // INCLUDE_INTERFACE_GUI_SCREENS_START_MENU_PANES_GAME_EDITOR_START_MENU_GAME_EDITOR_EXTERNS_H
