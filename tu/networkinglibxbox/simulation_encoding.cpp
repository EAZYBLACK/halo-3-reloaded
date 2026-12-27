// networkinglibxbox/simulation_encoding.obj: from the records 0xa2810 0xa2eb0 0xa3258 0xa55f0 0xa5810 0xa5a00 0xa5e58 0x3adbd8 0x3addb0 0x3ade48 0x3adf70 0x3ae060 0x3ae320 0x3ae408 0x3ae670 0x3ae760 0x3ae7f8 0x3ae928 0x3aea30 0x3aec78 0x3aee70 0x3aef18 0x57e750
// @flags /TP /O2 /Oc
#include "math/real_math_types.h"
#include "math/real_math_bounds_storage.h"
#include "simulation/player_action.h"
#include "simulation/simulation_node_space_encoding_types.h"
#include "multithreading/thread_tls.h"
#include "memory/tls_globals.h"
#include "memory/data_types.h"
#include "game/player_absolute_index.h"
#include "tag_files/tag_types.h"
#include "units/unit_control.h"
#include "game/players.h"
#include "scenario/scenario.h"
#include "game/aim_assist.h"
#include "networking/replication/replication_encoding.h"
#include "physics/bsp3d.h"
#include "simulation/simulation_encoding.h"
#include "memory/bitstream.h"
#include "scenario/scenario_structure_bsp_reference.h"
#include "networking/player_configuration_encoding_types.h"
#include "simulation/simulation_machine_update_entry_types.h"
#include "cache/cache_files.h"
#include "networking/network_game_definitions.h"
#include "networking/transport/transport_unique_identifier_types.h"
#include "cache/cache_file_tag_resource_runtime_interface.h"
#include "cseries/cseries.h"
#include "math/real_math.h"
#include <stdlib.h>
#include <string.h>
#include "scenario/scenario_access.h"
#include "structures/structure_bsp_tag.h"
#include "simulation/simulation_machine_update_types.h"
#include "simulation/simulation_queue_types.h"
#include "simulation/simulation_queue.h"
#include "simulation/simulation_players.h"
#include "math/real_math_constants.h"
#include "simulation/simulation_encoding_constants.h"
#include "networking/replication/replication_motion.h"
#include "simulation/simulation_update_types.h"
// @address 0x7e67ac k_null_rectangle3d_storage
struct bsp3d;
class c_bitstream;
union real_point3d;
union real_rectangle3d;
// @address 0xab9f0 ?bsp3d_test_point@@YAJPBUbsp3d@@JPBTreal_point3d@@@Z
// @address 0xb2fa8 ?dequantize_real@@YAMJMMJ_N@Z
// @address 0x1ae060 ?dequantize_real_point3d@@YAXPBTlong_point3d@@PBTreal_rectangle3d@@JPATreal_point3d@@@Z
// @address 0x8c3f24 ?g_active_structure_bsp_mask@@3KA
// @address 0x7f0f88 ?global_scenario@@3PAUscenario@@A
// @address 0x7f0f8c ?global_tag_instances@@3PBUcache_file_tag_instance@@B
// @address 0xb2960 ?quantize_real@@YAJMMMJ_N0@Z
// @address 0x1adfd8 ?quantize_real_point3d@@YAXPBTreal_point3d@@PBTreal_rectangle3d@@JPATlong_point3d@@@Z
// @address 0x1ae0c8 ?real_rectangle3d_enclose_rectangle@@YAPATreal_rectangle3d@@PAT1@PBT1@@Z
// @address 0x231d70 ?write_bits_internal@c_bitstream@@AAAXPBEJ@Z
// @address 0x232190 ?read_bit_internal@c_bitstream@@AAA_NXZ
// @address 0x231e28 ?read_bits_internal@c_bitstream@@AAAXPAEJ@Z
// @address 0x2322b0 ?read_value_internal@c_bitstream@@AAAKJ@Z
// @address 0x231690 ?read_vector@c_bitstream@@QAAXPBDPATreal_vector3d@@MMJ@Z
// @address 0x231ee0 ?write_bit_internal@c_bitstream@@AAAX_N@Z
// @address 0x231fc8 ?write_value_internal@c_bitstream@@QAAXKJ@Z
// @address 0x2320a8 ?write_value_internal@c_bitstream@@QAAX_KJ@Z
// @address 0x3c4380 ?simulation_write_quantized_node_space_position@@YAXPAVc_bitstream@@PBTreal_point3d@@W4e_simulation_node_space_encoding_type@@J@Z
// @address 0xb3038 ?aim_assist_targeting_decode@@YA_NPAVc_bitstream@@PAUs_aim_assist_targeting_result@@@Z
// @address 0x3c4258 ?simulation_compare_quantized_positions@@YA_NPBTreal_point3d@@0JPBTreal_rectangle3d@@@Z
// @address 0x3ef810 ?allocate@c_simulation_queue@@QAAXJPAPAUs_simulation_queue_element@@@Z
// @address 0xb5c38 ?decode@c_simulation_queue@@QAA_NPAVc_bitstream@@@Z
// @address 0xb2c90 ?player_action_decode@@YA_NPAVc_bitstream@@PAUplayer_action@@@Z
// @address 0x594848 determinism_debug_manager_decode_game_state_checksum
// @address 0x3c41c0 ?simulation_read_quantized_position@@YAXPAVc_bitstream@@PATreal_point3d@@JPBTreal_rectangle3d@@@Z
// @address 0x3c5280 ?simulation_encoding_get_world_bounds@@YAXPATreal_rectangle3d@@@Z
// @address 0x3c5328 ?simulation_encoding_point_within_world@@YA_NPBTreal_point3d@@@Z
// @address 0x3dee70 ?player_configuration_client_decode@@YA_NPAVc_bitstream@@PAUs_player_configuration_from_client@@W4e_player_configuration_encoding_type@@@Z
// @address 0x3df3c8 ?player_configuration_host_decode@@YA_NPAVc_bitstream@@PAUs_player_configuration_from_host@@W4e_player_configuration_encoding_type@@@Z
// @address 0x231858 ?compare_quantized_reals@c_bitstream@@SA_NMMMMJ_N0@Z
// @address 0x2319b0 ?compare_vectors@c_bitstream@@SA_NPBTreal_vector3d@@0MMJ@Z
// @address 0x3dec58 player_configuration_client_encode
// @address 0x3df2a0 ?player_configuration_host_encode@@YAXPAVc_bitstream@@PBUs_player_configuration_from_host@@W4e_player_configuration_encoding_type@@@Z

