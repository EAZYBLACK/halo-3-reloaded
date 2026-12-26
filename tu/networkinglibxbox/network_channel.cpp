#if !defined(_XBOX) || defined(__clang__)
#include "main/port_diagnostics.h"
#include "items/shot_delivery_trace.h"
__declspec(thread) shot_delivery::state shot_delivery::trace;
#endif
// networkinglibxbox/network_channel.obj: from the records 0x417e48 0x417fc0 0x418148 0x418210 0x418588 0x418658 0x4186d8 0x4189c8 0x418e00 0x418e60 0x419068 0x419160 0x4191c8 0x419330 0x419360
// @flags /TP /O2 /Oc
// @address 0x42ec50 ?establish@c_network_channel@@QAAXK@Z
// @address 0x42e950 ?allocate@c_network_channel@@QAAXKPBDPAVc_network_link@@PAVc_network_observer@@PAVc_network_message_gateway@@PAVc_network_message_handler@@PAVc_network_message_type_collection@@PBUs_channel_configuration@@@Z
// @address 0x42f090 ?close@c_network_channel@@QAAXW4e_network_channel_closure_reason@@@Z
// @address 0x42f160 ?deallocate@c_network_channel@@QAAXXZ
// @address 0x42fcd0 ?iterator_next@c_network_channel@@ABA_NPAUs_client_iterator@1@@Z

#include <string.h>
#include "networking/delivery/network_channel_activity_types.h"
#include "networking/delivery/network_channel_state_types.h"
#include "networking/delivery/network_channel_closure_reason_types.h"
#include "simulation/simulation.h"
#include "memory/bitstream.h"
#include "networking/transport/transport_address.h"
#include "networking/messages/network_message_type_collection.h"
#include "memory/sliding_window.h"
#include "networking/delivery/network_delivery_types.h"
#include "networking/network_statistics.h"
#include "networking/network_channel_client_info_types.h"
#include "networking/messages/network_message_queue.h"

#include "networking/delivery/network_channel.h"
#include "networking/network_time_types.h"
#include "networking/messages/network_messages_connect.h"
#include "cseries/crt_xdk.h"
// @address 0x8e64d8 network_time_globals
#include "networking/delivery/network_link.h"
#include "networking/messages/network_message_handler.h"
#include "networking/session/network_session_parameter_observer.h"
#include "networking/messages/network_message_gateway.h"

#if !defined(_XBOX) || defined(__clang__)
#include "cseries/cseries.h"
extern "C" void port_write_error(const char *text);
#endif

namespace {
static __forceinline unsigned long network_channel_time_get()
{
    if (network_time_globals.time_locked)
        return network_time_globals.time_locked_timestamp;
    return GetTickCount();
}
static __forceinline void network_channel_reset_activity_times(unsigned long *activity_times)
{
    for (long activity = 0; activity < 6; ++activity)
        activity_times[activity] = network_channel_time_get();
}
static __forceinline void network_channel_send_connection_established(
    c_network_message_queue *queue, unsigned long remote_identifier, unsigned long identifier, bool initial_establishment)
{
    s_network_message_connect_establish message;
    message.channel_identifier = identifier;
    message.remote_channel_identifier = remote_identifier;
    if (initial_establishment)
        network_message_queue_send_message_in_first_fragment(queue, _network_message_connect_establish, sizeof(message), &message);
}
}

__forceinline void c_network_channel::record_activity(e_network_channel_activity activity)
{
    m_activity_timers[activity] = network_channel_time_get();
}

__forceinline void c_network_channel::establish_connection()
{
    m_channel_state = _network_channel_state_connected;
    m_connected_timestamp = network_channel_time_get();
}

