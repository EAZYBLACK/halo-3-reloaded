#ifndef SIMULATION_GAME_INTERFACE_SIMULATION_GAME_UNITS_H
#define SIMULATION_GAME_INTERFACE_SIMULATION_GAME_UNITS_H

#include "networking/simulation/simulation_event_definition.h"
#include "simulation/game_interface/simulation_game_object_entity_definition.h"

class c_simulation_unit_entity_definition : public c_simulation_object_entity_definition
{
public:
    ~c_simulation_unit_entity_definition() {}

    virtual long create_object(long, const void *, unsigned long *, long, const void *);
    virtual e_simulation_entity_type entity_type();
    virtual bool entity_creation_decode(long creation_data_size, void *creation_data,
        c_bitstream *packet, bool decode_for_network);
    virtual void entity_creation_encode(long creation_data_size, const void *creation_data, const s_simulation_view_telemetry_data *telemetry_data,
        c_bitstream *packet, bool encode_for_network);
    virtual bool entity_update_encode(bool initial_update, unsigned long update_mask, unsigned long *update_mask_written, long state_data_size,
        const void *state_data, const s_simulation_view_telemetry_data *telemetry_data, c_bitstream *packet, long must_leave_space_bits, bool encode_for_network);
    virtual bool entity_update_decode(bool initial_update, unsigned long *update_mask, long state_data_size, void *state_data,
        c_bitstream *packet, bool decode_for_network);
    virtual bool entity_can_be_created(const s_simulation_entity *entity, const s_simulation_view_telemetry_data *telemetry_data);
    virtual void rotate_entity_indices(const s_simulation_entity *entity);
    virtual const char *entity_type_name();
    virtual long state_data_size();
    virtual long update_flag_count();
    virtual long creation_minimum_required_bits(const s_simulation_entity *entity, const s_simulation_view_telemetry_data *telemetry_data);
    virtual long update_minimum_required_bits(const s_simulation_entity *entity, const s_entity_update_data *update_data);
    virtual void build_object_creation_data(long unit_index, long creation_data_size, void *creation_data);
    virtual bool build_baseline_state_data(long creation_data_size, const void *creation_data, long baseline_state_data_size, void *baseline_state_data);
    virtual void prepare_state_data_for_gameworld(unsigned long update_mask, long state_data_size, void *state_data);
    virtual bool entity_state_lossy_compare(void *state_data_a, void *state_data_b, long state_data_size);
    virtual unsigned long handle_object_update(long unit_index, unsigned long update_mask, long state_data_size, void *state_data);
    virtual void apply_object_update(long unit_index, unsigned long update_mask, long state_data_size, const void *state_data);
    __forceinline long object_creation_required_bits() { long bits = 100; bits += 12; return bits; }
    virtual void write_creation_description_to_string(
        const s_simulation_entity *entity, const s_simulation_view_telemetry_data *telemetry_data, long buffer_length, char *buffer);
    virtual bool promote_object_to_authority(long unit_index);
    virtual long creation_data_size();
    virtual unsigned long initial_update_mask();
    virtual bool entity_type_is_gameworld_object();
    virtual bool entity_creation_lossy_compare(void *creation_data_a, void *creation_data_b, long creation_data_size);
    virtual void prepare_creation_data_for_gameworld(long creation_data_size, void *creation_data);
    virtual bool object_required_to_join_game(long unit_index);
    virtual bool handle_delete_object(long unit_index);
    virtual bool ensure_object_position_update_quantization_inside_bsp();
};

// Unit and vehicle event definitions; the shared base class declares the interface.
class c_simulation_unit_enter_vehicle_event_definition : public c_simulation_event_definition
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
    virtual void write_description_to_string(const c_replication_outgoing_event *, const s_simulation_view_telemetry_data *, float, long, char *);
    virtual s_simulation_event_requirements gather_requirements_data(const c_replication_outgoing_event *event, const s_simulation_view_telemetry_data *telemetry_data);
    virtual void event_payload_encode(long payload_size, const void *payload, c_bitstream *packet, bool encode_for_network);
    virtual bool event_payload_decode(long payload_size, void *payload, c_bitstream *packet, bool decode_for_network);
    virtual void prepare_event_data_for_gameworld(long payload_size, void *payload);
    virtual bool apply_game_event(long reference_gamestate_count, const long *gamestate_indices, long payload_size, const void *payload);
};