struct scenario;



static const float k_simulation_encoding_lead_vector_minimum_magnitude = 0.01f;
static const float k_simulation_encoding_lead_vector_maximum_magnitude = 15.0f;

// @address 0x3c3fe8 ?simulation_write_quantized_position@@YAXPAVc_bitstream@@PBTreal_point3d@@J_NPBTreal_rectangle3d@@@Z
class c_cache_file_tag_resource_allocator;
extern "C" {
// @address 0x7e6ae0 wiggle_table
const long_point3d wiggle_table[14] =
{
    { 0, 0, 1 },
    { 1, 1, 1 },
    { -1, 1, 1 },
    { 1, -1, 1 },
    { -1, -1, 1 },
    { 1, 1, -1 },
    { -1, 1, -1 },
    { 1, -1, -1 },
    { -1, -1, -1 },
    { 1, 0, 0 },
    { 0, 1, 0 },
    { -1, 0, 0 },
    { 0, -1, 0 },
    { 0, 0, -1 },
};
}

static __forceinline bool simulation_encoding_thread_has_resource_access()
{
    return g_resource_runtime_manager.m_live_object->m_threaded_tag_resource_cache.m_per_thread_acquired_access_cache[get_current_thread_index()] != 0;
}


// @address 0x27538 k_node_space_bounds


static __forceinline void simulation_encoding_read_bits(c_bitstream *stream, unsigned char *data, long size_in_bits)
{
    for (; size_in_bits >= 64; size_in_bits -= 64, data += 8)
        *(unsigned __int64 *)data = bitstream_read_accumulator_from_memory(stream, 64);
    if (size_in_bits > 0)
    {
        unsigned __int64 value = bitstream_read_accumulator_from_memory(stream, size_in_bits) << (64 - size_in_bits);
        for (unsigned long byte_count = (unsigned long)size_in_bits / 8; byte_count != 0; --byte_count)
        {
            *data++ = (unsigned char)(value >> 56);
            value <<= 8;
        }
        if (size_in_bits % 8)
            *data = (unsigned char)(value >> 56);
    }
}

// @address 0x3c4a80 ?simulation_machine_update_decode@@YA_NPAVc_bitstream@@PAUsimulation_machine_update@@@Z

struct bsp3d;

static __forceinline bool error_occurred(const c_bitstream *stream)
{
    bool result = stream->m_bitstream_data.current_memory_bit_position > (stream->m_data_size_bytes << 3);
    if (stream->m_data_error_detected)
        result = true;
    return result;
}

// @address 0x3c4b70 simulation_camera_update_encode

static __forceinline void simulation_encoding_write_unit_vector(c_bitstream *stream, const real_vector3d *vector)
{
    stream->write_integer("vector", quantize_unit_vector3d(vector), 19);
}
static __forceinline void simulation_encoding_read_unit_vector(c_bitstream *stream, real_vector3d *vector)
{
    long quantized_vector = stream->read_integer("vector", 19);
    bitstream_read_unit_vector(quantized_vector, vector);
}

// @address 0x3c4e40 ?unit_control_encode@@YA_NPAVc_bitstream@@PBUunit_control_data@@@Z

// @address 0x3c5088 ?unit_control_decode@@YA_NPAVc_bitstream@@PAUunit_control_data@@@Z

// @address 0xb55f0 simulation_queue_encode

bool aim_assist_targeting_decode(c_bitstream *bitstream, s_aim_assist_targeting_result *aim_assist)
{
    bool success = true;
    aim_assist_targeting_clear(aim_assist);
    if (bitstream->read_bool("autoaim-exists"))
    {
        aim_assist->primary_autoaim_level = bitstream->read_quantized_real("primary-autoaim-level", 0.0f, 1.0f, 4, false);
        aim_assist->secondary_autoaim_level = bitstream->read_quantized_real("secondary-autoaim-level", 0.0f, 1.0f, 4, false);
        aim_assist->flags = bitstream->read_integer("flags", 3);
        if (aim_assist->flags & FLAG(_aim_assist_targeting_result_lead_vector_valid_bit))
            bitstream->read_vector("lead-vector", &aim_assist->target_lead_vector, k_simulation_encoding_lead_vector_minimum_magnitude,
                k_simulation_encoding_lead_vector_maximum_magnitude, 8);
        aim_assist->object_index = bitstream->read_integer("target-object", 32);
        if (aim_assist->object_index != NONE && bitstream->read_bool("model-target-exists"))
            aim_assist->model_target_index = bitstream->read_integer("model-target", 5);
    }
    if (bitstream->read_bool("target-player-exists"))
    {
        long absolute_player_index = bitstream->read_integer("target-player", 4);
        aim_assist->player_index = player_index_from_absolute_player_index(absolute_player_index);
    }
    return success;
}

static __forceinline s_simulation_queue_element *simulation_encoding_queue_get_first_element(const c_simulation_queue *queue)
{
    s_simulation_queue_element *result = 0;
    if (queue->initialized && queue->m_queued_count > 0)
        result = queue->head;
    return result;
}
static __forceinline s_simulation_queue_element *simulation_encoding_queue_get_next_element(
    const c_simulation_queue *queue, s_simulation_queue_element *element)
{
    s_simulation_queue_element *result = 0;
    if (queue->initialized)
        result = element->next;
    return result;
}

