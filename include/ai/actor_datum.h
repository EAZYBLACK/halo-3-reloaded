#ifndef AI_ACTOR_DATUM_H
#define AI_ACTOR_DATUM_H

#include <stddef.h>

#include "math/real_math_types.h"
#include "objects/object_reference_types.h"
#include "ai/sector_ref.h"
#include "ai/ai_point3d.h"
#include "ai/ai_direction.h"
#include "ai/ai_actions.h"
#include "ai/actor_moving.h"
#include "ai/recent_obstacle.h"
#include "ai/interaction_target.h"
#include "ai/joint_behavior_types.h"
#include "ai/hint_ref.h"
#include "ai/firing_position_ref.h"
#include "ai/path_types.h"
#include "ai/path_destination.h"

// Six-byte remembered firing-position entry; actor_flush_position_indices visits four entries.
struct actor_discarded_firing_position {
    union { short ticks; struct { unsigned char temporary; char unused; }; };
    firing_position_ref index;
};

// match: 0x51c5d8: retain actors.cpp's existing aggregate-return unit-index boundary.
struct s_actors_unit_index { long value; };

struct actor_persistent_movement {
    union {
        real_plane3d plane;
        struct { real_vector3d direction; float offset; };
    };
    float persistent_movement_distance;
    short persistent_movement_ticks;
};

struct actor_dialogue_entry {
    long index;
    long time;
};

struct behavior_stimulus {
    long type;
    short ticks;
    short desire;
};

// Sampled body pose of an actor's unit (actor_input_sample_position fills it; actor_datum + 0x34c).
struct actor_position_data {
    real_point3d head_position;                            // unit_get_head_position
    real_point3d body_position;                            // object_get_origin
    real_vector3d body_facing;
    s_location body_location;
    real_vector3d velocity;
};

// values of actor_danger_zone::danger_type
enum
{
    _actor_danger_zone_none = 0,
    _actor_danger_zone_suicide,
    _actor_danger_zone_tracking_projectile,
    _actor_danger_zone_exploding,
    _actor_danger_zone_vehicle,
    NUMBER_OF_ACTOR_DANGER_ZONE_TYPES
};

// values of actor_danger_zone::hostility
enum
{
    _actor_danger_hostility_enemy = 0,
    _actor_danger_hostility_friend,
    _actor_danger_hostility_self,
    NUMBER_OF_ACTOR_DANGER_ZONE_HOSTILITIES
};

// The danger the actor is currently reacting to (actor_datum + 0x4c4), filled by the assess_*_danger functions.
struct actor_danger_zone {
    short danger_type;
    short hostility;
    bool allow_dive_evasion;
    bool allow_brace_evasion;
    char communicated;
    bool attached_to_us;
    long object_index;
    long owner_unit_index;
    long pref_index;
    float danger_radius;
    real_point3d position;
    real_vector3d velocity;
    real_point3d predict_danger_position;
    float current_distance_from_actor;
    float current_distance_from_center;
    float bounding_sphere_radius;
    real_point3d bounding_sphere_center;
    short time_until_explosion;
};


// bits of actor_path::ignorable_object_flags
enum e_obstacle_flags
{
    _obstacle_ignore_bit = 0,
    _obstacle_leapable_bit,
    _obstacle_smashable_bit,
    _obstacle_vaultable_bit,
    _obstacle_mountable_bit,
    _obstacle_hoistable_bit,
    _obstacle_destructible_bit,
    _obstacle_decelerate_bit,
    _obstacle_ignore_actors_bit
};

// The path the actor is following (actor_datum + 0x72c).
// The first part of path_result (ai/path_result.h): everything but the search error report.
struct actor_path {
    bool valid;
    bool steps_finish_path;                             // (path_result: reaches the requested destination)
    bool obstacle_on_goal;
    c_ai_point3d start_point;
    c_path_destination endpoint;
    long ignorable_object_index;
    c_flags_no_init<long, short, 8> ignorable_object_flags;
    signed char step_count;
    signed char step_index;
    path_step steps[4];
};

// One candidate turn of a ground vehicle (generate_turns / rate_turn / test_turn), and the turn a directional ground
// vehicle is following (actor_datum + 0x85c).
struct turn_info {
    bool left;                                    // (debug_warthog_turn_info prints LEFT/RIGHT)
    bool rev;                                 // (debug_warthog_turn_info prints (REV))
    float angle;
    float rating;
    real_vector2d expected_facing;
    float world_orientation;
    short turn_index;
    float current_throttle;
    float last_throttle;
    float last_yaw_angle;
    float last_urgency;
    float current_yaw_angle;
    bool valid;
};

// values of hovering_turn_info::last_mode
enum
{
    _ghost_mode_move_and_turn_independent = 0,
    _ghost_mode_direct_to_target,
    k_nondirectional_ground_movement_mode_count
};

// Steering history of a nondirectional ground vehicle or a giant (actor_datum + 0x85c).
struct hovering_turn_info {
    float last_yaw_angle;
    float last_throttle_scale;
    float current_yaw_angle;
    float current_throttle_scale;
    short last_mode;                                 // 1 when driving straight along the path, 0 when moving freely
};

struct actor_morph_data {
    long last_morph_time;
    short morph_delay_ticks;
    short ticks_getting_damaged_outside_range;
    unsigned short ticks_since_getting_damaged_outside_range;
    short default_form;
    signed char currently_in_default_form;
    bool pending_form_is_default;
    bool pending_form_propagate;
    short pending_form;
    short pending_form_priority;
    short turtle_delay_ticks;
};

struct actor_situation {
    unsigned char known_enemies;
    short highest_prop_class;
    long highest_prop_class_prop_index;
    bool close_enemy;
};

typedef char actor_morph_data_size[(sizeof(actor_morph_data) == 0x18) ? 1 : -1];
typedef char actor_situation_size[(sizeof(actor_situation) == 0xc) ? 1 : -1];
typedef char actor_situation_close_enemy_offset[(offsetof(actor_situation, close_enemy) == 8) ? 1 : -1];

// bits of actor_datum::postcombat_flags
enum
{
    _postcombat_flags_approached_bit = 0,
    _postcombat_flags_approach_target_bit
};

// bits of actor_datum::covered_flags
enum
{
    _actor_covered_exited_bit = 0,
    _actor_covered_countdown_bit
};

// bits of actor_datum::target_flags
enum e_target_flags
{
    _ai_target_any_target_ever_bit = 0,
    _ai_target_region_chosen_this_tick_bit,
    _ai_target_loose_target_selection_bit,
    _ai_target_disallow_target_change_bit,
    k_target_flags_count
};

// bits of actor_datum::flags
enum
{
    _actor_control_moving_bit = 0,
    _actor_control_moving_forced_by_aiming_bit,
    _actor_control_crouching_bit,
    _actor_control_stuck_bit,
    _actor_control_anchored_bit,
    _actor_control_persistent_movement_override_valid_bit,
    _actor_control_jumping_targeted_bit,
    _actor_control_allow_poses_bit,
    _actor_control_weapon_lowered_bit,
    _actor_control_free_facing_vector_bit,
    _actor_control_face_exactly_bit,
    _actor_control_aiming_succeeded_bit,
    _actor_control_overcharging_weapon_bit,
    _actor_control_fire_burst_secondary_bit,
    _actor_control_next_burst_secondary_bit,
    _actor_control_moved_since_last_burst_bit,
    _actor_control_current_fire_target_visible_bit,
    _actor_control_current_fire_target_underwater_bit,
    _actor_control_current_fire_target_superballistic_bit,
    _actor_control_current_fire_target_bombardment_bit,
    _actor_control_current_fire_target_outside_active_area_bit,
    _actor_control_grenade_aim_at_prop_bit,
    _actor_control_grenade_scripted_bit,
    _actor_control_aiming_at_fire_target_bit,
    _actor_control_burst_aim_by_vector_bit,
    _actor_control_phase_destination_valid_bit,
    _actor_control_turn_and_run_to_arrive_bit,
    _actor_control_intend_to_move_bit,
    _actor_control_walk_path_bit,
    _actor_control_face_aiming_bit,
    _actor_control_equipment_target_valid_bit,
    _actor_control_tank_throttle_near_target_bit
};