void c_network_channel::allocate(unsigned long flags, const char *remote_address_string, c_network_link *link, c_network_observer *observer,
    c_network_message_gateway *gateway, c_network_message_handler *message_handler, c_network_message_type_collection *message_types,
    const s_channel_configuration *configuration)
{
    m_channel_state = _network_channel_state_empty;
    m_channel_closure_reason = _network_channel_reason_none;
    memset(&m_channel_closure_address, 0, sizeof(m_channel_closure_address));
    m_channel_flags = FLAG(_network_channel_simulation_bit);
    m_channel_identifier = 0xffffffff;
    m_remote_channel_identifier = 0xffffffff;
    m_observer = observer;
    m_link = link;
    m_gateway = gateway;
    m_message_handler = message_handler;
    m_configuration = configuration;
    m_client_count = 0;
    memset(m_clients, 0, sizeof(m_clients));
    m_simulation_interface = 0;
    for (long activity = 0; activity < 6; ++activity)
        m_activity_timers[activity] = network_channel_time_get();
    c_network_connection *connection = &m_connection;
    connection->m_allocated = true;
    connection->m_channel_name = NULL;
    connection->reset();
    register_base_client(FLAG(_network_channel_client_base_client_bit) | FLAG(_network_channel_client_can_lose_connection_bit) |
        FLAG(_network_channel_client_data_may_be_delayed_safely_bit), (c_network_channel_client *)connection);
    c_network_message_queue *queue = &m_message_queue;
    queue->reset();
    queue->m_allocated = 1;
    queue->m_channel_name = NULL;
    queue->m_message_types = message_types;
    register_base_client(FLAG(_network_channel_client_base_client_bit) | FLAG(_network_channel_client_wants_retired_events_bit) |
        FLAG(_network_channel_client_can_lose_connection_bit), (c_network_channel_client *)queue);
    if (m_channel_flags & 8)
        register_base_client(FLAG(_network_channel_client_base_client_bit), (c_network_channel_client *)&m_simulation_gatekeeper);
}

// @address 0x42eac8 ?open@c_network_channel@@QAAXPBUtransport_address@@_NK@Z
void c_network_channel::open(const transport_address *remote_address, bool initiate_connection, unsigned long channel_identifier)
{
    m_remote_address = *remote_address;
    m_send_connect_packets = initiate_connection;
    m_channel_state = _network_channel_state_connecting;
    if (channel_identifier == (unsigned long)-1)
        channel_identifier = m_link->generate_channel_identifier();
    m_channel_identifier = channel_identifier;
    m_remote_channel_identifier = 0xffffffff;
    if (m_send_connect_packets)
    {
        m_first_connect_packet_timestamp = network_channel_time_get();
        m_next_connect_packet_timestamp = network_channel_time_get();
        m_sent_connect_packet_count = 0;
        check_to_send_connect_packet();
    }
    network_channel_reset_activity_times(m_activity_timers);
    m_connection.reset();
    c_network_message_queue *queue = &m_message_queue;
    queue->reset();
    c_network_message_queue::s_outgoing_fragment_record *fragment = network_message_queue_allocate_last_outgoing_fragment(queue, 32);
    if (fragment != 0)
    {
        queue->m_outgoing_window.open(queue->m_outgoing_window.newest_sequence_number() + 1);
        memset(fragment, 0, sizeof(*fragment));
        fragment->fragment_size_bytes = 32;
        queue->m_first_fragment_reserved = true;
    }
}

void c_network_channel::establish(unsigned long remote_channel_identifier)
{
    bool changed = false;
    if (m_channel_state == _network_channel_state_connecting)
    {
        m_channel_state = _network_channel_state_established;
        m_established_timestamp = network_channel_time_get();
        changed = true;
        m_remote_channel_identifier = remote_channel_identifier;
        network_channel_reset_activity_times(m_activity_timers);
    }
    network_channel_send_connection_established(&m_message_queue, m_remote_channel_identifier, m_channel_identifier, changed);
}

