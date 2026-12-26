// networkinglibxbox/network_link.obj: from the records 0x8f070 0x126978 0x3edd28 0x3edf20 0x3edfc8 0x3ee030 0x3ee0b8 0x3ee168 0x3ee228 0x3ee338 0x3ee498 0x3ee5d8 0x3ee6a8
// @flags /TP /O2
#include "simulation/simulation.h"
#include "cseries/crt_xdk.h"
#include "networking/delivery/network_channel_activity_types.h"
#include "networking/transport/transport_globals.h"
#include "cseries/cseries_types.h"
#include <string.h>
#include "networking/network_memory.h"
#include "networking/transport/transport_endpoint_winsock.h"
#include "networking/transport/transport_address.h"
#include "memory/bitstream.h"
#include "networking/online/voice_xenon.h"
#include "networking/network_statistics.h"
#include "networking/online/voice_interface_types.h"
#include "networking/delivery/network_channel.h"
#include "networking/delivery/network_link.h"
#include "xbox/winsock_services.h"
#include "networking/transport/transport_available.h"
#include "networking/network_globals.h"
#include "networking/online/voice_lifecycle.h"

// @address 0x9ef30 network_link_process_incoming_packets
// @address 0x406cd0 ?destroy_endpoints@c_network_link@@QAAXXZ
// @address 0x406d38 ?get_associated_channel@c_network_link@@SAPAVc_network_channel@@PBUtransport_address@@@Z
// @address 0x406dc0 ?adjust_packet_size@c_network_link@@SA_N_NJPAJ@Z
// @address 0x406e70 ?send_out_of_band@c_network_link@@QAAXPBVc_bitstream@@PBUtransport_address@@PAJ@Z
// @address 0x406f30 ?send_channel@c_network_link@@QAAXPBVc_bitstream@@JPBEPBUtransport_address@@PAJ@Z
// @address 0x407040 ?send_packet_internal@c_network_link@@AAAXPBUs_link_packet@1@@Z
// @address 0x4071a0 ?process_packet_internal@c_network_link@@AAAXPBUs_link_packet@1@@Z
// @address 0x4072e0 ?decode_packet@c_network_link@@ABA_NJPBEPAUs_link_packet@1@@Z
// @address 0x4073b0 ?compute_size_on_wire@c_network_link@@ABAJPBUs_link_packet@1@@Z

#include "networking/online/voice_queue_types.h"

struct s_network_link_incoming_packet_helper
{
    // match: 0x9ef30: friend access shim under #pragma optimize("c", off) without exposing FUN_82* in network_link.h.
    static __forceinline transport_endpoint **endpoints(c_network_link *link) { return link->m_endpoints; }
    // match: 0x9ef30: friend access shim under #pragma optimize("c", off) without exposing FUN_82* in network_link.h.
    static __forceinline bool decode(c_network_link *link, long size, const unsigned char *buffer, c_network_link::s_link_packet *packet)
    {
        return link->decode_packet(size, buffer, packet);
    }
    // match: 0x9ef30: friend access shim under #pragma optimize("c", off) without exposing FUN_82* in network_link.h.
    static __forceinline void process(c_network_link *link, const c_network_link::s_link_packet *packet)
    {
        link->process_packet_internal(packet);
    }
};

static __forceinline void network_link_endpoint_delete(transport_endpoint *endpoint)
{
    transport_endpoint_disconnect(endpoint);
    if (endpoint != 0)
        RtlFreeHeap(GetProcessHeap(), 0, endpoint);
}

static __forceinline bool network_link_packet_has_voice(long packet_mode)
{
    return packet_mode != _transport_type_vdp;
}

static __forceinline long network_link_transport_overhead(long transport_type)
{
    long overhead = 0;

    switch (transport_type)
    {
    case _transport_type_udp:
        overhead = 44;
        break;
    case _transport_type_vdp:
        overhead = 45;
        break;
    case _transport_type_tcp:
        overhead = 56;
        break;
    }

    return overhead;
}

// @address 0x406c28 ?create_endpoints@c_network_link@@QAA_NXZ
bool c_network_link::create_endpoints()
{
    bool ok = true;
    ok = ok && network_link_create_endpoint(_transport_type_vdp, 0x3e8, 0, &m_endpoints[0]);
    ok = ok && network_link_create_endpoint(_transport_type_udp, 0x3e9, 1, &m_endpoints[1]);
    if (ok) {
        m_endpoints_created = true;
    } else {
        destroy_endpoints();
    }
    return m_endpoints_created;
}