// bits of actor_datum::weapon_flags
enum
{
    _actor_weapon_overheated_bit = 0
};

// bits of actor_datum::vehicle_flags
enum
{
    _vehicle_memory_need_vehicle_bit = 0,
    _vehicle_memory_attach_failed_bit,
    _vehicle_memory_scripted_entry_bit
};

// values of actor_datum::path_error_stage, path_error_info::error_stage
enum
{
    _path_error_stage_none = 0,
    _path_error_stage_first_threshold,
    _path_error_stage_second_threshold,
    _path_error_stage_third_threshold,
    k_path_error_stage_count,
    k_path_error_max_error_stage = 32
};

// values of actor_datum::flying_turn_movement_mode
enum e_nondirectional_flying_movement_mode
{
    _movement_mode_none = 0,
    _movement_mode_stop_and_turn,
    _movement_mode_move_and_turn,
    _movement_mode_move_and_turn_independent,
    k_nondirectional_flying_mode_count
};

// values of actor_datum::swarm_target_type
enum
{
    _swarm_target_none = 0,
    _swarm_target_object,
    _swarm_target_prop,
    _swarm_target_actor,
    k_swarm_target_count
};

// values of actor_datum::path_status, actor_datum::path_status_unsigned
enum
{
    _path_status_undefined = 0,
    _path_status_executing,
    _path_status_finished,
    _path_status_failed,
    _path_status_pending,
    k_path_status_count
};

// values of actor_datum::override_movement_type
enum
{
    NUMBER_OF_ACTOR_MOVEMENT_TYPES = 9,
    _actor_movement_type_berserk = 51,
    _actor_movement_type_flaming = 71,
    _actor_movement_type_asleep = 136,
    _actor_movement_type_alert,
    _actor_movement_type_combat,
    _actor_movement_type_armored,
    _actor_movement_type_protected,
    _actor_movement_type_panic = 145,
    _actor_movement_type_stunned = 186
};

// values of actor_datum::goal_status
enum
{
    _actor_goal_unknown = 0,
    _actor_goal_no_goal,
    _actor_goal_en_route,
    _actor_goal_achieved,
    k_actor_goal_count
};

// values of actor_datum::current_fire_target_type_unsigned, actor_datum::current_fire_target_type, actor_datum::fire_target_type
enum
{
    _actor_fire_target_none = 0,
    _actor_fire_target_prop,
    _actor_fire_target_manual_point,
    NUMBER_OF_ACTOR_FIRE_TARGETS
};

// values of actor_datum::vehicle_driver_type
enum
{
    _actor_vehicle_driver_none = 0,
    _actor_vehicle_driver_unknown,
    _actor_vehicle_driver_nondirectional_flying,
    _actor_vehicle_driver_nondirectional_ground,
    _actor_vehicle_driver_directional_flying,
    _actor_vehicle_driver_directional_ground,
    NUMBER_OF_ACTOR_VEHICLE_DRIVER_TYPES
};

// values of actor_datum::surprise_level
enum
{
    _actor_surprise_none = 0,
    _actor_surprise_unprepared_enemy_close,
    _actor_surprise_unprepared_damage,
    NUMBER_OF_ACTOR_SURPRISE_TYPES
};

// values of actor_datum::state_mode
enum
{
    _actor_mode_braindead = 0,
    _actor_mode_asleep,
    _actor_mode_awake,
    _actor_mode_alert,
    _actor_mode_combat,
    _actor_mode_retreat,
    NUMBER_OF_ACTOR_MODES
};

// values of actor_datum::look_type
enum
{
    _look_type_none = 0,
    _look_type_idle,
    _look_type_default,
    k_look_type_count
};

// values of actor_datum::fire_state
enum
{
    _actor_fire_state_none = 0,
    _actor_fire_state_holding,
    _actor_fire_state_bursting,
    _actor_fire_state_pausing,
    _actor_fire_state_wild,
    NUMBER_OF_ACTOR_FIRE_STATES
};

