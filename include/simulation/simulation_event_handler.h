#ifndef SIMULATION_SIMULATION_EVENT_HANDLER_H
#define SIMULATION_SIMULATION_EVENT_HANDLER_H

// Functions defined in tu/networkinglibxbox/simulation_event_handler.cpp.

class c_simulation_event_definition;
class c_replication_outgoing_event;
struct s_simulation_view_telemetry_data;

float simulation_calculate_event_priority(c_simulation_event_definition *event_definition, const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data);

#endif // SIMULATION_SIMULATION_EVENT_HANDLER_H
