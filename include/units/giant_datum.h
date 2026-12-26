#ifndef UNITS_GIANT_DATUM_H
#define UNITS_GIANT_DATUM_H

#include "units/unit_types.h"
#include "units/motor_enums.h"
#include "ai/sector_ref.h"
#include <ppcintrinsics.h>

enum e_foot_tracking_state;

enum e_giant_buckle_state
{
    k_giant_buckle_state_none = 0,
    k_giant_buckle_state_descending,
    k_giant_buckle_state_paused,
    k_giant_buckle_state_ascending,
    k_giant_buckle_state_dead,
    k_giant_buckle_total_states
};

struct s_giant_scarab_anim
{
    short index;
    unsigned short count;
};

struct s_giant_scarab_motor_flags
{
    unsigned long storage;
    bool test(int bit) const { return (bool)(_rotl(storage, 32 - bit) & 1); }
    void clear(int bit) { storage &= ~(1ul << bit); }
    void set(int bit) { storage |= (1ul << bit); }
};

// bits of s_giant_foot_data::foot_flags
enum e_giant_foot_flags
{
    k_giant_foot_target_ready_bit = 0
};

struct s_giant_foot_data
{
    long foot_marker_name;
    real_point3d target_point;
    real_point3d source_point;
    real_point3d test_point;
    real_vector3d test_vector;
    float target_scale;
    short target_frame_index;
    c_flags_no_init<long, unsigned char, 8> foot_flags;
    c_enum<e_foot_tracking_state, unsigned char, 0, 4> state;
};

struct s_buckling_workspace
{
    short width, height;
    real_point3d points[32][32];
};

// bits of giant_datum::flags, giant_datum::motor_flags
enum e_giant_flag
{
    k_giant_waiting_to_buckle = 0,
    k_giant_buckle_rotation_bit,
    k_giant_buckle_crouch_bit,
    k_giant_buckle_death_bit,
    k_giant_custom_animation_startup_bit,
    k_giant_custom_animation_recovery_bit,
    k_giant_dead_and_finished_animating_bit,
    k_giant_constructed_with_static_physics_bit,
    k_giant_flag_count
};

struct giant_datum
{
    object_datum object;
    _unit_datum unit;
    s_giant_foot_data foot_data[4];
    char contact_points[0x55c - 0x538];
    s_buckling_workspace buckle_workspace;
    real_matrix4x3 bottom_center;
    real_point3d maxima;
    real_point3d minima;
    real_quaternion buckle_rotation;
    union { unsigned long flags; s_giant_scarab_motor_flags motor_flags; };
    unsigned char static_physics_timer;
    float buckling_slider_start;
    float buckling_slider_velocity;
    float buckling_slider_acceleration;
    float buckling_depth;
    float buckling_timeout;
    float custom_animation_recovery_time;
    long foot_count;
    char last_known_graph_index[0x35e4 - 0x35e0];
    long weapon_timeout; // zeroed at construction, never read
    char trigger_timeout[0x35ec - 0x35e8];
    long buckle_rotation_node_index;
    short buckling_type;
    c_enum<e_giant_buckle_state, short, 0, k_giant_buckle_total_states> buckling_state;
    real_matrix4x3 buckling_target;
    long last_pathfinding_attempt_time;
    short pathfinding_structure_index;
    long pathfinding_surface_index;
    c_sector_ref pathfinding_sector;
    long pathfinding_instanced_geometry_index;
    long pathfinding_object_index;
    unsigned long pathfinding_bsp_reference;
    real_point3d pathfinding_point;
};
typedef char giant_foot_data_offset[(offsetof(giant_datum, foot_data) == 0x448) ? 1 : -1];
typedef char giant_buckle_workspace_offset[(offsetof(giant_datum, buckle_workspace) == 0x55c) ? 1 : -1];
typedef char giant_buckling_target_offset[(offsetof(giant_datum, buckling_target) == 0x35f4) ? 1 : -1];
typedef char giant_datum_size[(sizeof(giant_datum) == 0x3650) ? 1 : -1];


typedef char giant_offset_motor_flags[(offsetof(giant_datum, motor_flags) == 0x35bc) ? 1 : -1];
typedef char giant_offset_buckling_slider_start[(offsetof(giant_datum, buckling_slider_start) == 0x35c4) ? 1 : -1];
typedef char giant_offset_buckling_depth[(offsetof(giant_datum, buckling_depth) == 0x35d0) ? 1 : -1];
typedef char giant_offset_custom_animation_recovery_time[(offsetof(giant_datum, custom_animation_recovery_time) == 0x35d8) ? 1 : -1];
typedef char giant_offset_anim[(offsetof(giant_datum, buckling_type) == 0x35f0) ? 1 : -1];
typedef char giant_offset_buckling_state[(offsetof(giant_datum, buckling_state) == 0x35f2) ? 1 : -1];

typedef char giant_offset_static_physics_timer[(offsetof(giant_datum, static_physics_timer) == 0x35c0) ? 1 : -1];
typedef char giant_offset_last_pathfinding_attempt_time[(offsetof(giant_datum, last_pathfinding_attempt_time) == 0x3628) ? 1 : -1];
typedef char giant_offset_pathfinding_structure_index[(offsetof(giant_datum, pathfinding_structure_index) == 0x362c) ? 1 : -1];
typedef char giant_offset_pathfinding_surface_index[(offsetof(giant_datum, pathfinding_surface_index) == 0x3630) ? 1 : -1];
typedef char giant_offset_pathfinding_instanced_geometry_index[
    (offsetof(giant_datum, pathfinding_instanced_geometry_index) == 0x3638) ? 1 : -1];
typedef char giant_offset_pathfinding_object_index[(offsetof(giant_datum, pathfinding_object_index) == 0x363c) ? 1 : -1];
typedef char giant_offset_pathfinding_bsp_reference[(offsetof(giant_datum, pathfinding_bsp_reference) == 0x3640) ? 1 : -1];
typedef char giant_offset_pathfinding_point[(offsetof(giant_datum, pathfinding_point) == 0x3644) ? 1 : -1];

#endif // UNITS_GIANT_DATUM_H
