// Three small executables exchange predicted contacts, host rays and hit requests.
#include <iostream>
#include <iomanip>
#include <string>
#define BR_TIMING
#if defined(CHAIN_FLIGHT)
#include "br_trace_flight.cpp"

int main() {
    std::cout<<std::setprecision(9);
    int client,id,tick;
    float x,y,z,centre,edge;
    while(std::cin>>client>>id>>tick>>x>>y>>z>>centre>>edge) {
        shoot(30,id,x,y,z,client);
        clock_data.time+=tick;
        patch(5,target,0,centre,0,.2f);
        if(edge>0) patch(4,NONE,0,edge+.5f,0,.5f);
        first_sweep();
        if(client) {
            assert(p.flags.test(_projectile_collided_with_simulation_object_bit) && p.simulation_collision_object_index==target);
            assert(p.simulation_collision_object_node_index==2 && !scene.hits && near_value(p.simulation_collision_object_position.x,5));
            std::cout<<p.simulation_collision_object_position.y<<' '<<p.simulation_collision_object_position.z<<'\n';
        } else if(scene.hits) {
            auto &hit=scene.direct[0];
            auto &d=hit.data;
            assert(scene.hits==1 && hit.target==target && d.shot_id==id && near_value(d.epicenter.x,5));
            assert(d.damage_owner.damage_owner_player_index==1 && d.damage_owner.damage_owner_team_index==1 && d.flags==8);
            std::cout<<"target "<<d.scales[0]<<' '<<d.scales[1]<<' '<<d.scales[2]<<' '<<int(d.damage_reporting_info)<<'\n';
        } else {
            if(scene.contact_count) assert(edge>0 && near_value(p.relative_position.x,4));
            std::cout<<(scene.contact_count ? "cover" : "clear")<<" 0 0 0 0\n";
        }
    }
}
#elif defined(CHAIN_DAMAGE)
#define TRIGGER_TO_SCORE
#include "vitality.cpp"

int main() {
    int id,tick,report;
    float scale,shield,multiplier;
    std::string contact;
    while(std::cin>>id>>tick>>contact>>scale>>shield>>multiplier>>report) {
        if(id==701) reset();
        time_data.time=3001+tick;
        seen={};
        float before=victim.shield_vitality;
        if(contact=="target") {
            damage_data_new(&shot,0);
            shot.damage_owner.set(1,1,1);
            shot.shot_id=short(id);
            shot.flags=8;
            shot.scales[0]=scale;
            shot.scales[1]=shield;
            shot.scales[2]=multiplier;
            shot.damage_reporting_info=static_cast<unsigned char>(report);
            fire(10); // Fixed synthetic damage to measure eligibility, not BR balance.
            assert(seen.shots==1 && seen.shot_identifier==id);
        }
        float delta=before-victim.shield_vitality;
        assert((delta>0)==(contact=="target") && victim.body_vitality==1);
        std::cout<<delta*victim.maximum_shield_vitality<<'\n';
    }
}
#else
#include "br_trace.cpp"

namespace cutoff {
using capacity::s_simulation_queue_element;
using capacity::_simulation_queue_element_type_game_global_event;
struct c_simulation_queue : capacity::c_simulation_queue {
    void transfer_elements(c_simulation_queue *);
};
// Only game-global events take the bitstream branch. Never silently simulate one.
class c_bitstream {
public:
    long m_data_size_alignment,m_data_size_bytes;
    unsigned char *m_data,*m_data_max;
    void reset(int) { std::abort(); }
    long read_integer(const char *,int) { std::abort(); }
    bool error_occurred() { std::abort(); }
    void finish_reading() { std::abort(); }
};
#include "cutoff.inc"

// Queue markers stand in for three already decoded events. Quarter ticks
// order insertion and snapshot without claiming any measured arrival time.
void replay(const int (&at)[3],int sixth_snapshot,int origin) {
    c_simulation_queue pending{};
    pending.initialized=true;
    s_simulation_queue_element markers[3]{};
    int inserted=0,moved=0;
    for(int tick=1;tick<=7;++tick) {
        int snapshot=tick==6 ? sixth_snapshot : tick*4;
        while(inserted<3 && at[inserted]<snapshot) {
            auto &marker=markers[inserted++];
            marker.type=capacity::_simulation_queue_element_type_event;
            ++pending.m_allocated_count;
            pending.m_allocated_size+=sizeof(marker);
            pending.enqueue(&marker);
        }
        c_simulation_queue update{};
        update.initialized=true;
        simulation_world_build_move_queue(&update,&pending);
        for(auto *e=update.get_first_element();e;e=update.get_next_element(e)) {
            assert(moved<3 && e==&markers[moved]);
            ++moved;
            std::cout<<tick-origin;
        }
    }
    assert(moved==3 && !pending.queued_count() && !pending.m_allocated_size);
    std::cout<<'\n';
}
}

