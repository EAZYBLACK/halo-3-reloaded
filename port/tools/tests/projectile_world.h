// Synthetic object storage and the small subset of tag fields used by the cases.
// No packed engine layouts are required. The real projectile flag numbers are shared.
#include "items/projectile_flags.h"
#include <cassert>
#include <cmath>
#include <cfloat>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#include <cstddef>

constexpr long NONE=-1, round_id=1, shooter=2, target=3, other=4;
constexpr int _game_simulation_distributed_client=4, _game_simulation_synchronous_client=2;
constexpr int _object_mask_projectile=8, _object_mask_all=-1, _object_wholly_under_media_bit=3;
constexpr int _object_was_in_local_physics_bit=1, _object_in_local_physics_bit=2, _object_deleted_when_deactivated_bit=0;
constexpr float k_projectiles_arc_epsilon=.0001f, k_projectiles_fat_test_maximum_fraction=FLT_MAX;
constexpr float k_projectiles_collision_minimum_effect_velocity=.25f, k_projectiles_collision_resting_normal=.3f;
constexpr float projectiles_translate_minimum_ground_normal=.3f, projectiles_ballistic_minimum_time=.001f;
#ifndef _MSC_VER
#define __assume(x) assert(x)
#endif
#ifndef _WIN32
unsigned long _rotl(unsigned long n,int bits) {
    unsigned int v=static_cast<unsigned int>(n);
    return bits ? (v<<bits)|(v>>(32-bits)) : v;
}
#endif
#define FLAG(n) (1ul<<(n))
#define TEST_BIT(v,n) (((v)&FLAG(n))!=0)
#define PIN(x,a,b) projectiles_pin(x,a,b)
float projectiles_min(float a,float b) { return a<b ? a : b; }
float projectiles_max(float a,float b) { return a>b ? a : b; }
float projectiles_pin(float v,float a,float b) { return projectiles_min(projectiles_max(v,a),b); }
struct bits {
    unsigned long m_storage;
    bool test(int i) const { return TEST_BIT(m_storage,i); }
    void set(int i,bool on) { if (on) m_storage|=FLAG(i); else m_storage&=~FLAG(i); }
    void clear() { m_storage=0; }
    operator unsigned long() const { return m_storage; }
};
void projectiles_old_flags_set(bits *v,int i,bool on) { v->set(i,on); }
struct real_point3d { float x,y,z; };
struct real_vector3d { float i,j,k; };
struct real_matrix4x3 { real_vector3d forward,left,up; real_point3d position; float scale; };
static_assert(sizeof(real_matrix4x3)==52);
struct real_plane3d { union { real_vector3d n,normal; }; };
real_matrix4x3 k_real_math_identity_matrix_storage{{1,0,0},{0,1,0},{0,0,1},{},1};
auto global_identity4x3=&k_real_math_identity_matrix_storage;
real_point3d origin{}, *global_origin3d=&origin;
real_vector3d zero{}, down{0,0,-1}, *global_down3d=&down, *global_zero_vector3d=&zero, *global_up3d=&global_identity4x3->up;
const real_vector3d k_projectiles_grenade_test_directions[]={{0,0,-1}};
float dot_product3d(const real_vector3d *a,const real_vector3d *b) { return a->i*b->i+a->j*b->j+a->k*b->k; }
float magnitude_squared3d(const real_vector3d *v) { return dot_product3d(v,v); }
float square_root(float x) { return std::sqrt(x); }
void scale_vector3d(const real_vector3d *a,float s,real_vector3d *r) { *r={a->i*s,a->j*s,a->k*s}; }
float normalize3d(real_vector3d *v) {
    float m=square_root(magnitude_squared3d(v));
    if (m<.0001f) return 0;
    scale_vector3d(v,1/m,v);
    return m;
}
void normalize3d_with_default(real_vector3d *v,const real_vector3d *fallback) { if (!normalize3d(v)) *v=*fallback; }
real_vector3d *cross_product3d(const real_vector3d *a,const real_vector3d *b,real_vector3d *r) {
    *r={a->j*b->k-a->k*b->j,a->k*b->i-a->i*b->k,a->i*b->j-a->j*b->i};
    return r;
}
real_vector3d *perpendicular3d(const real_vector3d *v, real_vector3d *r) {
    return cross_product3d(v,std::fabs(v->k)<.9f ? global_up3d : &global_identity4x3->left,r);
}
void subtract_vectors3d(const real_vector3d *a,const real_vector3d *b,real_vector3d *r) { *r={a->i-b->i,a->j-b->j,a->k-b->k}; }
void add_vectors3d(const real_vector3d *a,const real_vector3d *b,real_vector3d *r) { *r={a->i+b->i,a->j+b->j,a->k+b->k}; }
real_vector3d *vector_from_points3d(const real_point3d *a,const real_point3d *b,real_vector3d *r) { *r={b->x-a->x,b->y-a->y,b->z-a->z}; return r; }
void add_points3d(const real_point3d *a,const real_point3d *b,real_point3d *r) { *r={a->x+b->x,a->y+b->y,a->z+b->z}; }
void scale_point3d(const real_point3d *a,float s,real_point3d *r) { *r={a->x*s,a->y*s,a->z*s}; }
void point_from_line3d(const real_point3d *a,const real_vector3d *b,float s,real_point3d *r) {
    *r={a->x+s*b->i,a->y+s*b->j,a->z+s*b->k};
}
void point_from_line3d(const real_vector3d *a,const real_vector3d *b,float s,real_vector3d *r) {
    *r={a->i+s*b->i,a->j+s*b->j,a->k+s*b->k};
}
void component_vectors_from_normal3d(const real_vector3d *v,const real_vector3d *n,real_vector3d *a,real_vector3d *b) {
    scale_vector3d(n,dot_product3d(v,n),a);
    subtract_vectors3d(v,a,b);
}
void rotate_vector_about_axis(real_vector3d *v,const real_vector3d *axis,float s,float c) {
    real_vector3d cross;
    cross_product3d(axis,v,&cross);
    float d=dot_product3d(axis,v)*(1-c);
    scale_vector3d(v,c,v);
    point_from_line3d(v,&cross,s,v);
    point_from_line3d(v,axis,d,v);
}
float angle_between_vectors3d(const real_vector3d *a,const real_vector3d *b) {
    return std::acos(PIN(dot_product3d(a,b),-1.f,1.f));
}