extern "C" void simulation_queue_encode(const c_simulation_queue *queue, c_bitstream *bitstream)
{
    bitstream->write_integer("count", queue->m_queued_count, 12);
    bitstream->write_integer("size", queue->size, 17);
    for (s_simulation_queue_element *element = simulation_encoding_queue_get_first_element(queue); element;
        element = simulation_encoding_queue_get_next_element(queue, element))
    {
        bitstream->write_integer("type", element->type, 4);
        bitstream->write_integer("size", element->data_size, 10);
        bitstream->write_raw_data("data", element->data, element->data_size * 8);
    }
}

void simulation_write_quantized_position(c_bitstream *packet, const real_point3d *position, long axis_encoding_bit_count, bool fixup_quantized_position_inside_bsp,
    const real_rectangle3d *override_bounds)
{
    long_point3d quantized;
    real_rectangle3d bounds;
    if (override_bounds)
        bounds = *override_bounds;
    else
        simulation_encoding_get_world_bounds(&bounds);
    quantize_real_point3d(position, &bounds, axis_encoding_bit_count, &quantized);
    if (fixup_quantized_position_inside_bsp && simulation_encoding_thread_has_resource_access())
    {
        real_point3d dequantized;
        dequantize_real_point3d(&quantized, &bounds, axis_encoding_bit_count, &dequantized);
        if (!simulation_encoding_point_within_world(&dequantized) && simulation_encoding_point_within_world(position))
        {
            for (unsigned long index = 0; index < 14; index++)
            {
                long_point3d candidate;
                bool valid = true;
                for (long axis = 0; axis < 3; axis++)
                {
                    candidate.n[axis] = quantized.n[axis] + wiggle_table[index].n[axis];
                    if (candidate.n[axis] >= 0 && candidate.n[axis] < (1 << axis_encoding_bit_count))
                        continue;
                    else
                    {
                        valid = false;
                        break;
                    }
                }
                if (valid)
                {
                    dequantize_real_point3d(&candidate, &bounds, axis_encoding_bit_count, &dequantized);
                    if (simulation_encoding_point_within_world(&dequantized))
                    {
                        quantized = candidate;
                        break;
                    }
                }
            }
        }
    }
    packet->write_point3d("point-quantization", &quantized, axis_encoding_bit_count);
}

void simulation_read_quantized_position(class c_bitstream * packet, union real_point3d * position, long axis_encoding_bit_count,
    union real_rectangle3d const * override_bounds)
{
    long_point3d values;
    real_rectangle3d block;
    if (override_bounds)
        block = *override_bounds;
    else
        simulation_encoding_get_world_bounds(&block);
    for (int i = 0; i < 3; i++)
        values.n[i] = packet->read_integer("point-quantization", axis_encoding_bit_count);
    dequantize_real_point3d(&values, &block, axis_encoding_bit_count, position);
}

bool simulation_compare_quantized_positions(const real_point3d *position_a, const real_point3d *position_b, long axis_encoding_bit_count, const real_rectangle3d *override_bounds)
{
    // match: 0x3c4258: pins bits to li r5,16 at both quantize calls so bits needs no saved register (0xa0 frame)
    __assume(axis_encoding_bit_count == 16);
    bool result = true;
    long_point3d first_quantized;
    real_rectangle3d bounds;
    long_point3d second_quantized;
    if (!override_bounds)
        simulation_encoding_get_world_bounds(&bounds);
    else
        bounds = *override_bounds;
    quantize_real_point3d(position_a, &bounds, axis_encoding_bit_count, &first_quantized);
    quantize_real_point3d(position_b, &bounds, axis_encoding_bit_count, &second_quantized);
    for (long axis = 0; axis < 3; ++axis)
        result = result && abs(first_quantized.n[axis] - second_quantized.n[axis]) <= 1;
    return result;
}

void simulation_write_quantized_node_space_position(
    c_bitstream *packet, const real_point3d *position, e_simulation_node_space_encoding_type encoding_type, long axis_encoding_bit_count)
{
    long_point3d quantized_position;
    quantize_real_point3d(position, (const real_rectangle3d *)k_node_space_bounds[encoding_type], axis_encoding_bit_count, &quantized_position);
    packet->write_point3d("node-point-quantization", &quantized_position, axis_encoding_bit_count);
}

struct s_player_configuration_from_client;
struct s_player_configuration_from_host;

extern "C" {
// @address 0x222ec k_real_constant_pool
// @address 0x32f30 k_simulation_encoding_signed_unit_pool
// @address 0xc20 k_simulation_encoding_negative_half_pi
}

