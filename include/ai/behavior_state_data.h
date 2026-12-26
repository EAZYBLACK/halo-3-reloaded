#ifndef AI_BEHAVIOR_STATE_DATA_H
#define AI_BEHAVIOR_STATE_DATA_H

#include <stddef.h>

#include "ai/actor_type_grunt_types.h"
#include "ai/ai_point3d.h"
#include "ai/behavior.h"
#include "ai/firing_position_ref.h"
#include "ai/joint_behavior.h"
#include "ai/sector_ref.h"
#include "math/real_math_types.h"

// What each behavior remembers while it runs. A record follows the common header in the actor's
// behavior stack: c_behavior_state for a single actor, c_joint_behavior_data for a group.
// The cover, flee, deploy-turret, formation and stalker records are declared with their own types.

// behaviors with nothing special to remember: sleep, surge, bugger group uncover
struct c_generic_data : public c_behavior_state { bool finished; bool started_path; short ticks; };

struct c_activity_data : public c_behavior_state { short ticks; short cached_activity_index; short cached_variant_index; };
struct c_posture_data : public c_behavior_state { short vocalization_delay_ticks; short involuntary_vocalization_index; };

struct c_obey_state_data : public c_behavior_state
{
    short pad;
    bool initiative;
    bool allow_looking;
    bool allow_communication;
    bool finished;
    bool child_running;
};

struct c_go_to_state : public c_behavior_state { float destination_tolerance; };
struct c_ready_data : public c_behavior_state { short ticks; };
struct c_engage_state_data : public c_behavior_state { bool crouch_latched; };

class c_fight_state_data : public c_behavior_state
{
public:
    short firing_position_timer;
    short stop_timer;
    bool maneuver;
    bool disallow_crouch;
    bool use_current_position;
    bool ignore_lower_bound;
};

// bits of c_charge_state_data::melee_directions
enum
{
    _charge_direction_front_bit = 0,
    _charge_direction_back_bit,
    _charge_direction_left_bit,
    _charge_direction_right_bit
};

struct c_charge_state_data : public c_behavior_state
{
    long charge_end_time;
    short next_charge;
    bool launched_melee_attack;
    bool finished_melee_attack;
    bool aborted_melee_attack;
    bool offhand_melee;
    bool launched_leap;
    bool leap_pending;
    short leap_failure_timer;
    short leap_airborne_timer;
    real_vector2d leap_alignment_vector;
    float leap_horizontal_velocity;
    float leap_vertical_velocity;
    bool advancing;
    bool unable_to_advance;
    bool prop_unreachable;
    bool vocalized_charge;
    bool melee_suicide;
    signed char melee_directions;
    short melee_ticks_until_dangerous;
    short melee_tackle_ticks_until_dangerous;
    float attack_range;
    float tackle_attack_range;
};

struct c_flank_state_data : public c_behavior_state { bool find_new_flank_position; short perceived_ticks; };
struct c_stalk_data : public c_behavior_state { long pref_index; bool avoiding; bool fast; };
struct c_grapple_data : public c_behavior_state { bool force_field_on; long start_time; long grapple_start_time; bool grappling; long pref_index; };
struct c_suppressing_data : public c_behavior_state { long start_time; c_ai_point3d target_point; short vocalization_ticks; short min_presearch_time; };
struct c_destroy_obstacle_data : public c_behavior_state { bool visible; };
struct c_leap_on_cover_data : public c_behavior_state { bool jumped; bool airborne; long object_index; c_sector_ref sector_ref; c_ai_point3d point; };

// bits of c_cure_isolation_data::flags
enum
{
    _cure_isolation_flags_attempt_visible_enemy_bit = 0,
    _cure_isolation_flags_attempt_vehicle_bit,
    _cure_isolation_flags_attempt_undirected_bit,
    _cure_isolation_flags_attempt_teleport_bit,
    _cure_isolation_flags_attempt_jump_bit,
    _cure_isolation_flags_entering_vehicle_bit
};

class c_cure_isolation_data : public c_behavior_state
{
public:
    unsigned long flags;
    float facing_yaw;
    short attempts;
    bool finished;
};

// cover, danger and retreat