void c_network_channel::close(e_network_channel_closure_reason closure_reason)
{
#if !defined(_XBOX) || defined(__clang__)
    if (simulation_attached() && !closed())
    {
        unsigned long now = network_channel_time_get();
        PD_ADD(PM_DISCONNECTS, 1);
        PD_EVENT(PD_DISCONNECT, closure_reason, now - last_activity_time(_network_channel_activity_receive), 0, 0);
        char text[192];
        csnzprintf(text, sizeof(text),
            "port: simulation channel: close reason=%d id=%lu peer_id=%lu last_receive_ms=%lu network_ms=%lu\n",
            (int)closure_reason, get_identifier(), get_remote_identifier(),
            now - last_activity_time(_network_channel_activity_receive), now);
        port_write_error(text);
    }
#endif
    if (connected() && closure_reason != _network_channel_reason_connect_reinitiated)
    {
        s_network_message_connect_closed message;
        message.channel_identifier = get_identifier();
        message.remote_channel_identifier = get_remote_identifier();
        message.closure_reason = closure_reason;
        m_gateway->send_message_directed(&m_remote_address, _network_message_connect_closed, sizeof(message), &message);
    }
    if (m_simulation_interface)
        m_simulation_interface->notify_closed();
    m_channel_state = _network_channel_state_closed;
    m_channel_closure_reason = closure_reason;
    m_channel_closure_address = m_remote_address;
    m_channel_identifier = 0xffffffff;
    m_remote_channel_identifier = 0xffffffff;
}

// @address 0x42f160 ?deallocate@c_network_channel@@QAAXXZ
void c_network_channel::deallocate()
{
    if (!closed())
    {
        close(_network_channel_reason_channel_deleted);
    }
    if (m_message_queue.allocated())
    {
        m_message_queue.deallocate();
    }
    if (m_connection.allocated())
    {
        m_connection.deallocate();
    }
    m_channel_state = _network_channel_state_none;
}

void c_network_channel::update_activity(e_network_channel_activity activity_type)
{
    m_activity_timers[activity_type] = network_channel_time_get();
}

// @address 0x42f968 ?update_packet_delivery@c_network_channel@@AAAXXZ
void c_network_channel::update_packet_delivery()
{
    m_connection.update_packet_events();
    long sequence_number;
    long round_trip_msec;
    long size_on_wire;
    e_network_packet_event packet_event;
    while ((packet_event = m_connection.get_packet_event(&sequence_number, &size_on_wire, &round_trip_msec)) != _network_packet_event_none)
    {
        if (packet_event == _network_packet_event_acknowledged || packet_event == _network_packet_event_retired_acknowledged)
        {
            c_network_channel *channel = this;
            channel->record_activity(_network_channel_activity_receive_acknowledgement);
            if (channel->m_channel_state == _network_channel_state_established)
                channel->establish_connection();
        }
#if !defined(_XBOX) || defined(__clang__)
        if (packet_event == _network_packet_event_retired) PD_ADD(PM_PACKET_LATE, 1);
        if (packet_event == _network_packet_event_lost) PD_ADD(PM_PACKET_LOSS, 1);
        PD_EVENT(PD_CHANNEL, packet_event, size_on_wire, round_trip_msec, simulation_attached());
#endif
        m_observer->handle_packet_event(this, packet_event, sequence_number, size_on_wire, round_trip_msec);
        if (packet_event == _network_packet_event_acknowledged)
        {
            s_client_iterator iterator;
            iterator_begin(&iterator, FLAG(_network_channel_client_wants_acknowledgement_events_bit));
            while (iterator_next(&iterator))
                iterator.client->notify_packet_acknowledged(sequence_number);
        }
        if (packet_event == _network_packet_event_retired_acknowledged || packet_event == _network_packet_event_retired ||
            packet_event == _network_packet_event_lost)
        {
            bool lost = packet_event == _network_packet_event_lost;
            bool delivered = !lost;
            s_client_iterator iterator;
            iterator_begin(&iterator, FLAG(_network_channel_client_wants_retired_events_bit));
            while (iterator_next(&iterator))
                iterator.client->notify_packet_retired(sequence_number, delivered);
        }
    }
}