// values of actor_datum::cover_friend_behavior_index
enum
{
    _________BEHAVIOR_GROUPING_GENERAL________ = 0,
    _root_behavior,
    _null_behavior,
    _null_discrete_behavior,
    _obey_behavior,
    _guard_behavior,
    _follow_behavior,
    _ready_behavior,
    _smash_obstacle_impulse,
    _destroy_obstacle_behavior,
    _perch_behavior,
    _coverfriend_behavior,
    _blind_panic_behavior,
    _combat_behavior,
    _________BEHAVIOR_GROUPING_BROKEN________,
    _broken_behavior,
    _huddle_impulse,
    _huddle_behavior,
    _kamikaze_behavior,
    _broken_kamikaze_impulse,
    _broken_berserk_impulse,
    _broken_flee_impulse,
    _broken_scatter_impulse,
    _________BEHAVIOR_GROUPING_ENGAGE________,
    _equipment_impulse,
    _engage_behavior,
    _fight_behavior,
    _melee_charge_behavior,
    _melee_leaping_charge_behavior,
    _surprise_behavior,
    _grenade_impulse,
    _anti_vehicle_grenade_impulse,
    _stalk_behavior,
    _flank_behavior,
    _berserk_wander_impulse,
    _stalker_camo_control_impulse,
    _leader_abandoned_charge_impulse,
    _unassailable_enemy_grenade_impulse,
    _perimeter_behavior,
    _perimeter_timeout_component,
    _perimeter_spew_component,
    _________BEHAVIOR_GROUPING_BERSERK________,
    _shield_depleted_berserk_impulse,
    _last_man_berserk_impulse,
    _stuck_with_grenade_berserk_impulse,
    _________BEHAVIOR_GROUPING_PRESEARCH_______,
    _presearch_behavior,
    _presearch_uncover_impulse,
    _destroy_cover_behavior,
    _suppress_behavior,
    _grenade_uncover_impulse,
    _leap_on_cover_behavior,
    _________BEHAVIOR_GROUPING_LEADER________,
    _search_sync_behavior,
    _engage_sync_behavior,
    _________BEHAVIOR_GROUPING_SEARCH________,
    _search_behavior,
    _uncover_behavior,
    _investigate_behavior,
    _pursuit_sync_behavior,
    _find_pursuit_behavior,
    _refresh_target_impulse,
    _sense_target_impulse,
    _postsearch_behavior,
    _coverme_investigate_impulse,
    _________BEHAVIOR_GROUPING_SELF_DEFENSE________,
    _self_preservation_behavior,
    _cover_behavior,
    _cover_peek_behavior,
    _avoid_behavior,
    _evasion_impulse,
    _dive_impulse,
    _danger_cover_impulse,
    _danger_crouch_impulse,
    _proximity_melee_impulse,
    _proximity_self_preserve_impulse,
    _unreachable_enemy_self_preservation_impulse,
    _unassailable_enemy_self_preservation_impulse,
    _scary_target_self_preservation_impulse,
    _emerge_behavior,
    _shield_depleted_cover_impulse,
    _________BEHAVIOR_GROUPING_RETREAT________,
    _retreat_behavior,
    _retreat_grenade_impulse,
    _flee_behavior,
    _cower_behavior,
    _low_shield_retreat_impulse,
    _scary_target_retreat_impulse,
    _leader_dead_retreat_impulse,
    _peer_dead_retreat_impulse,
    _danger_retreat_impulse,
    _proximity_retreat_impulse,
    _charge_when_cornered_impulse,
    _surprise_retreat_impulse,
    _overheated_weapon_retreat_impulse,
    _________BEHAVIOR_GROUPING_AMBUSH________,
    _ambush_behavior,
    _coordinated_ambush_behavior,
    _proximity_ambush_impulse,
    _vulnerable_enemy_ambush_impulse,
    _nowhere_to_run_ambush_impulse,
    _________BEHAVIOR_GROUPING_VEHICLE________,
    _enter_vehicle_behavior,
    _vehicle_enter_friendly_impulse,
    _vehicle_enter_impulse,
    _vehicle_entry_engage_impulse,
    _vehicle_board_behavior,
    _vehicle_fight_behavior,
    _vehicle_fight_boost_component,
    _vehicle_charge_behavior,
    _vehicle_ram_behavior,
    _vehicle_cover_behavior,
    _damage_vehicle_cover_impulse,
    _exposed_rear_cover_impulse,
    _player_endagered_cover_impulse,
    _vehicle_avoid_behavior,
    _vehicle_pickup_behavior,
    _vehicle_pickup_player_behavior,
    _vehicle_exit_impulse,
    _danger_vehicle_exit_impulse,
    _vehicle_flip_impulse,
    _vehicle_flip_behavior,
    _vehicle_turtle_impulse,
    _vehicle_engage_patrol_impulse,
    _vehicle_engage_wander_impulse,
    _________BEHAVIOR_GROUPING_POSTCOMBAT________,
    _postcombat_behavior,
    _postpostcombat_behavior,
    _check_friend_behavior,
    _shoot_corpse_behavior,
    _postcombat_approach_behavior,
    _________BEHAVIOR_GROUPING_ALERT________,
    _alert_behavior,
    _________BEHAVIOR_GROUPING_IDLE________,
    _idle_behavior,
    _wander_behavior,
    _flight_wander_behavior,
    _patrol_behavior,
    _sleep_behavior,
    _________BEHAVIOR_GROUPING_BUGGERS________,
    _bugger_group_uncover_behavior,
    _________BEHAVIOR_GROUPING_SWARMS________,
    _swarm_root_behavior,
    _swarm_attack_behavior,
    _support_attack_behavior,
    _infect_impulse,
    _swarm_scatter_behavior,
    _________BEHAVIOR_GROUPING_COMBATFORMS________,
    _combatform_berserk_control_impulse,
    _flood_eject_parasite_behavior,
    _________BEHAVIOR_GROUPING_SENTINELS________,
    _sentinel_enforcer_weapon_control_impulse,
    _grapple_behavior,
    _________BEHAVIOR_GROUPING_GUARDIANS________,
    _surge_behavior,
    _guardian_proximity_surge_impulse,
    _guardian_danger_surge_impulse,
    _guardian_isolation_surge_impulse,
    _________BEHAVIOR_GROUPING_PUREFORMS________,
    _pureform_group_morph_impulse,
    _pureform_arrival_morph_impulse,
    _pureform_default_form_impulse,
    _pureform_search_morph_impulse,
    _pureform_stealth_active_camo_control_impulse,
    _pureform_stealth_damage_morph_impulse,
    _pureform_stealth_stalk_behavior,
    _stalk_thwarted_component,
    _pureform_stealth_stalk_group_behavior,
    _pureform_stealth_charge_recover_behavior,
    _pureform_ranged_proximity_morph_impulse,
    _pureform_tank_distance_damage_morph_impulse,
    _pureform_tank_throttle_control_impulse,
    _pureform_stealth_morph_behavior,
    _pureform_tank_morph_behavior,
    _pureform_ranged_morph_behavior,
    _pureform_ranged_turtle_behavior,
    _pureform_ranged_uncover_behavior,
    _________BEHAVIOR_GROUPING_SCARAB________,
    _scarab_root_behavior,
    _scarab_cure_isolation_behavior,
    _scarab_combat_behavior,
    _scarab_fight_behavior,
    _scarab_target_lock_impulse,
    _scarab_search_behavior,
    _scarab_search_pause_behavior,
    _________BEHAVIOR_GROUPING_ATOMS________,
    _go_to_behavior,
    _________BEHAVIOR_GROUPING_ACTIVITIES___,
    _activity_behavior,
    _posture_behavior,
    _activity_default_behavior,
    _________BEHAVIOR_GROUPING_SPECIAL________,
    _formation_behavior,
    _scared_by_leader_behavior,
    _stunned_behavior,
    _cure_isolation_behavior,
    _deploy_turret_behavior,
    NUMBER_OF_BEHAVIORS
};

// values of actor_datum::attachment_status
enum
{
    _vehicle_attachment_none = 0,
    _vehicle_attachment_pending,
    _vehicle_attachment_recent,
    _vehicle_attachment_locked,
    _vehicle_attachment_inaccessible
};

// values of actor_datum::aim_type
enum
{
    _aim_type_none = 0,
    _aim_type_idle,
    _aim_type_default,
    _aim_type_facing,
    _aim_type_facing_fixed,
    k_aim_type_count
};

// values of actor_datum::combat_status, command_script_datum::forced_combat_status, command_script_datum::abort_on_combat_status_level
enum
{
    _actor_combat_status_asleep = 0,
    _actor_combat_status_idle,
    _actor_combat_status_alert,
    _actor_combat_status_active,
    _actor_combat_status_uninspected,
    _actor_combat_status_definite,
    _actor_combat_status_certain,
    _actor_combat_status_visible,
    _actor_combat_status_clear_los,
    _actor_combat_status_dangerous,
    NUMBER_OF_ACTOR_COMBAT_STATUS_LEVELS
};

// values of actor_datum::swarm_action, swarm_creature_state::last_action
enum
{
    _swarm_action_none = 0,
    _swarm_action_attack_target,
    _swarm_action_swarm_target,
    _swarm_action_hound,
    _swarm_action_attached_to_enemy,
    _swarm_action_infect,
    _swarm_action_scatter,
    _swarm_action_obey,
    k_swarm_action_count
};

// values of actor_datum::glance_priority
enum
{
    _glance_priority_look = 0,
    _glance_priority_aim,
    _glance_priority_face
};