struct c_self_preservation_state_data : public c_behavior_state { bool started; bool finished; bool force_panic; };
struct c_avoid_state_data : public c_behavior_state { short ticks; real_vector3d facing; };
struct c_cover_friend_data : public c_behavior_state { short cover_friend_behavior_index; long cover_friend_actor_index; };
struct c_retreat_data : public c_behavior_state { bool initialized; long retreat_prop_index; short dialogue_type; };
struct c_perch_data : public c_behavior_state { firing_position_ref perch_position; short perch_ticks; short force_ticks; };
struct c_scatter_data : public c_behavior_state { bool safe; short safe_ticks; };
struct c_stunned_data : public c_behavior_state { short ticks; real_vector3d direction; };

struct c_cower_data : public c_behavior_state
{
    short forced_ticks;
    short timeout_ticks;
    short vocalization_ticks;
    bool has_approach_point;
    c_ai_point3d approach_point;
};

struct c_blind_panic_data : public c_behavior_state
{
    short ticks;
    union { real_vector3d direction; real_point3d direction_as_point; };
};

struct c_kamikaze_state_data : public c_behavior_state { long grenade_indices[2]; bool started; bool created; short vocalization_ticks; };

// search, guard, patrol and what follows a fight

struct c_search_state_data : public c_behavior_state { short search_desired_time; long start_time; long cached_target_prop; };

// shared by the uncover and investigate behaviors
struct c_uncover_state_data : public c_behavior_state
{
    bool finished;
    bool started;
    short line_of_sight_ticks;
    float uncover_distance_bounds;
    short failure_ticks;
    short search_ticks;
    short search_desired_time;
    bool at_destination;
};

// values of c_guard_state_data::cached_guard_state
enum
{
    _guard_state_default = 0,
    _guard_state_precombat,
    _guard_state_postcombat,
    k_guard_state_count
};

struct c_guard_state_data : public c_behavior_state
{
    bool find_new_guard_position;
    bool pre_initialized;
    bool exit_on_arrival;
    bool crouch;
    short firing_position_prefs;
    short cached_guard_state;
    firing_position_ref cached_guard_position;
};

// bits of c_patrol_state_data::flags
enum
{
    _patrol_state_forward_bit = 0,
    _patrol_state_arrived_bit,
    _patrol_state_facing_valid_bit,
    _patrol_state_behavior_set_up_bit,
    _patrol_state_behavior_finished_bit
};

class c_patrol_state_data : public c_behavior_state
{
public:
    short point_set_index;
    short point_index;
    short delay_ticks;
    short activity_index;
    long visited_destinations;
    long disallowed_destinations;
    float facing_angle;
    short variant_index;
    short flags;
    short command_script_index;
};

// shared by the behaviors that follow a fight: shoot corpse, check friend and the rest
struct c_postcombat_state_data : public c_behavior_state
{
    long look_prop_index;
    short wait_ticks;
    short timeout;
    bool post_combat_vocalized;
    bool path_begun;
    bool arrived;
    bool finished;
    struct s_point { c_ai_point3d position; c_sector_ref sector_ref; float radius; } point;
};

struct c_postcombat_approach_data : public c_behavior_state { bool found_actor; long approach_actor_index; };

// vehicles

class c_vehicle_board_data : public c_behavior_state
{
public:
    long prop_index;
    long vehicle_index;
    long unit_index;
    long melee_time;
    short seat_index;
    short boarded_seat_index;
    bool boarded;
    bool attempted_eviction;
    bool airborne;
    bool facing_valid;
    real_vector3d facing;
    short pathfinding_failures;
};

struct c_enter_vehicle_state_data : public c_behavior_state { float facing_yaw; short pathfinding_failures; short fake_entry_ticks; bool lock_facing; };
struct c_vehicle_pickup_data : public c_behavior_state { long pickup_unit_index; bool vocalised; bool should_vocalise; };
struct c_vehicle_fight_data : public c_behavior_state { bool boarded; };
struct c_vehicle_cover_data : public c_behavior_state { bool path_begun; short safe_ticks; };
struct c_vehicle_charge_data : public c_behavior_state { float abort_distance; };
struct c_vehicle_ram_data : public c_behavior_state { short ticks; real_vector3d direction; float d; short paralysis_ticks; };