class c_simulation_unit_exit_vehicle_event_definition : public c_simulation_event_definition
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
    virtual void write_description_to_string(const c_replication_outgoing_event *, const s_simulation_view_telemetry_data *, float, long, char *);
    virtual s_simulation_event_requirements gather_requirements_data(const c_replication_outgoing_event *event, const s_simulation_view_telemetry_data *telemetry_data);
    virtual void event_payload_encode(long payload_size, const void *payload, c_bitstream *packet, bool encode_for_network);
    virtual bool event_payload_decode(long payload_size, void *payload, c_bitstream *packet, bool decode_for_network);
    virtual void prepare_event_data_for_gameworld(long payload_size, void *payload);
    virtual bool apply_game_event(long reference_gamestate_count, const long *gamestate_indices, long payload_size, const void *payload);
};

class c_simulation_unit_board_vehicle_event_definition : public c_simulation_event_definition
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
    virtual void write_description_to_string(const c_replication_outgoing_event *, const s_simulation_view_telemetry_data *, float, long, char *);
    virtual s_simulation_event_requirements gather_requirements_data(const c_replication_outgoing_event *event, const s_simulation_view_telemetry_data *telemetry_data);
    virtual void event_payload_encode(long payload_size, const void *payload, c_bitstream *packet, bool encode_for_network);
    virtual bool event_payload_decode(long payload_size, void *payload, c_bitstream *packet, bool decode_for_network);
    virtual void prepare_event_data_for_gameworld(long payload_size, void *payload);
    virtual bool apply_game_event(long reference_gamestate_count, const long *gamestate_indices, long payload_size, const void *payload);
};

class c_simulation_unit_throw_initiate_event_definition : public c_simulation_event_definition
{
public:
    virtual e_simulation_event_type event_type();
    virtual const char *event_type_name();
    virtual long payload_size();
    virtual long number_of_entity_references();
    virtual bool reference_delays_entity_deletion();
    virtual bool event_can_be_transmitted(const c_replication_outgoing_event *, const s_simulation_view_telemetry_data *);
    virtual long minimum_required_bits(const c_replication_outgoing_event *, const s_simulation_view_telemetry_data *);
    virtual float calculate_relevance(const c_replication_outgoing_event *, const s_simulation_view_telemetry_data *, float);
    virtual void write_description_to_string(const c_replication_outgoing_event *, const s_simulation_view_telemetry_data *, float, long, char *);
    virtual s_simulation_event_requirements gather_requirements_data(const c_replication_outgoing_event *event, const s_simulation_view_telemetry_data *telemetry_data);
    virtual void event_payload_encode(long, const void *, c_bitstream *, bool);
    virtual bool event_payload_decode(long, void *, c_bitstream *, bool);
    virtual void prepare_event_data_for_gameworld(long payload_size, void *payload);
    virtual bool apply_game_event(long reference_gamestate_count, const long *gamestate_indices, long payload_size, const void *payload);
};

class c_simulation_unit_throw_release_event_definition : public c_simulation_event_definition
{
public:
    virtual e_simulation_event_type event_type();
    virtual const char *event_type_name();
    virtual long payload_size();
    virtual long number_of_entity_references();
    virtual bool reference_delays_entity_deletion();
    virtual bool event_can_be_transmitted(const c_replication_outgoing_event *, const s_simulation_view_telemetry_data *);
    virtual long minimum_required_bits(const c_replication_outgoing_event *, const s_simulation_view_telemetry_data *);
    virtual float calculate_relevance(const c_replication_outgoing_event *, const s_simulation_view_telemetry_data *, float);
    virtual void write_description_to_string(const c_replication_outgoing_event *, const s_simulation_view_telemetry_data *, float, long, char *);
    virtual s_simulation_event_requirements gather_requirements_data(const c_replication_outgoing_event *event, const s_simulation_view_telemetry_data *telemetry_data);
    virtual void event_payload_encode(long payload_size, const void *payload, c_bitstream *packet, bool encode_for_network);
    virtual bool event_payload_decode(long payload_size, void *payload, c_bitstream *packet, bool decode_for_network);
    virtual void prepare_event_data_for_gameworld(long payload_size, void *payload);
    virtual bool apply_game_event(long reference_gamestate_count, const long *gamestate_indices, long payload_size, const void *payload);
};

