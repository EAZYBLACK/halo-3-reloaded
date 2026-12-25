#ifndef INTERFACE_GUI_SCREENS_MAIN_MENU_GUI_SCREEN_MAIN_MENU_H
#define INTERFACE_GUI_SCREENS_MAIN_MENU_GUI_SCREEN_MAIN_MENU_H

#include "interface/c_gui_screen_widget.h"
#include "interface/controller_types.h"
#include "tag_files/string_ids.h"

class c_main_menu_screen_widget : public c_gui_screen_widget {
public:
    c_main_menu_screen_widget(long name);
    virtual ~c_main_menu_screen_widget() {}
    long get_in_use_controller_count(e_controller_index *out_first_in_use_controller);
    virtual void dispose();
    virtual bool handle_dialog_result(const c_dialog_result_message *message);
    virtual bool handle_list_item_chosen(const c_controller_input_message *message, long list_name,
        c_gui_list_item_widget *list_item_widget, c_gui_data *datasource);
    virtual bool handle_controller_input_message(const c_controller_input_message *message);
    virtual void update(unsigned long time);
    virtual void post_initialize();
    virtual e_gui_location get_gui_location() const { return _gui_location_main_menu; }
#if !defined(_XBOX) || defined(__clang__)
    virtual bool get_string_by_string_id(long string_identifier, c_static_wchar_string<1024> *buffer);
#endif
    void set_list_elements();
    long m_last_ui_lockdown_level;
    char m_checked_for_film_autoplayback;
    bool m_bink_was_active;
    char m_content_enumeration_active;
    char m_last_active_players[32];
    long m_progress_dialog_start_time_milliseconds;
    long m_url_key;
};

typedef char main_menu_screen_widget_size[(sizeof(void *) != 4 || ((sizeof(c_main_menu_screen_widget) == 0x1ab8))) ? 1 : -1];

#endif // INTERFACE_GUI_SCREENS_MAIN_MENU_GUI_SCREEN_MAIN_MENU_H
