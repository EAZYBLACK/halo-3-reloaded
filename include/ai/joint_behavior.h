#ifndef AI_JOINT_BEHAVIOR_H
#define AI_JOINT_BEHAVIOR_H

#include <stddef.h>

#include "ai/behavior.h"
#include "ai/behavior_info.h"

// Actor state for participation in a joint behavior.
class c_joint_behavior_data : public c_behavior_state
{
public:
    long jindex;
    short jstatus;
    short slot;
    bool initiator;
};

typedef char joint_behavior_data_offset_jindex[((offsetof(c_joint_behavior_data, jindex)) == 0x24) ? 1 : -1];
typedef char joint_behavior_data_offset_initiator[((offsetof(c_joint_behavior_data, initiator)) == 0x2c) ? 1 : -1];

// Formation joint-behavior state, written by the formation atom (ai_atoms.cpp) and read by the
// formation behavior callbacks (behavior.cpp). March behavior_formation_setup (82ee8ce0) takes a
// c_formation_data * and fills formation at +0x32, ai_index at +0x34, valid at
// +0x38, point_ref at +0x3c and seat at +0x40.
class c_formation_data : public c_joint_behavior_data
{
public:
    short position_index;
    unsigned short type;
    long ai_index;
    unsigned char valid;
    long point_ref;
    long point_ref_destination;
};

typedef char formation_data_position_index_offset[(offsetof(c_formation_data, position_index) == 0x30) ? 1 : -1];
typedef char type_data_type_offset[(offsetof(c_formation_data, type) == 0x32) ? 1 : -1];
typedef char formation_data_ai_index_offset[(offsetof(c_formation_data, ai_index) == 0x34) ? 1 : -1];
typedef char formation_data_requested_offset[(offsetof(c_formation_data, valid) == 0x38) ? 1 : -1];
typedef char formation_data_point_ref_offset[(offsetof(c_formation_data, point_ref) == 0x3c) ? 1 : -1];
typedef char formation_data_point_ref_destination_offset[(offsetof(c_formation_data, point_ref_destination) == 0x40) ? 1 : -1];


#include "ai/joint_behavior_functions.h"

struct s_behavior_input;
struct s_behavior_arguments;
class c_behavior_state;
struct joint_state_datum;
struct child_entry;
enum e_joint_type
{
    _joint_type_undefined = 0,
    _joint_type_invitation,
    _joint_type_blackboard,
    k_joint_type_count
};

bool joint_primitive_behavior_activate(long actor_index, c_behavior_state *data);
bool joint_primitive_behavior_perform(long actor_index, c_behavior_state *state);
void joint_primitive_behavior_control(long actor_index, c_behavior_state *data);
void joint_primitive_behavior_debug(long actor_index, c_behavior_state *state);

class Joint_primitive_behavior : public Primitive_behavior
{
public:
    typedef long (*activate_proc)(long, c_behavior_state *);
    typedef void (*notify_proc)(long, c_behavior_state *, joint_state_datum *);
    typedef bool (*perform_proc)(long, c_behavior_state *, joint_state_datum *);
    typedef short (*select_proc)(long, long, c_behavior_state *);

    Joint_primitive_behavior(short index, long flags, behavior_desire_proc desire, behavior_next_proc next,
        activate_proc activate, notify_proc deactivate, short layer, perform_proc perform, notify_proc control,
        e_joint_type type, select_proc count, short minimum, short maximum, float weight,
        behavior_clear_state_proc clear_state = 0)
        : Primitive_behavior(index, flags, desire, next, joint_primitive_behavior_activate,
              joint_primitive_behavior_deactivate, layer, joint_primitive_behavior_perform, joint_primitive_behavior_control,
              0, 0, 0, 0, 0, 0, clear_state),
          joint_activate(activate), joint_deactivate(deactivate), joint_behavior_debug(0), joint_perform(perform), joint_control(control), select_actors(count),
          joint_type(type), min_participants(minimum), max_participants(maximum), wait_seconds(weight)
    {
        joint = true;
    }

    Joint_primitive_behavior(short index, long flags, behavior_desire_proc desire, behavior_next_proc next,
        activate_proc activate, notify_proc deactivate, short layer, perform_proc perform, notify_proc control,
        e_joint_type type, select_proc count, short minimum, short maximum, float weight,
        behavior_object_proc on_delete, behavior_object_proc flush_prop, behavior_object_proc handle_delete,
        behavior_notify_proc flush_structure, behavior_firing_position_proc flush_positions,
        notify_proc debug, behavior_clear_state_proc clear_state)
        : Primitive_behavior(index, flags, desire, next, joint_primitive_behavior_activate,
              joint_primitive_behavior_deactivate, layer, joint_primitive_behavior_perform, joint_primitive_behavior_control,
              on_delete, flush_prop, handle_delete, flush_structure, flush_positions, joint_primitive_behavior_debug, clear_state),
          joint_activate(activate), joint_deactivate(deactivate), joint_behavior_debug(debug), joint_perform(perform), joint_control(control), select_actors(count),
          joint_type(type), min_participants(minimum), max_participants(maximum), wait_seconds(weight)
    {
        joint = true;
    }