// @address 0xb25f0 ?player_action_encode@@YAXPAVc_bitstream@@PBUplayer_action@@@Z
void player_action_encode(c_bitstream *bitstream, const player_action *action)
{
    bitstream->write_integer("control-context", action->control_context, 1);
    if (action->control_context == _player_action_control_context_unit)
        bitstream->write_integer("control-context-identifier", action->control_context_identifier, 4);
    bitstream->write_integer("control-flags", action->control_flags, 32);
    bitstream->write_integer("action-flags", action->action_flags, 14);
    bitstream->write_quantized_real("yaw", action->desired_facing_angles.yaw, 0.0f, 6.2831855f, 13, false, false);
    bitstream->write_quantized_real("pitch", action->desired_facing_angles.pitch, -3.1415927f, 3.1415927f, 12, false, false);
    bitstream->write_quantized_real("throttle-x", action->throttle.i, -1.0f, 1.0f, 5, true, false);
    bitstream->write_quantized_real("throttle-y", action->throttle.j, -1.0f, 1.0f, 5, true, false);
    bitstream->write_bool("map-editor-rotation-valid", action->map_editor_data.rotation_valid);
    if (action->map_editor_data.rotation_valid)
    {
        bitstream->write_quantized_real("map-editor-rotation-yaw", action->map_editor_data.rotation_yaw_pitch.i, -1.0f, 1.0f, 5, true, false);
        bitstream->write_quantized_real("map-editor-rotation-pitch", action->map_editor_data.rotation_yaw_pitch.j, -1.0f, 1.0f, 5, true, false);
    }
    bitstream->write_integer("map-editor-flags", action->map_editor_data.flags, 2);
    bitstream->write_quantized_real("trigger", action->primary_trigger, 0.0f, 1.0f, 5, false, false);
    bitstream->write_quantized_real("secondary-trigger", action->secondary_trigger, 0.0f, 1.0f, 5, false, false);
    bitstream->write_integer("weapon-set-identifier", action->desired_weapon_set.set_identifier + 1, 5);
    bitstream->write_integer("primary-weapon-index", action->desired_weapon_set.weapon_indices[0] + 1, 3);
    bitstream->write_integer("secondary-weapon-index", action->desired_weapon_set.weapon_indices[1] + 1, 3);
    bitstream->write_integer("grenade-index", action->desired_grenade_index + 1, 3);
    bitstream->write_integer("zoom-level", action->desired_zoom_level + 1, 2);
    bitstream->write_integer("interaction-type", action->action_context.interaction.type, 4);
    if (action->action_context.interaction.type != _player_interaction_none)
    {
        bitstream->write_integer("interaction-object", action->action_context.interaction.object_index, 32);
        switch (action->action_context.interaction.type)
        {
        case _player_interaction_evict_from_vehicle:
        case _player_interaction_enter_vehicle:
        case _player_interaction_board_vehicle:
            bitstream->write_integer("interaction-seat-index", action->action_context.interaction.seat_index, 6);
            break;
        case _player_interaction_pick_up_weapon:
        case _player_interaction_pick_up_multiplayer_weapon:
            bitstream->write_integer("interaction-pickup-flags", action->action_context.interaction.pick_up_flags, 4);
            break;
        }
    }
    bitstream->write_bool("melee-target-exists", action->action_context.melee_target_unit_index + 1 != 0);
    if (action->action_context.melee_target_unit_index != -1)
        bitstream->write_integer("melee-target-unit", action->action_context.melee_target_unit_index, 32);
    aim_assist_targeting_encode(bitstream, &action->aim_assist_data);
    bitstream->write_bool("velocity-exceeds-motion-tracker-threshold", action->player_velocity_exceeds_motion_sensor_threshold);
}

// @address 0xb2c90 ?player_action_decode@@YA_NPAVc_bitstream@@PAUplayer_action@@@Z
bool player_action_decode(c_bitstream *bitstream, player_action *action)
{
    bool success = true;
    player_action_clear(action);
    action->control_context = bitstream->read_integer("control-context", 1);
    if (action->control_context == _player_action_control_context_unit)
        action->control_context_identifier = (unsigned char)bitstream->read_integer("control-context-identifier", 4);
    action->control_flags = bitstream->read_integer("control-flags", 32);
    action->action_flags = (unsigned short)bitstream->read_integer("action-flags", 14);
    action->desired_facing_angles.yaw = bitstream->read_quantized_real("yaw", 0.0f, 6.2831855f, 13, false);
    action->desired_facing_angles.pitch = bitstream->read_quantized_real("pitch", -3.1415927f, 3.1415927f, 12, false);
    action->throttle.i = bitstream->read_quantized_real("throttle-x", -1.0f, 1.0f, 5, true);
    action->throttle.j = bitstream->read_quantized_real("throttle-y", -1.0f, 1.0f, 5, true);
    action->map_editor_data.rotation_valid = bitstream->read_bool("map-editor-rotation-valid");
    if (action->map_editor_data.rotation_valid)
    {
        action->map_editor_data.rotation_yaw_pitch.i = bitstream->read_quantized_real("map-editor-rotation-yaw", -1.0f, 1.0f, 5, true);
        action->map_editor_data.rotation_yaw_pitch.j = bitstream->read_quantized_real("map-editor-rotation-pitch", -1.0f, 1.0f, 5, true);
    }
    action->map_editor_data.flags = (unsigned short)bitstream->read_integer("map-editor-flags", 2);
    action->primary_trigger = bitstream->read_quantized_real("trigger", 0.0f, 1.0f, 5, false);
    action->secondary_trigger = bitstream->read_quantized_real("secondary-trigger", 0.0f, 1.0f, 5, false);
    action->desired_weapon_set.set_identifier = (short)(bitstream->read_integer("weapon-set-identifier", 5) - 1);
    action->desired_weapon_set.weapon_indices[0] = (signed char)(bitstream->read_integer("primary-weapon-index", 3) - 1);
    action->desired_weapon_set.weapon_indices[1] = (signed char)(bitstream->read_integer("secondary-weapon-index", 3) - 1);
    action->desired_grenade_index = (short)(bitstream->read_integer("grenade-index", 3) - 1);
    action->desired_zoom_level = (short)(bitstream->read_integer("zoom-level", 2) - 1);
    unsigned short *interaction_type = &action->action_context.interaction.type;
    *interaction_type = (unsigned short)bitstream->read_integer("interaction-type", 4);
    if (action->action_context.interaction.type != _player_interaction_none)
    {
        action->action_context.interaction.object_index = bitstream->read_integer("interaction-object", 32);
        switch (action->action_context.interaction.type)
        {
        case _player_interaction_evict_from_vehicle:
        case _player_interaction_enter_vehicle:
        case _player_interaction_board_vehicle:
            action->action_context.interaction.seat_index = (short)bitstream->read_integer("interaction-seat-index", 6);
            break;
        case _player_interaction_pick_up_weapon:
        case _player_interaction_pick_up_multiplayer_weapon:
            action->action_context.interaction.pick_up_flags = (unsigned char)bitstream->read_integer("interaction-pickup-flags", 4);
            break;
        }
    }
    else
    {
        action->action_context.interaction.object_index = NONE;
    }
    if (bitstream->read_bool("melee-target-exists"))
        action->action_context.melee_target_unit_index = bitstream->read_integer("melee-target-unit", 32);
    else
        action->action_context.melee_target_unit_index = NONE;
    aim_assist_targeting_decode(bitstream, &action->aim_assist_data);
    action->player_velocity_exceeds_motion_sensor_threshold = bitstream->read_bool("velocity-exceeds-motion-tracker-threshold");
    success = success && player_action_valid(action);
    return success;
}