// Actor state stored in the actor_data pool.
struct actor_datum {
    short identifier;                             // datum salt
    // meta:
    struct {                                      // March actor->meta
        short type;
        bool general_update;
        bool swarm;
        signed char frozen;
        bool active;
        bool squadless;
        bool force_active;
        unsigned char disposable;
        bool erase_next_tick;
        bool allowed_to_refresh_status;
        float original_vitality;
        union { long unit_index; s_actors_unit_index unit_index_reference; };
        long swarm_index;
        long next_actor_index;
        short team_index;
        bool squad_limbo;
        long prevehicle_squad_index;
        short squad_adoption_timeout;
        short squad_adoption_attempts;
        short outside_map_ticks;                      // (actor_general_update)
        short equipment_use_flags;              // (actor_new drop conditions)
        long squad_index;
        long starting_location_name;
        short fire_team_index;
        short starting_location_index;
        signed char pathfinding_timeslice;
        bool perception_timeslice;
        short pathfinding_service_timer;
        short perception_service_timer;
        long spawn_time;
        long first_active_time;
        long last_active_time;
        long last_in_pvs_time;                             // squadless_attach_actor stores game time
        long inactive_erase_time;
        short highest_prop_status_timer;
        short highest_prop_state_timer;
        union { long character_index; long character_definition_index; };
        long character_equipment_definition_index;                         // (actor_new selects equipment)
        long first_prop_ref_index;
        float min_trackable_weight;
        long clump_index;
        long clump_next_actor_index;
    };
    // state:
    char behavior_state_data[0x200];
    short behavior_state_offsets[8];
    short leaf_layer;
    invitation_data invitation[4];
    long behavior_check_timer[14];                    // behavior cooldown timestamps
    short state_mode;
    short combat_status;
    long combat_status_timer;
    behavior_stimulus behavior_stimulus[5];
    unsigned long stimulus_flags;
    bool group_searching;
    bool disallow_retreating;
    unsigned char arrived;
    bool blind;
    unsigned char deaf;
    bool flying;
    bool carrying_turret;
    bool had_visible_enemy;                           // actor_combat_status_update latches combat status >= 7
    bool stowed;
    bool force_weapon_up;                               // ai_scripting_set_weapon_up (March stb 818)
    bool dont_do_avoidance;
    bool searching;
    bool suppress_combat;
    bool broken;
    bool berserk;
    union {
        signed char covered_flags;
        // covered is the low two bits (actor_set_covered: cover_flags |= 1, &= ~2; retail 0x825308e0 rlwimi r6,r7,0,30,31);
        // the console allocates bit-fields from the most significant bit, x86 from the least.
        struct {
#if defined(_XBOX) && !defined(__clang__)
            signed char rest : 6;
            signed char covered : 2;
#else
            signed char covered : 2;
            signed char rest : 6;
#endif
        };
    };
    bool desired_berserk;
    bool desired_stowed;
    signed char not_sleeping_ticks;
    short berserk_ticks;
    short covered_ticks;
    // input:
    actor_position_data position;
    bool in_midair;
    bool underwater;
    bool climbing;
    bool driver;
    bool passenger;
    bool gunner;
    bool boarding;
    bool carrying_player;
    long root_vehicle_index;
    short vehicle_driver_type;
    unsigned short vehicle_state;
    // input:
    long gunning_unit_index;
    bool movement_disallowed;
    bool pathfinding_location_valid;
    c_ai_point3d pathfinding_point;
    c_sector_ref sector_ref;
    real_vector3d facing_vector;
    real_vector3d aiming_vector;
    real_vector3d looking_vector;
    real_vector3d looking_left_vector;
    real_vector3d looking_up_vector;
    float scariness;
    float body_vitality;
    float shield_vitality;
    float recent_body_damage;
    float recent_shield_damage;
    bool player_weighting_valid;                     // ai_dialogue caches dialogue_player_weighting here; actors clears it every update
    float player_weighting;                          // ai_dialogue: the cached weight
    c_recent_obstacle recent_obstacles[3];
    c_interaction_target interaction_target;
    // memory:
    long recent_dead_peer_time;
    short ticks_since_enemy_engaged;
    long last_damage_vocalization_time;
    short most_recent_interest;
    actor_dialogue_entry recent_interest_objects[4];
    long current_interest_object_index;                    // actor_looking_flush_deleted_object clears this pair
    float current_interest_object_interest;
    long postcombat_flags;
    c_sector_ref last_valid_sector;
    c_ai_point3d last_valid_pathfinding_point;
    bool pathfinding_currently_invalid;            // actor_find_pathfinding_location: no valid sector (else it copies it above)
    short chorus_vocalization_index;                   // actors name; ai_dialogue stores the speech item's vocalization
    short chorus_vocalization_delay_ticks;               // actors name; ai_dialogue stores a random delay in ticks
    signed char chorus_pitch_range_index;         // s_game_sound_deterministic_permutation.pitch_range_index (actors passes &0x47a to the vocalize call)
    signed char chorus_permutation_index;         // s_game_sound_deterministic_permutation.permutation_index
    bool armored;                              // (actor_input_update observes shield loss)
    short protecting;
    actor_morph_data morph;
    actor_situation situation;
    union { short target_flags; unsigned short targeting_flags; };
    short preferred_target_team_index;                     // ai_scripting_prefer_target_team
    long preferred_ai_index;                   // an ai_index set by script (hs_function 0x2c5da0); perception matches prop owners against it
    union { long target_prop_index; long combat_target_prop_index; };
    union { long target_marker_name; long targeting_marker; };
    union { unsigned long retreat_target_prop_index_unsigned; long retreat_target_prop_index; };
    long target_occluding_object_index;
    long since_any_target_visible_timer;                              // ticks: perception counts it up, reset on a new target
    union {
        unsigned short target_group_unsigned;           // perception compares the unsigned identifier
        short target_group;                        // No target uses the signed -1 sentinel.
    };
    // perception: salience of an unowned prop when target_group is set; actors clears it
    unsigned char target_group_include_player;
    actor_danger_zone danger_zone;
    // stimuli:
    short surprise_level;
    long surprise_prop_index;
    bool stunned;
    float stun_level;
    real_vector3d stunned_vector;
    long cover_friend_actor_index;
    unsigned short cover_friend_behavior_index;
    short cover_friend_dialogue_type;
    long tracking_projectile_start_time;         // (March 0x534)
    long tracking_projectile_last_time;          // (March 0x538)
    // activity:
    short activity_index;                         // March assert actor->activity.activity_index
    short activity_variant_index;
    short activity_point_set_index;
    bool starting_location_activity;
    // vehicle:
    long attached_vehicle_index;
    long attached_seat_unit_index;
    float attached_seat_score;                      // (ai_vehicles reservation score)
    short vehicle_flags;                    // seat reservation/entry bits (actors, ai_vehicles, behavior)
    union { unsigned short attached_seat_index_unsigned; short attached_seat_index; };
    short attachment_status;                         // Vehicle entry preference.
    short attachment_pending_ticks;
    short attachment_locked_ticks;
    short attachment_failure_ticks;
    short attachment_recent_ticks;
    long recent_vehicle_index;
    short recent_seat_index;
    short recent_vehicle_exit_ticks;
    short recent_vehicle_disallow_ticks;                     // ai_vehicles name; actor_stimulus sets 15 s on vehicle eviction
    short disallow_vehicle_exit_ticks;                      // (actor_handle_seat_attach 10-second delay)
    long vehicle_turtling_time;
    // player:
    unsigned char crouch_blocking_player_line_of_fire;
    unsigned char moving_into_player_line_of_fire;
    short crouch_timer;
    short moving_into_player_line_of_fire_timer;
    unsigned char player_looking_at_me;       // actor_player_looking_update
    bool greeting_stare;                             // actor_player_prop_state_refresh latches a close player
    short player_looking_ticks;
    short player_looking_index;
    float in_front_distance;
    union { unsigned short player_index_interested_unsigned; short player_index_interested; };
    short player_interested_ticks;
    short player_uninterested_ticks;                           // (ai_vehicles pickup state machine)
    // emotions:
    float instantaneous_danger;
    float perceived_danger;
    bool ignorant_of_broken_surfaces;
    long last_vehicle_charge_time;
    struct {                                      // March actor->firing_positions
        bool current_position_found_outside_range;
        bool search_areas_available;
        bool current_position_is_goal;
        short goal_status;
        long dynamic_firing_set_index;
        long dynamic_firing_set_support_object_index;
        short dynamic_firing_set_support_object_inaccessible_ticks;
        short current_discarded_firing_positions_entry;
        actor_discarded_firing_position firing_positions[4];
        union { int current_position_index_value; firing_position_ref current_position_index; };
        c_ai_point3d proxy_point;
        bool proxy_valid;
    };
    // orders, look:
    short aim_type;
    c_ai_direction aim_direction;
    short look_type;
    c_ai_direction look_direction;
    bool look_force_weapon_down;
    // orders, move:
    // orders, combat:
    // orders, swarm:
    struct {                                      // control state from dive_into_cover on (4-byte aligned)
        bool dive_into_cover;
        bool panicked;                           // behavior_flee_control; actor_get_movement_type selects 145
        bool flaming;                       // actor_get_movement_type's higher-priority movement override
        bool move_face_exactly;
        bool override_movement_direction;
        bool override_throttle;                   // Enables the movement speed override.
        long override_movement_type;
        union { real_point3d override_movement_direction_vector_as_point; real_vector3d override_movement_direction_vector; };
        float override_throttle_value;                       // Requested movement speed.
        bool order_jump;
        bool order_jump_leap;
        bool jump_boosted;
        bool order_jump_targeted;
        real_vector2d order_jump_alignment_vector;
        float order_jump_target_horizontal_vel;
        float order_jump_target_vertical_vel;
        long order_jump_target_pref_index;
        float scripted_turn_urgency;
        bool ignore_obstacles;                        // cs_ignore_obstacles (ai_atoms copies the command script's flag)
        bool scripted_disallow_movement;
        bool zig_zag;
        bool smart_boost;
        bool walk;
        bool allow_poses;
        bool allow_moving_poses;                               // set only by behavior_wander_control
        bool allow_path_jump;
        bool stationary_crouch;
        bool moving_crouch;
        bool disallow_combat_crouch;
        bool throttle_vehicle_speed;                 // scripted vehicle throttle (ai_vehicles, actor_moving, vehicle movement)
        float throttle_vehicle_desired;
        bool shoot_at_target;
        bool bombard_target;
        bool abort_burst;
        bool override_firing_restrictions;
        long fire_target_type;
        union { c_ai_point3d fire_target_point; long fire_target_prop_index; };
        bool disregard_visibility;
        bool use_secondary_trigger;
        union { bool lower_weapon; bool lower_weapon_alternate; };
        bool raise_weapon;
        unsigned char swarm_action;
        unsigned char swarm_target_type;
        long swarm_target_index;
    };
    c_ai_action actions;
    // control:
    long flags;
    // control, path:
    c_destination_orders destination_orders;      // March actor->control.path.destination_orders
    union { short path_status; unsigned short path_status_unsigned; };                             // Signed path state.
    bool path_refreshed_this_tick;
    short path_failure_count;
    // control, path, path:
    actor_path path;
    union {
        path_error_info path_error_info;
        struct {
            short path_error_stage;
            short path_error_num_thresholds;
            path_step_source failed_thresholds[3];
        };
    };
    // control:
    real_point3d stuck_point;
    short stuck_ticks;
    short isolation_count;                        // Isolation level used by the guardian surge.
    real_vector3d moving_towards_vector;
    real_vector3d moving_forced_aim_direction;
    union {
        actor_persistent_movement persistent_movement;
        struct {
            real_plane3d persistent_movement_plane;
            float persistent_movement_distance;
            short persistent_movement_ticks;
            short move_freeze_ticks;              // ai_dialogue raises it to a tick count (behavior.cpp agrees)
        };
    };
    short suppress_shooting_ticks;
    real_vector2d jump_alignment_vector;
    float jump_target_horizontal_vel;
    float jump_target_vertical_vel;
    long jump_target_pref_index;
    long deceleration_object_index;
    short deceleration_ticks;
    long last_deceleration_to_zero_time;
    union {                                       // 52 bytes of movement-controller state (actors clears all of it)
        struct {
            bool flying_turn_servo_to_target;
            bool flying_turn_finished;
            short flying_turn_movement_mode;
            union {                               // ground speed override / flying steering history
                float turn_angle_value;
                float flying_turn_last_yaw_angle;
            };
            float flying_turn_current_yaw_angle;
            float flying_turn_last_pitch_angle;
            float flying_turn_current_pitch_angle;
            float flying_turn_urgency;
            real_vector3d flying_turn_current_throttle;
            real_vector3d flying_turn_last_throttle;
        };
        turn_info turn;                   // directional ground vehicles (March debug_warthog_turn_info)
        hovering_turn_info hovering_turn;            // nondirectional ground vehicles and the giant scarab
    };
    short glance_priority;
    short glance_timer;
    c_ai_direction glance_direction;
    long idle_major_change_time;
    long idle_major_timer;
    long idle_minor_timer;
    c_ai_direction idle_major_direction;
    c_ai_direction idle_minor_direction;
    long pose_timer;
    real_vector3d desired_facing_vector;
    real_vector3d desired_aiming_vector;
    real_vector3d desired_looking_vector;
    short zig_zag_ticks;
    short emotion_ticks;                           // ai_dialogue sets it with the emotion of a dialogue event
    short weapon_flags;
    short fire_state;                           // Signed combat aiming mode.
    short fire_state_timer;
    short burst_disable_timer;
    short trigger_delay_timer;
    short blocked_timer;
    short special_fire_delay;
    short special_fire_deny_attempts;
    float accuracy;
    float burst_distance;
    long last_burst_start_time;
    short blocked_projectiles_count;
    union { short current_fire_target_type; unsigned short current_fire_target_type_unsigned; };               // March actor->control.current_fire_target_type
    union {
        long current_fire_target_prop_index;
        c_ai_point3d current_fire_target_manual_point;
    };
    long current_fire_target_timer;
    short current_fire_target_line_of_sight;
    short player_blocking_ticks;
    long last_player_blocking_time;
    c_ai_point3d current_fire_target_position;
    float current_fire_target_range;
    real_vector3d current_fire_target_aim_vector;
    float current_fire_target_distance;
    c_ai_point3d burst_initial_position;
    real_point3d burst_origin;
    real_vector3d burst_relative_position;
    real_vector3d burst_adjustment;
    real_point3d burst_target;
    float burst_aim_by_vector_velocity;
    real_vector3d burst_aim_vector;
    float burst_error;
    float burst_damage_modifier;                         // Scales actor damage.
    short grenade_request_ticks;                          // (ai_atoms name; read as a signed short)
    long grenade_last_throw_time;
    c_ai_point3d grenade_current_target;
    long grenade_current_prop_index;
    long grenade_current_ignore_object_index;
    real_vector3d grenade_current_aim_vector;
    float grenade_current_aim_speed;
    c_ai_point3d equipment_target;
    long last_hop_time;
    c_ai_point3d phase_destination;
    bool anchor_valid;
    real_point3d anchor_point;
    // output:
    long output_movement_type;
    // output, animation:
    long output_animation_impulse;
    real_vector2d output_animation_alignment_vector;
    // output:
    unsigned short output_aiming_speed;
    unsigned int output_control_flags;
    real_vector3d output_throttle;
    float output_analog_primary_trigger;
    float output_analog_secondary_trigger;
    real_vector3d output_facing_vector;
    real_vector3d output_aiming_vector;
    real_vector3d output_looking_vector;
    real_point3d output_gaze_position;
    long first_command_script_index;
    long commands_active_list;
    short commands_cl_layer;
};
typedef char actor_datum_off_override_throttle[(offsetof(actor_datum, override_throttle) == 0x621) ? 1 : -1];
typedef char actor_datum_off_override_throttle_value[(offsetof(actor_datum, override_throttle_value) == 0x634) ? 1 : -1];
typedef char actor_datum_off_zig_zag[(offsetof(actor_datum, zig_zag) == 0x656) ? 1 : -1];
typedef char actor_datum_off_burst_damage_modifier[(offsetof(actor_datum, burst_damage_modifier) == 0x9bc) ? 1 : -1];
typedef char actor_datum_off_zig_zag_ticks[(offsetof(actor_datum, zig_zag_ticks) == 0x904) ? 1 : -1];
typedef char actor_datum_off_last_hop_time[(offsetof(actor_datum, last_hop_time) == 0xa00) ? 1 : -1];
typedef char actor_datum_abort_burst_offset[(offsetof(actor_datum, abort_burst) == 0x666) ? 1 : -1];
typedef actor_datum s_actor_datum;

