#ifndef SIMULATION_GAME_INTERFACE_SIMULATION_GAME_PROJECTILES_H
#define SIMULATION_GAME_INTERFACE_SIMULATION_GAME_PROJECTILES_H

#include "simulation/game_interface/simulation_game_object_data_types.h"
#include "simulation/game_interface/simulation_game_object_entity_definition.h"
#include "networking/simulation/simulation_event_definition.h"

enum e_simulation_projectile_effect_flag
{
    _simulation_projectile_effect_detonation_bit = 0,
    _simulation_projectile_effect_super_detonation_bit,
    _simulation_projectile_effect_material_response_bit,
    _simulation_projectile_effect_detonation_sound_bit,
    _simulation_projectile_effect_detonation_airborne_bit
};

class c_bitstream;
class c_replication_outgoing_event;
struct s_simulation_entity;
struct s_entity_update_data;
struct s_simulation_view_telemetry_data;

struct s_simulation_projectile_state_data { s_simulation_object_state_data object_state; bool at_rest; };

struct s_projectile_targeting_data
{
    long object_index;
    short model_target_index;
    short pad6;
};

struct s_simulation_projectile_effect_event_data
{
    long projectile_definition_index;
    real_point3d position;
    real_vector3d forward;
    unsigned long projectile_effect_flags;
    real_vector3d material_normal;
    long material_index;
    bool location_valid;
    long cluster_index;
};

struct s_projectile_entity_update_state { s_simulation_object_state_data object_state; union { bool at_rest; unsigned char at_rest_byte; }; };

struct s_simulation_projectile_impact_effect_event_data
{
    long projectile_definition_index;
    float material_effect_scale;
    float material_effect_error;
    real_vector3d impact_direction_normal;
    real_point3d collision_point;
    real_vector3d collision_plane_normal;
    long material_index;
    bool generated_from_impact;
};

struct s_simulation_projectile_object_impact_effect_event_data
{
    long projectile_definition_index;
    float material_effect_scale;
    float material_effect_error;
    real_vector3d impact_direction_normal;
    real_point3d collision_point;
    real_vector3d collision_plane_normal;
    long material_index;
    bool generated_from_impact;
    char extra_padding[3];
    bool detonation_timer_started;
    long collision_node_index;
    long position_encoding_type;
};

struct s_simulation_projectile_creation_data
{
    s_simulation_object_creation_data object_creation;
    long owner_player_absolute_index, target_entity_index, target_entity_model_target_index;
    bool tracer, disable_deceleration;
    long target_gamestate_index;
};

struct s_simulation_projectile_attached_event_data
{
    bool attached_to_object;
    long parent_node_index;
    long position_encoding_type;
    real_point3d position;
    unsigned char location[4];
};

struct s_simulation_projectile_supercombine_request_event_data { long projectile_definition_index; };

class c_simulation_projectile_entity_definition : public c_simulation_object_entity_definition
{
public:
    ~c_simulation_projectile_entity_definition() {}
    virtual void build_object_creation_data(long projectile_index, long creation_data_size, void *creation_data);
    virtual bool entity_creation_decode(long creation_data_size, void *creation_data, c_bitstream *packet, bool decode_for_network);
    virtual const char *entity_type_name();
    virtual long creation_data_size();
    virtual void prepare_creation_data_for_gameworld(long creation_data_size, void *creation_data);
    virtual bool handle_delete_object(long projectile_index);
    virtual bool entity_can_be_created(const s_simulation_entity *entity, const s_simulation_view_telemetry_data *telemetry_data);
    virtual long creation_minimum_required_bits(const s_simulation_entity *entity, const s_simulation_view_telemetry_data *telemetry_data);
    virtual void prepare_state_data_for_gameworld(unsigned long update_mask, long state_data_size, void *state_data);
    virtual void rotate_entity_indices(const s_simulation_entity *entity);
    virtual long update_minimum_required_bits(const s_simulation_entity *entity, const s_entity_update_data *update_data);
    virtual long create_object(long p1, const void *p2, unsigned long *update_mask, long initial_state_data_size, const void *initial_state_data);
    virtual unsigned long handle_object_update(long projectile_index, unsigned long update_mask, long state_data_size, void *state_data);
    virtual bool entity_update_encode(bool initial_update, unsigned long update_mask, unsigned long *update_mask_written, long state_data_size, const void *state_data,
     const s_simulation_view_telemetry_data *telemetry_data, c_bitstream *bitstream, long must_leave_space_bits, bool encode_for_network);
    virtual bool entity_update_decode(bool initial_update, unsigned long *update_mask, long state_data_size, void *state_data, c_bitstream *bitstream, bool decode_for_network);
    virtual void apply_object_update(long projectile_index, unsigned long update_mask, long state_data_size, const void *state_data);
    virtual void write_creation_description_to_string(
        const s_simulation_entity *entity, const s_simulation_view_telemetry_data *telemetry_data, long buffer_length, char *buffer);
    virtual void entity_creation_encode(long creation_data_size, const void *creation_data,
        const s_simulation_view_telemetry_data *telemetry_data, c_bitstream *packet, bool encode_for_network);
    virtual e_simulation_entity_type entity_type();
    virtual long state_data_size();
    virtual long update_flag_count();
    virtual unsigned long initial_update_mask();
    virtual bool entity_type_is_gameworld_object();
    virtual bool entity_state_lossy_compare(void *state_data_a, void *state_data_b, long state_data_size);
    virtual bool entity_creation_lossy_compare(void *creation_data_a, void *creation_data_b, long creation_data_size);
    virtual bool build_baseline_state_data(long creation_data_size, const void *creation_data, long state_data_size, void *baseline_state_data);
    virtual bool object_required_to_join_game(long projectile_index);
    virtual bool promote_object_to_authority(long projectile_index);
    virtual bool ensure_object_position_update_quantization_inside_bsp();

};

