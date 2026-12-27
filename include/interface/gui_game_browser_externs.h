#ifndef INTERFACE_GUI_GAME_BROWSER_EXTERNS_H
#define INTERFACE_GUI_GAME_BROWSER_EXTERNS_H

// External dependencies used by gui_game_browser.
struct s_data_array;
struct s_level_datum;
template<long k_maximum_count> class c_static_wchar_string;
struct s_network_squad_status_data;
class c_gui_widget;
class c_gui_screen_widget;

extern "C" unsigned char player_appearance_valid(const char *player_appearance);
extern "C" bool levels_try_and_get_by_map_id(s_data_array *data_array, long map_id, s_level_datum *level);
extern "C" void string_list_get_interface_string(long tag_index, long string, c_static_wchar_string<1024> *buffer);
extern "C" bool user_interface_remote_squad_is_joinable(const s_network_squad_status_data *game_data);
extern "C" c_gui_widget *gui_widget_get_first_child_widget_by_type(c_gui_widget *widget, long type);
extern "C" void gui_screen_widget_load_display_group_by_name(c_gui_screen_widget *screen, long type, long name);


extern "C" unsigned long GetTickCount(void);

#endif // INTERFACE_GUI_GAME_BROWSER_EXTERNS_H