typedef char actor_datum_off_override_movement_direction_vector[(offsetof(actor_datum, override_movement_direction_vector) == 0x628) ? 1 : -1];

typedef char actor_firing_position_entry_size[(sizeof(actor_discarded_firing_position) == 6) ? 1 : -1];
typedef char actor_datum_off_firing_positions[(offsetof(actor_datum, firing_positions) + offsetof(actor_discarded_firing_position, index) == 0x5ba) ? 1 : -1];
typedef char actor_datum_off_control[((int)&((actor_datum *)0)->aim_type == 0x5e8) ? 1 : -1];
typedef char actor_datum_control_span[(offsetof(actor_datum, actions) - offsetof(actor_datum, aim_type) == 0xa0) ? 1 : -1];
typedef char actor_datum_off_dialogue_object[((int)&((actor_datum *)0)->current_interest_object_index == 0x454) ? 1 : -1];
typedef char actor_datum_off_dialogue_distance[((int)&((actor_datum *)0)->current_interest_object_interest == 0x458) ? 1 : -1];
typedef char actor_datum_off_aim_910[((int)&((actor_datum *)0)->trigger_delay_timer == 0x910) ? 1 : -1];
typedef char actor_datum_off_aim_9a8[((int)&((actor_datum *)0)->burst_aim_by_vector_velocity == 0x9a8) ? 1 : -1];
typedef char actor_datum_off_aim_9c4[((int)&((actor_datum *)0)->grenade_last_throw_time == 0x9c4) ? 1 : -1];
typedef char actor_datum_off_9dc[((int)&((actor_datum *)0)->grenade_current_ignore_object_index == 0x9dc) ? 1 : -1];
typedef char actor_datum_off_output_speed[((int)&((actor_datum *)0)->output_aiming_speed == 0xa34) ? 1 : -1];
typedef char actor_datum_off_output_gaze[((int)&((actor_datum *)0)->output_gaze_position == 0xa74) ? 1 : -1];

