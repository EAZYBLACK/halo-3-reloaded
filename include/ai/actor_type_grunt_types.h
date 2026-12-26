#ifndef INCLUDE_AI_ACTOR_TYPE_GRUNT_TYPES_H
#define INCLUDE_AI_ACTOR_TYPE_GRUNT_TYPES_H

#include <stddef.h>
#include "ai/behavior.h"
#include "ai/ai_point3d.h"
#include "ai/sector_ref.h"
#include "ai/firing_position_ref.h"
#include "math/real_math_types.h"
#include "objects/cluster_reference.h"

// values of pursuit_location::type
enum
{
    _pursuit_location_target = 0,
    _pursuit_location_position
};

// Where a character is looking for someone it has lost sight of.
struct pursuit_location
{
    unsigned short type;
    s_cluster_reference static_cluster_ref;
    c_sector_ref sector_ref;
    c_ai_point3d position;
};

typedef char pursuit_location_size[(sizeof(pursuit_location) == 0x18) ? 1 : -1];
typedef char pursuit_location_cluster_offset[(offsetof(pursuit_location, static_cluster_ref) == 2) ? 1 : -1];
typedef char pursuit_location_sector_offset[(offsetof(pursuit_location, sector_ref) == 4) ? 1 : -1];
typedef char pursuit_location_position_offset[(offsetof(pursuit_location, position) == 8) ? 1 : -1];

struct joint_invitation_iterator { long actor_index; short invitation_index; short behavior_index; bool checking_clump; };

// values of participant_entry::status
enum
{
    _joint_actor_undecided = 0,
    _joint_actor_refused,
    _joint_actor_rejected,
    _joint_actor_accepted
};

struct participant_entry { long actor_index; unsigned short status; short joint_priority; float grade; };

struct joint_vehicle_flip_data {
    long vehicle_index;
    short num_ready;
    short num_required;
    real_vector3d target_direction;
    short current_position_index;
};

typedef char joint_vehicle_flip_size[(sizeof(joint_vehicle_flip_data) == 0x18) ? 1 : -1];

struct surprise_data { long target_object_index; };
struct joint_scared_by_leader_data { long scared_actor_index; long leader_actor_index; bool played_berserk; };
struct joint_formation_data { bool started; short formation_type; long point_ref; long point_ref_destination; };
struct coordinated_ambush_data { bool launch_attack; bool finished; };
struct joint_presearch_data { long start_time; short min_presearch_time; short max_presearch_time; long pref_index; bool vocalized_end; };
struct joint_huddle_data { firing_position_ref position; long initiator_index; unsigned short actor_type; };

// What the members of a group pursuit know about their target; each contributes the newest sighting.
struct pursuit_sync_data {
    bool finished;
    long object_index;
    long last_completion_test_time;
    short ticks;
    float position_time;
    struct pursuit_location pursuit_location;
    float orphan_time;
    real_vector3d orphan_vector;
};

typedef char joint_pursuit_sync_size[(sizeof(pursuit_sync_data) == 0x3c) ? 1 : -1];

// values of joint_formation_data::formation_type
enum
{
    _formation_type_1x_column = 0,
    _formation_type_2x_column,
    _formation_type_3x_column,
    _formation_type_4x_column,
    _formation_type_wall,
    _formation_type_wedge,
    k_formation_type_count
};

// values of joint_state_datum::status, c_joint_behavior_data::jstatus
enum
{
    _joint_status_pending = 0,
    _joint_status_started,
    _joint_status_finished,
    _joint_status_cancelled,
    k_joint_status_count
};

struct joint_state_datum {
    union { long header; struct { short identifier; short datum_padding; }; };
    participant_entry participants[10];
    short behavior_index;
    short num_members;
    // PC port: stores 0..3; bool folds status==3 into 1 under Clang !range !{0, 2}.
    signed char status;
    long joint_type;
    long clump_index;
    short pending_timer;
    union {
        joint_vehicle_flip_data vehicle_flip;
        surprise_data surprise;
        joint_formation_data formation;
        joint_scared_by_leader_data scared_by_leader;
        coordinated_ambush_data coordinated_ambush;
        pursuit_sync_data pursuit_sync;
        joint_presearch_data presearch;
        joint_huddle_data huddle;
    };
};