class c_simulation_unit_melee_initiate_event_definition : public c_simulation_event_definition
{
public:
    virtual e_simulation_event_type event_type();
    virtual const char *event_type_name();
    virtual long payload_size();
    virtual long number_of_entity_references();
    virtual bool reference_delays_entity_deletion();
    virtual bool event_can_be_transmitted(const c_replication_outgoing_event *, const s_simulation_view_telemetry_data *);
    virtual long minimum_required_bits(const c_replication_outgoing_event *event, const s_simulation_view_telemetry_data *telemetry_data);
    virtual float calculate_relevance(const c_replication_outgoing_event *event, const s_simulation_view_telemetry_data *telemetry_data, float zero_relevance_distance);
    virtual void write_description_to_string(const c_replication_outgoing_event *, const s_simulation_view_telemetry_data *, float, long, char *);
    virtual s_simulation_event_requirements gather_requirements_data(const c_replication_outgoing_event *event, const s_simulation_view_telemetry_data *telemetry_data);
    virtual void event_payload_encode(long payload_size, const void *payload, c_bitstream *packet, bool encode_for_network);
    virtual bool event_payload_decode(long payload_size, void *payload, c_bitstream *packet, bool decode_for_network);
    virtual void prepare_event_data_for_gameworld(long payload_size, void *payload);
    virtual bool apply_game_event(long reference_gamestate_count, const long *gamestate_indices, long payload_size, const void *payload);
};

class c_simulation_unit_melee_damage_event_definition : public c_simulation_event_definition
{
public:
    virtual e_simulation_event_type event_type();
    virtual const char *event_type_name();
    virtual long payload_size();
    virtual long number_of_entity_references();
    virtual bool reference_delays_entity_deletion();
    virtual bool event_can_be_transmitted(const c_replication_outgoing_event *event, const s_simulation_view_telemetry_data *telemetry_data);
    virtual long minimum_required_bits(const c_replication_outgoing_event *event, const s_simulation_view_telemetry_data *telemetry_data);
    virtual float calculate_relevance(const c_replication_outgoing_event *, const s_simulation_view_telemetry_data *, float);
    virtual void write_description_to_string(const c_replication_outgoing_event *, const s_simulation_view_telemetry_data *, float, long, char *);
    virtual s_simulation_event_requirements gather_requirements_data(const c_replication_outgoing_event *event, const s_simulation_view_telemetry_data *telemetry_data);
    virtual void event_payload_encode(long payload_size, const void *payload, c_bitstream *packet, bool encode_for_network);
    virtual bool event_payload_decode(long payload_size, void *payload, c_bitstream *packet, bool decode_for_network);
    virtual void prepare_event_data_for_gameworld(long payload_size, void *payload);
    virtual bool apply_game_event(long reference_gamestate_count, const long *gamestate_indices, long payload_size, const void *payload);
};

class c_simulation_vehicle_flip_event_definition : public c_simulation_event_definition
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
    virtual void write_description_to_string(const c_replication_outgoing_event *, const s_simulation_view_telemetry_data *, float, long, char *);
    virtual s_simulation_event_requirements gather_requirements_data(const c_replication_outgoing_event *event, const s_simulation_view_telemetry_data *telemetry_data);
    virtual void event_payload_encode(long payload_size, const void *payload, c_bitstream *packet, bool encode_for_network);
    virtual bool event_payload_decode(long payload_size, void *payload, c_bitstream *packet, bool decode_for_network);
    virtual void prepare_event_data_for_gameworld(long payload_size, void *payload);
    virtual bool apply_game_event(long reference_gamestate_count, const long *gamestate_indices, long payload_size, const void *payload);
};

class c_simulation_vehicle_trick_event_definition : public c_simulation_event_definition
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
    virtual void write_description_to_string(const c_replication_outgoing_event *, const s_simulation_view_telemetry_data *, float, long, char *);
    virtual s_simulation_event_requirements gather_requirements_data(const c_replication_outgoing_event *event, const s_simulation_view_telemetry_data *telemetry_data);
    virtual void event_payload_encode(long payload_size, const void *payload, c_bitstream *packet, bool encode_for_network);
    virtual bool event_payload_decode(long payload_size, void *payload, c_bitstream *packet, bool decode_for_network);
    virtual void prepare_event_data_for_gameworld(long payload_size, void *payload);
    virtual bool apply_game_event(long reference_gamestate_count, const long *gamestate_indices, long payload_size, const void *payload);
};