typedef char actor_datum_off_combat_active[((int)&((actor_datum *)0)->had_visible_enemy == 0x33b) ? 1 : -1];
typedef char actor_datum_off_player_seen[((int)&((actor_datum *)0)->greeting_stare == 0x583) ? 1 : -1];

typedef char actor_datum_off_visible[((int)&((actor_datum *)0)->crouch_blocking_player_line_of_fire == 0x57c) ? 1 : -1];
typedef char actor_datum_off_visibility_ticks[((int)&((actor_datum *)0)->moving_into_player_line_of_fire_timer == 0x580) ? 1 : -1];
typedef char actor_datum_off_nearest_object[((int)&((actor_datum *)0)->in_front_distance == 0x588) ? 1 : -1];
typedef char actor_datum_off_boosted[((int)&((actor_datum *)0)->jump_boosted == 0x63a) ? 1 : -1];
typedef char actor_datum_off_pose_allowed[((int)&((actor_datum *)0)->allow_poses == 0x659) ? 1 : -1];
typedef char actor_datum_off_path_disabled[((int)&((actor_datum *)0)->path_refreshed_this_tick == 0x726) ? 1 : -1];
typedef char actor_datum_off_path_failures[((int)&((actor_datum *)0)->path_failure_count == 0x728) ? 1 : -1];
typedef char actor_datum_off_persistent[((int)&((actor_datum *)0)->persistent_movement == 0x820) ? 1 : -1];
typedef char actor_datum_off_obstacle[((int)&((actor_datum *)0)->deceleration_object_index == 0x850) ? 1 : -1];
typedef char actor_datum_off_obstacle_ticks[((int)&((actor_datum *)0)->deceleration_ticks == 0x854) ? 1 : -1];
typedef char actor_datum_off_jump_aim[((int)&((actor_datum *)0)->jump_alignment_vector == 0x83c) ? 1 : -1];
typedef char actor_datum_off_jump_horizontal[((int)&((actor_datum *)0)->jump_target_horizontal_vel == 0x844) ? 1 : -1];
typedef char actor_datum_off_jump_vertical[((int)&((actor_datum *)0)->jump_target_vertical_vel == 0x848) ? 1 : -1];

