// Fly explosive rounds through the engine's projectile and area damage code over a collision mesh.
// Input comes from blast_replay.py on stdin. Players are capsules that follow the given positions.
#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif
#define collision_test_vector patch_collision_test_vector
#include "projectile_world.h"
#undef collision_test_vector
#include <algorithm>
#include <vector>
bool collision_test_vector(s_collision_test_flags,bool,const real_point3d *,const real_vector3d *,long,long,long,collision_result *);

// The patch scene has no physics bodies. Rename those services and supply capsules below.
#define object_get_center_of_mass patch_center_of_mass
#define calculate_closest_point_and_normal_on_havok_component patch_closest_point
#define c_havok_component patch_component
#define damage_component_get patch_component_get
#define c_havok_contact_point_iterator patch_contact_iterator
#include "projectile_blast.h"
#undef object_get_center_of_mass
#undef calculate_closest_point_and_normal_on_havok_component
#undef c_havok_component
#undef damage_component_get
#undef c_havok_contact_point_iterator

static float clampf(float v,float lo,float hi) { return v<lo ? lo : v>hi ? hi : v; }
// The scene header falls back to these without a mesh. This tool refuses to run without one.
static bool scene_ray(real_point3d,real_vector3d,float *,float *) { std::abort(); }
static float scene_body(real_point3d,float) { std::abort(); }
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wunused-function"
#include "../botsim/collision_scene.h"
#pragma clang diagnostic pop

struct Body { real_point3d feet; float height,radius; } body;
constexpr float shell=.0005f; // Keep a contact on the open side of the surface it touched.

struct Sample { int tick; real_point3d at; bool crouched; };
struct Track { int slot; float shield,health; std::vector<Sample> samples; };
static std::vector<Track> tracks;
static int struck=NONE;
constexpr int SHOOTER=99;
static float stand,crouch,girth;

static bool place(const Track &t,int tick,Body *out) {
    for (size_t i=0;i<t.samples.size();++i) {
        auto &b=t.samples[i];
        if (b.tick<tick) continue;
        auto &a=i ? t.samples[i-1] : b;
        if (b.tick-tick>3 || (i && b.tick-a.tick>4)) return false;
        float f=b.tick==a.tick ? 0.f : float(tick-a.tick)/float(b.tick-a.tick);
        *out={{a.at.x+(b.at.x-a.at.x)*f,a.at.y+(b.at.y-a.at.y)*f,a.at.z+(b.at.z-a.at.z)*f},b.crouched ? crouch : stand,girth};
        return true;
    }
    return false;
}
// Squared distance from a point to the capsule's inner line.
static float axis_distance(const Body &b,real_point3d q,real_point3d *closest) {
    float lo=b.feet.z+b.radius,hi=b.feet.z+b.height-b.radius;
    *closest={b.feet.x,b.feet.y,clampf(q.z,lo,std::max(lo,hi))};
    return collision_scene::length2(collision_scene::sub(q,*closest));
}

bool collision_test_vector(s_collision_test_flags flags,bool,const real_point3d *from,const real_vector3d *delta,
                           long,long,long,collision_result *hit) {
    *hit={};
    point_from_line3d(from,delta,1,&hit->point);
    hit->object_index=NONE;
    hit->location={9};
    float best=2,slope;
    if (collision_scene::ray(*from,*delta,&best,&slope)) {
        hit->type=1;
        hit->fraction=best;
        hit->plane.n={0,0,1};
        hit->global_material_type={0};
    }
    // Only the round's own sweeps look for players. The cover test asks about the map.
    if (flags.object_flags<=2) {
        float length=square_root(magnitude_squared3d(delta));
        for (auto &t : tracks) {
            Body b;
            // A round ignores the player who fired it. The blast does not.
            if (t.slot==SHOOTER || length<=0 || !place(t,int(clock_data.time),&b)) continue;
            for (float s=0;s<=length;s+=.02f) {
                float f=s/length;
                if (f>=best) break;
                real_point3d q,c;
                point_from_line3d(from,delta,f,&q);
                if (axis_distance(b,q,&c)>b.radius*b.radius) continue;
                best=f;
                struck=t.slot;
                hit->type=4;
                hit->object_index=target;
                hit->fraction=f;
                break;
            }
        }
    }
    if (best>1) return false;
    float length=square_root(magnitude_squared3d(delta));
    best=std::max(0.f,best-(length>0 ? shell/length : 0));
    point_from_line3d(from,delta,best,&hit->point);
    return true;
}

