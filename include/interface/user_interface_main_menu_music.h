#ifndef INTERFACE_USER_INTERFACE_MAIN_MENU_MUSIC_H
#define INTERFACE_USER_INTERFACE_MAIN_MENU_MUSIC_H

// Main-menu music state stored in the user-interface globals.
class c_user_interface_main_menu_music
{
public:
    // values of c_user_interface_main_menu_music::m_game_shell_music_state, c_user_interface_main_menu_music::m_next_music_state, c_user_interface_main_menu_music::m_music_state
    enum e_music_state
    {
        _music_state_stopped = 0,
        _music_state_playing,
        k_number_of_music_states
    };

    c_user_interface_main_menu_music() : m_looping_sound_index(-1) {}
    void update();
    __forceinline void reset()
    {
        m_music_state = _music_state_stopped;
        m_next_music_state = _music_state_stopped;
        m_last_music_state_set_time = 0;
        m_game_shell_music_state = _music_state_stopped;
        m_looping_sound_index = -1;
    }

private:
    void change_state_update();
    void update_game_shell_music_state();
public:
    static int get_music_fade_time_milliseconds(void);
private:

    long m_music_state;
    long m_next_music_state;
    long m_game_shell_music_state;
    long m_last_music_state_set_time;
    long m_looping_sound_index;
    long m_msecs_when_stopped;
};
typedef char user_interface_main_menu_music_size[(sizeof(c_user_interface_main_menu_music) == 0x18) ? 1 : -1];

// Functions defined in tu/interfacelibxbox/user_interface_main_menu_music.cpp that other units call.


extern "C" bool g_should_music_be_playing;

#endif // INTERFACE_USER_INTERFACE_MAIN_MENU_MUSIC_H
