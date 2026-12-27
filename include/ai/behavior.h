#ifndef AI_BEHAVIOR_H
#define AI_BEHAVIOR_H

#include <stddef.h>

#include "ai/ai_point3d.h"
#include "ai/sector_ref.h"
#include "math/real_math_types.h"

enum
{
    _search_allowed_none = 0,
    _search_allowed_all,
    _search_allowed_trackers,
    k_search_allowed
};

enum
{
    _desire_none = 0,
    _desire_possible,
    _desire_interesting,
    _desire_important,
    _desire_very_important,
    _desire_critical,
    _desire_absolutely_critical,
    _desire_always,
    k_desire_count
};

// values of s_behavior_input::type
enum e_behavior_input_types
{
    _behavior_input_undefined = 0,
    _behavior_input_destination,
    _behavior_input_direction,
    _behavior_input_target,
    _behavior_input_impulse,
    _behavior_input_activity,
    k_behavior_input_types
};

// values of s_behavior_input::subtype
enum e_behavior_input_subtype
{
    _behavior_input_subtype_object = 0,
    _behavior_input_subtype_prop,
    _behavior_input_subtype_target,
    _behavior_input_subtype_raw_location,
    _behavior_input_subtype_vector,
    _behavior_input_subtype_value,
    _behavior_input_subtype_movement,
    _behavior_input_subtype_danger,
    _behavior_input_subtype_enum,
    _behavior_input_subtype_activity
};

// The impulse that pushed this behavior (+0x0c). Its object index is read by actor_flush_prop and
// actor_handle_deleted_object; behavior_go_to_perform keeps a pointer to it and reads the point and sector.
struct s_behavior_input
{
    unsigned char type;
    signed char subtype;
    union {
        struct { short activity_index; short variant; }; // type 5: an activity
        short enum_index;                                 // type 4: a behavior's number
        long object_index;
        c_ai_point3d point;
    };
    c_sector_ref sector_ref;
};

// values of c_behavior_state::child_status
enum
{
    _behavior_status_undefined = 0,
    _behavior_status_executing,
    _behavior_status_finished,
    _behavior_status_failed,
    NUMBER_OF_BEHAVIOR_STATUS
};

// One layer of an actor's behavior stack (ai\behavior.h; the March 2007 debug build asserts from
// ..\..\source\ai\behavior.h). A plain class: the March map owns no method of it. Each behavior keeps its
// own data after this header in a derived class (March names c_flee_state_data, c_patrol_state_data,
// c_kamikaze_state_data, c_cure_isolation_data, c_formation_data, c_joint_behavior_data), so a behavior
// callback that takes a c_behavior_state * converts it to its own derived class.
// Offsets: March behavior_clear_layer_state writes +0 (halfword), +4 (halfword) and +8 (word);
// behavior_state_fail_child writes +2 and +4. The derived data starts at +0x24 in every unit
// (behavior_guard_perform_state_data, swarm_scatter_behavior, flood stalker, scarab).
class c_behavior_state
{
public:
    short behavior_index;
    short selected_child;
    short child_status;
    short pad6;
    long activation_time;
    s_behavior_input input;
};

typedef char behavior_state_size_must_be_0x24[(sizeof(c_behavior_state) == 0x24) ? 1 : -1];
typedef char behavior_state_offset_activation_time[((offsetof(c_behavior_state, activation_time)) == 0x08) ? 1 : -1];
typedef char behavior_state_offset_input_activity_index[((offsetof(c_behavior_state, input.activity_index)) == 0x10) ? 1 : -1];
typedef char behavior_state_offset_input_sector_ref[((offsetof(c_behavior_state, input.sector_ref)) == 0x20) ? 1 : -1];


// Deploy-turret behavior state, written by the deploy atom (ai_atoms.cpp) and read by the
// deploy_turret behavior callbacks (behavior.cpp). March behavior_deploy_turret_setup (82f00620)
// sets keep at +0x39 and point_ref at +0x3c; behavior_deploy_turret_activate (82f00710) writes
// +0x24 (false), +0x28 (NONE) and +0x38 (false).
struct c_deploy_turret_data : public c_behavior_state
{
    bool turret_deployed;
    long deployed_vehicle_index;
    real_vector3d alignment_vector;
    bool alignment_valid;
    bool scripted_cs_index_valid;
    long scripted_cs_index;
};

typedef char deploy_turret_state_turret_deployed_offset[(offsetof(c_deploy_turret_data, turret_deployed) == 0x24) ? 1 : -1];
typedef char deploy_turret_state_deployed_vehicle_index_offset[(offsetof(c_deploy_turret_data, deployed_vehicle_index) == 0x28) ? 1 : -1];
typedef char deploy_turret_state_alignment_vector_offset[(offsetof(c_deploy_turret_data, alignment_vector) == 0x2c) ? 1 : -1];
typedef char deploy_turret_state_alignment_valid_offset[(offsetof(c_deploy_turret_data, alignment_valid) == 0x38) ? 1 : -1];
typedef char deploy_turret_state_scripted_cs_index_valid_offset[(offsetof(c_deploy_turret_data, scripted_cs_index_valid) == 0x39) ? 1 : -1];
typedef char deploy_turret_state_scripted_cs_index_offset[(offsetof(c_deploy_turret_data, scripted_cs_index) == 0x3c) ? 1 : -1];


