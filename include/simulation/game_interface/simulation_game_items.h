#ifndef SIMULATION_GAME_INTERFACE_SIMULATION_GAME_ITEMS_H
#define SIMULATION_GAME_INTERFACE_SIMULATION_GAME_ITEMS_H

#include <stddef.h>
#include "simulation/game_interface/simulation_game_object_data_types.h"
#include "simulation/game_interface/simulation_game_object_entity_definition.h"

struct s_entity_update_data;
struct s_simulation_entity;
struct s_simulation_view_telemetry_data;
class c_bitstream;

struct s_simulation_item_state_data
{
    s_simulation_object_state_data object_state;
    union { bool at_rest; unsigned char at_rest_byte; };
    union { bool equipment_deployed; unsigned char equipment_deployed_byte; };
    union { bool equipment_activated; unsigned char equipment_activated_byte; };
    short equipment_creator_absolute_player_index;
};
typedef char simulation_item_state_size[(sizeof(s_simulation_item_state_data) == 168) ? 1 : -1];

class c_simulation_item_entity_definition : public c_simulation_object_entity_definition
{
public:
    ~c_simulation_item_entity_definition() {}
    virtual const char *entity_type_name(void);
    virtual unsigned long handle_object_update(long item_index, unsigned long update_mask, long state_data_size, void *state_data);
    virtual void build_object_creation_data(long item_index, long creation_data_size, void *creation_data);
    virtual bool build_baseline_state_data(long creation_data_size, const void *creation_data, long baseline_state_data_size, void *baseline_state_data);
    virtual bool entity_can_be_created(const s_simulation_entity *entity, const s_simulation_view_telemetry_data *telemetry_data);
    virtual long update_minimum_required_bits(const s_simulation_entity *entity, const s_entity_update_data *update_data);
    virtual bool entity_update_encode(bool initial_update, unsigned long update_mask, unsigned long *update_mask_written, long state_data_size,
        const void *state_data, const s_simulation_view_telemetry_data *telemetry_data, c_bitstream *packet, long must_leave_space_bits, bool encode_for_network);
    virtual bool entity_update_decode(
        bool initial_update, unsigned long *update_mask, long state_data_size, void *state_data, c_bitstream *packet, bool decode_for_network);
    virtual bool entity_creation_decode(long creation_data_size, void *creation_data, c_bitstream *packet, bool decode_for_network);
    virtual long create_object(
        long creation_data_size, const void *creation_data, unsigned long *update_mask, long initial_state_data_size, const void *initial_state_data);
    virtual void write_creation_description_to_string(
        const s_simulation_entity *entity, const s_simulation_view_telemetry_data *telemetry_data, long buffer_length, char *buffer);

    virtual e_simulation_entity_type entity_type();
    virtual long state_data_size();
    virtual long creation_data_size();
    virtual long update_flag_count();
    virtual unsigned long initial_update_mask();
    virtual bool entity_type_is_gameworld_object();
    virtual long creation_minimum_required_bits(const s_simulation_entity *entity, const s_simulation_view_telemetry_data *telemetry_data);
    virtual void entity_creation_encode(long creation_data_size, const void *creation_data,
        const s_simulation_view_telemetry_data *telemetry_data, c_bitstream *packet, bool encode_for_network);
    virtual bool entity_state_lossy_compare(void *state_data_a, void *state_data_b, long state_data_size);
    virtual bool entity_creation_lossy_compare(void *creation_data_a, void *creation_data_b, long creation_data_size);
    virtual void rotate_entity_indices(const s_simulation_entity *entity);
    virtual void prepare_creation_data_for_gameworld(long creation_data_size, void *creation_data);
    virtual void prepare_state_data_for_gameworld(unsigned long update_mask, long state_data_size, void *state_data);
    virtual bool object_required_to_join_game(long item_index);
    virtual bool handle_delete_object(long item_index);
    virtual void apply_object_update(long item_index, unsigned long update_mask, long state_data_size, const void *state_data);
    virtual bool promote_object_to_authority(long item_index);
    virtual bool ensure_object_position_update_quantization_inside_bsp();

protected:
    bool item_update_encode(bool initial_update, unsigned long update_mask, unsigned long *update_mask_written,
        const s_simulation_view_telemetry_data *telemetry_data, const s_simulation_item_state_data *item_state_data, c_bitstream *packet,
        long must_leave_space_bits, bool encode_for_network);
};

extern "C" bool simulation_item_entity_definition_item_update_decode(c_simulation_item_entity_definition *entity_definition, bool initial_update,
    unsigned long *update_mask, void *item_state_data, c_bitstream *packet, bool decode_for_network);

#endif // SIMULATION_GAME_INTERFACE_SIMULATION_GAME_ITEMS_H
