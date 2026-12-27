#include "networking/online/online_cached_user.h"
#ifndef INTERFACE_GUI_GAME_DETAILS_EXTERNS_H
#define INTERFACE_GUI_GAME_DETAILS_EXTERNS_H

#include "interface/user_interface_timespan_format_types.h"

// External dependencies used by gui_game_details.
template<long k_maximum_count> class c_static_wchar_string;
struct s_data_array;
struct s_level_datum;

extern "C" unsigned char user_interface_get_timespan_string(long length_in_seconds, long format, long show_unused_components, c_static_wchar_string<1024> *text);
extern "C" bool levels_try_and_get_by_map_id(s_data_array *data_array, int map_id, s_level_datum *level);
extern "C" long network_squad_session_get_countdown_delayed_culprit(void);


#include "cseries/async_xoverlapped.h"

struct s_level_globals;
class c_gui_screen_widget;
class c_gui_game_details;
extern "C" {
unsigned long XShowMessageComposeUI(unsigned long controller_index, const unsigned __int64 *recipients, unsigned long recipient_count, const wchar_t *text);
}

#endif // INTERFACE_GUI_GAME_DETAILS_EXTERNS_H
