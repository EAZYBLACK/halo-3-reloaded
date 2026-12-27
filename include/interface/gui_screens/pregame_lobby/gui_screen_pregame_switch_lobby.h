#ifndef INTERFACE_GUI_SCREENS_C_GUI_SCREEN_PREGAME_SWITCH_LOBBY_H
#define INTERFACE_GUI_SCREENS_C_GUI_SCREEN_PREGAME_SWITCH_LOBBY_H

#include "interface/c_gui_screen_widget.h"
#include "tag_files/string_ids.h"

class c_gui_screen_pregame_switch_lobby : public c_gui_screen_widget
{
public:
    __forceinline c_gui_screen_pregame_switch_lobby(long name) : c_gui_screen_widget(name) {}
    virtual void post_initialize();
    virtual bool handle_list_item_chosen(const c_controller_input_message *message, long list_name, c_gui_list_item_widget *list_item_widget, c_gui_data *datasource);
};

typedef char c_gui_screen_pregame_switch_lobby_size[(sizeof(void *) != 4 || ((sizeof(c_gui_screen_pregame_switch_lobby) == 0x1a88))) ? 1 : -1];

#endif