void c_network_link::destroy_endpoints(void)
{
    for (long i = 0; i < 2; i++) {
        if (m_endpoints[i] != 0) {
            network_link_endpoint_delete(m_endpoints[i]);
            m_endpoints[i] = 0;
        }
    }
    m_endpoints_created = false;
}

static __forceinline void size_round_down(long *packet_size)
{
  if (*packet_size > 8)
    *packet_size -= *packet_size % 8;
}

c_network_channel *c_network_link::get_associated_channel(const transport_address *address)
{
  c_network_channel *channel = network_channel_iterate(0);
  while (true) {
    if (channel == 0)
      return channel;
    bool matched = false;
    if (channel->m_channel_state != _network_channel_state_none && channel->m_channel_state != _network_channel_state_empty)
      matched = transport_address_equivalent(&channel->m_remote_address, address, false);
    if (matched != 0)
      break;
    channel = network_channel_iterate(channel);
  }
  return channel;
}

bool c_network_link::adjust_packet_size(bool out_of_band, long voice_data_length, long *game_data_length)
{
  bool result = true;
  if (out_of_band) {
    size_round_down(game_data_length);
    if (*game_data_length > 1264)
      *game_data_length = 1264;
  }
  else {
    long available = 1262 - voice_data_length;
    available -= available % 8;
    if (available >= 0) {
      size_round_down(game_data_length);
      if (*game_data_length > available)
        *game_data_length = available;
    }
    else
      result = false;
  }
  return result;
}

inline void c_network_link::initialize_packet(s_link_packet *packet)
{
    packet->packet_mode = -1;
    packet->simulate_packet = false;
    memset(&packet->address, 0, sizeof(packet->address));
    packet->game_data_length = 0;
    packet->voice_data_length = 0;
}

void c_network_link::send_out_of_band(const c_bitstream *game_data, const transport_address *address, long *out_bytes_on_wire)
{
    bool success = true;
    s_link_packet packet;

    initialize_packet(&packet);
    packet.packet_mode = _transport_type_vdp;
    packet.address = *address;

    const unsigned char *data = game_data->get_data(&packet.game_data_length);
    if (packet.game_data_length <= sizeof(packet.game_data_buffer))
        memcpy(packet.game_data_buffer, data, packet.game_data_length);
    else
        success = false;

    if (success)
        send_packet_internal(&packet);
}

void c_network_link::send_channel(const c_bitstream *game_data, long voice_data_length, const unsigned char *voice_data,
    const transport_address *address, long *out_bytes_on_wire)
{
    long size = 0;
    bool success = true;
    s_link_packet packet;

    initialize_packet(&packet);
    packet.address = *address;
    packet.packet_mode = _transport_type_udp;
    packet.simulate_packet = false;

    if (success && game_data) {
        const unsigned char *data = game_data->get_data(&packet.game_data_length);
        if ((unsigned long)packet.game_data_length <= sizeof(packet.game_data_buffer))
            memcpy(packet.game_data_buffer, data, packet.game_data_length);
        else
            success = false;
    }

    if (success && voice_data_length > 0) {
        packet.voice_data_length = voice_data_length;
        if ((unsigned long)voice_data_length <= sizeof(packet.voice_data_buffer))
            memcpy(packet.voice_data_buffer, voice_data, voice_data_length);
        else
            success = false;
    }

    if (success) {
        send_packet_internal(&packet);
        size = compute_size_on_wire(&packet);
    }

    if (out_bytes_on_wire)
        *out_bytes_on_wire = size;
}

// match: 0x407040: helper must inline into send_packet_internal.
__forceinline void c_network_link::encode_packet(const s_link_packet *packet, long *data_length, unsigned char *data_buffer, long data_buffer_size) const
{
    if (network_link_packet_has_voice(packet->packet_mode)) {
        *(unsigned short *)data_buffer = (unsigned short)packet->game_data_length;
        memcpy(data_buffer + 2, packet->game_data_buffer, packet->game_data_length);
        memcpy(data_buffer + 2 + packet->game_data_length, packet->voice_data_buffer, packet->voice_data_length);
        *data_length = 2 + packet->game_data_length + packet->voice_data_length;
    }
    else {
        memcpy(data_buffer, packet->game_data_buffer, packet->game_data_length);
        *data_length = packet->game_data_length;
    }
}

