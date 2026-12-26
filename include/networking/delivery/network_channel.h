#ifndef NETWORKING_DELIVERY_NETWORK_CHANNEL_H
#define NETWORKING_DELIVERY_NETWORK_CHANNEL_H

#include <stddef.h>
#include <string.h>
#include "networking/delivery/network_channel_activity_types.h"
#include "networking/delivery/network_channel_state_types.h"
#include "networking/delivery/network_channel_closure_reason_types.h"
#include "networking/delivery/network_connection.h"
#include "networking/transport/transport_address.h"
#include "networking/messages/network_message_type_collection.h"
#include "networking/network_channel_client_info_types.h"
#include "networking/network_memory.h"

enum e_network_channel_client_flags
{
    _network_channel_client_base_client_bit = 0,
    _network_channel_client_simulation_client_bit,
    _network_channel_client_wants_acknowledgement_events_bit,
    _network_channel_client_wants_retired_events_bit,
    _network_channel_client_can_lose_connection_bit,
    _network_channel_client_data_may_be_delayed_safely_bit
};

class c_network_link;
class c_network_observer;
class c_network_message_gateway;
class c_network_message_handler;

class c_network_channel_simulation_interface
{
public:
    __forceinline c_network_channel_simulation_interface()
    {
        m_initialized = false;
        m_simulation_context = 0;
        m_simulation_closure_callback = 0;
        m_simulation_client_count = 0;
        memset(m_simulation_clients, 0, sizeof(m_simulation_clients));
        m_established = false;
    }
    __forceinline void initialize(bool simulation_is_authority, void *simulation_context, void (*closure_callback)(void *),
        long client_count, const unsigned long *client_flags, c_network_channel_client *const *clients)
    {
        m_initialized = true;
        m_simulation_is_authority = simulation_is_authority;
        m_simulation_context = simulation_context;
        m_simulation_closure_callback = closure_callback;
        m_simulation_client_count = client_count;
        for (long client_index = 0; client_index < client_count; ++client_index)
        {
            s_network_channel_client_info *client_info = &m_simulation_clients[client_index];
            client_info->flags = client_flags[client_index];
            client_info->client = clients[client_index];
        }
        m_established = false;
    }
    void dispose()
    {
        m_initialized = false;
    }
    void set_established(bool established)
    {
        m_established = established;
    }
    bool established() const
    {
        return m_established;
    }
    long get_clients(const s_network_channel_client_info **clients)
    {
        *clients = m_simulation_clients;
        return m_simulation_client_count;
    }
    void notify_closed() const
    {
        m_simulation_closure_callback(m_simulation_context);
    }
private:
    bool m_initialized;
    void *m_simulation_context;
    void (*m_simulation_closure_callback)(void *);
    long m_simulation_client_count;
    s_network_channel_client_info m_simulation_clients[4];
public:
    bool m_simulation_is_authority;
    bool m_established;
};

class c_network_channel_simulation_gatekeeper : public c_network_channel_client
{
public:
    c_network_channel_simulation_gatekeeper();
    ~c_network_channel_simulation_gatekeeper();
    virtual const char *get_client_name() const;
    virtual bool connection_lost(e_network_channel_closure_reason *reason) const;
    virtual bool has_data_to_transmit(bool *urgent) const;
    virtual long space_required_bits(long maximum_bits, long available_bits);
    virtual bool write_to_packet(long, c_bitstream *bitstream, long, long);
    virtual e_network_read_result read_from_packet(long *packet_sequence_number, c_bitstream *packet);
    virtual void notify_packet_acknowledged(long sequence_number);
    virtual void notify_packet_retired(long sequence_number, bool delivered);
    bool m_write_simulation_data_available, m_read_simulation_data_expected;
};

class c_network_message_queue : public c_network_channel_client
{
public:
    // bits of c_network_message_queue::s_incoming_fragment_record::flags
    enum
    {
        _incoming_fragment_received_bit = 0,
        _incoming_fragment_completes_message_bit
    };

    // bits of c_network_message_queue::s_outgoing_fragment_record::flags
    enum
    {
        _outgoing_fragment_delivered_bit = 0,
        _outgoing_fragment_transmitted_bit,
        _outgoing_fragment_requires_transmission_bit,
        _outgoing_fragment_completes_message_bit
    };

