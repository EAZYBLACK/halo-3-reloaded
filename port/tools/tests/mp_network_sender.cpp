// One client report, a competing request and the observer's real packet budget.
#define MP_NETWORK_SENDER
#include "mp_network_timing.cpp"
#include <cstdint>
#include <new>

void network_heap_free_block(void *p) { std::free(p); }

namespace sender {
using LONG_PTR=intptr_t;
#if INTPTR_MAX == INT64_MAX
#define HALO3_64BIT
#endif
struct c_replication_outgoing_event;
#include "requests.inc"
static_assert(sizeof(s_replication_sort_element)==sizeof(s_replication_outgoing_request));

// Count wire widths, including speculative writes. No actual network bytes.
class c_bitstream {
public:
    long capacity=0,used=0,saved=0;
    void set_data(unsigned char *,long bytes) { capacity=8*bytes; }
    void begin_writing() { used=0; }
    void finish_writing(long) { assert(used<=capacity); }
    void append(c_bitstream *p) { used+=p->used; }
    long get_space_left_in_bits() { return capacity-used; }
    long get_space_used_in_bits() { return used; }
    void push_position() { saved=used; }
    void pop_position(bool rollback) { if(rollback) used=saved; }
    void write_integer(const char *,long,long n) { used+=n; }
    void write_value_internal(unsigned long,long n) { used+=n; }
    void write_bool(const char *,bool) { ++used; }
    void write_quantized_real(const char *,float,float,float,long n,bool,bool) { used+=n; }
    void write_vector(...) { std::abort(); }
};
using c_client_packet_bitstream=c_bitstream;
struct real_vector3d {};
struct s_player_predicted_aim_assist {
    long entity_index=-1,model_target_index=-1;
    float primary_autoaim_level=0,secondary_autoaim_level=0;
    bool only_target_lead_vector_valid=false,target_lead_vector_valid=false;
    real_vector3d target_lead_vector;
};
constexpr float k_predicted_aim_assist_minimum_autoaim_level=0;
constexpr float k_predicted_aim_assist_lead_vector_minimum_magnitude=.01f;
constexpr float k_predicted_aim_assist_lead_vector_maximum_magnitude=15;
struct s_simulation_projectile_fire_predicted_impact_target { long impact_encoding_type,impact_entity_index,impact_gamestate_index; };
struct s_simulation_projectile_fire_predicted_data {
    long projectile_creation_id,target_index,impact_node_index,conical_random_seed;
    bool impact_data_valid,conical_data_valid;
    real_vector3d impact_position;
};
struct s_simulation_weapon_fire_event_data {
    long unit_inventory_index,weapon_definition_index,barrel_index,predicted_impact_target_count,predicted_projectile_fire_data_count;
    s_simulation_projectile_fire_predicted_impact_target predicted_impact_targets[1];
    s_simulation_projectile_fire_predicted_data predicted_projectile_fire_data[1];
    s_player_predicted_aim_assist predicted_aim_assist;
    real_vector3d aiming_vector;
    long reconstructed_aim_assist,tracked_model_target_index,tracked_entity_index,tracked_gamestate_index;
    bool barrel_should_recover,tracked_projectile_data_valid,generated_from_host_live_fire;
};
using e_simulation_node_space_encoding_type=long;
void simulation_write_definition_index(const char *,c_bitstream *s,long) { s->used+=12; }
void replication_entity_index_encode(c_bitstream *s,long) { s->used+=14; }
void simulation_write_quantized_node_space_position(c_bitstream *s,const real_vector3d *,long,long bits) {
    s->used+=3*bits;
}
long quantize_unit_vector3d(const real_vector3d *) { return 0; }
void aim_assist_targeting_encode(...) { std::abort(); }
struct s_simulation_view_telemetry_data {};
struct c_replication_outgoing_event {
    long m_timestamp=0,m_cancel_timer_milliseconds=1500,m_type=1,m_payload_data_size=sizeof(s_simulation_weapon_fire_event_data);
    unsigned long m_outgoing_mask=1,m_pending_acknowledgement_mask=0;
    c_replication_outgoing_event *m_next=nullptr;
    void *m_payload_data=nullptr;
    const void *get_payload_data() const { return m_payload_data; }
    long get_entity_reference(int i) const { return i ? -1 : 101; }
};
struct c_simulation_weapon_fire_event_definition {
    long minimum_required_bits(const c_replication_outgoing_event *,const s_simulation_view_telemetry_data *);
    void event_payload_encode(long,const void *,c_bitstream *,bool);
};
struct c_simulation_event_handler {
    c_simulation_weapon_fire_event_definition fire;
    int attempts=0;
    long calculate_requirements(c_replication_outgoing_event *e,const void *,float *priority) {
        *priority=.5f; // Active owner, fixed relative priority.
        return fire.minimum_required_bits(e,nullptr);
    }
    void write_outgoing_event(long,long size,const void *data,c_bitstream *s) {
        ++attempts;
        fire.event_payload_encode(size,data,s,true);
    }
};
struct c_replication_event_manager {
    c_simulation_event_handler *m_client;
    c_replication_outgoing_event *m_outgoing_event_list;
    void retire_outgoing_event(long,void *,bool) { std::abort(); }
};
struct Heap { void *allocate(size_t n) { return std::malloc(n); } } heap;
struct { Heap *heap; } network_shared_memory_globals{&heap};
struct { long replication_event_maximum_blocked_time,replication_maximum_requests_to_send_in_one_frame; } g_network_configuration{1500,0};
long network_time_since(long start) { return long(now)-start; }
struct c_simulation_world { long m_world_type,m_view_count; };
bool simulation_is_initialized() { return true; }
c_simulation_world *simulation_get_world() { std::abort(); }
struct c_replication_scheduler_client {
    long m_client_index=0;
    virtual bool has_data_to_transmit()=0;
    virtual long terminator_required_bits() const=0;
    virtual long build_outgoing_requests(const void *,long,s_replication_outgoing_request *)=0;
    virtual void write_to_packet(LONG_PTR,long,const void *,long,c_bitstream *,long)=0;
    virtual void write_terminator_to_packet(long,c_bitstream *)=0;
};
struct c_replication_event_manager_view : c_replication_scheduler_client {
    struct c_event_record { c_replication_outgoing_event *m_event; c_event_record *m_next; };
    struct c_packet_record { long m_packet_sequence_number; c_packet_record *m_next; c_event_record *m_event_list; };
    c_packet_record *m_packet_list=nullptr;
    c_replication_event_manager *m_event_manager=nullptr;
    long m_view_index=0,m_events_pending=1,m_events_in_transit=0,m_packet_list_length=0;
    bool m_fatal_error=false;
    bool has_data_to_transmit() override;
    long terminator_required_bits() const override;
    long build_outgoing_requests(const void *,long,s_replication_outgoing_request *) override;
    void write_to_packet(LONG_PTR,long,const void *,long,c_bitstream *,long) override;
    void write_terminator_to_packet(long,c_bitstream *) override;
    ~c_replication_event_manager_view() {
        while(m_packet_list) {
            auto *record=m_packet_list;
            m_packet_list=record->m_next;
            std::free(record->m_event_list); // At most one event per test packet.
            std::free(record);
        }
    }
};
struct Telemetry { const void *get_telemetry_for_for_view() { return nullptr; } } telemetry;
struct c_replication_scheduler {
    c_replication_scheduler_client *m_clients[3]{};
    long m_client_terminator_bits[3]{},m_total_terminator_bits=0;
    Telemetry *m_telemetry_provider=&telemetry;
    void register_client(long,c_replication_scheduler_client *);
    bool has_data_to_transmit(bool *) const;
    bool write_to_packet(long,c_bitstream *,long,long);
};
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wunused-parameter"
#include "sender.inc"
#pragma clang diagnostic pop

struct Other : c_replication_scheduler_client {
    explicit Other(long terminator) : terminator(terminator) {}
    const long terminator;
    long bits=0,priority=65536;
    bool has_data_to_transmit() override { return bits>0; }
    long terminator_required_bits() const override { return terminator; }
    long build_outgoing_requests(const void *,long n,s_replication_outgoing_request *r) override {
        assert(n>0);
        r->fixed_point_priority=priority;
        r->minimum_bits_required=bits;
        r->request_identifier=0;
        r->client_index=short(m_client_index);
        r->request_type=-1;
        return 1;
    }
    void write_to_packet(LONG_PTR,long,const void *,long,c_bitstream *s,long) override {
        s->used+=bits;
        bits=0;
    }
    void write_terminator_to_packet(long,c_bitstream *s) override { s->used+=terminator_required_bits(); }
};

// Apply a chosen amount of pressure on the first opportunity only.
// An unrelated control-sized request and all terminators stay in both packets.
int probe(int launch_tick,int fps,bool stream,bool hint,bool aim,int leave=-1,bool lower=false) {
    assert(fps==60 || fps==120);
    c_network_channel channel;
    c_network_observer observer;
    auto &peer=observer.peer;
    peer.stream.active=stream;
    peer.stream.current_packet_rate=observer.packet_rate_get_maximum_given_bandwidth_bps(
        peer.stream.current_bandwidth_bps,true,false);
    s_simulation_weapon_fire_event_data data{};
    data.predicted_impact_target_count=data.predicted_projectile_fire_data_count=hint;
    data.predicted_projectile_fire_data[0].impact_data_valid=hint;
    if(aim) data.predicted_aim_assist.entity_index=101;
    c_replication_outgoing_event event;
    event.m_payload_data=&data;
    c_simulation_event_handler handler;
    c_replication_event_manager manager{&handler,&event};
    c_replication_event_manager_view view;
    view.m_event_manager=&manager;
    Other competing(3),control(1);
    if(lower) competing.priority=1;
    c_replication_scheduler scheduler;
    scheduler.register_client(0,&view);
    scheduler.register_client(1,&competing);
    scheduler.register_client(2,&control);
    assert(scheduler.m_total_terminator_bits==5);
    int first=-1;
    int committed_bits=hint ? 139 : 70;
    if(aim) committed_bits+=25;
    long sequence=0;
    for(int t=0;t<(launch_tick+4)*tick;t+=1000*ms/fps) {
        now=10000+t/ms;
        bool due=t>=launch_tick*tick;
        if(t%tick==0) control.bits=196;
        if(t==launch_tick*tick) event.m_timestamp=long(now);
        bool urgent=false,sequenced,fill;
        bool pending=due ? scheduler.has_data_to_transmit(&urgent) : control.has_data_to_transmit();
        long game,voice;
        if(!observer.channel_should_send_packet(&channel,pending,false,urgent,
                                            &sequenced,&fill,&game,&voice,0,nullptr)) continue;
        ++sequence;
        if(!due) {
            control.bits=0;
            continue;
        }
        assert(urgent && sequenced && voice==0);
        c_bitstream packet;
        packet.set_data(nullptr,game);
        constexpr long reserve=96; // Synthetic channel overhead, outside scheduler.
        long budget=packet.capacity-reserve-scheduler.m_total_terminator_bits;
        if(first==-1) {
            first=t;
            if(fps==120 && stream && launch_tick==25)
                assert(game==224 && budget-control.bits==1495);
            s_replication_outgoing_request request{};
            assert(view.build_outgoing_requests(nullptr,1,&request)==1);
            assert(request.minimum_bits_required==(hint ? 113 : 68));
            if(leave>=0) {
                competing.bits=budget-control.bits-leave;
                assert(competing.bits>0);
            }
        }
        long traffic=competing.bits+control.bits;
        bool overflow=scheduler.write_to_packet(sequence,&packet,5,reserve);
        assert(packet.get_space_left_in_bits()>=reserve);
        long written=packet.used-5-(traffic-competing.bits-control.bits);
        if(view.has_data_to_transmit()) {
            assert(t==first && leave>=0 && !lower && leave<committed_bits);
            assert(!written && !view.m_events_in_transit && !event.m_pending_acknowledgement_mask);
            bool skipped=leave<(hint ? 113 : 68);
            assert(overflow==skipped && handler.attempts==!skipped);
            continue;
        }
        assert(written==committed_bits && event.m_pending_acknowledgement_mask==1);
        assert(view.m_events_in_transit==1 && view.m_packet_list->m_packet_sequence_number==sequence);
        assert(view.m_packet_list->m_event_list->m_event==&event);
        if(lower) assert(overflow && competing.bits>0);
        int wait=t-launch_tick*tick;
        if(leave>=0)
            std::printf("tick %d hint %d aim %d remaining %d competing %s first_ms %.2f written_ms %.2f attempts %d bits %ld\n",
                        launch_tick,hint,aim,leave,lower ? "lower" : "higher",double(first-launch_tick*tick)/ms,
                        double(wait)/ms,handler.attempts,written);
        return wait;
    }
    std::abort();
}

// A clock-only counterfactual with enough space. Compare an exact 30 Hz
// deadline at each possible frame offset with the measured gate schedule.
// Keep the absolute delay as well as the intervals between applications.
void compare_slots(int fps) {
    auto existing=opportunities(fps,true,false);
    int frame=1000*ms/fps,frames=tick/frame;
    int total=0;
    for(int i=0;i<99;++i) total+=existing[i];
    std::printf("%d FPS stream mean gate wait over 99 ticks %.2f ms\n",fps,double(total)/(99*ms));
    for(int offset=0;offset<tick;offset+=frame) {
        Times waits{};
        for(int i=0;i<3;++i) {
            int generated=(21+2*i)*tick;
            int slot=(generated-offset+tick-1)/tick;
            waits[i]=slot*tick+offset-generated;
            assert(waits[i]==offset);
        }
        auto applied=host_ticks(waits,25);
        assert(applied[0]==(offset>5*ms) && applied[1]-applied[0]==2 && applied[2]-applied[1]==2);
        std::printf("exact 30 Hz, offset %d of %d frames: wait %.2f ms, host %d/%d/%d\n",
                    offset/frame,frames,double(waits[0])/ms,applied[0],applied[1],applied[2]);
    }
}
}

