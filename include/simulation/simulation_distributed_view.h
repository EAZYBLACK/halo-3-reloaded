#ifndef SIMULATION_SIMULATION_DISTRIBUTED_VIEW_H
#define SIMULATION_SIMULATION_DISTRIBUTED_VIEW_H
#include <stddef.h>
#include "memory/data_types.h"
#include "networking/replication/replication_scheduler.h"
#include "networking/replication/replication_entity_manager_view.h"
#include "networking/replication/replication_event_manager_view.h"
#include "networking/replication/replication_control_view.h"
#include "networking/simulation/simulation_view_telemetry.h"
#include "game/game_results_replicator.h"

// Member order and member
// sizes and trailing results replicator: simulation_view.cpp's distributed view.
struct c_simulation_distributed_view
{
    c_simulation_distributed_view();
    // Element header of the distributed_views data array, written by datum_new_at_index.
    s_datum_header m_header;
    c_replication_scheduler m_replication_scheduler;
    c_replication_entity_manager_view m_entity_view;
    c_replication_event_manager_view m_event_view;
    c_replication_control_view m_control_view;
    c_simulation_view_telemetry_provider m_telemetry_provider;
    long m_telemetry_alignment;
    c_game_results_replicator m_game_results_replicator;
};
typedef char simulation_distributed_view_m_control_view_offset[(sizeof(void *) != 4 || offsetof(c_simulation_distributed_view, m_control_view) == 0x4118) ? 1 : -1];
typedef char simulation_distributed_view_telemetry_offset[(sizeof(void *) != 4
    || offsetof(c_simulation_distributed_view, m_telemetry_provider) == 0x5438) ? 1 : -1];
typedef char simulation_distributed_view_results_offset[(sizeof(void *) != 4 || offsetof(c_simulation_distributed_view, m_game_results_replicator) == 0x54e0) ? 1 : -1];
#endif