// @address 0x3c4470 ?player_action_compare@@YA_NPBUplayer_action@@PAU1@@Z
bool player_action_compare(const player_action *action1, player_action *action2)
{
    const s_aim_assist_targeting_result *state1 = &action1->aim_assist_data;
    s_aim_assist_targeting_result *state2 = &action2->aim_assist_data;
    bool result = true;
    result = result && c_bitstream::compare_quantized_reals(action1->desired_facing_angles.yaw, action2->desired_facing_angles.yaw,
        0.0f, 6.2831855f, 13, false, true);
    result = result && c_bitstream::compare_quantized_reals(action1->desired_facing_angles.pitch, action2->desired_facing_angles.pitch,
        -3.1415927f, 3.1415927f, 12, false, false);
    result = result && c_bitstream::compare_quantized_reals(action1->throttle.i, action2->throttle.i,
        -1.0f, 1.0f, 5, true, false);
    result = result && c_bitstream::compare_quantized_reals(action1->throttle.j, action2->throttle.j,
        -1.0f, 1.0f, 5, true, false);
    result = result &&
        c_bitstream::compare_quantized_reals(
            action1->primary_trigger, action2->primary_trigger,
        0.0f, 1.0f, 5, false, false);
    result = result &&
        c_bitstream::compare_quantized_reals(
            action1->secondary_trigger, action2->secondary_trigger,
        0.0f, 1.0f, 5, false, false);
    result = result &&
        c_bitstream::compare_quantized_reals(
            state1->primary_autoaim_level, state2->primary_autoaim_level,
        0.0f, 1.0f, 4, false, false);
    result = result &&
        c_bitstream::compare_quantized_reals(
            state1->secondary_autoaim_level, state2->secondary_autoaim_level,
        0.0f, 1.0f, 4, false, false);
    result = result && c_bitstream::compare_vectors(&state1->target_lead_vector, &state2->target_lead_vector,
        k_simulation_encoding_lead_vector_minimum_magnitude, k_simulation_encoding_lead_vector_maximum_magnitude, 8);
    if (result)
    {
        action2->desired_facing_angles = action1->desired_facing_angles;
        action2->throttle = action1->throttle;
        action2->primary_trigger = action1->primary_trigger;
        action2->secondary_trigger = action1->secondary_trigger;
        state2->primary_autoaim_level = state1->primary_autoaim_level;
        state2->secondary_autoaim_level = state1->secondary_autoaim_level;
        state2->target_lead_vector = state1->target_lead_vector;
    }
    return result;
}

struct s_network_game_definitions_client_configuration;

// @address 0x3c4730 ?simulation_player_update_encode@@YAXPAVc_bitstream@@PBUsimulation_player_update@@@Z
void simulation_player_update_encode(c_bitstream *packet, const simulation_player_update *player_update)
{
    packet->write_integer("player-index", player_update->player_index, 4);
    packet->write_raw_data("player-identifier", player_update->player_identifier.identifier, 64);
    packet->write_integer("update-type", player_update->update_type, 3);
    if (player_update->update_type == _simulation_player_update_type_added)
    {
        packet->write_bool("player-left-game", player_update->player_left_game);
        packet->write_bool("player-joined-in-progress", player_update->player_joined_in_progress);
        if (!player_update->player_left_game)
        {
            packet->write_raw_data("machine-identifier", player_update->machine_identifier.identifier, 48);
            packet->write_integer("user-index", player_update->user_index, 2);
            packet->write_integer("controller-index", player_update->controller_index, 2);
        }
    }
    if (player_update->update_type == _simulation_player_update_type_added || player_update->update_type == _simulation_player_update_type_configuration)
    {
        player_configuration_client_encode(packet,
            (const s_network_game_definitions_client_configuration *)&player_update->player_data.client,
            _player_configuration_encoding_type_full);
        player_configuration_host_encode(
            packet, (const s_player_configuration_from_host *)&player_update->player_data.host, _player_configuration_encoding_type_full);
    }
    if (player_update->update_type == _simulation_player_update_type_swap)
    {
        packet->write_integer("swap-player-index", player_update->swap_player_index, 4);
        packet->write_raw_data("swap-player-identifier", player_update->swap_player_identifier.identifier, 64);
    }
}

// @address 0x3c4818 ?simulation_player_update_decode@@YA_NPAVc_bitstream@@PAUsimulation_player_update@@@Z
bool simulation_player_update_decode(c_bitstream *packet, simulation_player_update *player_update)
{
    bool result = true;
    player_update->player_index = packet->read_integer("player-index", 4);
    packet->read_raw_data("player-identifier", (void *)(player_update->player_identifier.identifier), 64);
    player_update->update_type = packet->read_integer("update-type", 3);
    if (player_update->player_index >= 0 && player_update->player_index < 16 &&
        player_update->update_type >= 0 && player_update->update_type < k_simulation_player_update_type_count)
    {
        if (player_update->update_type == _simulation_player_update_type_added)
        {
            player_update->player_left_game = packet->read_bool("player-left-game");
            player_update->player_joined_in_progress = packet->read_bool("player-joined-in-progress");
            if (!player_update->player_left_game)
            {
                unsigned char *buffer = player_update->machine_identifier.identifier;
                unsigned __int64 value = bitstream_read_accumulator_from_memory(packet, 48) << 16;
                unsigned long bytes = 6;
                do {
                    *buffer++ = (unsigned char)(value >> 56);
                    value <<= 8;
                    --bytes;
                } while (bytes != 0);
                player_update->user_index = packet->read_integer("user-index", 2);
                player_update->controller_index = packet->read_integer("controller-index", 2);
                result = result && player_update->user_index >= 0 && player_update->user_index < 4;
                result = result && player_update->controller_index >= 0 && player_update->controller_index < k_number_of_controllers;
            }
            else
            {
                memset(&player_update->machine_identifier, 0, sizeof(player_update->machine_identifier));
                player_update->user_index = -1;
                player_update->controller_index = -1;
            }
        }
        if (player_update->update_type == _simulation_player_update_type_added || player_update->update_type == _simulation_player_update_type_configuration)
        {
            result = result &&
                player_configuration_client_decode(
                    packet, (s_player_configuration_from_client *)&player_update->player_data.client, _player_configuration_encoding_type_full);
            result = result &&
                player_configuration_host_decode(
                    packet, (s_player_configuration_from_host *)&player_update->player_data.host, _player_configuration_encoding_type_full);
        }
        if (player_update->update_type == _simulation_player_update_type_swap)
        {
            player_update->swap_player_index = packet->read_integer("swap-player-index", 4);
            packet->read_raw_data("swap-player-identifier", (void *)(player_update->swap_player_identifier.identifier), 64);
            result = result && player_update->swap_player_index >= 0 && player_update->swap_player_index < 16;
            result = result && player_update->swap_player_index != player_update->player_index;
        }
    }
    else
        result = false;
    return result;
}

