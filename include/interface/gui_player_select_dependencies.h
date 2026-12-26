#ifndef INCLUDE_INTERFACE_GUI_PLAYER_SELECT_DEPENDENCIES_H
#define INCLUDE_INTERFACE_GUI_PLAYER_SELECT_DEPENDENCIES_H

#include "shell/shell_types.h"
struct s_medal_index_and_count;

extern "C" bool medal_compare(s_medal_index_and_count a, s_medal_index_and_count b, void *context);
extern "C" bool play_line_compare(long actor_index1, long actor_index2, const void *ignored);
extern "C" void gui_player_select_screen_widget_show_service_record_or_file_share(void *widget, e_controller_index controller_index, unsigned char show_service_record);

class c_gui_widget;
class c_player_select_focus_item;

extern "C" unsigned long XUserAreUsersFriends(unsigned long user_index, const unsigned __int64 *xuids, unsigned long xuid_count,
    int *results, void *overlapped);
extern "C" long g_experience_rank_icon_element_handles[14][4];        // 14 ranks by 4 grades of the rank icon element handles
extern "C" c_player_select_focus_item *gui_widget_get_first_child_widget_by_type(c_gui_widget *widget, long type);
extern "C" c_player_select_focus_item *gui_widget_get_next_list_item_widget(c_gui_widget *widget, bool only_consider_valid_items);
extern "C" unsigned long XShowPlayerReviewUI(unsigned long user_index, unsigned __int64 xuid);
extern "C" unsigned long XShowFriendRequestUI(unsigned long user_index, unsigned __int64 xuid);

#endif // INCLUDE_INTERFACE_GUI_PLAYER_SELECT_DEPENDENCIES_H