#ifndef BR_DELIVERY
int main() {
    using sender::probe;
    for(int fps:{60,120}) for(bool stream:{false,true}) {
        const int start=fps==60 ? 46 : 21;
        auto reference=burst(opportunities(fps,stream,false),start);
        Times waits{};
        for(int i=0;i<3;++i) waits[i]=probe(start+2*i,fps,stream,true,true);
        assert(waits==reference);
        std::printf("%d FPS ",fps);
        check(stream ? "stream with control" : "tick data with control",waits,25,-1,
              stream ? Times{0,2,5} : Times{0,2,4});
    }
    for(bool hint:{false,true}) for(bool aim:{false,true}) {
        int bits=(hint ? 139 : 70)+(aim ? 25 : 0);
        for(int left:{(hint ? 113 : 68)-1,bits-1,bits}) {
            int delay=probe(25,120,true,hint,aim,left);
            assert(delay==(left<bits ? 1050 : 450));
        }
    }
    assert(probe(25,120,true,true,true,120,true)==25*ms);
    assert(probe(25,120,true,false,false,120)==25*ms);
    int delayed=probe(25,120,true,true,false,120);
    check("stream crowded final",{0,0,delayed},25,-1,{0,2,6});
    // Earlier in the same stream, the gate alone admits every round on time.
    Times baseline{};
    for(int i=0;i<3;++i) baseline[i]=probe(19+2*i,120,true,true,false);
    assert((baseline==Times{0,0,0}));
    check("earlier burst",baseline,25,-1,{0,2,4});
    baseline[2]=probe(23,120,true,true,false,120);
    assert(baseline[2]==tick);
    check("earlier crowded final",baseline,25,-1,{0,2,5});
    sender::compare_slots(60);
    sender::compare_slots(120);
}
#endif