bool simulation_machine_update_decode(c_bitstream *packet, simulation_machine_update *machine_update)
{
    bool success = true;
    machine_update->machine_valid_mask = packet->read_integer("machine-valid-mask", 16);
    for (long machine_index = 0; machine_index < 16; ++machine_index)
    {
        if (machine_update->machine_valid_mask & (1 << machine_index))
            simulation_encoding_read_bits(packet, (unsigned char *)&machine_update->machine_identifiers[machine_index], 48);
        else
            memset(&machine_update->machine_identifiers[machine_index], 0, sizeof(machine_update->machine_identifiers[machine_index]));
    }
    success = success && !packet->error_occurred();
    return success;
}

extern "C" void simulation_camera_update_encode(c_bitstream *packet, const s_simulation_camera_update *camera_update)
{
    packet->write_integer("type", camera_update->camera_type, 2);
    if (camera_update->camera_type != _simulation_update_camera_none)
    {
        packet->write_integer("target-absolute-player-index", camera_update->target_absolute_player_index + 1, 5);
        if (camera_update->camera_type == _simulation_update_camera_third_person_or_flying)
        {
            simulation_write_quantized_position(packet, &camera_update->position, 16, true, 0);
            packet->write_raw_data("camera-update-forward", &camera_update->forward, 96);
            packet->write_bool("zoomed", camera_update->zoomed);
        }
    }
}

// @address 0x3c4c08 ?simulation_camera_update_decode@@YA_NPAVc_bitstream@@PAUs_simulation_camera_update@@@Z
bool simulation_camera_update_decode(c_bitstream *packet, s_simulation_camera_update *camera_update)
{
    bool success = true;
    camera_update->camera_type = packet->read_integer("type", 2);
    if (camera_update->camera_type != _simulation_update_camera_none) {
        camera_update->target_absolute_player_index = packet->read_integer("target-absolute-player-index", 5) - 1;
        if (camera_update->camera_type == _simulation_update_camera_third_person_or_flying) {
            ::simulation_read_quantized_position(
                packet, &camera_update->position, 16, 0);
            packet->read_raw_data("camera-update-forward", &camera_update->forward, 96);
            camera_update->zoomed = packet->read_bool("zoomed");
        }
        success = success && (camera_update->target_absolute_player_index == NONE || VALID_INDEX(camera_update->target_absolute_player_index, 16));
    }
    success = success && !error_occurred(packet);
    success = success && VALID_INDEX(camera_update->camera_type, 3);
    return success;
}

bool unit_control_encode(c_bitstream *bitstream, const unit_control_data *unit_control)
{
    bitstream->write_integer("animation-seat", unit_control->animation_seat, 32);
    bitstream->write_integer("animation-speed", unit_control->aiming_speed, 32);
    bitstream->write_integer("weapon-set-id", unit_control->set_identifier, 32);
    bitstream->write_raw_data("weapon-set-indices", unit_control->weapon_set_indices, 16);
    bitstream->write_integer("grenade-index", unit_control->grenade_index, 32);
    bitstream->write_integer("zoom-level", unit_control->zoom_level, 32);
    bitstream->write_integer("control-flags", unit_control->control_flags, 32);
    bitstream->write_quantized_real("primary-trigger", unit_control->primary_trigger, 0.0f, 1.0f, 20, true, false);
    bitstream->write_quantized_real("secondary-trigger", unit_control->secondary_trigger, 0.0f, 1.0f, 20, true, false);
    bitstream->write_quantized_real("throttle-i", unit_control->throttle.i, -1.0f, 1.0f, 20, true, false);
    bitstream->write_quantized_real("throttle-j", unit_control->throttle.j, -1.0f, 1.0f, 20, true, false);
    bitstream->write_quantized_real("throttle-k", unit_control->throttle.k, -1.0f, 1.0f, 20, true, false);
    simulation_encoding_write_unit_vector(bitstream, &unit_control->facing_vector);
    simulation_encoding_write_unit_vector(bitstream, &unit_control->aiming_vector);
    simulation_encoding_write_unit_vector(bitstream, &unit_control->looking_vector);
    simulation_write_quantized_position(bitstream, &unit_control->gaze_position, 16, false, 0);
    bitstream->write_raw_data("aim-assist-data", unit_control->aim_assist_data_bytes, 288);
    return !bitstream->error_occurred();
}