class c_simulation_projectile_effect_event_definition : public c_simulation_event_definition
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
    virtual void write_description_to_string(
        const c_replication_outgoing_event *event, const s_simulation_view_telemetry_data *telemetry_data, float zero_relevance_distance, long buffer_length, char *buffer);
    virtual s_simulation_event_requirements gather_requirements_data(const c_replication_outgoing_event *event, const s_simulation_view_telemetry_data *telemetry_data);
    virtual void event_payload_encode(long payload_size, const void *payload, c_bitstream *packet, bool encode_for_network);
    virtual bool event_payload_decode(long payload_size, void *payload, c_bitstream *packet, bool decode_for_network);
    virtual void prepare_event_data_for_gameworld(long payload_size, void *payload);
    virtual bool apply_game_event(long reference_gamestate_count, const long *gamestate_indices, long payload_size, const void *payload);
};

class c_simulation_projectile_supercombine_request_event_definition : public c_simulation_event_definition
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
    virtual void write_description_to_string(
        const c_replication_outgoing_event *event, const s_simulation_view_telemetry_data *telemetry_data, float zero_relevance_distance, long buffer_length, char *buffer);
    virtual s_simulation_event_requirements gather_requirements_data(const c_replication_outgoing_event *, const s_simulation_view_telemetry_data *);
    virtual void event_payload_encode(long payload_size, const void *payload, c_bitstream *packet, bool encode_for_network);
    virtual bool event_payload_decode(long payload_size, void *payload, c_bitstream *packet, bool decode_for_network);
    virtual void prepare_event_data_for_gameworld(long payload_size, void *payload);
    virtual bool apply_game_event(long reference_gamestate_count, const long *gamestate_indices, long payload_size, const void *payload);
};

class c_simulation_projectile_attached_event_definition : public c_simulation_event_definition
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
    virtual void write_description_to_string(
        const c_replication_outgoing_event *event, const s_simulation_view_telemetry_data *telemetry_data, float zero_relevance_distance, long buffer_length, char *buffer);
    virtual s_simulation_event_requirements gather_requirements_data(const c_replication_outgoing_event *event, const s_simulation_view_telemetry_data *telemetry_data);
    virtual void event_payload_encode(long payload_size, const void *payload, c_bitstream *packet, bool encode_for_network);
    virtual bool event_payload_decode(long payload_size, void *payload, c_bitstream *packet, bool decode_for_network);
    virtual void prepare_event_data_for_gameworld(long payload_size, void *payload);
    virtual bool apply_game_event(long reference_gamestate_count, const long *gamestate_indices, long payload_size, const void *payload);
};

class c_simulation_projectile_impact_effect_event_definition : public c_simulation_event_definition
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
    virtual void write_description_to_string(
        const c_replication_outgoing_event *event, const s_simulation_view_telemetry_data *telemetry_data, float zero_relevance_distance, long buffer_length, char *buffer);
    virtual s_simulation_event_requirements gather_requirements_data(const c_replication_outgoing_event *event, const s_simulation_view_telemetry_data *telemetry_data);
    virtual void event_payload_encode(long payload_size, const void *payload, c_bitstream *packet, bool encode_for_network);
    virtual bool event_payload_decode(long payload_size, void *payload, c_bitstream *packet, bool decode_for_network);
    virtual void prepare_event_data_for_gameworld(long payload_size, void *payload);
    virtual bool apply_game_event(long reference_gamestate_count, const long *gamestate_indices, long payload_size, const void *payload);
};

class c_simulation_projectile_object_impact_effect_event_definition : public c_simulation_event_definition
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

typedef char projectile_creation_packet_size[(sizeof(s_simulation_projectile_creation_data) == 0x24) ? 1 : -1];
typedef char projectile_creation_target_offset[(offsetof(s_simulation_projectile_creation_data, target_entity_index) == 0x14) ? 1 : -1];
typedef char projectile_creation_gamestate_offset[(offsetof(s_simulation_projectile_creation_data, target_gamestate_index) == 0x20) ? 1 : -1];
typedef char projectile_object_impact_payload_size[(sizeof(s_simulation_projectile_object_impact_effect_event_data) == 0x44) ? 1 : -1];

#endif // SIMULATION_GAME_INTERFACE_SIMULATION_GAME_PROJECTILES_H
