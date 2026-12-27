#ifndef CAMERA_SAVED_FILM_DIRECTOR_INTERNALS_H
#define CAMERA_SAVED_FILM_DIRECTOR_INTERNALS_H

#include "camera/director_globals_types.h"
#include "camera/camera_types.h"

struct s_game_input_state;

// values of c_observer_director::m_show_hud_state
enum
{
    _observer_director_show_hud_state_both_on = 0,
    _observer_director_show_hud_state_saved_film_off,
    _observer_director_show_hud_state_both_off,
    k_observer_director_show_hud_state_count
};

class c_observer_director : public c_director
{
public:
    c_observer_director() {}
    c_observer_director(long user_index);
    virtual e_director_mode get_type() const { return _director_mode_observer; }
    virtual void update(float elapsed_time);
    virtual bool should_draw_hud() const;
    virtual bool should_draw_hud_saved_film() const;
    virtual bool inhibits_facing() const { return true; }
    virtual bool inhibits_input() const { return true; }
    virtual void select_fallback_target();
    void update_changing_cameras(s_game_input_state *input);
    long m_desired_camera_mode;
    long m_show_hud_state;
    unsigned char m_current_camera_mode_index;
    bool m_ever_had_target;
};

class c_saved_film_director : public c_observer_director
{
public:
    c_saved_film_director() {}
    __forceinline c_saved_film_director(long user_index) : c_observer_director(user_index)
    {
        set_camera_mode(_camera_mode_first_person, 0.0f);
        m_speed_controlled_by_trigger = false;
    }
    virtual e_director_mode get_type() const { return _director_mode_saved_film; }
    virtual void update(float elapsed_time);
    virtual void select_fallback_target();
    bool m_speed_controlled_by_trigger;
};

typedef char saved_film_director_playback_offset[(sizeof(void *) != 4 || ((offsetof(c_saved_film_director, m_speed_controlled_by_trigger) == 0x158))) ? 1 : -1];

#endif