    c_network_message_queue();
    ~c_network_message_queue();
    virtual const char *get_client_name() const;
    virtual long space_required_bits(long maximum_bits, long available_bits);
    virtual void notify_packet_acknowledged(long sequence_number);
    virtual bool connection_lost(e_network_channel_closure_reason *channel_closure_reason) const;
    virtual bool has_data_to_transmit(bool *data_requires_acknowledgement) const;
    virtual bool write_to_packet(long packet_sequence_number, c_bitstream *packet, long reserved_space_bits, long must_leave_space_bits);
    virtual e_network_read_result read_from_packet(long *packet_sequence_number, c_bitstream *packet);
    virtual void notify_packet_retired(long outgoing_packet_sequence_number, bool delivered);
    void send_message(e_network_message_type message_type, long raw_message_size, const void *raw_message_payload);
    long get_space_available() const { return (512 - m_outgoing_window.current_size()) * 32; }
    struct s_outgoing_fragment_record
    {
        unsigned char flags;
        unsigned char fragment_size_bytes;
        unsigned short fragment_size_bits;
        long packet_sequence_number;
        s_outgoing_fragment_record *next_fragment;
        unsigned char payload[0];
    };
    struct s_incoming_fragment_record
    {
        unsigned char flags;
        unsigned char fragment_size_bytes;
        unsigned short fragment_size_bits;
        s_incoming_fragment_record *next_fragment;
        char data[32];
    };
    void reset();
    void reset_for_channel_connection();
    bool retrieve_message(e_network_message_type *message_type, long *raw_message_size, long raw_message_buffer_size, void *raw_message_buffer);
private:
    bool handle_fragment(long fragment_sequence_number, bool fragment_completes_message, long fragment_size_bits, long fragment_size_bytes, const void *fragment_payload);
public:
    __forceinline const s_outgoing_fragment_record *get_first_outgoing_fragment() const
    {
        return m_outgoing_fragment_list_head;
    }
    __forceinline void free_first_outgoing_fragment()
    {
        s_outgoing_fragment_record *fragment = m_outgoing_fragment_list_head;
        if (fragment == m_outgoing_fragment_list_tail) {
            m_outgoing_fragment_list_head = 0;
            m_outgoing_fragment_list_tail = 0;
        } else {
            m_outgoing_fragment_list_head = fragment->next_fragment;
        }
#ifdef HALO3_64BIT
        m_outgoing_payload_bytes -= fragment->fragment_size_bytes + offsetof(s_outgoing_fragment_record, payload);
#else
        m_outgoing_payload_bytes -= fragment->fragment_size_bytes + 12;
#endif
        ::network_heap_free_block(fragment);
    }
    void free_first_incoming_fragment();
    __forceinline bool allocated() const { return m_allocated; }
    __forceinline void deallocate()
    {
        reset();
        m_allocated = false;
        m_channel_name = NULL;
    }
    bool m_allocated;
    bool m_connection_lost, m_first_fragment_reserved, m_second_fragment_sent;
    bool m_establishment_received;
    const char *m_channel_name;
    c_network_message_type_collection *m_message_types;
    c_sliding_window m_outgoing_window;
    s_outgoing_fragment_record *m_outgoing_fragment_list_head;
    s_outgoing_fragment_record *m_outgoing_fragment_list_tail;
    c_sliding_window m_incoming_window;
    s_incoming_fragment_record *m_incoming_fragment_list_head;
    s_incoming_fragment_record *m_incoming_fragment_list_tail;
    long m_outgoing_payload_bytes;
    long m_incoming_payload_bytes;
};

struct s_channel_configuration
{
    long connect_request_interval_msec;
    long connect_request_count;
    long connect_request_timeout_msec;
    long establish_timeout_msec;
};

// bits of c_network_channel::m_channel_flags
enum e_network_channel_flags
{
    _network_channel_transmit_only_bit = 0,
    _network_channel_receive_only_bit,
    _network_channel_voice_only_bit,
    _network_channel_simulation_bit
};

