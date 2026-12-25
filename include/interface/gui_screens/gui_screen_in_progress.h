#ifndef INTERFACE_GUI_SCREENS_GUI_SCREEN_IN_PROGRESS_H
#define INTERFACE_GUI_SCREENS_GUI_SCREEN_IN_PROGRESS_H

#include "cseries/cseries.h"
#include "cseries/crt_xdk.h"
#include "interface/c_gui_screen_widget.h"
#include "interface/c_player_profile.h"
#include "interface/user_interface_messages.h"
#include "interface/experience_rank_types.h"
#include "interface/experience_grade_types.h"

class c_gui_group_widget;

enum
{
    _spartan_dialog_string_top_most = 0x1000c,
    _spartan_dialog_string_spartan_milestone_dialog = 0x1006b,
    _spartan_dialog_string_spartan_rank_dialog = 0x1006d
};

class c_gui_screen_in_progress : public c_gui_screen_widget
{
public:
    __forceinline c_gui_screen_in_progress(long name) :
        c_gui_screen_widget(name), m_title(NONE), m_message(NONE), m_loaded_manually(false)
    {
    }
    virtual void update(unsigned long current_milliseconds);

    __forceinline void setup(long title, long message) { m_title = title; m_message = message; }
    __forceinline void set_loaded_manually(bool loaded_manually) { m_loaded_manually = loaded_manually; }

    long m_title;
    long m_message;
    bool m_loaded_manually;
};

typedef char gui_in_progress_show_progress_offset[(sizeof(void *) != 4 || ((offsetof(c_gui_screen_in_progress, m_loaded_manually) == 0x1a90))) ? 1 : -1];

// The two pop-ups below colour the player strip in the same way, so they share one copy of that step.
class c_gui_screen_spartan_dialog : public c_gui_screen_widget
{
public:
    virtual void update_render_state(unsigned long current_milliseconds);

protected:
    __forceinline c_gui_screen_spartan_dialog(long name) : c_gui_screen_widget(name) {}
};

// "You have reached a new milestone": stays until a button is pressed, which it ignores for the first two seconds.
class c_gui_spartan_milestone : public c_gui_screen_spartan_dialog
{
public:
    __forceinline c_gui_spartan_milestone(long name) :
        c_gui_screen_spartan_dialog(name), m_player_milestone((e_experience_milestone)0), m_allow_dismiss_time(0)
    {
        m_allow_dismiss_time = GetTickCount() + 2000;
    }

    virtual void update(unsigned long current_milliseconds);
    virtual bool handle_controller_input_message(const c_controller_input_message *message);

    void setup(e_experience_milestone player_milestone) { m_player_milestone = player_milestone; }

private:
    void update_player_strip();

    e_experience_milestone m_player_milestone;
    unsigned long m_allow_dismiss_time;
};

// "You have been promoted": shows the old and the new rank for a set time.
class c_gui_spartan_rank : public c_gui_screen_spartan_dialog
{
public:
    __forceinline c_gui_spartan_rank(long name) :
        c_gui_screen_spartan_dialog(name), m_old_player_rank((e_experience_rank)0), m_old_player_grade((e_experience_grade)0),
        m_new_player_rank((e_experience_rank)0), m_new_player_grade((e_experience_grade)0)
    {
    }

    virtual void initialize();
    virtual void update(unsigned long current_milliseconds);

    void setup(e_experience_rank old_player_rank, e_experience_grade old_player_grade,
        e_experience_rank new_player_rank, e_experience_grade new_player_grade)
    {
        m_old_player_rank = old_player_rank;
        m_old_player_grade = old_player_grade;
        m_new_player_rank = new_player_rank;
        m_new_player_grade = new_player_grade;
    }

private:
    void update_player_strip();
    static void update_medal(c_gui_group_widget *group_widget, e_experience_rank rank, e_experience_grade grade);

    e_experience_rank m_old_player_rank;
    e_experience_grade m_old_player_grade;
    e_experience_rank m_new_player_rank;
    e_experience_grade m_new_player_grade;
};

typedef char spartan_milestone_dialog_size[(sizeof(void *) != 4 || sizeof(c_gui_spartan_milestone) == 0x1a90) ? 1 : -1];
typedef char spartan_rank_dialog_size[(sizeof(void *) != 4 || sizeof(c_gui_spartan_rank) == 0x1a98) ? 1 : -1];

// The messages that open the two pop-ups.
class c_load_spartan_milestone_screen_message : public c_load_screen_message
{
public:
    __forceinline c_load_spartan_milestone_screen_message(e_controller_index controller, e_window_index window, e_experience_milestone player_milestone) :
        c_load_screen_message(_spartan_dialog_string_spartan_milestone_dialog, controller, window, _spartan_dialog_string_top_most),
        m_player_milestone(player_milestone)
    {
    }
    virtual void apply_initial_state(c_gui_screen_widget *screen_widget) const;

    e_experience_milestone m_player_milestone;
};

class c_load_spartan_rank_screen_message : public c_load_screen_message
{
public:
    __forceinline c_load_spartan_rank_screen_message(e_controller_index controller, e_window_index window,
        e_experience_rank old_player_rank, e_experience_grade old_player_grade,
        e_experience_rank new_player_rank, e_experience_grade new_player_grade) :
        c_load_screen_message(_spartan_dialog_string_spartan_rank_dialog, controller, window, _spartan_dialog_string_top_most),
        m_old_player_rank(old_player_rank), m_old_player_grade(old_player_grade),
        m_new_player_rank(new_player_rank), m_new_player_grade(new_player_grade)
    {
    }
    virtual void apply_initial_state(c_gui_screen_widget *screen_widget) const;

    e_experience_rank m_old_player_rank;
    e_experience_grade m_old_player_grade;
    e_experience_rank m_new_player_rank;
    e_experience_grade m_new_player_grade;
};

#endif // INTERFACE_GUI_SCREENS_GUI_SCREEN_IN_PROGRESS_H
