#ifndef SIMULATION_GAME_INTERFACE_SIMULATION_GAME_DEVICE_DEFINITIONS_H
#define SIMULATION_GAME_INTERFACE_SIMULATION_GAME_DEVICE_DEFINITIONS_H

#include "simulation/game_interface/simulation_game_object_entity_definition.h"
#include "simulation/game_interface/simulation_game_object_data_types.h"
#include "simulation/simulation_entity_types.h"
#include "networking/simulation/simulation_event_definition.h"

struct s_simulation_device_state_data
{
    s_simulation_object_state_data object_state;
    float position;
    float position_group_position;
    float power;
    float power_group_power;
};
typedef char simulation_device_state_size[(sizeof(s_simulation_device_state_data) == 0xb0) ? 1 : -1];
typedef char simulation_device_position_offset[(offsetof(s_simulation_device_state_data, position) == 0xa0) ? 1 : -1];

class c_simulation_device_entity_definition : public c_simulation_object_entity_definition
{
public:
    ~c_simulation_device_entity_definition() {}
    virtual e_simulation_entity_type entity_type();
    virtual const char *entity_type_name();
    virtual long state_data_size();
    virtual bool build_baseline_state_data(long creation_data_size, const void *creation_data, long baseline_state_data_size, void *baseline_state_data);
    virtual unsigned long handle_object_update(long device_index, unsigned long update_mask, long state_data_size, void *state_data);
    virtual long create_object(long creation_data_size, const void *creation_data, unsigned long *update_mask,
        long initial_state_data_size, const void *initial_state_data);
    virtual void apply_object_update(long device_index, unsigned long update_mask, long state_data_size, const void *state_data);
    virtual void write_creation_description_to_string(const s_simulation_entity *entity,
        const s_simulation_view_telemetry_data *telemetry_data, long buffer_length, char *buffer);
    virtual void entity_creation_encode(long creation_data_size, const void *creation_data,
        const s_simulation_view_telemetry_data *telemetry_data, c_bitstream *packet, bool encode_for_network);
    virtual bool entity_update_encode(bool initial_update, unsigned long update_mask, unsigned long *update_mask_written,
        long state_data_size, const void *state_data, const s_simulation_view_telemetry_data *telemetry_data,
        c_bitstream *packet, long must_leave_space_bits, bool encode_for_network);
    virtual bool entity_update_decode(bool initial_update, unsigned long *update_mask, long state_data_size,
        void *state_data, c_bitstream *packet, bool decode_for_network);
    virtual bool entity_state_lossy_compare(void *state_data_a, void *state_data_b, long state_data_size);
    static void apply_device_position_update(long device_index, bool initial_update, bool position_update, float position,
        bool position_group_update, float position_group_position, bool power_update, float power,
        bool power_group_update, float power_group_power);
    virtual long creation_data_size();
    virtual long update_flag_count();
    virtual unsigned long initial_update_mask();
    virtual bool entity_type_is_gameworld_object();
    virtual bool entity_can_be_created(const s_simulation_entity *entity, const s_simulation_view_telemetry_data *telemetry_data);
    virtual long creation_minimum_required_bits(const s_simulation_entity *entity, const s_simulation_view_telemetry_data *telemetry_data);
    virtual long update_minimum_required_bits(const s_simulation_entity *entity, const s_entity_update_data *update_data);
    virtual bool entity_creation_decode(long creation_data_size, void *creation_data, c_bitstream *packet, bool decode_for_network);
    virtual bool entity_creation_lossy_compare(void *creation_data_a, void *creation_data_b, long creation_data_size);
    virtual void rotate_entity_indices(const s_simulation_entity *entity);
    virtual void prepare_creation_data_for_gameworld(long creation_data_size, void *creation_data);
    virtual void prepare_state_data_for_gameworld(unsigned long update_mask, long state_data_size, void *state_data);
    virtual void build_object_creation_data(long device_index, long creation_data_size, void *creation_data);
    virtual bool object_required_to_join_game(long device_index);
    virtual bool handle_delete_object(long device_index);
    virtual bool promote_object_to_authority(long device_index);
    virtual bool ensure_object_position_update_quantization_inside_bsp();
};

class c_simulation_device_touch_event_definition : public c_simulation_event_definition
{
public:
    virtual e_simulation_event_type event_type();
    virtual const char *event_type_name();
    virtual long payload_size();
    virtual long number_of_entity_references();
    virtual bool reference_delays_entity_deletion();
    virtual bool event_can_be_transmitted(const c_replication_outgoing_event *event, const s_simulation_view_telemetry_data *telemetry_data);
    virtual long minimum_required_bits(const c_replication_outgoing_event *event, const s_simulation_view_telemetry_data *telemetry_data);
    virtual float calculate_relevance(const c_replication_outgoing_event *event, const s_simulation_view_telemetry_data *telemetry_data, float zero_relevance_distance);
    virtual void write_description_to_string(const c_replication_outgoing_event *event,
        const s_simulation_view_telemetry_data *telemetry_data, float zero_relevance_distance, long buffer_length, char *buffer);
    virtual s_simulation_event_requirements gather_requirements_data(const c_replication_outgoing_event *event, const s_simulation_view_telemetry_data *telemetry_data);
    virtual void event_payload_encode(long payload_size, const void *payload, c_bitstream *packet, bool encode_for_network);
    virtual bool event_payload_decode(long payload_size, void *payload, c_bitstream *packet, bool decode_for_network);
    virtual void prepare_event_data_for_gameworld(long payload_size, void *payload);
    virtual bool apply_game_event(long reference_gamestate_count, const long *gamestate_indices, long payload_size, const void *payload);
};

#endif