struct s_location { long id; };
struct s_damage_owner { long damage_owner_object_index, damage_owner_player_index, damage_owner_team_index; };
class c_global_material_type {
public:
    long m_index;
    bool operator==(c_global_material_type b) const { return m_index==b.m_index; }
};
const c_global_material_type k_global_material_type_invalid{NONE};
struct s_global_material_definition { c_global_material_type parent_type; };
struct tag_ref { long index; };
struct block { long count; void *address; };
struct s_projectile_conical_projection_definition { long yaw_count, pitch_count; float spread,distribution_exponent; };
struct s_projectile_material_response_definition {
    c_global_material_type material_type;
    short default_response, possible_response, scale_effects_by;
    long possible_response_flags;
    float possible_response_chance_fraction, penetration_initial_friction, reflection_perpendicular_friction, reflection_parallel_friction, velocity_noise, angle_noise;
    struct { float lower, upper; } possible_response_angle, possible_response_velocity;
} default_projectile_material_response;
struct projectile_definition {
    unsigned long targeting_flags, damage_reporting_type;
    unsigned char reporting_type;
    short detonation_timer_mode, super_detonation_projectile_count;
    long impact_noise, detonation_noise;
    float boarding_detonation_time,super_detonation_time;
    float collision_radius, detonation_minimum_velocity, initial_velocity_end_distance, runtime_oo_acceleration_distance, initial_velocity, final_velocity, bounce_detonation_maximum_range;
    float air_gravity_scale, water_gravity_scale, detonation_maximum_range, detonation_maximum_time, detonation_minimum_time;
    float arming_time, guided_angular_velocity_lower_bound, guided_angular_velocity_upper_bound, guided_angular_velocity_at_rest;
    float air_maximum_damage_distance, water_maximum_damage_distance, danger_radius, material_effect_radius;
    block material_responses, brute_grenade, fire_bomb_grenade, conical_projection;
    tag_ref impact_damage, attached_detonation_damage, boarding_attached_detonation_damage, super_attached_detonation_damage;
    tag_ref detonation_damage, boarding_detonation_damage, super_detonation_damage;
    tag_ref stationary_impact_effect, object_impact_effect, detonation_sound, detonation_timer_started, flyby_sound;
    tag_ref ground_detonation_effect, airborne_detonation_effect, super_detonation_effect;
};
struct _object_definition { tag_ref model; unsigned long flags; };
struct s_model_definition { block damage_info; };
struct s_model_damage_info { c_global_material_type runtime_global_shield_material_type; unsigned long flags; };
struct s_projectile_targeting_data { long object_index,model_target_index; };
struct object_datum {
    long havok_component_index;
    long definition_index, parent, parent_node_index, object_type, gamestate_index;
    long first_child_object_index, next_object_index, node_matrices_offset, local_physics_space_object_index;
    float shield_vitality, body_vitality;
    s_damage_owner damage_owner;
    real_point3d relative_position,bounding_sphere_center;
    real_vector3d angular_velocity,translational_velocity,forward,up;
    s_location location;
    union { bits m_object_flags; unsigned long object_flags; };
    union { bits m_physics_flags; unsigned long physics_flags; };
    bits flag_bits;
    unsigned long damage_flags, simulation_flags;
    struct { long player_index,team_index; } unit;
    struct { long on_ground_ticks; } vehicle;
    float bounding_sphere_radius;
    long melee_damage_unique_identifier,component_index,recycling_flags;
    real_matrix4x3 nodes[3];
};
struct s_projectile_object_datum : object_datum {
    bits flags;
    signed char action;
    short time_of_flight_ticks, shot_id, consecutive_collision_counter;
    long secondary_ignore_object_index, ignore_object_index, weapon_index, simulation_collision_object_index, simulation_collision_object_node_index;
    s_projectile_targeting_data targeting_data;
    long object_index, model_target_index;
    c_global_material_type hit_global_material;
    real_vector3d rotation_axis,hit_normal;
    real_point3d simulation_collision_object_position, start_point;
    float damage_scale, maximum_damage_distance, odometer, bounce_odometer, thrust_odometer, velocity_scale;
    float detonation_timer,arming_time,arming_time_delta,detonation_timer_delta,super_detonation_check_timer,super_detonation_check_timer_delta;
    float guided_angular_velocity, last_thrust_speed,rotation_sine,rotation_cosine;
};
using unit_datum=s_projectile_object_datum;
struct s_object_header { s_projectile_object_datum *datum; long object_type; };
struct object_placement_data { long creator_object_index,creator_player_index; real_point3d position; };
struct s_water_physics_test_sphere_result { c_global_material_type material_type; };
struct s_collision_test_flags { unsigned long object_flags,collision_flags; };
constexpr s_collision_test_flags _collision_test_for_projectiles_flags{1,0}, _collision_test_for_projectiles_fat_flags{2,0};
struct collision_result {
    long type, object_index, node_index, material_index, region_index, flags, structure_bsp_index;
    long instanced_geometry_instance_index,breakable_surface_set_index,breakable_surface_index,surface_index,bsp_reference;
    float fraction;
    real_point3d point;
    real_plane3d plane;
    s_location location;
    c_global_material_type global_material_type;
};
using translate_collision_result=collision_result;
using detonate_collision_result=collision_result;
struct c_aoe_damage_batchifier {
    float m_flush_batch_search_radius;
    bool get_closest_instance(...) const { std::abort(); }
};
struct s_damage_data {
    long definition_index;
    long flags,shot_id,area_of_effect_spike_object,damage_creating_object_index,melee_damage_unique_identifier;
    bool area_of_effect_spike,area_of_effect_emp;
    c_aoe_damage_batchifier *optional_batchifier;
    real_vector3d aoe_force_direction,area_of_effect_forward;
    float area_of_effect_intensity,area_of_effect_distance;
    unsigned char damage_reporting_info;
    union { float scales[3]; struct { float scale,shake_scale,multiplier; }; };
    float material_effect_scale;
    union { s_damage_owner damage_owner,owner_data; };
    real_point3d origin,epicenter;
    real_vector3d direction;
    s_location location;
    c_global_material_type global_material_type;
    const s_projectile_material_response_definition *material_response;
};

