#ifndef AI_SWARMS_H
#define AI_SWARMS_H

#include <stddef.h>
#include "ai/cl_engine.h"

// Functions defined in tu/ailibxbox/swarms.cpp.

struct actor_position_data;
struct actor_starting_location_definition;
union real_point3d;
struct swarm_spawner_definition;

void __tls_set_g_scenario_kill_trigger_volumes_state_allocator(void *new_address);
void swarms_dispose_from_old_map();
void actor_detach_swarm(long actor_index);
void swarm_spawner_end(short spawner_index);
void swarm_spawners_handle_deleted_object(long deleted_object_index);
void swarm_spawners_update();
void swarm_delete(long swarm_index);
long swarm_perception_creature_from_swarm(long swarm_index, actor_position_data *sense_position, long existing_creature_index);
bool swarm_perception_find_sense_position(long swarm_index, const real_point3d *position, actor_position_data *sense_position);
void swarm_handle_creature_death(long creature_index, long damage_owner_object_index, short damage_category);
void swarm_freeze(long swarm_index);
short swarm_spawner_new(swarm_spawner_definition *spawner_def);
long swarm_create_creature(long swarm_index, long character_definition_index, long creature_definition_index,
    actor_starting_location_definition *starting_location, bool place_exactly, bool from_spawner);
void swarm_spawner_new_swarm(short spawner_index);
long swarm_place(long character_definition_index, actor_starting_location_definition *starting_location, short flags);
void ai_handle_creature_delete(long creature_index);
void swarm_creature_handle_action_finished(long creature_index, long, long);
void swarm_input_update(long swarm_index);
bool ai_swarm_creature_handle_attach(long creature_index, long impact_biped_index);
void swarm_update(long actor_index);
void __tls_set_g_swarm_spawners_allocator(void *new_address);

struct object_marker;
union real_vector3d;

extern "C" void actor_attach_swarm(long actor_index, long swarm_index);
bool swarm_remove_creature(long swarm_index, long creature_index, bool allow_creature_delete, bool allow_actor_delete);
bool swarm_creature_infect(long creature_index, long object_index, struct object_marker const * marker, union real_vector3d const * forward_ref);
bool swarm_spawner_starting_location_new(actor_starting_location_definition *starting_location, short spawner_index);
extern "C" void swarm_spawner_new_creature(short spawner_index);
void swarm_spawner_accelerate_creature(short spawner_index, long creature_index);
extern "C" void swarm_set_data_allocator(void);
extern "C" void swarm_set_spawner_allocator(void);
void swarm_creature_update(long actor_index, long creature_index);
bool swarm_target_get_info(short type, long index, long * object_index, union real_point3d * origin, union real_point3d * center);
// match: 0x541058: pointer __restrict qualifier prevents alias reload
extern "C" bool ai_allow_attachment(long biped_index, bool *__restrict allow_infection_ref);

struct creature_datum;
struct swarm_creature_iterator;
creature_datum *swarm_creature_iterator_next(swarm_creature_iterator *iterator);

#include "math/real_math_types.h"
#include "ai/ai_flocks.h"

// A swarm (0x34 bytes, TLS g_swarm_data / tls_swarm_data()).
struct swarm_datum {
    long identifier;
    long actor_index;
    real_point3d swarm_center;
    short member_count;
    short original_member_count;
    long first_swarm_creature_index;                      // the first creature; swarm_creature_state::next_swarm_creature_index links the rest
    short num_killed;                            // compared with character_swarm_properties::scatter_num_killed
    long last_kill_time;
    real_point3d anchor;
    char anchor_valid;
    bool connected_to_spawner;
};

// bits of swarm_creature_state::flags
enum
{
    _swarm_creature_attached_to_object_bit = 0
};

// A swarm creature's object header block (creature_datum::creature.ai_state_storage); March swarm_creature_update_timers.
struct swarm_creature_state {
    short flags;
    long actor_index;
    long swarm_index;
    long next_swarm_creature_index;
    long combat_target_prop_index;
    real_point3d position;
    long surface_index;
    short last_action;
    short action_ticks;
    s_atom_control obey;             // cs_helper, +0x28
    short attack_delay_ticks;
    long infection_target_pref_index;                          // the prop being infected (infect_get_impulse), NONE when free
    short infection_target_type;                         // actor_resurrect's resurrect_type when the infection completes
    bool centering;
    bool jump_targeted;                          // creature_move_update_jumping consumes it (swarm_creature_aim_jump)
    real_vector3d jump_velocity;                  // the velocity a requested jump launches with
    s_perlin_state perlin;
    real_vector3d desired_forward;
    real_vector3d desired_up;
    real_vector3d throttle;
    bool animation_request;
    char action_alignment[3];
    long animation_state_name;
    long animation_mode_name;
    short stuck_ticks;
    real_point3d stuck_point;
};

typedef char swarm_creature_animation_mode_name_offset[(offsetof(swarm_creature_state, animation_mode_name) == 0xac) ? 1 : -1];
typedef char swarm_creature_animation_state_name_offset[(offsetof(swarm_creature_state, animation_state_name) == 0xa8) ? 1 : -1];

typedef char swarm_datum_size[(sizeof(swarm_datum) == 0x34) ? 1 : -1];
typedef char swarm_creature_state_offset_prop_ref[(offsetof(swarm_creature_state, infection_target_pref_index) == 0x50) ? 1 : -1];
typedef char swarm_creature_state_offset_perlin[(offsetof(swarm_creature_state, perlin) == 0x64) ? 1 : -1];

typedef char swarm_creature_prop_offset[(offsetof(swarm_creature_state, combat_target_prop_index) == 0x10) ? 1 : -1];
typedef char swarm_creature_control_offset[(offsetof(swarm_creature_state, obey) == 0x28) ? 1 : -1];

typedef char swarm_creature_state_size[(sizeof(swarm_creature_state) == 0xc0) ? 1 : -1];
typedef char swarm_original_member_count_offset[(offsetof(swarm_datum, original_member_count) == 0x16) ? 1 : -1];
typedef char swarm_anchor_offset[(offsetof(swarm_datum, anchor) == 0x24) ? 1 : -1];
typedef char swarm_anchor_valid_offset[(offsetof(swarm_datum, anchor_valid) == 0x30) ? 1 : -1];
typedef char swarm_member_swarm_offset[(offsetof(swarm_creature_state, swarm_index) == 8) ? 1 : -1];
typedef char swarm_returning_offset[(offsetof(swarm_creature_state, centering) == 0x56) ? 1 : -1];

#include "memory/data.h"
#include "ai/ai_tls_data.h"
#include "ai/swarm_creature_iterator_types.h"

// Starts an iterator over the swarm's creatures.
static __forceinline void swarm_creature_iterator_new(long swarm_index, swarm_creature_iterator *iterator)
{
    swarm_datum *swarm = datum_get<swarm_datum>(g_swarm_data, swarm_index);
    iterator->creature_index = -1;
    iterator->next_creature_index = swarm->first_swarm_creature_index;
}

#endif // AI_SWARMS_H