bool unit_control_decode(c_bitstream *bitstream, unit_control_data *unit_control)
{
    unit_control->animation_seat = bitstream->read_integer("animation-seat", 32);
    unit_control->aiming_speed = (short)bitstream->read_integer("animation-speed", 32);
    unit_control->set_identifier = (short)bitstream->read_integer("weapon-set-id", 32);
    simulation_encoding_read_bits(bitstream, unit_control->weapon_set_indices, 16);
    unit_control->grenade_index = (short)bitstream->read_integer("grenade-index", 32);
    unit_control->zoom_level = (short)bitstream->read_integer("zoom-level", 32);
    unit_control->control_flags = bitstream->read_integer("control-flags", 32);
    unit_control->primary_trigger = bitstream->read_quantized_real("primary-trigger", 0.0f, 1.0f, 20, true);
    unit_control->secondary_trigger = bitstream->read_quantized_real("secondary-trigger", 0.0f, 1.0f, 20, true);
    unit_control->throttle.i = bitstream->read_quantized_real("throttle-i", -1.0f, 1.0f, 20, true);
    unit_control->throttle.j = bitstream->read_quantized_real("throttle-j", -1.0f, 1.0f, 20, true);
    unit_control->throttle.k = bitstream->read_quantized_real("throttle-k", -1.0f, 1.0f, 20, true);
    simulation_encoding_read_unit_vector(bitstream, &unit_control->facing_vector);
    simulation_encoding_read_unit_vector(bitstream, &unit_control->aiming_vector);
    simulation_encoding_read_unit_vector(bitstream, &unit_control->looking_vector);
    ::simulation_read_quantized_position(bitstream, &unit_control->gaze_position, 16, 0);
    bitstream->read_raw_data("aim-assist-data", unit_control->aim_assist_data_bytes, 288);
    return !bitstream->error_occurred();
}

void simulation_encoding_get_world_bounds(real_rectangle3d *world_bounds)
{
    unsigned long active_mask = g_active_structure_bsp_mask;
    *world_bounds = k_null_rectangle3d_storage;
    for (long bsp_index = 0; bsp_index < 16; bsp_index++) {
        if (active_mask & (1 << bsp_index)) {
            structure_bsp *bsp = global_structure_bsp_get(bsp_index);
            real_rectangle3d_enclose_rectangle(world_bounds, &bsp->world_bounds);
        }
    }
}

bool simulation_encoding_point_within_world(const real_point3d *position)
{
    unsigned long active_mask = global_structure_bsp_active_mask_get();
    bool result = false;
    for (long bsp_index = 0; bsp_index < 16; bsp_index++) {
        if ((active_mask & (1 << bsp_index)) && bsp3d_test_point(::global_bsp3d_get(bsp_index), 0, position) != NONE) {
            result = true;
            break;
        }
    }
    return result;
}

extern "C" bool determinism_debug_manager_decode_game_state_checksum(c_bitstream *bitstream, long *determinism_verification)
{
    unsigned long flags = bitstream->read_integer("checksum-zero-mask", 32);
    determinism_verification[0] = flags;
    if (!(flags & 1))
        determinism_verification[1] = bitstream->read_integer("checksum", 32);
    else
        determinism_verification[1] = 0;
    flags >>= 1;
    if (!(flags & 1))
        determinism_verification[2] = bitstream->read_integer("checksum", 32);
    else
        determinism_verification[2] = 0;
    flags >>= 1;
    for (long index = 3; index <= 32; ++index)
    {
        if (!(flags & 1))
            determinism_verification[index] = bitstream->read_integer("checksum", 32);
        else
            determinism_verification[index] = 0;
        flags >>= 1;
    }
    return !bitstream->error_occurred();
}

// @address 0x3c4d38 ?simulation_update_compare@@YA_NPBUsimulation_update@@PAU1@@Z
bool simulation_update_compare(const simulation_update *update1, simulation_update *update2)
{
    bool result = true;
    if (update1->valid_player_mask == update2->valid_player_mask)
    {
        for (long index = 0; index < 16; index++)
        {
            if ((update1->valid_player_mask & (1 << index)) && result)
            {
                result = player_action_compare(&update1->player_actions[index], &update2->player_actions[index]);

            }
        }
        if (update1->valid_player_prediction_mask == update2->valid_player_prediction_mask)
        {
            for (long index = 0; index < 16; index++)
            {
                if ((update1->valid_player_prediction_mask & (1 << index)) && result)
                {
                    result = player_prediction_compare_identical(&update1->player_prediction[index], &update2->player_prediction[index]);

                }
            }
        }
        else
            result = false;
    }
    else
        result = false;
    if (result)
    {
        result = update1->bookkeeping_simulation_queue.compare(&update2->bookkeeping_simulation_queue);

    }
    if (result)
    {
        result = update1->game_simulation_queue.compare(&update2->game_simulation_queue);

    }
    return result;
}

static __forceinline void simulation_encoding_machine_update_encode(c_bitstream *packet, const simulation_machine_update *machine_update)
{
    packet->write_integer("machine-valid-mask", machine_update->machine_valid_mask, 16);
    for (long machine_index = 0; machine_index < 16; ++machine_index)
    {
        if (machine_update->machine_valid_mask & (1 << machine_index))
        {
            const unsigned char *identifier = machine_update->machine_identifiers[machine_index].identifier;
            unsigned __int64 value = 0;
            for (unsigned long byte_index = 6; byte_index != 0; --byte_index)
                value = (value << 8) | *identifier++;
            packet->write_value_internal(value, 48);
        }
    }
}