// A scene is a list of small patches perpendicular to X. Only the collision
// service is replaced. The TU chooses the test vectors and resolves the hits.
struct Patch {
    float x,y,z,radius;
    long object,material;
    bool breakable=false;
    real_vector3d normal={-1,0,0};
};
struct Request {
    s_damage_data data;
    long target,node,region,material;
    real_vector3d normal;
};
struct Scene {
    s_projectile_object_datum objects[12];
    s_object_header headers[12];
    projectile_definition definition;
    s_projectile_material_response_definition responses[8];
    s_global_material_definition materials[8];
    _object_definition object_def;
    s_model_definition model;
    s_model_damage_info shield;
    Patch patches[16];
    Request direct[24], area[24], surface[24];
    long requests, moves;
    long count, rays, offset_rays, hits, areas, surfaces, deletes, hides, attaches, events, widgets;
    long last_effect, last_ignored, last_self, last_flags, contact_count, emissions;
    bool predicted, water, mover, use_physics, resolve_blast;
    float roll, multiplier;
    unsigned long cone_seed;
} scene;
auto &p=scene.objects[round_id];
auto &def=scene.definition;
auto &response=scene.responses[0];
struct { s_object_header *data; } headers{scene.headers}, *object_header_data=&headers;
struct game_globals_storage { struct { long game_simulation,game_mode,campaign_difficulty; } options; } game, *game_globals=&game;
struct { long time,rate; } clock_data, *game_time_globals=&clock_data;
struct { bool ai_initialized_for_map; } ai{}, *ai_globals=&ai;
long global_projectile_last_damaged_ultimate_parent_index=NONE;
long datum_index_to_absolute_index(long i) { assert(i>=0 && i<12); return i; }
#define DATUM_INDEX_TO_ABSOLUTE_INDEX datum_index_to_absolute_index
auto object_get_and_verify_type(long i,long) { return &scene.objects[datum_index_to_absolute_index(i)]; }
auto object_try_and_get_and_verify_type(long i,unsigned long) { return i==NONE ? nullptr : object_get_and_verify_type(i,0); }
void *tag_get(long,long id) {
    if (id==10) return &def;
    if (id==11) return &scene.object_def;
    if (id==12) return &scene.model;
    std::abort();
}
void *projectile_tag_block_element(const block *b,long i,long size) {
    assert(i>=0 && i<b->count);
    if (size==64) return &static_cast<s_projectile_material_response_definition *>(b->address)[i];
    assert(size==256 && i==0);
    return b->address;
}
s_global_material_definition *projectile_global_get_material(c_global_material_type m) {
    return m.m_index>=0 && m.m_index<8 ? &scene.materials[m.m_index] : nullptr;
}
auto global_material_resolve_underwater_material_proxy(c_global_material_type m,const real_point3d *) { return m; }
auto unit_override_damage_info_material_type(long,c_global_material_type m) { return m; }
float game_tick_length() { return 1.f/clock_data.rate; }
float game_seconds_to_ticks_real(float s) { return s*clock_data.rate; }
float global_gravity_get() { return 10; }
float game_difficulty_get_value(long) { return 1; }
float projectile_definition_get_velocity_multiplier(long) { return scene.multiplier; }
bool water_physics_test_sphere(...) { return scene.water; }
bool simulation_query_object_is_predicted(long) { return scene.predicted; }
real_matrix4x3 *object_get_world_matrix(long,real_matrix4x3 *m) { *m=*global_identity4x3; return m; }
void object_get_origin(long i,real_point3d *q) { *q=scene.objects[i].relative_position; }
void object_get_location(long i,s_location *l) { *l=scene.objects[i].location; }
void object_get_orientation(long i,real_vector3d *f,real_vector3d *u) {
    if (f) *f=scene.objects[i].forward;
    if (u) *u=scene.objects[i].up;
}
void object_set_position_direct(long i,const real_point3d *pos,const real_vector3d *f,const real_vector3d *u,const s_location *,bool) {
    auto &o=scene.objects[i];
    if (pos) o.relative_position=*pos;
    if (f) o.forward=*f;
    if (u) o.up=*u;
}
void object_set_velocities(long i,const real_vector3d *v,const real_vector3d *) { scene.objects[i].translational_velocity=*v; }
void object_set_at_rest(long i,bool rest) { scene.objects[i].flags.set(_projectile_at_rest_on_early_mover_object_bit,rest); }
void object_detach(long i) { scene.objects[i].parent=NONE; }
void object_delete(long i) { assert(i==round_id); ++scene.deletes; }
void object_set_hidden(long i,bool hidden) { assert(i==round_id && hidden); ++scene.hides; }
void projectile_get_target_point(long,real_point3d *q) { *q=scene.objects[p.object_index].relative_position; }
bool collision_test_vector(s_collision_test_flags flags,bool,const real_point3d *from,const real_vector3d *delta,
                           long first,long second,long self,collision_result *hit) {
    assert(++scene.rays<160);
    scene.offset_rays+=flags.object_flags==2;
    scene.last_ignored=second;
    scene.last_self=self;
    scene.last_flags=flags.object_flags;
    *hit={};
    point_from_line3d(from,delta,1,&hit->point);
    hit->object_index=NONE;
    hit->location={9};
    if (delta->i==0) return false;
    float nearest=2;
    for (int i=0; i<scene.count; ++i) {
        auto &s=scene.patches[i];
        if (s.object!=NONE && (s.object==first || s.object==second || s.object==self)) continue;
        float t=(s.x-from->x)/delta->i;
        if (t<=.000001f || t>1 || t>=nearest) continue;
        real_point3d q;
        point_from_line3d(from,delta,t,&q);
        if (std::fabs(q.y-s.y)>s.radius || std::fabs(q.z-s.z)>s.radius) continue;
        nearest=t;
        hit->fraction=t;
        hit->point=q;
        hit->plane.n=s.normal;
        hit->type=s.object==NONE ? 1 : 4;
        hit->object_index=s.object;
        hit->node_index=2;
        hit->region_index=3;
        hit->material_index=4;
        hit->global_material_type={s.material};
        hit->flags=s.breakable ? 8 : 0;
    }
    return nearest<=1;
}