// match: 0x407040: helper must inline into send_packet_internal.
__forceinline void c_network_link::send_data_immediate(long packet_mode, const transport_address *address, long packet_data_length, const void *packet_data)
{
    transport_address destination = *address;

    switch (packet_mode)
    {
    case _transport_type_udp:
        destination.port = 1000;
        break;
    case _transport_type_vdp:
        destination.port = 1001;
        break;
    default:
        // match: 0x407040: retained accepted transport-type assumption in send_data_immediate.
        __assume(0);
    }

    if (m_endpoints[packet_mode] != 0) {
        long bytes_written = ::transport_endpoint_write_to(m_endpoints[packet_mode], (void const *)(packet_data),
            (short)packet_data_length, &destination);
        if (bytes_written != packet_data_length && bytes_written == -1) {
            if (packet_mode == _transport_type_udp) {
                c_network_channel *channel = get_associated_channel(address);
                if (channel != 0)
                    channel->notify_destination_unreachable();
            }
        }
    }
}

void c_network_link::send_packet_internal(const s_link_packet *packet)
{
    long packet_size;
    unsigned char packet_data[4096];

    encode_packet(packet, &packet_size, packet_data, sizeof(packet_data));
    m_packets_transmitted.add_event(packet->game_data_length);
    m_upstream_bandwidth.add_event(compute_size_on_wire(packet));

    if (packet_size <= 1264 && packet_size > 0) {
        send_data_immediate(packet->packet_mode, &packet->address, packet_size, packet_data);
    }
}

static __forceinline void network_link_process_voice_data(const unsigned char *data, long data_size)
{
    if (g_voice_interface_globals.initialized && voice_lifecycle_valid())
        g_voice_queue.decode_peer_voice_stream(data, data_size);
}

void c_network_link::process_packet_internal(const s_link_packet *packet)
{
    long size_on_wire = compute_size_on_wire(packet);
    m_packets_received.add_event(packet->game_data_length);
    m_downstream_bandwidth.add_event(size_on_wire);

    switch (packet->packet_mode)
    {
    case _transport_type_udp:
    {
        c_network_channel *channel = get_associated_channel(&packet->address);
        if (channel != 0 && !channel->closed()) {
            if (packet->game_data_length > 0) {
                c_bitstream packet_data;
                bitstream_initialize(&packet_data, packet->game_data_buffer, packet->game_data_length);
                channel->receive_packet(&packet_data, size_on_wire, false);
            }
            if (packet->voice_data_length > 0) {
                network_link_process_voice_data(packet->voice_data_buffer, packet->voice_data_length);
                channel->update_activity(_network_channel_activity_receive_voice);
            }
        }
        break;
    }
    case _transport_type_vdp:
    {
        c_bitstream packet_data;
        bitstream_initialize(&packet_data, packet->game_data_buffer, packet->game_data_length);
        if (m_out_of_band_consumer)
            m_out_of_band_consumer->receive_out_of_band_packet(&packet->address, &packet_data);
        break;
    }
    default:
        // match: 0x4071a0: retained accepted packet-type assumption.
        __assume(0);
    }
}

bool c_network_link::decode_packet(long data_length, const unsigned char *data_buffer, s_link_packet *packet) const
{
    bool success = true;
    if (network_link_packet_has_voice(packet->packet_mode)) {
        if (data_length >= 2) {
            packet->game_data_length = *(const unsigned short *)data_buffer;
            packet->voice_data_length = data_length - (packet->game_data_length + 2);
            if (packet->game_data_length >= 0 && (unsigned long)packet->game_data_length <= 1536 && packet->voice_data_length >= 0 && (unsigned long)packet->voice_data_length <= 512) {
                XMemCpy(packet->game_data_buffer, data_buffer + 2, packet->game_data_length);
                XMemCpy(packet->voice_data_buffer, data_buffer + packet->game_data_length + 2, packet->voice_data_length);
            }
            else
                success = false;
        }
        else
            success = false;
    }
    else if ((unsigned long)data_length <= 1536) {
        packet->game_data_length = data_length;
        XMemCpy(packet->game_data_buffer, data_buffer, data_length);
    }
    else
        success = false;
    return success;
}

long c_network_link::compute_size_on_wire(const s_link_packet *packet) const
{
    long size = packet->game_data_length;
    long transport_type = network_link_packet_has_voice(packet->packet_mode) ? _transport_type_vdp : _transport_type_udp;

    if (size % 8 > 0)
        size += 8 - size % 8;

    return network_link_transport_overhead(transport_type) + size + packet->voice_data_length;
}