namespace {
static __forceinline long network_channel_time_since(unsigned long time)
{
    return network_channel_time_get() - time;
}
}
// @address 0x42fb70 ?check_to_send_connect_packet@c_network_channel@@AAAXXZ
void c_network_channel::check_to_send_connect_packet()
{
    if (network_channel_time_since(m_first_connect_packet_timestamp) >= m_configuration->connect_request_timeout_msec)
        close(_network_channel_reason_connect_request_timeout);
    else if (network_channel_time_since(m_next_connect_packet_timestamp) >= 0 && m_sent_connect_packet_count < m_configuration->connect_request_count)
    {
        s_network_message_connect_request message;
        message.requested_channel_flags = m_channel_flags;
        message.channel_identifier = m_channel_identifier;
        m_gateway->send_message_directed(&m_remote_address, _network_message_connect_request, sizeof(message), &message);
        m_next_connect_packet_timestamp = network_channel_time_get() + m_configuration->connect_request_interval_msec;
    }
}

// @address 0x42fc68 ?complete_establishment@c_network_channel@@AAAXXZ
void c_network_channel::complete_establishment()
{
    m_channel_state = _network_channel_state_connected;
    m_connected_timestamp = network_channel_time_get();
}

// @address 0x42fcd0 ?iterator_next@c_network_channel@@ABA_NPAUs_client_iterator@1@@Z
// match: 0x42fcd0: pointer __restrict qualifier prevents alias reload
bool c_network_channel::iterator_next(s_client_iterator *__restrict iterator) const
{
    const s_network_channel_client_info *current_client = 0;
    long client_designator = iterator->client_designator;
    long client_index = iterator->client_index;
    for (;;)
    {
        current_client = 0;
        bool advanced = false;
        if (client_designator == -1)
        {
            client_designator = 0;
            client_index = 0;
            advanced = true;
        }
        if (!current_client && !(client_designator & (long)0x80000000))
        {
            long index = client_designator & 0x7fffffff;
            if (!advanced)
            {
                ++index;
                advanced = true;
                client_designator = index & 0x7fffffff;
                client_index = index;
            }
            if (index >= 0 && index < m_client_count)
                current_client = &m_clients[index];
            else
            {
                client_designator = 0x80000000;
                client_index = m_client_count;
                advanced = true;
            }
        }
        if (!current_client && (client_designator & (long)0x80000000))
        {
            const s_network_channel_client_info *clients = 0;
            long client_count = 0;
            long index = client_designator & 0x7fffffff;
            if (!advanced)
            {
                ++index;
                advanced = true;
                client_designator = (index & 0x7fffffff) | 0x80000000;
                client_index = index + m_client_count;
            }
            if (m_simulation_interface)
                client_count = m_simulation_interface->get_clients(&clients);
            if (index >= 0 && index < client_count)
                current_client = &clients[index];
            else
            {
                client_designator = -1;
                client_index = -1;
                advanced = true;
            }
        }
        if (client_designator == -1)
            break;
        else if ((current_client->flags & iterator->required_client_flags) == iterator->required_client_flags)
            break;
    }
    iterator->client_designator = client_designator;
    iterator->client_index = client_index;
    if (iterator->client_designator == -1)
    {
        iterator->client = 0;
        iterator->client_flags = 0;
    }
    else
    {
        iterator->client = current_client->client;
        iterator->client_flags = current_client->flags;
    }
    return iterator->client_designator != -1;
}

bool c_network_channel_simulation_gatekeeper::write_to_packet(long, c_bitstream *bitstream, long, long)
{
    bitstream->write_bool("simulation-data", m_write_simulation_data_available);
    return false;
}

// @address 0x42fe68 ?read_from_packet@c_network_channel_simulation_gatekeeper@@UAA?AW4e_network_read_result@@PAJPAVc_bitstream@@@Z
e_network_read_result c_network_channel_simulation_gatekeeper::read_from_packet(long *packet_sequence_number, c_bitstream *packet)
{
    e_network_read_result result = _network_read_result_ok;
    bool simulation_data = packet->read_bool("simulation-data");
    if (simulation_data != m_read_simulation_data_expected)
        result = _network_read_result_premature_stop;
    return result;
}