typedef char actor_datum_size_stim[(sizeof(behavior_stimulus) == 8) ? 1 : -1];
typedef char actor_datum_size_position[(sizeof(actor_position_data) == 0x34) ? 1 : -1];
typedef char actor_datum_size_danger_zone[(sizeof(actor_danger_zone) == 0x58) ? 1 : -1];
typedef char actor_datum_size_path[(sizeof(actor_path) == 0xb0) ? 1 : -1];
typedef char actor_datum_size_actor[(sizeof(actor_datum) == 0xa8c) ? 1 : -1];
typedef char actor_datum_off_vehicle_turn_index[(offsetof(actor_datum, turn) + offsetof(turn_info, turn_index) == 0x874) ? 1 : -1];
typedef char actor_datum_off_path_error_info[(offsetof(actor_datum, path_error_info) == 0x7dc) ? 1 : -1];
typedef char actor_datum_off_failed_thresholds[(offsetof(actor_datum, failed_thresholds) == 0x7e0) ? 1 : -1];
typedef char actor_datum_off_output_alignment[(offsetof(actor_datum, output_animation_alignment_vector) == 0xa2c) ? 1 : -1];
typedef char actor_datum_off_script_layer[(offsetof(actor_datum, commands_cl_layer) == 0xa88) ? 1 : -1];
typedef char actor_datum_off_boarding_dialogue_active[((int)&((actor_datum *)0)->player_looking_at_me == 0x582) ? 1 : -1];
typedef char actor_datum_off_boarding_dialogue_ticks[((int)&((actor_datum *)0)->player_looking_ticks == 0x584) ? 1 : -1];
typedef char actor_datum_off_boarding_dialogue_player_index[((int)&((actor_datum *)0)->player_looking_index == 0x586) ? 1 : -1];
typedef char actor_datum_off_recent_obstacles[((int)&((actor_datum *)0)->recent_obstacles == 0x404) ? 1 : -1];
typedef char actor_datum_off_invitations[((int)&((actor_datum *)0)->invitation == 0x288) ? 1 : -1];
typedef char actor_datum_off_interaction_target[((int)&((actor_datum *)0)->interaction_target == 0x41c) ? 1 : -1];
typedef char actor_datum_off_dialogue_entries[((int)&((actor_datum *)0)->recent_interest_objects == 0x434) ? 1 : -1];
typedef char actor_datum_off_flee_movement[((int)&((actor_datum *)0)->panicked == 0x61d) ? 1 : -1];
typedef char actor_datum_off_flying_throttle[((int)&((actor_datum *)0)->flying_turn_current_throttle == 0x874) ? 1 : -1];
typedef char actor_datum_off_ignore_obstacles[((int)&((actor_datum *)0)->ignore_obstacles == 0x654) ? 1 : -1];
typedef char actor_datum_off_throttle_override_valid[((int)&((actor_datum *)0)->throttle_vehicle_speed == 0x65f) ? 1 : -1];
typedef char actor_datum_off_throttle_override[((int)&((actor_datum *)0)->throttle_vehicle_desired == 0x660) ? 1 : -1];
typedef char actor_datum_off_vehicle_turn[((int)&((actor_datum *)0)->turn == 0x85c) ? 1 : -1];
typedef char actor_datum_off_ground_steering[((int)&((actor_datum *)0)->hovering_turn == 0x85c) ? 1 : -1];
typedef char actor_datum_off_attention_level[((int)&((actor_datum *)0)->glance_priority == 0x890) ? 1 : -1];
typedef char turn_info_size[(sizeof(turn_info) == 0x34) ? 1 : -1];
typedef char turn_info_off_index[((int)&((turn_info *)0)->turn_index == 0x18) ? 1 : -1];
typedef char turn_info_off_valid[((int)&((turn_info *)0)->valid == 0x30) ? 1 : -1];
typedef char actor_datum_off_previous_aim[((int)&((actor_datum *)0)->idle_minor_direction == 0x8c8) ? 1 : -1];
typedef char actor_datum_off_output_animation[((int)&((actor_datum *)0)->output_movement_type == 0xa24) ? 1 : -1];
typedef char actor_path_off_final_point[((int)&((actor_path *)0)->steps_finish_path == 0x01) ? 1 : -1];
typedef char actor_path_off_start_point[((int)&((actor_path *)0)->start_point == 0x04) ? 1 : -1];
typedef char actor_path_off_destination_vector[((int)&((actor_path *)0)->endpoint.m_alignment == 0x24) ? 1 : -1];
typedef char actor_path_off_destination_sector[((int)&((actor_path *)0)->endpoint.m_sector_ref == 0x30) ? 1 : -1];
typedef char actor_path_off_destination_distance[((int)&((actor_path *)0)->endpoint.m_target_radius == 0x34) ? 1 : -1];
typedef char actor_datum_off_outside_bsp[((int)&((actor_datum *)0)->outside_map_ticks == 0x2c) ? 1 : -1];
typedef char actor_datum_off_equipment_conditions[((int)&((actor_datum *)0)->equipment_use_flags == 0x2e) ? 1 : -1];
typedef char actor_datum_off_equipment[((int)&((actor_datum *)0)->character_equipment_definition_index == 0x60) ? 1 : -1];
typedef char actor_datum_off_child_test_times[((int)&((actor_datum *)0)->behavior_check_timer == 0x2c8) ? 1 : -1];
typedef char actor_datum_off_dialogue_sector[((int)&((actor_datum *)0)->last_valid_sector == 0x460) ? 1 : -1];
typedef char actor_datum_off_dialogue_point[((int)&((actor_datum *)0)->last_valid_pathfinding_point == 0x464) ? 1 : -1];
typedef char actor_datum_off_had_shield[((int)&((actor_datum *)0)->armored == 0x47c) ? 1 : -1];
typedef char actor_datum_off_reserved_distance[((int)&((actor_datum *)0)->attached_seat_score == 0x558) ? 1 : -1];
typedef char actor_datum_off_attach_timer[((int)&((actor_datum *)0)->attachment_pending_ticks == 0x562) ? 1 : -1];
typedef char actor_datum_off_exited_vehicle[((int)&((actor_datum *)0)->recent_vehicle_index == 0x56c) ? 1 : -1];
typedef char actor_datum_off_detach_timer[((int)&((actor_datum *)0)->recent_vehicle_exit_ticks == 0x572) ? 1 : -1];
typedef char actor_datum_off_seat_attach_timer[((int)&((actor_datum *)0)->disallow_vehicle_exit_ticks == 0x576) ? 1 : -1];
typedef char actor_datum_off_pickup_state[((int)&((actor_datum *)0)->player_uninterested_ticks == 0x590) ? 1 : -1];
typedef char actor_datum_off_output_throttle[((int)&((actor_datum *)0)->output_throttle == 0xa3c) ? 1 : -1];
typedef char actor_datum_off_output_primary_trigger[((int)&((actor_datum *)0)->output_analog_primary_trigger == 0xa48) ? 1 : -1];
typedef char actor_datum_off_output_secondary_trigger[((int)&((actor_datum *)0)->output_analog_secondary_trigger == 0xa4c) ? 1 : -1];
typedef char actor_datum_off_output_facing[((int)&((actor_datum *)0)->output_facing_vector == 0xa50) ? 1 : -1];
typedef char actor_datum_off_output_aiming[((int)&((actor_datum *)0)->output_aiming_vector == 0xa5c) ? 1 : -1];
typedef char actor_datum_off_output_looking[((int)&((actor_datum *)0)->output_looking_vector == 0xa68) ? 1 : -1];
typedef char actor_datum_offset_unit_index[(((int)&((actor_datum *)0)->unit_index) == 0x14) ? 1 : -1];
typedef char actor_datum_offset_squad_index[(((int)&((actor_datum *)0)->squad_index) == 0x30) ? 1 : -1];
typedef char actor_datum_offset_character_index[(((int)&((actor_datum *)0)->character_index) == 0x5c) ? 1 : -1];
typedef char actor_datum_offset_behavior_state_data[(((int)&((actor_datum *)0)->behavior_state_data) == 0x74) ? 1 : -1];
typedef char actor_datum_offset_behavior_mode[(((int)&((actor_datum *)0)->state_mode) == 0x300) ? 1 : -1];
typedef char actor_datum_offset_behavior_stimulus[(((int)&((actor_datum *)0)->behavior_stimulus) == 0x308) ? 1 : -1];
typedef char actor_datum_offset_position[(((int)&((actor_datum *)0)->position) == 0x34c) ? 1 : -1];
typedef char actor_datum_offset_root_vehicle_index[(((int)&((actor_datum *)0)->root_vehicle_index) == 0x388) ? 1 : -1];
typedef char actor_datum_offset_pathfinding_point[(((int)&((actor_datum *)0)->pathfinding_point) == 0x398) ? 1 : -1];
typedef char actor_datum_offset_facing_vector[(((int)&((actor_datum *)0)->facing_vector) == 0x3ac) ? 1 : -1];
typedef char actor_datum_offset_target_prop_index[(((int)&((actor_datum *)0)->target_prop_index) == 0x4ac) ? 1 : -1];
typedef char actor_datum_offset_danger_zone[(((int)&((actor_datum *)0)->danger_zone) == 0x4c4) ? 1 : -1];
typedef char actor_datum_offset_attached_vehicle_index[(((int)&((actor_datum *)0)->attached_vehicle_index) == 0x550) ? 1 : -1];
typedef char actor_datum_offset_dynamic_firing_set_index[(((int)&((actor_datum *)0)->dynamic_firing_set_index) == 0x5ac) ? 1 : -1];
typedef char actor_datum_offset_aim_direction[(((int)&((actor_datum *)0)->aim_direction) == 0x5ec) ? 1 : -1];
typedef char actor_datum_offset_action[(((int)&((actor_datum *)0)->actions) == 0x688) ? 1 : -1];
typedef char actor_datum_offset_path[(((int)&((actor_datum *)0)->path) == 0x72c) ? 1 : -1];
typedef char actor_datum_offset_isolation_count[(((int)&((actor_datum *)0)->isolation_count) == 0x806) ? 1 : -1];
typedef char actor_datum_offset_shooting_suppression_ticks[(((int)&((actor_datum *)0)->suppress_shooting_ticks) == 0x838) ? 1 : -1];
typedef char actor_datum_offset_glance_direction[(((int)&((actor_datum *)0)->glance_direction) == 0x894) ? 1 : -1];
typedef char actor_datum_offset_control_control_flags[(((int)&((actor_datum *)0)->output_control_flags) == 0xa38) ? 1 : -1];
typedef char actor_datum_offset_command_list_active[(((int)&((actor_datum *)0)->commands_active_list) == 0xa84) ? 1 : -1];
typedef char actor_datum_offset_preferred_ai_index[(((int)&((actor_datum *)0)->preferred_ai_index) == 0x4a8) ? 1 : -1];
typedef char actor_datum_offset_since_any_target_visible_timer[(((int)&((actor_datum *)0)->since_any_target_visible_timer) == 0x4bc) ? 1 : -1];
typedef char actor_datum_offset_activity_activity_index[(((int)&((actor_datum *)0)->activity_index) == 0x548) ? 1 : -1];
typedef char actor_datum_offset_destination_orders[(((int)&((actor_datum *)0)->destination_orders) == 0x6bc) ? 1 : -1];
typedef char actor_datum_offset_path_status[(((int)&((actor_datum *)0)->path_status) == 0x724) ? 1 : -1];
typedef char actor_datum_offset_current_fire_target_type[(((int)&((actor_datum *)0)->current_fire_target_type) == 0x926) ? 1 : -1];
typedef char actor_datum_offset_player_weighting[(((int)&((actor_datum *)0)->player_weighting) == 0x400) ? 1 : -1];
typedef char actor_datum_offset_chorus_vocalization_index[(((int)&((actor_datum *)0)->chorus_vocalization_index) == 0x476) ? 1 : -1];
typedef char actor_datum_offset_chorus_permutation_index[(((int)&((actor_datum *)0)->chorus_permutation_index) == 0x47b) ? 1 : -1];
typedef char actor_datum_offset_close_enemy[(((int)&((actor_datum *)0)->situation.close_enemy) == 0x4a0) ? 1 : -1];
typedef char actor_datum_offset_damage_dialogue[(((int)&((actor_datum *)0)->last_damage_vocalization_time) == 0x42c) ? 1 : -1];
typedef char actor_datum_offset_blind[(((int)&((actor_datum *)0)->blind) == 0x337) ? 1 : -1];
typedef char actor_datum_offset_deaf[(((int)&((actor_datum *)0)->deaf) == 0x338) ? 1 : -1];
typedef char actor_datum_offset_last_morph[(((int)&((actor_datum *)0)->morph.last_morph_time) == 0x480) ? 1 : -1];
typedef char actor_datum_offset_morph_delay[(((int)&((actor_datum *)0)->morph.morph_delay_ticks) == 0x484) ? 1 : -1];
typedef char actor_datum_offset_current_form[(((int)&((actor_datum *)0)->morph.default_form) == 0x48a) ? 1 : -1];
typedef char actor_datum_offset_currently_in_default_form[(((int)&((actor_datum *)0)->morph.currently_in_default_form) == 0x48c) ? 1 : -1];
typedef char actor_datum_offset_pending_form_is_default[(((int)&((actor_datum *)0)->morph.pending_form_is_default) == 0x48d) ? 1 : -1];
typedef char actor_datum_offset_pending_form_priority[(((int)&((actor_datum *)0)->morph.pending_form_priority) == 0x492) ? 1 : -1];
typedef char actor_datum_offset_target_group_unsigned[(((int)&((actor_datum *)0)->target_group_unsigned) == 0x4c0) ? 1 : -1];
typedef char actor_datum_offset_target_group_include_player[(((int)&((actor_datum *)0)->target_group_include_player) == 0x4c2) ? 1 : -1];
typedef char actor_datum_offset_recent_vehicle_disallow_ticks[(((int)&((actor_datum *)0)->recent_vehicle_disallow_ticks) == 0x574) ? 1 : -1];
typedef char actor_datum_offset_move_freeze_ticks[(((int)&((actor_datum *)0)->move_freeze_ticks) == 0x836) ? 1 : -1];
typedef char actor_datum_offset_emotion_ticks[(((int)&((actor_datum *)0)->emotion_ticks) == 0x906) ? 1 : -1];