// @address 0x61fe40 bind
// @address 0x61fe20 setsockopt
#define INL_BIND(result, endpoint, address) do { \
    bool binding_ok = false; \
    long socket_address_size; \
    unsigned char socket_address[32]; \
    if (transport_available() && \
        transport_endpoint_get_socket_address(address, &socket_address_size, socket_address) && \
        transport_endpoint_create_socket(endpoint, address)) { \
        if (bind(endpoint->socket, socket_address, socket_address_size) == 0) binding_ok = true; \
        else WSAGetLastError(); \
    } \
    result = binding_ok; \
} while (0)
#define INL_BROADCAST(result, endpoint) do { \
    long value = 1; \
    bool option_ok = false; \
    if (transport_available() && endpoint->socket != -1) { \
        if (setsockopt(endpoint->socket, 0xffff, 32, &value, sizeof(value)) != 0) WSAGetLastError(); \
        else option_ok = true; \
    } \
    result = option_ok; \
} while (0)
// @address 0x406a30 network_link_create_endpoint
extern "C" bool network_link_create_endpoint(long endpoint_type, long port, bool broadcast, transport_endpoint **out_endpoint)
{
    transport_endpoint *endpoint = transport_endpoint_create((e_transport_type)endpoint_type);
    bool success = true;
    if (endpoint) {
        transport_address address;
        address.port = (unsigned short)port;
        address.address_length = 4;
        address.address.ipv4_address = 0;
        bool bound;
        INL_BIND(bound, endpoint, &address);
        success = success && bound;
        success = success && transport_endpoint_set_blocking(endpoint, false);
        if (broadcast)
        {
            long value;
            bool option_ok;
            success = success &&
                (value = 1, option_ok = false,
                    ((transport_available() && endpoint->socket != -1)
                            ? ((setsockopt(endpoint->socket, 0xffff, 32, &value, sizeof(value)) != 0) ? (WSAGetLastError(), 0)
                                                                                                        : (option_ok = true, 0))
                            : 0),
                    option_ok);
        }
        if (success) *out_endpoint = endpoint;
        else {
            transport_endpoint_disconnect(endpoint);
            RtlFreeHeap(GetProcessHeap(), 0, endpoint);
        }
    } else success = false;
    return success;
}


// match: 0x136860: retained accepted optimization state before process_all_channels.
#pragma optimize("c", on)
// @address 0x136860 ?process_all_channels@c_network_link@@QAAXXZ
void c_network_link::process_all_channels(void)
{
    c_network_channel *channels[32] = { 0 };
    long channel_count = 0;
    for (c_network_channel *channel = network_channel_iterate(0);
         channel != 0; channel = network_channel_iterate(channel))
    {
        channels[channel_count++] = channel;
    }

    if (channel_count != 0)
    {
        c_network_link *link = g_network_link;
        long first_channel_index = link->m_next_first_channel_index % channel_count;
        long channel_index = first_channel_index;
        bool advance = false;
        do
        {
            if (channels[channel_index]->idle() && channel_index == first_channel_index)
                advance = true;
            channel_index = (channel_index + 1) % channel_count;
        } while (channel_index != first_channel_index);

        if (advance == true)
            ++link->m_next_first_channel_index;
    }
}

// match: 0x9ef30: retained BASE optimization state for the held C entry.
#pragma optimize("c", off)



extern "C" void network_link_process_incoming_packets(void *unused)
{
    // match: 0x9ef30: retained BASE parameter-home workaround; natural member probes are -4B/-8B.
    void **keep = &unused;
    c_network_link *link = g_network_link;
    unsigned char buffer[4096];
    transport_address address;
    c_network_link::s_link_packet packet;
    long size;
    long channel_index;
    bool received;
    do {
        bool processed = false;
        received = false;
        for (long i = 0; !received && i < 2; i++) {
            bool have = false;
            if (s_network_link_incoming_packet_helper::endpoints(link)[i] != 0) {
                short n = transport_endpoint_read_from(s_network_link_incoming_packet_helper::endpoints(link)[i], buffer, sizeof(buffer), &address);
                if (n > 0 && transport_address_valid(&address)) {
                    size = n;
                    have = true;
                }
            }
            if (have) {
                channel_index = i;
                received = true;
            }
        }
        if (received) {
            packet.simulate_packet = false;
            memset(&packet.address, 0, sizeof(packet.address));
            packet.game_data_length = 0;
            packet.voice_data_length = 0;
            packet.packet_mode = channel_index;
            packet.address = address;
            processed = s_network_link_incoming_packet_helper::decode(
                link, size, (unsigned char const *)(buffer), &packet);
        }
        if (processed)
            s_network_link_incoming_packet_helper::process(link, &packet);
    } while (received);
}
