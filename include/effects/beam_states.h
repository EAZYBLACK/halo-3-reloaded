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
    static unsigned long x_force_used_states;
    c_beam_states()
    {
        m_state_values[11] = 0.0f;
        m_beam_system = 0;
        m_beam_location = 0;
        m_beam = 0;
        m_valid_states = 0x800;
        m_used_states = c_beam_states::x_force_used_states;
    }

    // The caller supplies the initial value for the trailing state.
    __forceinline c_beam_states(float zero)
    {
        m_state_values[11] = zero;
        m_beam_system = 0;
        m_beam_location = 0;
        m_beam = 0;
        m_valid_states = 0x800;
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
            invalidate_states(96);
            update_states(96);
        }
    }
    unsigned long get_beam_system_used_states();
    void update_states(unsigned long states);
    void set_beam_system(const c_beam_system *beam_system);

private:
    const c_beam_system *m_beam_system;
    const c_beam_location *m_beam_location;
    const c_beam *m_beam;
    float m_state_values[12];
    unsigned long m_valid_states;
    unsigned long m_used_states;
};

typedef char beam_states_size[(sizeof(void *) != 4 || ((sizeof(c_beam_states) == 0x44) )) ? 1 : -1];

#endif // EFFECTS_BEAM_STATES_H