// Behavior inputs, arguments and child tables shared by the behavior callbacks.

struct s_behavior_arguments { short short_val0; short short_val1; float real_val0; };

// values of child_entry::check_type
enum
{
    _check_type_always = 0,
    _check_type_timer,
    _check_type_once,
    _check_type_stimulus,
    k_check_type_count
};

struct child_entry
{
    unsigned short behavior_index;
    void (*behavior_setup)(c_behavior_state *state, const s_behavior_arguments *arguments);
    bool override;
    short check_type;
    short index;
    float seconds;
    bool static_args_valid;
    unsigned char : 8;
    unsigned char : 8;
    unsigned char : 8;
    s_behavior_arguments static_args;
    child_entry *next;
    short type;
};

// values of custom_child_entry::type
enum
{
    _custom_entry_type_pre = 0,
    _custom_entry_type_before,
    _custom_entry_type_replace,
    _custom_entry_type_after,
    _custom_entry_type_post
};

struct custom_child_entry { short type; short behavior_index; child_entry entry; };

struct custom_child_list { short parent; custom_child_entry *children; short num_children; };

typedef char child_entry_size[(sizeof(void *) != 4 || sizeof(child_entry) == 0x28) ? 1 : -1];
typedef char custom_child_list_size[(sizeof(void *) != 4 || sizeof(custom_child_list) == 0xc) ? 1 : -1];

// Functions defined in tu/ailibxbox/behavior.cpp.

struct joint_state_datum;
union real_point3d;
struct s_behavior_arguments;
struct s_behavior_input;

short actor_executing_layer(long actor_index, short value);

// Whether the actor runs a behavior on the layer.
static __forceinline bool actor_executing(long actor_index, short layer)
{
    return actor_executing_layer(actor_index, layer) != -1;
}

long behavior_build_condition_flags(long actor_index);
bool behavior_change(long actor_index, short layer, short behavior_index, c_behavior_state *new_state);
short behavior_presearch_get_desire(long actor_index, const s_behavior_input *input, const s_behavior_arguments *arguments);
void behaviors_initialize();
short behavior_decide_sequential_looping(long actor_index, short layer, c_behavior_state *new_state_data);
void actor_get_desired_follow_range(long actor_index, long follow_unit_index, float *desired_distance_sq, float *max_distance_sq);
long behavior_presearch_activate(long actor_index, c_behavior_state *state);
short behavior_presearch_next(long actor_index, c_behavior_state *data, c_behavior_state *next_state);
void behavior_presearch_deactivate(long actor_index, c_behavior_state *data, joint_state_datum *joint_state);
void behavior_presearch_flush_prop(long actor_index, c_behavior_state *state, long prop_ref_index);
void ai_handle_deployed_turret(long actor_index, long deployed_object_index);
bool behavior_allowed_to_investigate(long actor_index, long prop_ref_index);
void mark_executing_behaviors(long actor_index);
short behavior_melee_charge_get_desire(long actor_index, const s_behavior_input *input, const s_behavior_arguments *arguments);
void action_selection(long actor_index);
bool actor_assess_danger(long actor_index, float buffer_radius, bool *destination_inside_danger_zone_ref, bool *inside_danger_zone_ref, bool *moving_into_danger_ref, bool *danger_imminent_ref, float *seconds_to_intersection_ref);
short behavior_presearch_decide(long actor_index, short layer, class c_behavior_state *new_state_data, struct joint_state_datum *joint_state);
bool vehicle_find_destination(long actor_index, long vehicle_index, real_point3d *entry_point, c_ai_point3d *destination_point, c_sector_ref *sector_reference,
    bool *modified_out, bool airborne);
short equipment_activate_impulse_get_impulse(long actor_index, c_behavior_state *state);
short behavior_search_get_desire(long actor_index, const s_behavior_input *input, const s_behavior_arguments *arguments);
extern "C" long vehicle_player_occupant(long unit_index, long *child_unit_index, bool driver_only);
extern "C" bool actor_has_special_equipment(long actor_index);

short behavior_surprise_get_desire(long actor_index, const s_behavior_input *input, const s_behavior_arguments *arguments);
short behavior_search_next(long actor_index, c_behavior_state *state, c_behavior_state *new_data);
short berserk_get_impulse(long actor_index, c_behavior_state *new_data);
short behavior_decide_prioritized(long actor_index, short layer, c_behavior_state *new_state_data);
short behavior_decide_sequential(long actor_index, short layer, c_behavior_state *new_state_data);

