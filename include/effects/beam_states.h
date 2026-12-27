#ifndef EFFECTS_BEAM_STATES_H
#define EFFECTS_BEAM_STATES_H

#include <stddef.h>

class c_beam_system;
class c_beam_location;
class c_beam;


// Twelve indexed state values.
class c_beam_states
{
public:
    // bits of c_beam_states::m_valid_states, and what m_state_values holds
    enum e_input
    {
        _profile_capped_percentile = 0,
        _profile_uncapped_percentile,
        _game_time,
        _system_age,
        _beam_random,
        _beam_correlation_1,
        _beam_correlation_2,
        _beam_length,
        _system_lod,
        _effect_a_scale,
        _effect_b_scale,
        _invalid,
        k_total_count
    };

    static unsigned long x_force_used_states;
    c_beam_states()
    {
        m_state_values[_invalid] = 0.0f;
        m_beam_system = 0;
        m_beam_location = 0;
        m_beam = 0;
        m_valid_states = FLAG(_invalid);
        m_used_states = c_beam_states::x_force_used_states;
    }

    // The caller supplies the initial value for the trailing state.
    __forceinline c_beam_states(float zero)
    {
        m_state_values[_invalid] = zero;
        m_beam_system = 0;
        m_beam_location = 0;
        m_beam = 0;
        m_valid_states = FLAG(_invalid);
        m_used_states = c_beam_states::x_force_used_states;
    }

    float get_state_value(long state_index) const { return m_state_values[state_index]; }
    void invalidate_states(unsigned long states) { m_valid_states &= ~states; }
    void set_beam_location(const c_beam_location *beam_location)
    {
        if (beam_location != m_beam_location)
        {
            m_beam_location = beam_location;
            invalidate_states(0);
            update_states(0);
        }
    }
    void set_beam(const c_beam *beam)
    {
        if (beam != m_beam)
        {
            m_beam = beam;
            invalidate_states(FLAG(_beam_correlation_1) | FLAG(_beam_correlation_2));
            update_states(FLAG(_beam_correlation_1) | FLAG(_beam_correlation_2));
        }
    }
    unsigned long get_beam_system_used_states();
    void update_states(unsigned long states);
    void set_beam_system(const c_beam_system *beam_system);

private:
    const c_beam_system *m_beam_system;
    const c_beam_location *m_beam_location;
    const c_beam *m_beam;
    float m_state_values[k_total_count];
    unsigned long m_valid_states;
    unsigned long m_used_states;
};

typedef char beam_states_size[(sizeof(void *) != 4 || ((sizeof(c_beam_states) == 0x44) )) ? 1 : -1];

#endif // EFFECTS_BEAM_STATES_H