__forceinline void c_network_observer::notify_channel_packet_received(c_network_channel *channel, long bytes_on_wire)
{
    find_observer_by_channel(channel)->received_bytes_statistics.add_event(bytes_on_wire);
}

__forceinline void c_network_observer::notify_channel_packet_sent(
    c_network_channel *channel, long size_on_wire, long game_bits, long filler_bits, long voice_bytes)
{
    m_bandwidth_statistics.add_event(size_on_wire);
    s_channel_observer *channel_observer = find_observer_by_channel(channel);
    if (channel_observer->stream.active)
    {
        long index = find_observer_index_by_observer(channel_observer);
        s_channel_observer *observer = &m_channel_observers[index];
        observer->stream.period_transmission_bytes += size_on_wire;
        observer->stream.mini_period_bits_transmitted_game += game_bits;
        observer->stream.mini_period_bits_transmitted_fill += filler_bits;
        observer->stream.mini_period_bits_transmitted_voice += voice_bytes * 8;
    }
}

// @address 0x42f4d0 ?send_packet@c_network_channel@@AAAXPAVc_bitstream@@_N1JPAXPAJ33@Z
void c_network_channel::send_packet(c_bitstream *packet, bool sequenced_packet, bool force_fill_packet, long voice_data_size, void *voice_data,
    long *out_bytes_on_wire, long *out_bytes_game_data, long *out_bytes_voice_data)
// match: 0x42f4d0: value range assumption guides branch lowering
{ __assume(packet != 0);
    long size_on_wire = 0;
    long sequence_number = -1;
    bool success = true;
    long game_bytes = 0;
    long voice_bytes_sent = 0;
    long game_bits = 0;
    long filler_bits = 0;
#ifdef ITEMS_SHOT_DELIVERY_TRACE_H
    shot_delivery::packet delivery(m_channel_identifier, m_remote_channel_identifier, &sequence_number);
#endif
    if (sequenced_packet)
    {
        sequence_number = m_connection.generate_sequence_number(network_channel_time_get());
        success = sequence_number != -1;
    }
    if (success)
    {
        long space_required = 0;
        packet->begin_writing(8, 0, false);
        long space_available = packet->get_space_left_in_bits();
        unsigned long client_flags;
        if (m_simulation_interface && m_simulation_interface->m_established)
        {
            m_simulation_gatekeeper.m_write_simulation_data_available = true;
            client_flags = 0;
        }
        else
        {
            m_simulation_gatekeeper.m_write_simulation_data_available = false;
            client_flags = FLAG(_network_channel_client_base_client_bit);
        }
        s_client_iterator iterator;
        iterator_begin(&iterator, client_flags);
        long space_required_bits_per_client[7];
        memset(space_required_bits_per_client, 0, sizeof(space_required_bits_per_client));
        while (iterator_next(&iterator))
        {
            long minimum_bits = iterator.client->space_required_bits(space_available, space_available - space_required);
            space_required_bits_per_client[iterator.client_index] = minimum_bits;
            space_required += minimum_bits;
        }
        ++space_required;
        if (space_required > space_available)
            success = false;
        if (success)
        {
            iterator_begin(&iterator, client_flags);
            while (iterator_next(&iterator))
            {
                long minimum_bits = space_required_bits_per_client[iterator.client_index];
                space_required -= minimum_bits;
                iterator.client->write_to_packet(sequence_number, packet, minimum_bits, space_required);
                if (packet->get_space_left_in_bits() < space_required)
                {
                    success = false;
                    break;
                }
            }
        }
        if (success)
        {
            game_bits = packet->get_space_used_in_bits() + 1;
            if (force_fill_packet && packet->get_space_left_in_bits() > 15)
            {
                long filler_size = packet->get_space_left_in_bits() - 15;
                filler_bits = packet->get_space_left_in_bits() - 1;
                packet->write_bool("filler-exists", true);
                packet->write_integer("filler-size-bits", filler_size, 14);
                unsigned char filler[1536];
                memset(filler, 0, (filler_size + 7) / 8);
                packet->write_raw_data("filler", filler, filler_size);
            }
            else
                packet->write_bool("filler-exists", false);
        }
    }
    if (success)
    {
                packet->finish_writing(0);
                m_link->send_channel(packet, voice_data_size, static_cast<const unsigned char *>(voice_data), &m_remote_address, &size_on_wire);
                if (size_on_wire > 0)
                {
                    game_bytes = packet->m_data_size_bytes;
                    voice_bytes_sent = voice_data_size;
                }
                if (sequence_number != -1)
                {
                    c_network_connection *connection = &m_connection;
                    c_network_connection::s_connection_outgoing_packet *outgoing = connection->get_outgoing_packet(sequence_number);
                    outgoing->size_on_wire = size_on_wire;
                    outgoing->send_timestamp = network_channel_time_get();
                    connection->m_outgoing_window_size_bytes += size_on_wire;
                }
                m_observer->notify_channel_packet_sent(this, size_on_wire, game_bits, filler_bits, voice_data_size);
    }
#ifdef ITEMS_SHOT_DELIVERY_TRACE_H
    delivery.sent(size_on_wire);
#endif
    if (out_bytes_on_wire) *out_bytes_on_wire = size_on_wire;
    if (out_bytes_game_data) *out_bytes_game_data = game_bytes;
    if (out_bytes_voice_data) *out_bytes_voice_data = voice_bytes_sent;
}