// single species

struct c_flight_wander_data : public c_behavior_state { short position_index; };
struct c_perimeter_data : public c_behavior_state { short timeout_ticks; short spew_ticks; short damage_ticks; unsigned char spew_allowed; };
struct c_infection_form_eject : public c_behavior_state { short ejection_ticks; };
struct c_stalker_stalk_group_data : public c_behavior_state { short looking_ticks; };
struct c_stalker_charge_recovery_data : public c_behavior_state { union { real_vector3d hint_vector; real_point3d hint_vector_as_point; }; };
struct c_scarab_fight_data : public c_behavior_state { unsigned char retreating; unsigned char finished; };
struct c_scarab_search_pause_data : public c_behavior_state { long end_time; bool crouch; };

// group behaviors

struct c_actor_surprise_data : public c_joint_behavior_data { long pref_index; long timer; };
struct c_emerge_data : public c_joint_behavior_data { short ticks; };
struct c_presearch_data : public c_joint_behavior_data { long start_time; long cached_target_prop_index; short min_presearch_time; short max_presearch_time; };
struct c_pursuit_sync_individual_data : public c_joint_behavior_data { short wait_ticks; };

// bits of c_vehicle_flip_data::flags
enum
{
    _vehicle_flip_ready_bit = 0,
    _vehicle_flip_in_place_bit,
    _vehicle_flip_target_valid_bit,
    _vehicle_flip_finished_path_bit
};

class c_vehicle_flip_data : public c_joint_behavior_data
{
public:
    c_ai_point3d target_point;
    c_sector_ref target_sector;
    short position_index;
    short flags;
};

typedef char generic_data_size[(sizeof(c_generic_data) == 0x28) ? 1 : -1];
typedef char activity_data_size[(sizeof(c_activity_data) == 0x2c) ? 1 : -1];
typedef char obey_state_data_size[(sizeof(c_obey_state_data) == 0x2c) ? 1 : -1];
typedef char charge_state_data_size[(sizeof(c_charge_state_data) == 0x58) ? 1 : -1];
typedef char grapple_data_size[(sizeof(c_grapple_data) == 0x38) ? 1 : -1];
typedef char suppressing_data_size[(sizeof(c_suppressing_data) == 0x3c) ? 1 : -1];
typedef char leap_on_cover_data_size[(sizeof(c_leap_on_cover_data) == 0x40) ? 1 : -1];
typedef char cure_isolation_data_size[(sizeof(c_cure_isolation_data) == 0x30) ? 1 : -1];
typedef char cower_data_size[(sizeof(c_cower_data) == 0x3c) ? 1 : -1];
typedef char kamikaze_state_data_size[(sizeof(c_kamikaze_state_data) == 0x30) ? 1 : -1];
typedef char search_state_data_size[(sizeof(c_search_state_data) == 0x30) ? 1 : -1];
typedef char uncover_state_data_size[(sizeof(c_uncover_state_data) == 0x34) ? 1 : -1];
typedef char guard_state_data_size[(sizeof(c_guard_state_data) == 0x30) ? 1 : -1];
typedef char patrol_state_data_size[(sizeof(c_patrol_state_data) == 0x40) ? 1 : -1];
typedef char postcombat_state_data_size[(sizeof(c_postcombat_state_data) == 0x48) ? 1 : -1];
typedef char vehicle_board_data_size[(sizeof(c_vehicle_board_data) == 0x4c) ? 1 : -1];
typedef char enter_vehicle_state_data_size[(sizeof(c_enter_vehicle_state_data) == 0x30) ? 1 : -1];
typedef char vehicle_ram_data_size[(sizeof(c_vehicle_ram_data) == 0x3c) ? 1 : -1];
typedef char actor_surprise_data_size[(sizeof(c_actor_surprise_data) == 0x38) ? 1 : -1];
typedef char presearch_data_size[(sizeof(c_presearch_data) == 0x3c) ? 1 : -1];
typedef char vehicle_flip_data_size[(sizeof(c_vehicle_flip_data) == 0x48) ? 1 : -1];

#endif // AI_BEHAVIOR_STATE_DATA_H
