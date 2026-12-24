#ifndef INCLUDE_AI_ACTOR_TYPE_GRUNT_TYPES_H
#define INCLUDE_AI_ACTOR_TYPE_GRUNT_TYPES_H

#include <stddef.h>
#include "ai/behavior.h"
#include "ai/ai_point3d.h"
#include "ai/sector_ref.h"
#include "ai/firing_position_ref.h"
#include "math/real_math_types.h"
#include "objects/cluster_reference.h"

struct s_pursuit_position
{
    unsigned short type;
    union
    {
        unsigned short cluster_ref_value;
        s_cluster_reference static_cluster_ref;
        struct { unsigned char bsp_index, cluster_index; };
    };
    c_sector_ref sector;
    c_ai_point3d position;
};

typedef char pursuit_position_size[(sizeof(s_pursuit_position) == 0x18) ? 1 : -1];
typedef char pursuit_position_sector_offset[(offsetof(s_pursuit_position, sector) == 4) ? 1 : -1];
typedef char pursuit_position_point_offset[(offsetof(s_pursuit_position, position) == 8) ? 1 : -1];

struct joint_invitation_iterator { long actor_index; short index; short behavior_index; bool checking_clump; };

struct joint_member { long actor_index; unsigned short status; short joint_priority; float grade; };

struct joint_vehicle_flip_data {
    long vehicle_index;
    short num_ready;
    short num_required;
    real_vector3d target_direction;
    short current_position_index;
};

typedef char joint_vehicle_flip_size[(sizeof(joint_vehicle_flip_data) == 0x18) ? 1 : -1];

struct joint_state_datum {
    union { long header; struct { short identifier; short datum_padding; }; };
    union { joint_member members[10]; joint_member participants[10]; };
    short behavior_index;
    union { short member_count; short participant_count; };
    union
    {
        // PC port: status/phase store 0..3; bool folds status==3 into 1 under Clang !range !{0, 2}.
        unsigned char active;
        unsigned char phase;
        struct
        {
            signed char status;
            long joint_type;
            long clump_index;
            short pending_timer;
        };
    };
    union {
        joint_vehicle_flip_data vehicle_flip;
        struct { long start_time; short min_presearch_time, max_presearch_time; long prop_ref_index; bool vocalized_end; } presearch;
        struct { firing_position_ref position; long initiator_index; unsigned short actor_type; } huddle;
        struct { bool started; short formation_type; long point_ref, point_ref_destination; } formation_data;
        struct {
            union {
                long object_index;
                long scared_actor_index;
                long surprise_target_object_index;
                bool pursuit_sync_finished;
                bool ambush_launch_attack;
                struct { bool formation_started; bool ambush_finished; short formation_type; };
            };
            union
            {
                long leader_actor_index;
                long formation_point_ref;
                long target;
                long link;
                long second_leader;
                short vehicle_flip_num_ready;
            };
            union { bool leader_played_berserk; long formation_point_ref_destination; long last_update; long second_point; };
            struct
            {
                short pursuit_sync_ticks;
                float pursuit_sync_position_time;
                union { s_pursuit_position pursuit_sync_pursuit_location; unsigned short vehicle_flip_current_position_index; };
                float pursuit_sync_orphan_time;
                real_vector3d pursuit_sync_orphan_vector;
            };
        };
    };
};

typedef char joint_state_datum_size[(sizeof(joint_state_datum) == 204) ? 1 : -1];
typedef char joint_state_members_offset[(offsetof(joint_state_datum, members) == 4) ? 1 : -1];
typedef char joint_state_count_offset[(offsetof(joint_state_datum, member_count) == 0x7e) ? 1 : -1];
typedef char joint_state_payload_offset[(offsetof(joint_state_datum, formation_started) == 0x90) ? 1 : -1];

typedef char joint_state_first_point_offset[(offsetof(joint_state_datum, formation_point_ref) == 0x94) ? 1 : -1];
typedef char joint_state_second_point_offset[(offsetof(joint_state_datum, formation_point_ref_destination) == 0x98) ? 1 : -1];

class c_flee_state_data : public c_behavior_state
{
public:
    firing_position_ref firing_position;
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
typedef char flee_state_position_offset[(offsetof(c_flee_state_data, firing_position) == 0x24) ? 1 : -1];
typedef char flee_state_flee_actor_index_offset[(offsetof(c_flee_state_data, flee_actor_index) == 0x28) ? 1 : -1];
typedef char flee_state_exposure_offset[(offsetof(c_flee_state_data, forced_flee_ticks) == 0x30) ? 1 : -1];
typedef char flee_state_resolved_offset[(offsetof(c_flee_state_data, initialized) == 0x37) ? 1 : -1];

typedef char joint_state_pursuit_sync_ticks_offset[(offsetof(joint_state_datum, pursuit_sync_ticks) == 0x9c) ? 1 : -1];
typedef char joint_state_pursuit_sync_pursuit_location_offset[(offsetof(joint_state_datum, pursuit_sync_pursuit_location) == 0xa4) ? 1 : -1];
typedef char joint_state_pursuit_sync_orphan_vector_offset[(offsetof(joint_state_datum, pursuit_sync_orphan_vector) == 0xc0) ? 1 : -1];
typedef char joint_member_status_offset[(offsetof(joint_member, status) == 4) ? 1 : -1];
typedef char joint_presearch_prop_ref_index_offset[(offsetof(joint_state_datum, presearch.prop_ref_index) == 0x98) ? 1 : -1];
typedef char joint_huddle_actor_type_offset[(offsetof(joint_state_datum, huddle.actor_type) == 0x98) ? 1 : -1];
typedef char joint_formation_point_ref_destination_offset[(offsetof(joint_state_datum, formation_data.point_ref_destination) == 0x98) ? 1 : -1];
typedef char joint_member_joint_priority_offset[(offsetof(joint_member, joint_priority) == 0x6) ? 1 : -1];
typedef char joint_member_grade_offset[(offsetof(joint_member, grade) == 0x8) ? 1 : -1];
typedef char joint_state_behavior_offset[(offsetof(joint_state_datum, behavior_index) == 0x7c) ? 1 : -1];
typedef char joint_state_joint_type_offset[(offsetof(joint_state_datum, joint_type) == 0x84) ? 1 : -1];
typedef char joint_state_clump_offset[(offsetof(joint_state_datum, clump_index) == 0x88) ? 1 : -1];
typedef char joint_state_pending_timer_offset[(offsetof(joint_state_datum, pending_timer) == 0x8c) ? 1 : -1];
typedef char joint_state_object_offset[(offsetof(joint_state_datum, object_index) == 0x90) ? 1 : -1];
typedef char joint_vehicle_flip_payload_offset[(offsetof(joint_state_datum, vehicle_flip) == 0x90) ? 1 : -1];
typedef char joint_vehicle_flip_target_direction_offset[(offsetof(joint_state_datum, vehicle_flip.target_direction) == 0x98) ? 1 : -1];
typedef char joint_vehicle_flip_current_position_index_offset[(offsetof(joint_state_datum, vehicle_flip.current_position_index) == 0xa4) ? 1 : -1];

#endif
