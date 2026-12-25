// One observer and one event list survive all three reports. No sockets.
// "now" uses the same 18 time units per millisecond as the pacing fixture.
#define BR_DELIVERY
#include "mp_network_sender.cpp"
#include <iostream>

namespace sender {
struct Report { int offset,entity,node; };

void transmit(const Report (&rounds)[3],int start,bool stream,int remaining,bool lower) {
    c_network_channel channel;
    c_network_observer observer;
    auto &peer=observer.peer;
    peer.stream.active=stream;
    peer.stream.current_packet_rate=observer.packet_rate_get_maximum_given_bandwidth_bps(
        peer.stream.current_bandwidth_bps,true,false);
    s_simulation_weapon_fire_event_data data[3]{};
    c_replication_outgoing_event events[3]{};
    c_simulation_event_handler handler;
    c_replication_event_manager manager{&handler,nullptr};
    c_replication_event_manager_view view;
    view.m_event_manager=&manager;
    view.m_events_pending=0;
    Other competing(3),control(1);
    if(lower) competing.priority=1;
    c_replication_scheduler scheduler;
    scheduler.register_client(0,&view);
    scheduler.register_client(1,&competing);
    scheduler.register_client(2,&control);
    assert(scheduler.m_total_terminator_bits==5);

    int generated=0,written=0,first=-1,sequence=0;
    for(int t=0;t<(start+8)*tick && written<3;t+=tick/4) {
        now=10000+t/ms;
        if(t%tick==0) control.bits=196;
        if(generated<3 && t==(start+rounds[generated].offset)*tick) {
            assert(generated==written); // No overlapping pending rounds in this sweep.
            auto &event=events[generated];
            auto &payload=data[generated];
            payload.predicted_impact_target_count=payload.predicted_projectile_fire_data_count=1;
            payload.predicted_impact_targets[0].impact_entity_index=rounds[generated].entity;
            payload.predicted_projectile_fire_data[0].impact_data_valid=true;
            payload.predicted_projectile_fire_data[0].impact_node_index=rounds[generated].node;
            event.m_payload_data=&payload;
            event.m_timestamp=long(now);
            event.m_next=manager.m_outgoing_event_list;
            manager.m_outgoing_event_list=&event;
            ++view.m_events_pending;
            ++generated;
        }
        bool urgent=false,sequenced,fill;
        bool pending=scheduler.has_data_to_transmit(&urgent);
        long game,voice;
        if(!observer.channel_should_send_packet(&channel,pending,false,urgent,
                                                &sequenced,&fill,&game,&voice,0,nullptr)) continue;
        ++sequence;
        assert(sequenced && !voice);
        c_bitstream packet;
        packet.set_data(nullptr,game);
        constexpr long reserve=96;
        if(written<generated && first<0) {
            first=t;
            if(written==2 && remaining>=0) {
                competing.bits=packet.capacity-reserve-scheduler.m_total_terminator_bits-control.bits-remaining;
                assert(competing.bits>0);
            }
        }
        const long traffic=control.bits+competing.bits;
        int before=handler.attempts;
        scheduler.write_to_packet(sequence,&packet,5,reserve);
        const long bits=packet.used-5-(traffic-control.bits-competing.bits);
        assert(packet.get_space_left_in_bits()>=reserve);
        if(written==generated) {
            assert(!bits && handler.attempts==before);
            continue;
        }
        auto &event=events[written];
        if(view.has_data_to_transmit()) {
            // 138 bits admit the 113-bit estimate but roll back the 139-bit write.
            assert(!bits && !event.m_pending_acknowledgement_mask && first==t);
            assert(written==2 && !lower && remaining==138 && handler.attempts==before+1);
            continue;
        }
        auto *packet_record=view.m_packet_list;
        assert(bits==139 && handler.attempts==before+1 && event.m_pending_acknowledgement_mask==1);
        assert(view.m_events_in_transit==written+1 && packet_record->m_packet_sequence_number==sequence);
        assert(packet_record->m_event_list->m_event==&event && !packet_record->m_event_list->m_next);
        std::cout<<first-start*tick<<' '<<t-start*tick<<' '<<sequence<<' ';
        first=-1;
        ++written;
    }
    assert(written==3 && !view.m_events_pending);
    std::cout<<'\n';
}
}

int main() {
    sender::Report reports[3]{};
    for(auto &r:reports) {
        std::cin>>r.offset>>r.entity>>r.node;
        assert(std::cin && r.entity!=-1 && r.node>=0);
    }
    int start,remaining;
    bool stream,lower;
    while(std::cin>>start>>stream>>remaining>>lower)
        sender::transmit(reports,start,stream,remaining,lower);
}
