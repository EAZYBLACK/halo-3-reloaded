#if !defined(_XBOX) || defined(__clang__)
#include "main/port_diagnostics.h"
#endif
// networkinglibxbox/replication_control_view.obj: from the records 0x41bc70 0x41bc98 0x41be00 0x41bf88 0x41c158
// @compiler xdk6130
#include "cseries/crt_xdk.h"
// @flags /TP /O2 /Oc
#include "networking/simulation/simulation_view_telemetry.h"
#include "memory/bitstream.h"
// @address 0x432908 ?write_to_packet@c_replication_control_view@@UAAXJJPBXJPAVc_bitstream@@J@Z
// @address 0x432c60 ?process_incoming_request@c_replication_control_view@@UAAXPAUs_replication_incoming_request@@@Z
// @address 0x231ee0 ?write_bit_internal@c_bitstream@@AAAX_N@Z
// @address 0x231fc8 ?write_value_internal@c_bitstream@@QAAXKJ@Z
#include <string.h>
#include "networking/replication/replication_encoding.h"

#include "networking/replication/replication_motion.h"

#include "networking/replication/replication_types.h"



#include "networking/network_time_access.h"

#include "networking/replication/replication_control_view.h"
#include "networking/network_configuration_types.h"
#include "networking/network_configuration.h"
#include "networking/network_memory.h"
#include "networking/network_memory_types.h"

 static __forceinline long replication_control_view_player_motion_minimum_required_bits()
{
    return 53;
}

static __forceinline long replication_control_view_player_prediction_minimum_required_bits()
{
    return 135;
}





bool c_replication_control_view::has_data_to_transmit() {
    return m_motion_available_send != 0 || m_prediction_available_send != 0;
}

void c_replication_control_view::write_to_packet(
    LONG_PTR request_identifier, long request_type, const void *telemetry_data, long packet_sequence_number, c_bitstream *packet, long must_leave_space_bits)
{
    unsigned long control_mask = 1 << request_identifier;
    packet->push_position();
    packet->write_bool("control-exists", true);
    packet->write_integer("control-index", (long)request_identifier, 5);
    packet->write_bool("motion-exists", (m_motion_available_send & control_mask) != 0);
    if (m_motion_available_send & control_mask)
        player_motion_encode(packet, &m_motion[request_identifier]);
    packet->write_bool("prediction-exists", (m_prediction_available_send & control_mask) != 0);
    if (m_prediction_available_send & control_mask)
        player_prediction_encode(packet, &m_prediction[request_identifier], true);
    if (packet->get_space_left_in_bits() < must_leave_space_bits)
    {
        packet->pop_position(true);
    }
    else
    {
        packet->pop_position(false);
        m_motion_available_send &= ~control_mask;
        m_prediction_available_send &= ~control_mask;
        m_motion_timestamp[request_identifier] = network_time_get();
    }
}

void c_replication_control_view::write_terminator_to_packet(long packet_sequence_number, c_bitstream *packet)
{
    packet->write_bool("control-exists", false);
}

// @address 0x432a90 ?read_from_packet@c_replication_control_view@@UAA?AW4e_network_read_result@@JPAVc_bitstream@@JPAUs_replication_incoming_request@@PAJ@Z
#if !defined(_XBOX) || defined(__clang__)
// Local receive-to-consume time only. Keep timestamps outside the replicated structures.
// A second request in the same window must match the same decoded block, never another peer.
struct s_diag_arrival { const void *key; unsigned arrived; };
static s_diag_arrival g_diag_inputs[64];
static unsigned diag_input_slot(const void *key)
{
    return (unsigned)(((__UINTPTR_TYPE__)key >> 4) & 63);
}
#endif
e_network_read_result c_replication_control_view::read_from_packet(
    long packet_index, c_bitstream *packet, long maximum_requests, s_replication_incoming_request *requests, long *request_count)
{
    e_network_read_result result = _network_read_result_ok;
    long count = 0;
    s_replication_incoming_request *request = requests;
    do {
        if (!packet->read_bool("control-exists"))
            break;
        unsigned long control_index = packet->read_integer("control-index", 5);
        if (control_index > 31 || count >= maximum_requests) {
            result = _network_read_result_corrupt;
            break;
        }
        void *motion = 0;
        void *prediction = 0;
        bool motion_exists = packet->read_bool("motion-exists");
        if (motion_exists) {
            motion = network_shared_memory_globals.heap->allocate(sizeof(s_player_motion));
            if (motion) {
                if (!player_motion_decode(packet, (s_player_motion *)motion))
                    result = _network_read_result_corrupt;
            } else {
                result = _network_read_result_discard;
            }
        }
        bool prediction_exists = packet->read_bool("prediction-exists");
        if (prediction_exists) {
            prediction = network_shared_memory_globals.heap->allocate(sizeof(s_player_prediction));
            if (prediction) {
                if (!player_prediction_decode(packet, (s_player_prediction *)prediction, true))
                    result = _network_read_result_corrupt;
            } else {
                result = _network_read_result_discard;
            }
        }
        if (result == _network_read_result_ok) {
            if (motion_exists || prediction_exists) {
                ++count;
                s_replication_incoming_request *current_request = request;
                ++request;
                current_request->entity_index = control_index;
                current_request->request_type = -1;
                current_request->block_count = 2;
                current_request->blocks[0].block_type = _network_memory_block_replication_control_motion;
                current_request->blocks[0].block_data = motion;
                current_request->blocks[1].block_type = _network_memory_block_replication_control_prediction;
                current_request->blocks[1].block_data = prediction;
                current_request->blocks[0].block_size = motion ? sizeof(s_player_motion) : 0;
                current_request->blocks[1].block_size = prediction ? sizeof(s_player_prediction) : 0;
#if !defined(_XBOX) || defined(__clang__)
                if (port_diag_enabled() && motion) {
                    auto &d = g_diag_inputs[diag_input_slot(motion)];
                    d.arrived = port_diag_timer();
                    d.key = motion;
                }
#endif
                continue;
            }
            result = _network_read_result_corrupt;
        }
        if (motion)
            ::network_heap_free_block(motion);
        if (prediction)
            ::network_heap_free_block(prediction);
        if (result != _network_read_result_ok)
            break;
    } while (result == _network_read_result_ok);
    *request_count = count;
    return result;
}