// Method names and qualifiers: March networking/delivery/network_channel.h.
// Observer state begins at +0xa70.
class c_network_channel
{
public:
    c_network_channel();
    ~c_network_channel();
    void *operator new(size_t, void *pointer) { return pointer; }
    struct s_client_iterator
    {
        unsigned long required_client_flags;
        long client_designator;
        long client_index;
        unsigned long client_flags;
        c_network_channel_client *client;
    };
    e_network_channel_state get_state() const { return m_channel_state; }
    __forceinline bool closed() const { return get_state() <= _network_channel_state_closed; }
    bool connected() const { return get_state() == _network_channel_state_connected; }
    __forceinline bool network_channel_established() const { return get_state() >= _network_channel_state_established; }
    bool allocated() const { return m_channel_state != _network_channel_state_none; }
    bool simulation_attached() const { return m_simulation_interface != 0; }
    bool simulation_is_authority() const { return m_simulation_interface && m_simulation_interface->m_simulation_is_authority; }
    c_network_channel_simulation_interface *const *simulation_interface_storage() const { return &m_simulation_interface; }
    void notify_destination_unreachable()
    {
        if (!closed())
            m_destination_unreachable = true;
    }
    void set_connection_packet_timeout(long timeout_msec) { m_connection.m_current_timeout_msec = timeout_msec; }
    e_network_channel_closure_reason closure_reason() const
    {
        e_network_channel_closure_reason reason = _network_channel_reason_none;
        if (closed())
            reason = m_channel_closure_reason;
        return reason;
    }
    unsigned long last_activity_time(e_network_channel_activity activity_type) const
    {
        unsigned long time = 0;
        if (!closed())
            time = m_activity_timers[activity_type];
        return time;
    }
    long get_connection_safe_sequence_range() const
    {
        long range = 0;
        if (connected())
            range = 128;
        return range;
    }
    long get_connection_safe_sequence_range_remaining() const
    {
        long remaining = 0;
        if (connected())
            remaining = m_connection.get_safe_sequence_range_remaining();
        return remaining;
    }
    long get_message_space_available() const
    {
        long available = 0;
        if (connected())
            available = m_message_queue.get_space_available();
        return available;
    }
    long get_message_space_maximum_size_bytes() const { return 0x4000; }
    bool idle();
    unsigned long get_identifier() const { return m_channel_identifier; }
    unsigned long get_remote_identifier() const { return m_remote_channel_identifier; }
    void allocate(unsigned long flags, const char *remote_address_string, c_network_link *link, c_network_observer *observer,
        c_network_message_gateway *gateway, c_network_message_handler *message_handler, c_network_message_type_collection *message_types,
        const s_channel_configuration *configuration);
    void open(const transport_address *remote_address, bool initiate_connection, unsigned long channel_identifier);
    void establish(unsigned long remote_channel_identifier);
    void close(e_network_channel_closure_reason closure_reason);
    void deallocate();
    void update_activity(e_network_channel_activity activity_type);
    bool established() const;
    bool receive_packet(c_bitstream *packet, long packet_size_on_wire, bool consistency_check_only);
private:
    void send_packet(c_bitstream *packet, bool sequenced_packet, bool force_fill_packet, long voice_data_size, void *voice_data, long *out_bytes_on_wire,
        long *out_bytes_game_data, long *out_bytes_voice_data);
    void complete_establishment();
    void update_packet_delivery();
    void check_to_send_connect_packet();
    __forceinline void record_activity(e_network_channel_activity activity);
    __forceinline void establish_connection();
    __forceinline void register_base_client(unsigned long flags, c_network_channel_client *client)
    {
        s_network_channel_client_info *info = &m_clients[m_client_count];
        info->flags = flags;
        info->client = client;
        ++m_client_count;
    }
    __forceinline void iterator_begin(s_client_iterator *iterator, unsigned long client_flags) const
    {
        iterator->required_client_flags = client_flags;
        iterator->client_designator = -1;
        iterator->client_index = -1;
        iterator->client_flags = 0;
        iterator->client = 0;
    }
    bool iterator_next(s_client_iterator *iterator) const;
public:
    c_network_link *m_link;
    c_network_observer *m_observer;
    c_network_message_gateway *m_gateway;
    c_network_message_handler *m_message_handler;
    const s_channel_configuration *m_configuration;
    c_network_connection m_connection;
    c_network_message_queue m_message_queue;
    c_network_channel_simulation_gatekeeper m_simulation_gatekeeper;
    long m_client_count;
    s_network_channel_client_info m_clients[3];
    c_network_channel_simulation_interface *m_simulation_interface;
    unsigned long m_channel_flags;
    unsigned long m_channel_identifier;
    unsigned long m_remote_channel_identifier;
    e_network_channel_state m_channel_state;
    e_network_channel_closure_reason m_channel_closure_reason;
    transport_address m_channel_closure_address;
    transport_address m_remote_address;
    bool m_send_connect_packets;
    unsigned long m_first_connect_packet_timestamp;
    unsigned long m_next_connect_packet_timestamp;
    long m_sent_connect_packet_count;
    unsigned long m_established_timestamp;
    unsigned long m_connected_timestamp;
    unsigned long m_activity_timers[6];
    bool m_destination_unreachable;
    char m_alignment_a6d[3];
};

typedef char network_channel_size[(sizeof(void *) != 4 || sizeof(c_network_channel) == 0xa70) ? 1 : -1];
typedef char network_channel_queue_offset[(sizeof(void *) != 4 || offsetof(c_network_channel, m_message_queue) == 0x974) ? 1 : -1];
typedef char network_channel_state_offset[(sizeof(void *) != 4 || offsetof(c_network_channel, m_channel_state) == 0xa0c) ? 1 : -1];
typedef char network_channel_activity_offset[(sizeof(void *) != 4 || offsetof(c_network_channel, m_activity_timers) == 0xa54) ? 1 : -1];

#endif
