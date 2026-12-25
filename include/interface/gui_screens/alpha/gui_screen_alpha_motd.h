#ifndef INTERFACE_GUI_SCREENS_ALPHA_GUI_SCREEN_ALPHA_MOTD_H
#define INTERFACE_GUI_SCREENS_ALPHA_GUI_SCREEN_ALPHA_MOTD_H

#include "interface/c_gui_screen_widget.h"

class c_gui_screen_alpha_motd : public c_gui_screen_widget
{
public:
    __forceinline c_gui_screen_alpha_motd(long name) : c_gui_screen_widget(name) {}
    virtual ~c_gui_screen_alpha_motd() {}
    virtual void post_initialize();
    virtual bool handle_controller_input_message(const c_controller_input_message *message);

private:
    char m_buffer[4096];
    long m_buffer_length;
};

typedef char gui_screen_alpha_motd_size[(sizeof(void *) != 4 || ((sizeof(c_gui_screen_alpha_motd) == 0x2a90))) ? 1 : -1];

class c_gui_screen_alpha_locked_down : public c_gui_screen_widget
{
public:
    __forceinline c_gui_screen_alpha_locked_down(long name) : c_gui_screen_widget(name), m_allow_dismissal_milliseconds(0x7fffffffL) {}
    virtual void post_initialize();
    virtual bool handle_controller_input_message(const c_controller_input_message *message);

private:
    long m_allow_dismissal_milliseconds;
};

typedef char gui_screen_alpha_locked_down_size[(sizeof(void *) != 4 || ((sizeof(c_gui_screen_alpha_locked_down) == 0x1a90))) ? 1 : -1];

class c_start_menu_game_editor;

// The save-variant prompt the game editor opens (screen 0x100ca); the load message hands it the editor and the
// save-as choice.
class c_gui_screen_forge_legal : public c_gui_screen_widget
{
public:
    __forceinline c_gui_screen_forge_legal(long name) : c_gui_screen_widget(name) {}
    virtual ~c_gui_screen_forge_legal() {}
    virtual void post_initialize() {}
    virtual bool handle_controller_input_message(const c_controller_input_message *message);

    __forceinline void set_invoked_from(c_start_menu_game_editor *invoked_from) { m_invoked_from = invoked_from; }
    __forceinline void set_save_as(bool save_as) { m_save_as = save_as; }

private:
    c_start_menu_game_editor *m_invoked_from;
    bool m_save_as;
};

typedef char gui_screen_forge_legal_size[(sizeof(void *) != 4 || ((sizeof(c_gui_screen_forge_legal) == 0x1a90))) ? 1 : -1];

#endif