// Data defined in tu/ailibxbox/behavior.cpp that other units use.

struct child_entry;
struct precomputed_child_list
{
    short index;
    signed char count;
    char pad3;
};

typedef char precomputed_child_list_size_must_be_4[(sizeof(precomputed_child_list) == 4) ? 1 : -1];
typedef char precomputed_child_list_offset_count[((offsetof(precomputed_child_list, count)) == 2) ? 1 : -1];

extern child_entry *g_precomputed_child_entries[5120];
extern precomputed_child_list g_precomputed_child_list_indices[197][25];

extern long g_action_selection_nonce;
extern long global_condition_flags;

struct behavior_info;
struct custom_child_list;

extern behavior_info global_behavior_info[197];
extern short behavior_input_type_compatibility[k_behavior_input_types];
extern custom_child_list *global_custom_behavior_list[25];

extern "C" {
extern const float k_behavior_follow_ranges[2];
extern const float k_behavior_surprise_movement_values[];
extern long k_behavior_posture_type_names[];
extern long k_posture_variant_indices[35][10];
extern short g_behavior_posture_variant_counts[35];
extern short k_clump_state_combat_status[];
extern short k_movement_combat_status_index[];
extern short k_movement_combat_status_table[];
}

class Behavior_header;
struct actor_datum;
class c_cure_isolation_data;
class c_fight_state_data;
class c_flee_state_data;
class c_patrol_state_data;
class c_vehicle_board_data;
struct path_state;
union real_point2d;
union real_vector2d;
union real_vector3d;
struct seat_entry_info;

Behavior_header *actor_behavior_get(actor_datum *actor, short layer_index);
extern "C" float behavior_get_grenade_delay(long actor_index);
bool actor_search_allowed(long actor_index);
c_behavior_state *actor_behavior_state_allocate(actor_datum *actor, short layer);
extern "C" bool behavior_vehicle_charge_activate(long actor_index, c_behavior_state *state);
void fight_reset_firing_position_timer(long actor_index, c_fight_state_data *state_data);
short behavior_flee_get_desire(long actor_index, const s_behavior_input *input, const s_behavior_arguments *arguments);
bool flee_at_flee_position(long actor_index, c_flee_state_data *data);
bool formation_get_position(long actor_index, short formation, short member_index, const real_point2d *origin,
    const real_vector2d *forward, const real_vector2d *right, real_point2d *position);
void patrol_choose_random_point(short num_points, c_patrol_state_data *patrol, bool recursed);
void actor_request_search(long actor_index);
short behavior_self_preserve_time_left(long actor_index);
short behavior_wander_get_desire(long actor_index, const s_behavior_input *input, const s_behavior_arguments *arguments);
bool emerge_wait_for_actor(long actor_index, long other_actor_index, float *distance_ref, short *ticks_ref);
bool cover_friend_continue(long actor_index, long cover_friend_actor_index, short cover_friend_behavior_index);
extern "C" short construct_child_list_internal(child_entry **output_children, custom_child_list *custom_children, child_entry *default_children,
    short number_of_default_children);
short behavior_update_running_child(long actor_index, short layer, c_behavior_state *new_state_data, short *output_running_behavior_index);
void test_child_entry(long actor_index, child_entry *entry, short *behavior_index, short *desire, c_behavior_state *state_data, c_behavior_state *new_state_data);
long pickup_find_passenger(long actor_index);
void formation_get_facing(joint_state_datum *joint_state, real_vector2d *facing);
bool leap_on_cover_object_get_target_point(long actor_index, long object_index, union real_point3d * target_point);
bool board_activate_helper(long actor_index, c_vehicle_board_data *board_data);
bool fight_choose_fight_point(long actor_index, c_fight_state_data *state_data);
bool actor_action_find_escape_from_danger(long actor_index, short *escape_direction_reference, float *escape_distance_reference,
    real_vector2d *alignment_vector_reference, bool *escape_blocked_reference);
bool action_flee_current_position_exposed(long actor_index, c_flee_state_data *flee_data);
void action_flee_find_flee_position(long actor_index, bool respect_direction, c_flee_state_data *flee_data);
bool find_pursuit_position(long actor_index, long prop_ref_index);
bool cure_isolation_visible_enemy(long actor_index, path_state *area_path_state, float test_distance);
bool cure_isolation_attached_vehicle(long actor_index, seat_entry_info *seat_info, c_cure_isolation_data *state_data, path_state *area_path_state);
bool cure_isolation_undirected(long actor_index, path_state *area_path_state, float test_distance);
extern "C" bool behavior_avoid_control_helper(long actor_index, float velocity_threshold, real_vector3d *evasion_vector_ref);

extern long g_current_actions_nonce;

extern child_entry behavior_presearch_children[];

#endif
