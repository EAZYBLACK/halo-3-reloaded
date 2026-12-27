#ifndef EFFECTS_CONTRAIL_STATES_TYPES_H
#define EFFECTS_CONTRAIL_STATES_TYPES_H

#include <stddef.h>

class c_contrail_system;
class c_contrail_location;
class c_contrail;
class c_contrail_profile;


// Sixteen cached state values per contrail.
// March contrail_states.h:107 attests get_state_value; the remaining methods are
// emitted by contrails.obj and contrail_states.obj in the March debug build.
class c_contrail_states
{
public:
    // bits of c_contrail_states::valid_states
    enum e_input
    {
        _profile_age = 0,
        _profile_random,
        _profile_correlation_1,
        _profile_correlation_2,
        _profile_correlation_3,
        _profile_correlation_4,
        _game_time,
        _system_age,
        _contrail_random,
        _contrail_correlation_1,
        _contrail_correlation_2,
        _location_speed,
        _system_lod,
        _effect_a_scale,
        _effect_b_scale,
        _invalid
    };

    static unsigned long x_force_used_states;
    c_contrail_states()
    {
        m_contrail_system = 0;
        m_contrail_location = 0;
        contrail = 0;
        m_contrail_profile = 0;
        m_state_values[_invalid] = 0.0f;
        valid_states = FLAG(_invalid);
        used_states = c_contrail_states::x_force_used_states;
    }

    float get_state_value(long state_index) const { return m_state_values[state_index]; }
    void invalidate_states(unsigned long states) { valid_states &= ~states; }
    void set_contrail_profile(const ::c_contrail_profile *contrail_profile)
    {
        m_contrail_profile = contrail_profile;
        invalidate_states(FLAG(_profile_age) | FLAG(_profile_correlation_1) | FLAG(_profile_correlation_2) | FLAG(_profile_correlation_3) | FLAG(_profile_correlation_4));
        update_states(FLAG(_profile_age) | FLAG(_profile_correlation_1) | FLAG(_profile_correlation_2) | FLAG(_profile_correlation_3) | FLAG(_profile_correlation_4));
    }
    void set_contrail_location(const c_contrail_location *contrail_location)
    {
        if (contrail_location != m_contrail_location)
        {
            m_contrail_location = contrail_location;
            invalidate_states(FLAG(_location_speed));
            update_states(FLAG(_location_speed));
        }
    }
    void set_contrail(const ::c_contrail *new_contrail)
    {
        if (new_contrail != contrail)
        {
            contrail = new_contrail;
            invalidate_states(FLAG(_contrail_correlation_1) | FLAG(_contrail_correlation_2));
            update_states(FLAG(_contrail_correlation_1) | FLAG(_contrail_correlation_2));
        }
    }
    unsigned long get_contrail_system_used_states();
    void set_contrail_system(const c_contrail_system *contrail_system);
    void update_states(unsigned long states);

    const c_contrail_system *m_contrail_system;
    const c_contrail_location *m_contrail_location;
    const ::c_contrail *contrail;
    const ::c_contrail_profile *m_contrail_profile;
    float m_state_values[16];
    unsigned long valid_states;
    unsigned long used_states;
};

typedef char contrail_states_size[(sizeof(void *) != 4 || ((sizeof(c_contrail_states) == 0x58) )) ? 1 : -1];
typedef char contrail_states_m_contrail_location_offset[(sizeof(void *) != 4 || ((offsetof(c_contrail_states, m_contrail_location) == 4) )) ? 1 : -1];
typedef char contrail_states_contrail_offset[(sizeof(void *) != 4 || ((offsetof(c_contrail_states, contrail) == 8) )) ? 1 : -1];
typedef char contrail_states_m_contrail_profile_offset[(sizeof(void *) != 4 || ((offsetof(c_contrail_states, m_contrail_profile) == 12) )) ? 1 : -1];
typedef char contrail_states_m_state_values_offset[(sizeof(void *) != 4 || ((offsetof(c_contrail_states, m_state_values) == 16) )) ? 1 : -1];
typedef char contrail_states_valid_states_offset[(sizeof(void *) != 4 || ((offsetof(c_contrail_states, valid_states) == 80) )) ? 1 : -1];
typedef char contrail_states_used_states_offset[(sizeof(void *) != 4 || ((offsetof(c_contrail_states, used_states) == 84) )) ? 1 : -1];

#endif // EFFECTS_CONTRAIL_STATES_TYPES_H