class c_simulation_unit_pickup_event_definition : public c_simulation_event_definition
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
    virtual void write_description_to_string(const c_replication_outgoing_event *, const s_simulation_view_telemetry_data *, float, long, char *);
    virtual s_simulation_event_requirements gather_requirements_data(const c_replication_outgoing_event *event, const s_simulation_view_telemetry_data *telemetry_data);
    virtual void event_payload_encode(long payload_size, const void *payload, c_bitstream *packet, bool encode_for_network);
    virtual bool event_payload_decode(long payload_size, void *payload, c_bitstream *packet, bool decode_for_network);
    virtual void prepare_event_data_for_gameworld(long payload_size, void *payload);
    virtual bool apply_game_event(long reference_gamestate_count, const long *gamestate_indices, long payload_size, const void *payload);
};

class c_simulation_unit_equipment_use_event_definition : public c_simulation_event_definition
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
    virtual void write_description_to_string(const c_replication_outgoing_event *, const s_simulation_view_telemetry_data *, float, long, char *);
    virtual s_simulation_event_requirements gather_requirements_data(const c_replication_outgoing_event *event, const s_simulation_view_telemetry_data *telemetry_data);
    virtual void event_payload_encode(long payload_size, const void *payload, c_bitstream *packet, bool encode_for_network);
    virtual bool event_payload_decode(long payload_size, void *payload, c_bitstream *packet, bool decode_for_network);
    virtual void prepare_event_data_for_gameworld(long payload_size, void *payload);
    virtual bool apply_game_event(long reference_gamestate_count, const long *gamestate_indices, long payload_size, const void *payload);
};

class c_simulation_unit_equipment_pickup_event_definition : public c_simulation_event_definition {
public:
    virtual e_simulation_event_type event_type();
    virtual const char *event_type_name();
    virtual long payload_size();
    virtual long number_of_entity_references();
    virtual bool reference_delays_entity_deletion();
    virtual bool event_can_be_transmitted(const c_replication_outgoing_event *, const s_simulation_view_telemetry_data *);
    virtual long minimum_required_bits(const c_replication_outgoing_event *, const s_simulation_view_telemetry_data *);
    virtual float calculate_relevance(const c_replication_outgoing_event *, const s_simulation_view_telemetry_data *, float);
    virtual void write_description_to_string(const c_replication_outgoing_event *, const s_simulation_view_telemetry_data *, float, long, char *);
    virtual s_simulation_event_requirements gather_requirements_data(const c_replication_outgoing_event *, const s_simulation_view_telemetry_data *);
    virtual void event_payload_encode(long payload_size, const void *payload, c_bitstream *packet, bool quantize);
    virtual bool event_payload_decode(long payload_size, void *payload, c_bitstream *packet, bool quantize);
    virtual void prepare_event_data_for_gameworld(long payload_size, void *payload);
    virtual bool apply_game_event(long reference_gamestate_count, const long *gamestate_indices, long payload_size, const void *payload);
};

class c_simulation_unit_melee_clang_event_definition : public c_simulation_event_definition
{
public:
    virtual e_simulation_event_type event_type();
    virtual const char *event_type_name();
    virtual long payload_size();
    virtual long number_of_entity_references();
    virtual bool reference_delays_entity_deletion();
    virtual bool event_can_be_transmitted(const c_replication_outgoing_event *, const s_simulation_view_telemetry_data *);
    virtual long minimum_required_bits(const c_replication_outgoing_event *, const s_simulation_view_telemetry_data *);
    virtual float calculate_relevance(const c_replication_outgoing_event *event, const s_simulation_view_telemetry_data *telemetry_data, float zero_relevance_distance);
    virtual void write_description_to_string(const c_replication_outgoing_event *event, const s_simulation_view_telemetry_data *telemetry_data,
        float zero_relevance_distance, long buffer_length, char *buffer);
    virtual s_simulation_event_requirements gather_requirements_data(const c_replication_outgoing_event *, const s_simulation_view_telemetry_data *);
    virtual void event_payload_encode(long payload_size, const void *payload, c_bitstream *packet, bool encode_for_network);
    virtual bool event_payload_decode(long payload_size, void *payload, c_bitstream *packet, bool decode_for_network);
    virtual void prepare_event_data_for_gameworld(long payload_size, void *payload);
    virtual bool apply_game_event(long reference_gamestate_count, const long *gamestate_indices, long payload_size, const void *payload);
};

#endif