void c_replication_control_view::process_incoming_request(s_replication_incoming_request *request) {
    long entity_index = request->entity_index;
    if (request->blocks[0].block_data != 0) {
#if !defined(_XBOX) || defined(__clang__)
        if (port_diag_enabled()) {
            auto &d = g_diag_inputs[diag_input_slot(request->blocks[0].block_data)];
            int us = -1;
            if (d.key == request->blocks[0].block_data) {
                us = (int)(port_diag_timer() - d.arrived);
                if (us >= 0) PD_MAX(PM_INPUT_ARRIVAL_MAX_MS, (unsigned)us / 1000);
                d.key = 0;
            }
            PD_EVENT(PD_ARRIVAL, entity_index, us, request->blocks[1].block_data != 0, 0);
        }
#endif
        memcpy(&m_motion[entity_index], request->blocks[0].block_data, sizeof(s_player_motion));
        m_motion_available_receive |= (1 << entity_index);
    }
    if (request->blocks[1].block_data != 0) {
        memcpy(&m_prediction[entity_index], request->blocks[1].block_data, sizeof(s_player_prediction));
        m_prediction_available_receive |= (1 << entity_index);
    }
}

// @address 0x4327a0 ?build_outgoing_requests@c_replication_control_view@@UAAJPBXJPAUs_replication_outgoing_request@@@Z
long c_replication_control_view::build_outgoing_requests(const void *telemetry_data, long maximum_number_of_requests, s_replication_outgoing_request *requests)
{
    long request_count = 0;
    unsigned long control_mask = 1;
    s_replication_outgoing_request *request = requests;
    for (long control_index = 0; control_index < 32; control_index++, control_mask <<= 1)
    {
        if (request_count >= maximum_number_of_requests)
            break;
        long motion_available = m_motion_available_send & control_mask;
        long prediction_available = m_prediction_available_send & control_mask;
        if (motion_available == 0 && prediction_available == 0)
            continue;
        s_replication_outgoing_request *current = request;
        request_count++;
        request++;
        long size_in_bits = 6;
        size_in_bits++;
        if (motion_available != 0)
            size_in_bits += replication_control_view_player_motion_minimum_required_bits();
        size_in_bits++;
        if (prediction_available != 0)
            size_in_bits += replication_control_view_player_prediction_minimum_required_bits();
        current->client_index = m_client_index;
        float priority = g_network_configuration.replication_base_non_player_motion_priority;
        if (motion_available != 0)
        {
            float relevance;
            long transmission_period;
            m_telemetry_provider->calculate_control_relevance(control_index, telemetry_data, &relevance, &transmission_period);
            long elapsed = network_time_since_inline(m_motion_timestamp[control_index]);
            if (elapsed >= g_network_configuration.replication_max_priority_threshold)
            {
                priority = g_network_configuration.replication_max_priority;
            }
            else if (elapsed >= transmission_period)
            {
                priority = g_network_configuration.replication_medium_priority_relevance_scale * relevance + g_network_configuration.replication_medium_priority_base;
            }
            else
            {
                priority = g_network_configuration.replication_min_priority_relevance_scale * relevance + g_network_configuration.replication_min_priority_base;
            }
        }
        current->request_identifier = control_index;
        current->request_type = -1;
        current->minimum_bits_required = size_in_bits;
        current->fixed_point_priority = (long)(priority * 65536.0f);
    }
    return request_count;
}