// @address 0x11cd7d0 g_network_message_decode_buffer
// Initial contents are all zero across sizeof(s_network_message_queue_buffer).
s_network_message_queue_buffer g_network_message_decode_buffer;

// @address 0x42f1e0 ?receive_packet@c_network_channel@@QAA_NPAVc_bitstream@@J_N@Z
bool c_network_channel::receive_packet(c_bitstream *packet, long packet_size_on_wire, bool consistency_check_only)
{
    long problem = _network_read_result_ok;
    long sequence_number = -1;
#ifdef ITEMS_SHOT_DELIVERY_TRACE_H
    shot_delivery::packet delivery(m_remote_channel_identifier, m_channel_identifier, &sequence_number, !consistency_check_only);
#endif
    bool success = false;
    if (!consistency_check_only)
        packet->begin_reading();
    unsigned long client_flags;
    if (m_simulation_interface && m_simulation_interface->m_established)
    {
        m_simulation_gatekeeper.m_read_simulation_data_expected = true;
        client_flags = 0;
    }
    else
    {
        m_simulation_gatekeeper.m_read_simulation_data_expected = false;
        client_flags = FLAG(_network_channel_client_base_client_bit);
    }
    s_client_iterator iterator;
    iterator_begin(&iterator, client_flags);
    while (iterator_next(&iterator))
    {
        problem = iterator.client->read_from_packet(&sequence_number, packet);
        if (problem != _network_read_result_ok)
            break;
    }
    if (problem == _network_read_result_ok && packet->read_bool("filler-exists"))
    {
        long filler_size = packet->read_integer("filler-size-bits", 14);
        if (filler_size < 1 || filler_size > 0x3000)
        {
            problem = _network_read_result_corrupt;
        }
        else
        {
            unsigned char filler[1536];
            packet->read_raw_data("filler", filler, filler_size);
            if (packet->error_occurred())
                problem = _network_read_result_corrupt;
        }
    }
    if (packet->error_occurred())
        problem = _network_read_result_corrupt;
    switch (problem)
    {
    case _network_read_result_premature_stop:
        packet->discard_remaining_data();
    case _network_read_result_ok:
        packet->finish_reading();
        success = true;
        if (!consistency_check_only)
        {
            update_activity(_network_channel_activity_receive);
            update_packet_delivery();
            m_connection.notify_packet_received(sequence_number);
            e_network_message_type message_type;
            long message_size;
            while (m_message_queue.retrieve_message(&message_type, &message_size, 0x10000, &g_network_message_decode_buffer))
            {
                if (established() || message_type == _network_message_connect_establish)
                {
                    if (m_channel_state == _network_channel_state_established && message_type != _network_message_connect_establish)
                        complete_establishment();
                    m_message_handler->handle_channel_message(this, message_type, message_size, &g_network_message_decode_buffer);
                }
            }
        }
        break;
    case _network_read_result_discard:
        break;
    case _network_read_result_corrupt:
        break;
    default:
        // match: 0x42f1e0: unreachable hint omits dead branch check
        __assume(0);
    }
    if (!closed() && !consistency_check_only)
        m_observer->notify_channel_packet_received(this, packet_size_on_wire);
    return success;
}