namespace blast {
void object_get_center_of_mass(long,real_point3d *q) { *q={body.feet.x,body.feet.y,body.feet.z+body.height*.5f}; }
bool calculate_closest_point_and_normal_on_havok_component(long,const real_point3d *from,real_point3d *closest,real_vector3d *normal) {
    float d=square_root(axis_distance(body,*from,closest));
    if (d<=body.radius) {
        *closest=*from;
        *normal=zero;
        return true;
    }
    vector_from_points3d(closest,from,normal);
    scale_vector3d(normal,1/d,normal);
    point_from_line3d(closest,normal,body.radius,closest);
    return true;
}
struct c_havok_component {
    bool calculate_physics_bounding_box(real_rectangle3d *r) { *r={body.feet.z,body.feet.z+body.height}; return true; }
} component;
void *damage_component_get(long) { return &component; }
struct c_havok_contact_point_iterator {
    c_havok_contact_point_iterator(long,bool) {}
    bool valid() const { return true; }
};
}

// Shield and health of the player being looked at, in the engine's own fractions. Rows from blast_replay.py give
// the full amounts and what the armour table lets through.
struct Vitals { float shield,health,lower,upper,spike,armour,full_shield,full_health; } vitals;
struct Unit {
    struct { long player_index; } unit;
    struct { float shield_vitality,body_vitality; unsigned damage_flags; } object;
} unit;
static const Unit *trace_unit(long,int) { return &unit; }
static void hurt_player(s_damage_data *data,long i,long node,long region,long material,const real_vector3d *normal) {
    object_cause_damage(data,i,node,region,material,normal);
    float amount=data->scale*vitals.upper+(1-data->scale)*vitals.lower;
    if (data->area_of_effect_spike) amount+=vitals.spike;
    amount*=data->multiplier*vitals.armour;
    float shield=std::min(amount,unit.object.shield_vitality*vitals.full_shield);
    unit.object.shield_vitality-=shield/vitals.full_shield;
    unit.object.body_vitality-=(amount-shield)/vitals.full_health;
    if (unit.object.body_vitality<=0) unit.object.damage_flags=4;
}
// Use the header as the game compiles it. Only its two services are stand-ins.
#define ITEMS_HIT_REGISTRATION_TRACE_H
#undef HITREG_TRACE
#define HITREG_TRACE(...) std::fprintf(stderr,"hitreg " __VA_ARGS__)
static bool tracing;
namespace hit_registration { static bool tracing(unsigned char) { return ::tracing; } }
#define unit_datum Unit
#define object_try_and_get_and_verify_type trace_unit
#define s_damage_effect_definition blast::s_damage_effect_definition
#include "objects/blast_trace.h"
#undef s_damage_effect_definition
#undef object_try_and_get_and_verify_type
#undef unit_datum
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wunused-parameter"
#define object_cause_damage hurt_player
#include "decisions.inc"
#undef object_cause_damage
#pragma clang diagnostic pop

static void reset() {
    scene=Scene{};
    blast::state.count=blast::state.lines=0;
    game.options={1,2,1};
    for (int i=0;i<12;++i) {
        auto &o=scene.objects[i];
        scene.headers[i]={&o,0};
        o.parent=o.parent_node_index=o.first_child_object_index=o.next_object_index=NONE;
        o.weapon_index=o.object_index=o.targeting_data.object_index=NONE;
        o.definition_index=11;
        o.unit.player_index=o.havok_component_index=o.component_index=NONE;
        o.node_matrices_offset=offsetof(object_datum,nodes);
        for (auto &node : o.nodes) node=*global_identity4x3;
        o.forward={1,0,0};
        o.up={0,0,1};
    }
    for (auto &m : scene.materials) m.parent_type={NONE};
    scene.object_def.model.index=NONE;
    scene.multiplier=1;
    scene.responses[0].material_type={0};
    def.material_responses={1,scene.responses}; // response 0: go off
    def.impact_damage=def.attached_detonation_damage=def.boarding_attached_detonation_damage=def.super_attached_detonation_damage={NONE};
    def.boarding_detonation_damage=def.super_detonation_damage={NONE};
    def.stationary_impact_effect=def.object_impact_effect=def.detonation_timer_started=def.flyby_sound={NONE};
    def.detonation_sound=def.airborne_detonation_effect=def.ground_detonation_effect=def.super_detonation_effect={NONE};
    def.detonation_damage={31};
    p.definition_index=10;
    p.object_type=scene.headers[round_id].object_type=_object_type_projectile;
    p.damage_owner={shooter,7,1};
    p.location={9};
    p.simulation_collision_object_index=NONE;
    scene.last_effect=NONE;
    global_projectile_last_damaged_ultimate_parent_index=NONE;
}

