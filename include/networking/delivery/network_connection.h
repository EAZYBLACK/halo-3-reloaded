#ifndef NETWORKING_DELIVERY_NETWORK_CONNECTION_H
#define NETWORKING_DELIVERY_NETWORK_CONNECTION_H

#include "memory/sliding_window.h"
#include "networking/delivery/network_delivery_types.h"
#include "networking/delivery/network_channel_client.h"

class c_bitstream;

class c_network_connection : public c_network_channel_client
{
    friend class c_network_channel;
public:
    // bits of c_network_connection::s_connection_incoming_packet::flags
    enum
    {
        _incoming_packet_received_bit = 0
    };

    // bits of c_network_connection::s_connection_outgoing_packet::flags
    enum
    {
        _outgoing_packet_acknowledged_bit = 0,
        _outgoing_packet_generated_acknowledgement_event_bit,
        _outgoing_packet_delivered_bit,
        _outgoing_packet_lost_bit,
        _outgoing_packet_retired_bit,
        _outgoing_packet_explicitly_acknowledged_bit
    };

    c_network_connection();
    ~c_network_connection();
    virtual bool connection_lost(e_network_channel_closure_reason *channel_closure_reason) const;
    bool allocated() const { return m_allocated; }
    void deallocate() { m_allocated = false; m_channel_name = NULL; }
private:
    __forceinline void update_packet_events()
    {
        long packet_event;
        long sequence_number;
        while (remove_retired_packet(false, &packet_event, &sequence_number))
            ;
    }
public:
    struct s_connection_incoming_packet { unsigned short flags; };
    struct s_connection_outgoing_packet
    {
        unsigned long send_timestamp;
        long size_on_wire;
        long round_trip_msec;
        unsigned short unretired_window_size;
        unsigned short flags;
    };
    virtual const char *get_client_name() const;
    virtual bool has_data_to_transmit(bool *data_requires_acknowledgement) const;
    virtual long space_required_bits(long packet_size_bits, long packet_remaining_bits);
    virtual bool write_to_packet(long packet_sequence_number, c_bitstream *packet, long reserved_space_bits, long must_leave_space_bits);
    virtual e_network_read_result read_from_packet(long *packet_sequence_number, c_bitstream *packet);
    virtual void notify_packet_acknowledged(long sequence_number);
    virtual void notify_packet_retired(long sequence_number, bool delivered);
    void reset();
    long generate_sequence_number(unsigned long send_timestamp);
    e_network_packet_event get_packet_event(long *sequence_number, long *size_on_wire, long *round_trip_msec);
    void notify_packet_received(long incoming_packet_sequence_number);
private:
    s_connection_incoming_packet *get_incoming_packet(long sequence_number);
    s_connection_outgoing_packet *get_outgoing_packet(long sequence_number);
    e_network_read_result handle_sequence_number(bool incoming_packet_is_sequenced, long incoming_sequence_identifier, long incoming_window_size, long *incoming_sequence_number);
    e_network_read_result handle_acknowledgements(
        long packet_sequence_number, long remote_sequence_identifier, long missing_packet_bitvector_size, unsigned long *missing_packet_bitvector, bool remote_acknowledge_fully_retired);
    bool retire_packet(e_network_packet_event *event, long *sequence_number, long *size, long *round_trip_time);
    void retire_incoming_packets();
    bool remove_retired_packet(bool force, long *packet_event, long *sequence_number);
public:
    long get_safe_sequence_range_remaining() const
    {
        long range_used = m_outgoing_window.newest_sequence_number() - m_highest_outgoing_acknowledged_sequence_number;
        return 128 - range_used;
    }
public:
    bool m_allocated;
    bool m_connection_lost;
    const char *m_channel_name;
    c_sliding_window m_incoming_window;
    c_sliding_window m_outgoing_window;
    long m_outgoing_retired_sequence_number;
    long m_outgoing_window_size_bytes;
    s_connection_incoming_packet m_incoming_packet_storage[128];
    s_connection_outgoing_packet m_outgoing_packet_storage[128];
    long m_highest_outgoing_acknowledged_sequence_number;
    long m_highest_incoming_acknowledged_sequence_number;
    long m_highest_incoming_known_retired_sequence_number;
    bool m_incoming_window_fully_retired;
    bool m_outgoing_window_fully_retired;
    long m_current_timeout_msec;
};

#endif // NETWORKING_DELIVERY_NETWORK_CONNECTION_H