int main(int argc,char **argv) {
    if(argc==2 && std::string(argv[1])=="--cutoff") {
        cutoff::replay({7,15,23},24,2); // regular insertion, regular snapshot
        cutoff::replay({7,15,21},24,2); // earlier insertion in the same window
        cutoff::replay({7,15,25},24,2); // later insertion misses the snapshot
        cutoff::replay({7,15,23},22,2); // earlier snapshot misses a regular insertion
        return 0;
    }
    if(argc==2 && std::string(argv[1])=="--snapshots") {
        // A poll precedes the snapshot on the same frame. replay uses strict
        // ordering, so label a just-inserted marker one substep earlier.
        int a,b,c;
        while(std::cin>>a>>b>>c) {
            assert(a>=0 && a<b && b<c && c<=28);
            cutoff::replay({a-1,b-1,c-1},24,0);
        }
        return 0;
    }
    fire::Profile profile;
    assert(profile.read());
    auto client=fire::local(profile,30,false,false);
    std::cout<<std::setprecision(9);
    if(argc==2 && std::string(argv[1])=="--reports") {
        // local() ends with a motion-channel control. Restore the BR definition.
        fire::start(profile,30,4);
        // The predicted sweep must have recorded a target for all three.
        for(auto &s:client.shots) {
            auto r=s.event;
            r.count=1;
            r.results[0]={0,true,3,0,{},false,0};
            r.enqueue();
            const auto &e=events::seen.event;
            assert(!r.local && e.predicted_impact_target_count==1 && e.predicted_projectile_fire_data_count==1);
            assert(e.predicted_projectile_fire_data[0].impact_data_valid && !e.predicted_projectile_fire_data[0].conical_data_valid);
            assert(!e.tracked_projectile_data_valid && e.predicted_aim_assist.entity_index==-1);
            std::cout<<r.tick<<' '<<e.predicted_impact_targets[0].impact_entity_index<<' '<<e.predicted_projectile_fire_data[0].impact_node_index<<'\n';
        }
        return 0;
    }
    for(auto &s:client.shots)
        std::cout<<s.ray.i<<' '<<s.ray.j<<' '<<s.ray.k<<'\n';

    int tick,hint,index=0,previous=0;
    float centre,y,z;
    while(std::cin>>tick>>hint>>centre>>y>>z) {
        if(index==0) {
            fire::start(profile,30,5);
            previous=0;
        }
        Request r=client.shots[index].event;
        assert(tick>previous && tick>r.tick);
        int idle=0;
        // Apply before the weapon update. step() increments time on entry,
        // so share the event tick with the first step after dispatch.
        for(int t=previous;t<tick;++t) {
            fire::step(0);
            ++idle;
        }
        assert(fire::b.current_error==0 && fire::b.state==0);
        if(hint) {
            r.count=1;
            r.results[0]={0,true,3,0,{},false,0};
        }
        r.enqueue();
        // Contact-centred synthetic node. At send time the patch is at y=0.
        events::target.nodes[0].dx=5;
        node_y=y+centre;
        node_z=z;
        ++fire::ticks.time;
        events::simulation_queue_event_apply(&events::element);
        --fire::ticks.time;
        assert(events::seen.checks==1 && events::seen.dispatches==1 && !events::PM_QUEUE_REJECTIONS);
        assert(fire::launch.updates==index+1 && fire::mag.rounds_loaded==35-index);
        assert(fire::launch.initial[index].shot_id==701+index);
        auto v=fire::launch.placements[index].forward;
        int used=events::seen.report.predicted_count;
        assert(used==hint);
        if(used) assert(std::fabs(5*v.j/v.i-node_y)<.00001f && std::fabs(5*v.k/v.i-node_z)<.00001f);
        std::cout<<v.i<<' '<<v.j<<' '<<v.k<<' '<<idle<<' '<<used<<' '<<fire::seed
                 <<' '<<fire::launch.cone_max*57.2957795f<<'\n';
        previous=tick;
        index=(index+1)%3;
    }
    assert(index==0);
}
#endif