// Everything within reach of one explosion, one player at a time, in the engine's own order.
static void consequences(int tick,s_damage_data data,int direct) {
    if (tracing) blast_trace::explosion(&data,&blast::state.effect);
    for (auto &t : tracks) {
        if (!place(t,tick,&body)) continue;
        auto &o=scene.objects[target];
        o.relative_position={body.feet.x,body.feet.y,body.feet.z+body.height*.5f};
        o.bounding_sphere_radius=body.height*.5f;
        o.component_index=0;
        o.unit.player_index=5;
        o.melee_damage_unique_identifier=0;
        blast::state.lines=0;
        scene.hits=0;
        unit={{t.slot},{t.shield,t.health,0}};
        auto copy=data;
        copy.area_of_effect_spike_object=t.slot==direct ? target : NONE;
        blast::s_damage_best_choice best[3]={{NONE,0},{NONE,0},{NONE,0}};
        blast::area_of_effect_cause_damage_to_object(&copy,target,NONE,false,best);
        // The engine also visits players it only shakes, with a multiplier of zero.
        bool hurt=scene.hits>0 && scene.direct[0].data.multiplier>0;
        // Is any of the head or the feet in plain view of the blast?
        int seen=0;
        for (float z : {body.height-.05f,.05f}) {
            real_point3d q{body.feet.x,body.feet.y,body.feet.z+z};
            real_vector3d v;
            vector_from_points3d(&data.origin,&q,&v);
            seen=seen*2+!collision_scene::ray(data.origin,v,nullptr,nullptr);
        }
        std::printf(" %d %.4f %.4f %d %d %d %.5f %.5f",t.slot,copy.area_of_effect_distance,copy.area_of_effect_intensity,copy.area_of_effect_intensity>0 && !hurt,
                    int(hurt && copy.area_of_effect_spike),seen,unit.object.shield_vitality,unit.object.body_vitality);
    }
}

int main(int argc,char **) {
    tracing=argc>1;
    auto &e=blast::state.effect;
    unsigned long flight;
    float g1,g2,start,span,fall,range,slowest,round_radius;
    int kind;
    if (std::scanf("%d%f%f%f%f%f",&kind,&e.radius.lower,&e.radius.upper,&e.damage.area_of_effect_core_radius,&e.shake_radius,
                   &e.aoe_spike_radius)!=6) return 2;
    auto &m=vitals;
    if (std::scanf("%f%f%f%f%f%f",&m.lower,&m.upper,&m.spike,&m.armour,&m.full_shield,&m.full_health)!=6) return 2;
    if (std::scanf("%lx%f%f%f%f%f%f%f%f",&flight,&g1,&g2,&start,&span,&fall,&range,&slowest,&round_radius)!=9) return 2;
    if (std::scanf("%f%f%f",&stand,&crouch,&girth)!=3 || !collision_scene::read()) return 2;
    int id,tick,players;
    real_point3d eye;
    float yaw,pitch,push;
    while (std::scanf("%d%d%f%f%f%f%f%f%d",&id,&tick,&eye.x,&eye.y,&eye.z,&yaw,&pitch,&push,&players)==9) {
        tracks.assign(players,{});
        for (auto &t : tracks) {
            int n;
            if (std::scanf("%d%d%f%f",&t.slot,&n,&t.shield,&t.health)!=4) return 2;
            t.samples.resize(n);
            for (auto &s : t.samples) {
                int c;
                if (std::scanf("%d%f%f%f%d",&s.tick,&s.at.x,&s.at.y,&s.at.z,&c)!=5) return 2;
                s.crouched=c;
            }
        }
        reset();
        clock_data={tick,30};
        def.damage_reporting_type=kind;
        def.targeting_flags=flight;
        def.initial_velocity=g1;
        def.final_velocity=g2;
        def.initial_velocity_end_distance=start;
        def.runtime_oo_acceleration_distance=1/span;
        def.air_gravity_scale=fall;
        def.detonation_maximum_range=range;
        def.detonation_minimum_velocity=slowest;
        def.collision_radius=round_radius;
        p.forward={std::cos(yaw)*std::cos(pitch),std::sin(yaw)*std::cos(pitch),std::sin(pitch)};
        p.relative_position=eye;
        // weapon_barrel_create_projectiles starts the round with the shooter's own forward speed.
        scale_vector3d(&p.forward,push,&p.translational_velocity);
        struck=NONE;
        object_placement_data placement{shooter,7,eye};
        projectile_new(round_id,&placement,nullptr);
        bool distributed=false;
        unsigned short seed=0;
        projectile_initial_update(round_id,false,0,&distributed,&seed);
        while (!scene.areas && clock_data.time<tick+90) {
            ++clock_data.time;
            projectile_update(round_id);
        }
        std::printf("shot %d",id);
        if (scene.areas) {
            auto data=scene.area[0].data;
            std::printf(" %ld %d %.4f %.4f %.4f",clock_data.time-tick,struck,data.origin.x,data.origin.y,data.origin.z);
            consequences(int(clock_data.time),data,struck);
        }
        std::puts("");
    }
}
