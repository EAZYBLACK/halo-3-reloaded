#ifndef AI_ACTOR_MOVING_H
#define AI_ACTOR_MOVING_H

#include <stddef.h>

#include "ai/pathfinding_mode_types.h"

#include "math/real_math_types.h"
#include "cseries/cseries_wrapped.h"
#include "ai/sector_ref.h"
#include "ai/firing_position_ref.h"
#include "ai/ai_point3d.h"
#include "ai/ai_actions.h"
#include "ai/reserved_hints.h"

struct firing_position_ref;
class c_path_destination;

enum e_destination_flags
{
    _destination_desired_facing_go_by_bit = 0,
    _destination_desired_facing_valid_bit = 1,
    _destination_keep_moving_bit = 2,
    _destination_action_valid_bit = 3,                      // action pending (posture, corner, land set it; equals compares action)
    _destination_hit_waypoint_bit = 4,
    _destination_perch_bit = 5,
    _destination_air_bit = 6,
    k_destination_flags = 7
};

// values of c_destination_orders::m_destination_type
enum
{
    _destination_none = 0,
    _destination_raw_location,
    _destination_raw_airborne_location,
    _destination_firing_position,
    _destination_prop,
    NUMBER_OF_DESTINATION_TYPES
};

// 0x68-byte movement orders (actor_datum + 0x6bc; March asserts `actor->control.path.destination_orders`).
// Every method kept out
// of line (all but test and set) lives in actor_moving.cpp. March's constructor builds `flags` (c_flags()).
// type: 0 none, 1 point, 2 air point, 3 firing position, 4 prop.
class c_destination_orders
{
public:
    void clear();
    bool equals(long actor_index, c_destination_orders *orders);
    bool ground_destination();
    bool air_destination();
    bool to_raw(long actor_index, c_path_destination *raw, e_pathfinding_mode *pathfinding_mode_ref);
    // match: 0x54f9f0, 0x55f738: callers keep the point/sector words live across the call; removal reloads both words from memory after the call.
    __declspec(noalias) bool to_point(c_ai_point3d *point, c_sector_ref *sector_ref);
    __forceinline bool to_point(real_point3d *point, c_sector_ref *sector_ref)
    {
        c_ai_point3d ai_point;
        ai_point.set(point);
        return to_point(&ai_point, sector_ref);
    }
    bool to_air_point(c_ai_point3d *point);
    __forceinline bool to_air_point(real_point3d *point)
    {
        c_ai_point3d ai_point;
        ai_point.set(point);
        return to_air_point(&ai_point);
    }
    bool to_firing_position(firing_position_ref fp_ref);
    bool to_prop(long prop_ref_index);
    bool corner(long actor_index, const c_ai_point3d *anchor_point, real_vector3d *anchor_alignment, short corner_type, bool open);
    bool posture(long actor_index, const c_ai_point3d *anchor_point, real_vector3d *anchor_alignment, long posture_name);
    bool perch(long actor_index, real_vector3d *normal);
    bool land(long actor_index);
    __forceinline bool test(e_destination_flags bit) { return m_flags.test(bit); }
    __forceinline void set(e_destination_flags bit) { set(bit, true); }
    __forceinline void set(e_destination_flags bit, bool val) { m_flags.set(bit, val); }

    short m_destination_type;
    c_flags<e_destination_flags, short, k_destination_flags> m_flags;
    union                                         // 0x04 per type (March clear() memsets each member)
    {
        struct
        {
            c_ai_point3d point;
            c_sector_ref sector_ref;
        } m_raw;                                  // types 1, 2
        firing_position_ref m_firing_position;    // type 3
        struct
        {
            long prop_index;
        } m_prop;                                 // type 4
    };
    long m_ignore_target_object_index;            // object (to_prop: prop state's, else the prop ref's)
    float m_scripted_speed;
    float m_scripted_goal_throttle;
    float m_destination_tolerance;
    float m_raw_path_destination_tolerance;
    real_vector3d m_destination_facing;           // March assert text names it
    c_ai_action m_destination_action;
};

typedef char destination_orders_size[(sizeof(c_destination_orders) == 0x68) ? 1 : -1];
typedef char destination_orders_offset_m_ignore_target_object_index[((offsetof(c_destination_orders, m_ignore_target_object_index)) == 0x18) ? 1 : -1];
typedef char destination_orders_offset_facing[((offsetof(c_destination_orders, m_destination_facing)) == 0x2c) ? 1 : -1];
typedef char destination_orders_offset_m_destination_action[((offsetof(c_destination_orders, m_destination_action)) == 0x38) ? 1 : -1];


#include "ai/actor_moving_functions.h"

float rays_nearest_distance(real_point2d *, real_vector2d *, real_point2d *, real_vector2d *, bool *, float *, float *);

enum e_deceleration_obstacle_results;
float deceleration_obstacle_attenuation(long actor_index, long unit_index, float pathfinding_radius, float deceleration_distance,
    float normalized_speed, float buffer_distance, const real_vector2d *desired_movement_direction, real_point3d *obstacle_position_out,
    float *obstacle_radius_out, e_deceleration_obstacle_results *explanation);

#endif // AI_ACTOR_MOVING_H
