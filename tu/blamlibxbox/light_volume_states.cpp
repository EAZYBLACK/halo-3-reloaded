// blamlibxbox/light_volume_states.obj: from the records 0x300598 0x300688
// @compiler xdk6130
// @flags /TP /O2 /Oc

#include "tag_files/tag_types.h"
#include "memory/datum_index.h"
#include "tag_files/tag_groups.h"
#include "memory/tls_globals.h"
#include "effects/beam_states.h"
#include "effects/beam_types.h"

// @address 0x316530 ?set_beam_system@c_beam_states@@QAAXPBVc_beam_system@@@Z
void c_beam_states::set_beam_system(const c_beam_system *beam_system)
{
    const c_beam_system *old = m_beam_system;
    if (beam_system == old)
        return;
    unsigned long old_flags = 0;
    const cache_file_tag_instance *instances = global_tag_instances;
    if (old)
    {
        c_beam_system_definition *definition =
            (c_beam_system_definition *)instances[datum_index_to_absolute_index(old->m_definition_index)].definition;
        int count = definition->m_beams.count;
        if (count > 0)
        {
            c_beam_definition *entry = (c_beam_definition *)definition->m_beams.address;
            do
            {
                old_flags |= entry->m_used_states;
                entry++;
            } while (--count != 0U);
        }
    }
    unsigned long kept = m_used_states & ~old_flags;
    m_beam_system = beam_system;
    unsigned long new_flags = 0;
    m_used_states = kept;
    m_valid_states = m_valid_states & ~FLAG(_system_age) & ~(FLAG(_system_lod) | FLAG(_effect_a_scale) | FLAG(_effect_b_scale));
    if (beam_system)
    {
        c_beam_system_definition *definition =
            (c_beam_system_definition *)instances[datum_index_to_absolute_index(beam_system->m_definition_index)].definition;
        int count = definition->m_beams.count;
        if (count > 0)
        {
            unsigned long *flags = &((c_beam_definition *)definition->m_beams.address)->m_used_states;
            do
            {
                new_flags |= *flags;
                flags += sizeof(c_beam_definition) / sizeof(unsigned long);
            } while (--count != 0U);
        }
    }
    m_used_states |= new_flags;
    update_states(FLAG(_game_time) | FLAG(_system_age) | FLAG(_beam_length) | FLAG(_system_lod) | FLAG(_effect_a_scale) | FLAG(_effect_b_scale) | FLAG(_invalid));
}

// @address 0x316440 ?update_states@c_beam_states@@QAAXK@Z
void c_beam_states::update_states(unsigned long states)
{
    unsigned long pending = m_used_states & ~m_valid_states & states;
    if (pending != 0)
    {
        if ((pending & (FLAG(_beam_correlation_1) | FLAG(_beam_correlation_2))) != 0)
        {
            const c_beam *volume = m_beam;
            m_state_values[_beam_correlation_1] = volume->m_random_seed[0];
            m_state_values[_beam_correlation_2] = volume->m_random_seed[1];
            m_state_values[_beam_length] = volume->m_capped_length;
        }

        if ((pending & (FLAG(_system_age) | FLAG(_system_lod) | FLAG(_effect_a_scale) | FLAG(_effect_b_scale))) != 0)
        {
            const c_beam_system *system = m_beam_system;
            m_state_values[_system_age] = system->m_age;
            m_state_values[_system_lod] = (float)(double)system->m_lod;
            m_state_values[_effect_a_scale] = system->m_effect_scale_a;
            m_state_values[_effect_b_scale] = system->m_effect_scale_b;
        }

        if ((pending & FLAG(_game_time)) != 0)
        {
            game_time_globals_definition *globals = tls_game_time_globals();
            m_state_values[_game_time] = (float)(double)(globals->time % globals->tick_rate) * globals->tick_length;
        }
    }

    m_valid_states = m_valid_states | pending;
}
