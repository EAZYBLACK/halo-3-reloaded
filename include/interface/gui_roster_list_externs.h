#ifndef INTERFACE_GUI_ROSTER_LIST_EXTERNS_H
#define INTERFACE_GUI_ROSTER_LIST_EXTERNS_H

#include "interface/gui_widget_hierarchy.h"

#include "interface/c_gui_list_widget.h"

struct s_temporary_team_change
{
    bool temporary_team_change_active;
    long desired_team;
    long set_time;
    unsigned long lying_end_time;
};

class c_gui_roster_list_widget : public c_gui_list_widget
{
public:
    c_gui_roster_list_widget(bool game_roster_is_local_party, bool remote_team_game);
    virtual void update(unsigned long current_milliseconds);
    virtual void update_render_state(unsigned long current_milliseconds);
    __forceinline bool get_is_team_game() const { return m_is_team_game_internal; }
    __forceinline void update_team_mode();
    bool m_game_roster_is_local_party_internal;
    bool m_is_team_game_internal;
    bool m_team_switching_enabled;
    bool m_show_party_bar_internal;
    s_temporary_team_change m_temporary_team[16];
};

extern "C" {
c_gui_widget *gui_widget_get_first_child_widget_by_type(c_gui_widget *widget, long type);
c_gui_widget *gui_widget_get_next_list_item_widget(c_gui_widget *widget, bool only_consider_valid_items);
bool user_interface_networking_should_allow_team_switching(void);
}

#endif // INTERFACE_GUI_ROSTER_LIST_EXTERNS_H
