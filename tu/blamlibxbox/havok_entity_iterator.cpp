// blamlibxbox/havok_entity_iterator.obj: from the records 0x106d08
// @flags /TP /O2 /Oc
// @address 0x116bd0 ?next@c_havok_entity_iterator@@QAA_NXZ
#include <ppcintrinsics.h>
#include "phys/phys_island.h"
#include "physics/havok_entity_iterator.h"


bool c_havok_entity_iterator::next()
{
    bool found = false;
    if (m_island_index == -1) {
        m_island_index = 0;
        m_entity_index = 0;
        if (m_iteration_type == _iteration_type_inactive_entities)
            m_active_islands_processed = 1;
    } else {
        m_entity_index = m_entity_index + 1;
    }
    if (m_active_islands_processed == 0) {
        while (m_island_index < m_world->m_active_islands.m_size) {
            if (m_entity_index < m_world->m_active_islands.m_data[m_island_index]->m_island_entities.m_size) {
                found = true;
                break;
            }
            m_entity_index = 0;
            m_island_index = m_island_index + 1;
        }
        if (found == 0) {
            m_active_islands_processed = 1;
            m_island_index = 0;
            m_entity_index = 0;
        }
    }
    if (m_active_islands_processed == 0)
        return found;
    if (m_iteration_type != _iteration_type_all_entities && m_iteration_type != _iteration_type_inactive_entities)
        return found;
    while (m_island_index < m_world->m_inactive_islands.m_size) {
        if (m_entity_index < m_world->m_inactive_islands.m_data[m_island_index]->m_island_entities.m_size) {
            found = true;
            break;
        }
        m_entity_index = 0;
        m_island_index = m_island_index + 1;
    }
    return found;
}