    activate_proc joint_activate;
    notify_proc joint_deactivate;
    notify_proc joint_behavior_debug;
    perform_proc joint_perform;
    notify_proc joint_control;
    select_proc select_actors;
    e_joint_type joint_type;
    short min_participants;
    short max_participants;
    float wait_seconds;
};

typedef char joint_primitive_behavior_size[(sizeof(void *) != 4 || sizeof(Joint_primitive_behavior) == 0x70) ? 1 : -1];

struct Joint_mutex_group : public Mutex_group
{
    long (*joint_activate)(long, c_behavior_state *);
    void (*joint_deactivate)(long, c_behavior_state *, joint_state_datum *);
    short (*joint_decide)(long, short, c_behavior_state *, joint_state_datum *);
    long update;
    short (*select_actors)(long, long, c_behavior_state *);
    long joint_type;
    short min_participants;
    short max_participants;
    float wait_seconds;

    Joint_mutex_group(
        short behavior_index,
        long condition_flags,
        short (*get_desire_fn)(long, const s_behavior_input *, const s_behavior_arguments *),
        short (*next_fn)(long, c_behavior_state *, c_behavior_state *),
        long (*activate_fn)(long, c_behavior_state *),
        void (*deactivate_fn)(long, c_behavior_state *, joint_state_datum *),
        short layer_behavior_index_arg,
        short (*decide_fn)(long, short, c_behavior_state *, joint_state_datum *),
        short num_children,
        child_entry *children_arg,
        e_joint_type joint_type,
        short (*select_actors)(long, long, c_behavior_state *),
        short min_participants,
        short max_participants,
        float wait_seconds,
        void (*flush_actor)(long, c_behavior_state *, long),
        void (*flush_prop_fn)(long, c_behavior_state *, long),
        void (*flush_object)(long, c_behavior_state *, long),
        void (*flush_structure_indices)(long, c_behavior_state *),
        void (*flush_firing_position_indices)(long, c_behavior_state *, bool),
        void (*behavior_debug)(long, c_behavior_state *, joint_state_datum *),
        void (*clear_non_deterministic_behavior_state)(c_behavior_state *));
};

typedef char joint_mutex_group_size_check[(sizeof(void *) != 4 || sizeof(Joint_mutex_group) == 0x70) ? 1 : -1];

typedef char joint_mutex_group_condition_flags_offset[(offsetof(Joint_mutex_group, condition_flags) == 4) ? 1 : -1];
typedef char joint_mutex_group_executing_offset[(offsetof(Joint_mutex_group, executing) == 0xc) ? 1 : -1];
typedef char joint_mutex_group_children_offset[(sizeof(void *) != 4 || ((offsetof(Joint_mutex_group, children) == 0x4c))) ? 1 : -1];
typedef char joint_mutex_group_disallowed_offset[(offsetof(Joint_mutex_group, disallowed) == 8) ? 1 : -1];
typedef char joint_mutex_group_parent_offset[(sizeof(void *) != 4 || ((offsetof(Joint_mutex_group, parent) == 32))) ? 1 : -1];
typedef char joint_mutex_group_flush_actor_offset[(sizeof(void *) != 4 || ((offsetof(Joint_mutex_group, flush_actor) == 36))) ? 1 : -1];
typedef char joint_mutex_group_flush_object_offset[(sizeof(void *) != 4 || ((offsetof(Joint_mutex_group, flush_object) == 44))) ? 1 : -1];
typedef char joint_mutex_group_flush_structure_indices_offset[(sizeof(void *) != 4 || ((offsetof(Joint_mutex_group, flush_structure_indices) == 48))) ? 1 : -1];
typedef char joint_mutex_group_flush_firing_position_indices_offset[(sizeof(void *) != 4 || ((offsetof(Joint_mutex_group, flush_firing_position_indices) == 52))) ? 1 : -1];
typedef char joint_mutex_group_num_children_offset[(sizeof(void *) != 4 || ((offsetof(Joint_mutex_group, num_children) == 72))) ? 1 : -1];
typedef char joint_mutex_group_update_offset[(sizeof(void *) != 4 || ((offsetof(Joint_mutex_group, update) == 92))) ? 1 : -1];

extern Joint_mutex_group presearch_behavior;

#endif
