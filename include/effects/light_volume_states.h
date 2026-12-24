#ifndef EFFECTS_LIGHT_VOLUME_STATES_H
#define EFFECTS_LIGHT_VOLUME_STATES_H

class c_light_volume_system;
class c_light_volume_location;
class c_light_volume;

extern "C" unsigned long k_light_volume_states_initial_flags;

// Ten indexed state values, the inputs a light volume's editable properties can name.
class c_light_volume_states
{
public:
    enum e_input
    {
        _profile_percentile,
        _game_time,
        _system_age,
        _light_volume_random,
        _light_volume_correlation_1,
        _light_volume_correlation_2,
        _system_lod,
        _effect_a_scale,
        _effect_b_scale,
        _invalid,
        k_input_count
    };

    float get_state_value(long state) const { return m_state_values[state]; }

    c_light_volume_system *m_light_volume_system;
    c_light_volume_location *m_light_volume_location;
    c_light_volume *m_light_volume;
    float m_state_values[k_input_count];
    unsigned long m_valid_states;
    unsigned long m_used_states;
};

typedef char light_volume_states_size[(sizeof(void *) != 4 || sizeof(c_light_volume_states) == 0x3c) ? 1 : -1];

// Functions defined in tu/blamlibxbox/contrail_states.cpp that other units call.
extern "C" void light_volume_states_set_system(c_light_volume_states *states, c_light_volume_system *system);
extern "C" void light_volume_states_update_states(c_light_volume_states *states, unsigned long mask);

#endif // EFFECTS_LIGHT_VOLUME_STATES_H