typedef char actor_datum_off_last_discarded[(offsetof(actor_datum, current_discarded_firing_positions_entry) == 0x5b6) ? 1 : -1];
typedef char actor_datum_off_current_firing_point[(offsetof(actor_datum, proxy_point) == 0x5d4) ? 1 : -1];

// Combat control layout checks.

typedef char actor_combat_off_look_force_weapon_down[(offsetof(actor_datum, look_force_weapon_down) == 0x618) ? 1 : -1];

typedef char actor_combat_off_override_firing_restrictions[(offsetof(actor_datum, override_firing_restrictions) == 0x667) ? 1 : -1];

typedef char actor_combat_off_special_fire_delay[(offsetof(actor_datum, special_fire_delay) == 0x914) ? 1 : -1];

typedef char actor_combat_off_current_fire_target_manual_point[(offsetof(actor_datum, current_fire_target_manual_point) == 0x928) ? 1 : -1];

typedef char actor_combat_off_burst_initial_position[(offsetof(actor_datum, burst_initial_position) == 0x968) ? 1 : -1];

typedef char actor_combat_off_burst_error[(offsetof(actor_datum, burst_error) == 0x9b8) ? 1 : -1];

typedef char actor_combat_off_grenade_current_aim_vector[(offsetof(actor_datum, grenade_current_aim_vector) == 0x9e0) ? 1 : -1];

// Member boundaries around implicit alignment gaps.
typedef char actor_datum_flee_control_layout[
    (offsetof(actor_datum, dive_into_cover) == 0x61c) ? 1 : -1];
typedef char actor_datum_layer_count_layout[
    (offsetof(actor_datum, leaf_layer) == 0x284) ? 1 : -1];
typedef char actor_datum_berserk_ticks_layout[
    (offsetof(actor_datum, berserk_ticks) == 0x348) ? 1 : -1];
typedef char actor_datum_ticks_since_combat_layout[
    (offsetof(actor_datum, ticks_since_enemy_engaged) == 0x428) ? 1 : -1];
typedef char actor_datum_dialogue_entries_layout[
    (offsetof(actor_datum, recent_interest_objects) == 0x434) ? 1 : -1];
typedef char actor_datum_throttle_ticks_layout[
    (offsetof(actor_datum, protecting) == 0x47e) ? 1 : -1];
typedef char actor_datum_prop_count_layout[
    (offsetof(actor_datum, situation.known_enemies) == 0x498) ? 1 : -1];
typedef char actor_datum_best_prop_class_layout[
    (offsetof(actor_datum, situation.highest_prop_class) == 0x49a) ? 1 : -1];
typedef char actor_datum_surprise_prop_index_layout[
    (offsetof(actor_datum, surprise_prop_index) == 0x520) ? 1 : -1];
typedef char actor_datum_stun_scale_layout[
    (offsetof(actor_datum, stun_level) == 0x528) ? 1 : -1];
typedef char actor_datum_exited_vehicle_index_layout[
    (offsetof(actor_datum, recent_vehicle_index) == 0x56c) ? 1 : -1];
typedef char actor_datum_activity_scariness_layout[
    (offsetof(actor_datum, instantaneous_danger) == 0x594) ? 1 : -1];
typedef char actor_datum_charge_deactivate_time_layout[
    (offsetof(actor_datum, last_vehicle_charge_time) == 0x5a0) ? 1 : -1];
typedef char actor_datum_goal_status_layout[
    (offsetof(actor_datum, goal_status) == 0x5a8) ? 1 : -1];
typedef char actor_datum_control_type_layout[
    (offsetof(actor_datum, override_movement_type) == 0x624) ? 1 : -1];
typedef char actor_datum_secondary_control_target_layout[
    (offsetof(actor_datum, swarm_target_index) == 0x684) ? 1 : -1];
typedef char actor_datum_grenade_throw_time_layout[
    (offsetof(actor_datum, grenade_last_throw_time) == 0x9c4) ? 1 : -1];
typedef char actor_datum_movement_target_layout[
    (offsetof(actor_datum, anchor_point) == 0xa18) ? 1 : -1];
typedef char actor_path_start_point_layout[
    (offsetof(actor_path, start_point) == 4) ? 1 : -1];
typedef char actor_danger_zone_ticks_layout[
    (offsetof(actor_danger_zone, time_until_explosion) == 0x54) ? 1 : -1];

#endif // AI_ACTOR_DATUM_H