void damage_data_new(s_damage_data *d,long index) {
    *d={};
    d->definition_index=index;
    d->global_material_type={NONE};
    d->area_of_effect_spike_object=d->damage_creating_object_index=NONE;
    d->scales[0]=d->scales[1]=d->scales[2]=1;
}
void object_cause_damage(s_damage_data *data,long i,long node,long region,long material,const real_vector3d *normal) {
    assert(scene.hits<24);
    scene.direct[scene.hits++]={*data,i,node,region,material,normal ? *normal : zero};
}
namespace blast { long area_of_effect_cause_damage(s_damage_data *,long,long); }
void area_of_effect_cause_damage(s_damage_data *data,long i,long ignore) {
    assert(scene.areas<24);
    scene.area[scene.areas++]={*data,i,NONE,NONE,NONE,{}};
    if (scene.resolve_blast) blast::area_of_effect_cause_damage(data,i,ignore);
}
void breakable_surface_damage(long,long,long,long,s_damage_data *data,long) {
    assert(scene.surfaces<24);
    scene.surface[scene.surfaces++].data=*data;
}
auto object_header_get(long i) { return &scene.headers[datum_index_to_absolute_index(i)]; }
constexpr int _object_mask_biped=1, _simulation_event_type_projectile_supercombine_request=0;
struct s_projectile_supercombine_payload { long definition; };
struct { struct { float cancel_timer_milliseconds; } simulation_events[1]; } g_network_configuration;
struct { long player_input_user_mapping[12]; } mapping, *player_mapping_globals=&mapping;
long player_data;
void *datum_try_and_get(long,long i) { return i==7 ? &player_data : nullptr; }
void simulation_event_generate(...) { ++scene.requests; }
void object_attach_to_node(long parent,long i,short node) {
    auto &child=scene.objects[i];
    child.parent=parent;
    child.parent_node_index=node;
    child.next_object_index=scene.objects[parent].first_child_object_index;
    scene.objects[parent].first_child_object_index=i;
}
void matrix4x3_transpose_transform_normal(const real_matrix4x3 *m,const real_vector3d *a,real_vector3d *r) {
    *r={dot_product3d(&m->forward,a),dot_product3d(&m->left,a),dot_product3d(&m->up,a)};
}
void simulation_action_projectile_attached(...) { ++scene.attaches; }
void simulation_action_object_update(...) {}
void ai_handle_projectile_attach(...) {}
struct c_havok_component {
    void move_simple_shape_phantom(...) { std::abort(); }
    void update_phantoms_which_intersect_shape_phantom() { std::abort(); }
};
int g_havok_component_data;
template<class T> T *datum_get(int,long) { std::abort(); }
bool object_move_in_early_mover_local_space(long,real_vector3d *mover,real_vector3d *,bool physics) {
    ++scene.moves;
    scene.use_physics=physics;
    *mover={0,2,0};
    return scene.mover;
}
bool object_get_early_mover_local_space_velocity(...) { return false; }
void projectile_brute_grenade_update(...) {}
void widgets_new(long) { ++scene.widgets; }
unsigned long rng;
#define TLS_RANDOM_SEED (&rng)
unsigned long random_seed_next(unsigned long *seed) { return *seed=0x12340000; }
float projectiles_random_real() { return scene.roll; }
float _real_random_range(unsigned long *,float a,float b) { return a+(b-a)*scene.roll; }
void _distriubuite_vector_in_cone3d(unsigned long *seed,const char *,const char *,int,const real_vector3d *axis,
                                   long,long,long,long,float,float,float,real_vector3d *out) {
    ++scene.emissions;
    scene.cone_seed=*seed;
    *out=*axis;
}

