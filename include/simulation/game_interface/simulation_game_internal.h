#ifndef SIMULATION_GAME_INTERFACE_SIMULATION_GAME_INTERNAL_H
#define SIMULATION_GAME_INTERFACE_SIMULATION_GAME_INTERNAL_H

// Definition table indices use 12 bits.
__forceinline long simulation_definition_table_index_bits() { return 12; }


class c_bitstream;
union real_point3d;
union real_vector3d;
struct s_simulation_view_telemetry_data;
enum e_simulation_game_position_update_result;
enum e_simulation_game_position_update_context;

e_simulation_game_position_update_result simulation_evaluate_position_update(long object_index,
    e_simulation_game_position_update_context update_context, const real_point3d *position, const real_vector3d *forward, const real_vector3d *up,
    const real_vector3d *translational_velocity, const real_vector3d *angular_velocity);

float simulation_calculate_position_relevance(const real_point3d *position, float zero_relevance_distance, const s_simulation_view_telemetry_data *telemetry_data);
void simulation_write_definition_index(const char *description, c_bitstream *packet, long definition_index);
long simulation_read_definition_index(const char *description, c_bitstream *packet);
float simulation_calculate_entity_relevance(long entity_count, const long *entity_indices, float zero_relevance_distance, const s_simulation_view_telemetry_data *telemetry_data, bool *out_player_in_set);
void simulation_apply_position_update(long object_index, long update_context, long update_result, const real_point3d *position,
    const real_vector3d *forward, const real_vector3d *up, const real_vector3d *linear_velocity, const real_vector3d *angular_velocity);

class c_simulation_event_definition;
class c_replication_outgoing_event;

extern "C" float simulation_calculate_event_relevance(c_simulation_event_definition *event_definition,
    const c_replication_outgoing_event *event, float zero_relevance_distance, const s_simulation_view_telemetry_data *telemetry_data, bool *out_player_in_set);

#endif // SIMULATION_GAME_INTERFACE_SIMULATION_GAME_INTERNAL_H