// @address 0xb53d0 ?simulation_update_encode@@YAXPAVc_bitstream@@PBUsimulation_update@@@Z
void simulation_update_encode(c_bitstream *packet, const simulation_update *update)
{
    packet->write_integer("update-number", update->update_number, 32);
    packet->write_integer("flags", update->flags, 4);
    packet->write_integer("player-flags", update->valid_player_mask, 16);
    packet->write_integer("action-test-flags", update->action_test_flags, 27);
    for (long index = 0; index < 16; ++index)
    {
        if (update->valid_player_mask & (1 << index))
            player_action_encode(packet, &update->player_actions[index]);
    }
    packet->write_integer("valid-actor-mask", update->valid_actor_mask, 16);
    for (long index = 0; index < 16; ++index)
    {
        if (update->valid_actor_mask & (1 << index))
        {
            packet->write_integer("actor-unit-index", update->actor_unit_indices[index], 32);
            unit_control_encode(packet, &update->actor_control[index]);
        }
    }
    packet->write_bool("machine-update-exists", update->machine_update_valid);
    if (update->machine_update_valid)
        simulation_encoding_machine_update_encode(packet, &update->machine_update);
    packet->write_integer("valid-player-prediction-mask", update->valid_player_prediction_mask, 16);
    for (long index = 0; index < 16; ++index)
    {
        if (update->valid_player_prediction_mask & (1 << index))
            player_prediction_encode(packet, &update->player_prediction[index], false);
    }
    packet->write_integer("valid-camera-mask", update->valid_camera_update_mask, 1);
    if ((long)update->valid_camera_update_mask & 1)
        simulation_camera_update_encode(packet, &update->camera_updates);
    packet->write_integer("verify-game-time", update->verify_game_time, 32);
    packet->write_integer("verify-random", update->verify_random_seed, 32);
    packet->write_bool("checksums-exist", false);
    simulation_queue_encode(&update->bookkeeping_simulation_queue, packet);
    simulation_queue_encode(&update->game_simulation_queue, packet);
}

static __forceinline bool simulation_encoding_version_valid(short version)
{
    return ((unsigned long)version & 0xfffffff0) == 0 && 1;
}
static __forceinline void simulation_encoding_queue_dispose(c_simulation_queue *queue)
{
    if (queue->initialized)
    {
        queue->clear();
        queue->initialized = false;
    }
}

// @address 0xb57e0 ?simulation_update_decode@@YA_NPAVc_bitstream@@PAUsimulation_update@@@Z
bool simulation_update_decode(c_bitstream *packet, simulation_update *update)
{
    bool success = true;
    long checksums[34];
    update->update_number = packet->read_integer("update-number", 32);
    update->flags = (short)packet->read_integer("flags", 4);
    update->valid_player_mask = packet->read_integer("player-flags", 16);
    update->action_test_flags = packet->read_integer("action-test-flags", 27);
    for (long index = 0; index < 16; ++index)
    {
        if (update->valid_player_mask & (1 << index))
            success = (success && player_action_decode(packet, &update->player_actions[index])) ? 1 : 0;
    }
    update->valid_actor_mask = packet->read_integer("valid-actor-mask", 16);
    for (long index = 0; index < 16; ++index)
    {
        if (update->valid_actor_mask & (1 << index))
        {
            update->actor_unit_indices[index] = packet->read_integer("actor-unit-index", 32);
            success = (success && unit_control_decode(packet, &update->actor_control[index])) ? 1 : 0;
        }
    }
    update->machine_update_valid = packet->read_bool("machine-update-exists");
    if (update->machine_update_valid)
        success = (success && simulation_machine_update_decode(packet, &update->machine_update)) ? 1 : 0;
    update->valid_player_prediction_mask = packet->read_integer("valid-player-prediction-mask", 16);
    for (long index = 0; index < 16; ++index)
    {
        if (update->valid_player_prediction_mask & (1 << index))
            success = (success && player_prediction_decode(packet, &update->player_prediction[index], false)) ? 1 : 0;
    }
    update->valid_camera_update_mask = packet->read_integer("valid-camera-mask", 1);
    if ((long)update->valid_camera_update_mask & 1)
        success = (success && simulation_camera_update_decode(packet, &update->camera_updates)) ? 1 : 0;
    update->verify_game_time = packet->read_integer("verify-game-time", 32);
    update->verify_random_seed = packet->read_integer("verify-random", 32);
    if (packet->read_bool("checksums-exist"))
        success = (success && determinism_debug_manager_decode_game_state_checksum(packet, checksums)) ? 1 : 0;
    bool bookkeeping_success = success && update->bookkeeping_simulation_queue.decode(packet);
    bool simulation_success = bookkeeping_success && update->game_simulation_queue.decode(packet);
    bool stream_success = simulation_success && !error_occurred(packet);
    bool bounds_success = stream_success && !packet->overflowed();
    bool time_success = bounds_success && update->verify_game_time >= 0;
    bool number_success = time_success && update->update_number >= 0;
    bool result = (number_success && simulation_encoding_version_valid(update->flags)) ? 1 : 0;
    if (!result)
    {
        simulation_encoding_queue_dispose(&update->bookkeeping_simulation_queue);
        simulation_encoding_queue_dispose(&update->game_simulation_queue);
    }
    return result;
}

// @address 0xb5c38 ?decode@c_simulation_queue@@QAA_NPAVc_bitstream@@@Z
bool c_simulation_queue::decode(c_bitstream *bitstream)
{
    bool success = true;
    m_allocated_count = 0;
    m_allocated_size = 0;
    m_queued_count = 0;
    size = 0;
    head = 0;
    tail = 0;
    initialized = true;
    long queued_count = bitstream->read_integer("queue-count", 12);
    long queued_size = bitstream->read_integer("queue-size", 17);
    if (queued_count >= 0 && queued_count <= 4096 && queued_size >= 0 && queued_size <= 0x20000)
    {
        for (long index = 0; index < queued_count; index++)
        {
            long type = bitstream->read_integer("type", 4);
            long size = bitstream->read_integer("size", 10);
            s_simulation_queue_element *element = 0;
            if (type >= 0 && type <= _simulation_queue_element_type_sandbox_event && type != _simulation_queue_element_type_none)
            {
                if (size > 0)
                {
                    allocate(size, &element);
                    if (element)
                    {
                        element->type = type;
                        bitstream->read_raw_data("data", element->data, element->data_size * 8);
                        enqueue(element);
                    }
                    else
                    {
                        success = false;
                    }
                }
                else
                {
                    success = false;
                }
            }
            else
            {
                success = false;
            }
            if (!success)
                break;
        }
        if (queued_count != m_queued_count)
            success = false;
        if (queued_size != size)
            success = false;
    }
    else
    {
        success = false;
    }
    return success;
}
