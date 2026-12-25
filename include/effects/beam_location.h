#ifndef EFFECTS_BEAM_LOCATION_H
#define EFFECTS_BEAM_LOCATION_H

#include "effects/beam_types.h"
#include "effects/beams_globals.h"
#include "memory/data.h"
#include "memory/data_types.h"
#include "math/real_math_types.h"

#include "effects/beam_location_types.h"

__forceinline c_beam_location *c_beam_location::get(long datum_index)
    {
        s_data_array *locations = (s_data_array *)g_beam_location_data;
        return datum_get<c_beam_location>(locations, datum_index);
    }

__forceinline const c_beam_definition *c_beam::get_definition() const
{
    c_beam_location *location = c_beam_location::get(m_parent_location_index);
    c_beam_system *system = c_beam_system::get(location->m_parent_system_index);
    c_beam_system_definition *definition = TAG_GET('beam', c_beam_system_definition, system->m_definition_index);
    return definition->get_beam_definition(m_definition_block_index);
}

#endif