enum e_effect_type { _material_effect_impact, _material_effect_fizzle, _material_effect_overpenetrate,
                     _material_effect_attach, _material_effect_bounce, _material_effect_ricochet };
enum { _effect_not_deterministic,_effect_deterministic,_string_id_global__forward };
struct s_effect_vector { real_vector3d forward; real_point3d position; long name; };
struct s_effect_creation_data {
    bits m_flags;
    float scale_a,scale_b;
    long effect_vector_count,damage_reporting_info;
    s_effect_vector *effect_vectors;
    collision_result *collision;
};
struct s_sound_location { real_point3d position; real_vector3d translational_velocity; };
struct s_projectile_sound_data { s_sound_location sound; s_location location; };
struct s_projectile_hit {};
struct translate_attachment {};
struct weapon_definition { long barrel_count; };
struct weapon_datum { long definition_index; struct { long effect_index; } barrels[2]; };
void projectile_get_effects_by_projectile(long,const real_point3d *,const projectile_definition *,e_effect_type type,
                                          c_global_material_type,bool,long *) {
    scene.last_effect=type;
    ++scene.contact_count;
}
void simulation_action_projectile_detonate(long,unsigned long flags,...) { ++scene.events; scene.last_flags=flags; }
translate_attachment *projectiles_translate_get_attachments(const object_datum *,long *count) { *count=0; return nullptr; }
long players_first_active_user() { return NONE; }
long players_next_active_user(long) { return NONE; }
bool projectile_create_water_effects(...) { return false; }
bool projectile_flyby_sound_try_new(...) { std::abort(); }
bool collision_test_line(...) { std::abort(); }
#define UNUSED_SERVICE(name) void name(...) {}
#define UNEXPECTED(name) void name(...) { std::abort(); }
UNUSED_SERVICE(build_common_effect_vectors)
UNUSED_SERVICE(effect_creation_data_initialize)
UNUSED_SERVICE(projectile_effect_new)
UNUSED_SERVICE(simulation_action_projectile_impact)
UNUSED_SERVICE(projectile_material_detonation_effect)
UNUSED_SERVICE(projectile_detonation_effect)
UNUSED_SERVICE(unit_notify_of_tracking_or_locking)
UNUSED_SERVICE(object_force_inside_bsp)
UNEXPECTED(projectile_orient_brute_grenade)
UNEXPECTED(_random_vector_in_cone3d)
UNEXPECTED(unattached_impulse_sound_new)
UNEXPECTED(projectiles_collision_sound_rotation)
UNEXPECTED(sound_location_set_forward)
UNEXPECTED(projectiles_translate_attachment_lens_flares)
UNEXPECTED(effect_ping_from_child_projectile)
UNEXPECTED(actor_handle_projectile_impact)
UNEXPECTED(ai_handle_spatial_effect)

// Keep the PC code compiled but leave its optional traces and entry correction off.
#define HITREG_TRACE(...) ((void)0)
#define PD_ADD(...) ((void)0)
#define PD_EVENT(...) ((void)0)
bool port_diag_enabled() { return false; }
namespace hit_registration {
constexpr unsigned long continuing_round=4;
bool can_check_entry(...) { return false; }
bool tracing(int) { return false; }
}
namespace hit_evidence {
bool port_hit_active(long) { return false; }
struct step { int kind,continuing,type,object,node,biped,region; float fraction,from[3],to[3]; };
struct damage { int target,node,region,material,removed; float shield0,shield1,body0,body1; };
struct finish { int predicted; };
UNEXPECTED(record)
}
