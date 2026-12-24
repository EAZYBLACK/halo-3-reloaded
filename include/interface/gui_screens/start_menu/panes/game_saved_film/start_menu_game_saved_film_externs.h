#ifndef INTERFACE_START_MENU_GAME_SAVED_FILM_EXTERNS_H
#define INTERFACE_START_MENU_GAME_SAVED_FILM_EXTERNS_H

class c_gui_screen_widget;
struct c_screenshots_uploader;
extern "C" {
extern c_screenshots_uploader *g_screenshots_uploader;
void start_menu_game_multiplayer_handle_leave_game_choice(c_gui_screen_widget *screen, long controller_index);
}
#endif