typedef char joint_state_datum_size[(sizeof(joint_state_datum) == 204) ? 1 : -1];
typedef char joint_state_participants_offset[(offsetof(joint_state_datum, participants) == 4) ? 1 : -1];
typedef char joint_state_count_offset[(offsetof(joint_state_datum, num_members) == 0x7e) ? 1 : -1];
typedef char joint_state_payload_offset[(offsetof(joint_state_datum, formation.started) == 0x90) ? 1 : -1];

typedef char joint_state_first_point_offset[(offsetof(joint_state_datum, formation.point_ref) == 0x94) ? 1 : -1];
typedef char joint_state_second_point_offset[(offsetof(joint_state_datum, formation.point_ref_destination) == 0x98) ? 1 : -1];

class c_flee_state_data : public c_behavior_state
{
public:
    firing_position_ref flee_firing_position_index;
    long flee_actor_index;
    short flee_ticks;
    short vocalization_ticks;
    short forced_flee_ticks;
    unsigned char flee_from_last_visible_location;
    bool find_new_flee_position;
    bool flee_firing_position_found_randomly;
    bool unable_to_flee;
    bool done_fleeing;
    bool initialized;
};

typedef char flee_state_size[(sizeof(c_flee_state_data) == 0x38) ? 1 : -1];
typedef char flee_state_position_offset[(offsetof(c_flee_state_data, flee_firing_position_index) == 0x24) ? 1 : -1];
typedef char flee_state_flee_actor_index_offset[(offsetof(c_flee_state_data, flee_actor_index) == 0x28) ? 1 : -1];
typedef char flee_state_exposure_offset[(offsetof(c_flee_state_data, forced_flee_ticks) == 0x30) ? 1 : -1];
typedef char flee_state_resolved_offset[(offsetof(c_flee_state_data, initialized) == 0x37) ? 1 : -1];

typedef char joint_state_pursuit_sync_ticks_offset[(offsetof(joint_state_datum, pursuit_sync.ticks) == 0x9c) ? 1 : -1];
typedef char joint_state_pursuit_sync_pursuit_location_offset[(offsetof(joint_state_datum, pursuit_sync.pursuit_location) == 0xa4) ? 1 : -1];
typedef char joint_state_pursuit_sync_orphan_vector_offset[(offsetof(joint_state_datum, pursuit_sync.orphan_vector) == 0xc0) ? 1 : -1];
typedef char joint_member_status_offset[(offsetof(participant_entry, status) == 4) ? 1 : -1];
typedef char joint_presearch_pref_index_offset[(offsetof(joint_state_datum, presearch.pref_index) == 0x98) ? 1 : -1];
typedef char joint_huddle_actor_type_offset[(offsetof(joint_state_datum, huddle.actor_type) == 0x98) ? 1 : -1];
typedef char joint_member_joint_priority_offset[(offsetof(participant_entry, joint_priority) == 0x6) ? 1 : -1];
typedef char joint_member_grade_offset[(offsetof(participant_entry, grade) == 0x8) ? 1 : -1];
typedef char joint_state_behavior_offset[(offsetof(joint_state_datum, behavior_index) == 0x7c) ? 1 : -1];
typedef char joint_state_joint_type_offset[(offsetof(joint_state_datum, joint_type) == 0x84) ? 1 : -1];
typedef char joint_state_clump_offset[(offsetof(joint_state_datum, clump_index) == 0x88) ? 1 : -1];
typedef char joint_state_pending_timer_offset[(offsetof(joint_state_datum, pending_timer) == 0x8c) ? 1 : -1];
typedef char joint_state_object_offset[(offsetof(joint_state_datum, surprise.target_object_index) == 0x90) ? 1 : -1];
typedef char joint_vehicle_flip_payload_offset[(offsetof(joint_state_datum, vehicle_flip) == 0x90) ? 1 : -1];
typedef char joint_vehicle_flip_target_direction_offset[(offsetof(joint_state_datum, vehicle_flip.target_direction) == 0x98) ? 1 : -1];
typedef char joint_vehicle_flip_current_position_index_offset[(offsetof(joint_state_datum, vehicle_flip.current_position_index) == 0xa4) ? 1 : -1];

#endif
