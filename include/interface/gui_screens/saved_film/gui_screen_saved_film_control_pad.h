#ifndef INTERFACE_GUI_SCREEN_SAVED_FILM_CONTROL_PAD_H
#define INTERFACE_GUI_SCREEN_SAVED_FILM_CONTROL_PAD_H

#include "interface/c_gui_screen_widget.h"
#include "tag_files/string_ids.h"
#include "saved_games/saved_film_recording_state.h"

class c_saved_film_control_pad : public c_gui_screen_widget
{
public:
    __forceinline c_saved_film_control_pad(long name) : c_gui_screen_widget(name), m_previous_state(_saved_film_snippet_state_none) {}
    virtual ~c_saved_film_control_pad() {}
    virtual void post_initialize();
    void update_enabled_menu_items();
    virtual void update(unsigned long current_milliseconds);
    virtual bool handle_list_item_chosen(const c_controller_input_message *message, long list_name,
        c_gui_list_item_widget *list_item_widget, c_gui_data *datasource);
    virtual bool handle_controller_input_message(const c_controller_input_message *message);
    virtual bool handle_dialog_result(const c_dialog_result_message *dialog_result_message);
    long m_previous_state;
};
typedef char saved_film_control_pad_size[(sizeof(void *) != 4 || ((sizeof(c_saved_film_control_pad) == 0x1a90))) ? 1 : -1];

#endif
