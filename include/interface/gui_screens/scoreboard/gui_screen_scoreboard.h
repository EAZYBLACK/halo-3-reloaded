#ifndef INTERFACE_GUI_SCREENS_SCOREBOARD_GUI_SCREEN_SCOREBOARD_H
#define INTERFACE_GUI_SCREENS_SCOREBOARD_GUI_SCREEN_SCOREBOARD_H

// Functions defined in tu/interfacelibxbox/gui_screen_scoreboard.cpp.

class c_message;

void user_interface_messaging_post(class c_message const * _sym_p0);

class c_gui_screen_scoreboard;

extern "C" bool gui_screen_scoreboard_get_is_interactive(c_gui_screen_scoreboard *screen);
extern "C" void gui_screen_scoreboard_update_scoreboard_alpha(int controller_index);
extern "C" void saved_film_manager_update_ui_screens(void);

#endif // INTERFACE_GUI_SCREENS_SCOREBOARD_GUI_SCREEN_SCOREBOARD_H