// @address 0x42ed18 ?idle@c_network_channel@@QAA_NXZ
bool c_network_channel::idle()
{
    bool sent_packet = false;
    if (m_channel_state == _network_channel_state_connecting && m_send_connect_packets)
        check_to_send_connect_packet();
    if (m_channel_state == _network_channel_state_established)
    {
        if (network_channel_time_since(m_established_timestamp) > m_configuration->establish_timeout_msec)
            close(_network_channel_reason_establish_timeout);
    }
    if (network_channel_established())
    {
        s_client_iterator iterator;
        iterator_begin(&iterator, FLAG(_network_channel_client_can_lose_connection_bit));
        while (iterator_next(&iterator))
        {
            e_network_channel_closure_reason reason = _network_channel_reason_none;
            if (iterator.client->connection_lost(&reason))
            {
                close(reason);
                break;
            }
        }
    }
    if (network_channel_established())
    {
        bool game_data_pending = false;
        bool force_heartbeat = false;
        bool send_sequenced = false;
        unsigned long flags;
        if (m_simulation_interface && m_simulation_interface->m_established)
            flags = 0;
        else
            flags = FLAG(_network_channel_client_base_client_bit);
        s_client_iterator iterator;
        iterator_begin(&iterator, flags);
        while (iterator_next(&iterator))
        {
            bool urgent = false;
            if (iterator.client->has_data_to_transmit(&urgent))
            {
                if (iterator.client_flags & FLAG(_network_channel_client_data_may_be_delayed_safely_bit))
                    force_heartbeat = true;
                else
                    game_data_pending = true;
                if (urgent)
                    send_sequenced = true;
            }
        }
        bool sequenced;
        bool force_fill;
        long game_data_size;
        long voice_data_size;
        unsigned char voice_data[512];
        if (m_observer->channel_should_send_packet(this, game_data_pending, force_heartbeat, send_sequenced,
            &sequenced, &force_fill, &game_data_size, &voice_data_size, sizeof(voice_data), voice_data))
        {
            unsigned char data[1536];
            c_bitstream packet;
            bitstream_initialize(&packet, data, sizeof(data));
            packet.m_data = data;
            packet.m_data_max = data + game_data_size;
            packet.m_data_size_bytes = game_data_size;
            sent_packet = true;
            packet.reset(0);
            long size_on_wire;
            long game_bytes;
            long voice_bytes;
            send_packet(&packet, sequenced, force_fill, voice_data_size, voice_data_size > 0 ? voice_data : 0,
                &size_on_wire, &game_bytes, &voice_bytes);
            (this)->update_activity(_network_channel_activity_send);
            if (sequenced)
                (this)->update_activity((_network_channel_activity_send_sequenced));
            if (voice_data_size > 0)
                (this)->update_activity((_network_channel_activity_send_voice));
        }
    }
    if (network_channel_established())
        update_packet_delivery();
    if (m_destination_unreachable)
    {
        if (!closed())
            close(_network_channel_reason_destination_unreachable);
        m_destination_unreachable = false;
    }
    return sent_packet;
}
