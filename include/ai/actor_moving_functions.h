#ifndef AI_ACTOR_MOVING_FUNCTIONS_H
#define AI_ACTOR_MOVING_FUNCTIONS_H

#include "math/real_math_types.h"

enum
{
    _actor_evade_left = 0,
    _actor_evade_right,
    _actor_evade_forward,
    _actor_evade_back,
    _actor_evade_random_side,
    _actor_evade_random_all
};

enum
{
    _actor_moving_round_turn_in = 0,
    _actor_moving_round_turn_average,
    _actor_moving_round_turn_out
};

enum
{
    _character_jump_none = 0,
    _character_jump_down,
    _character_jump_step,
    _character_jump_crouch,
    _character_jump_stand,
    _character_jump_storey,
    _character_jump_tower,
    _character_jump_infinite,
    k_character_jump_count
};

class c_ai_point3d;
class c_sector_ref;
class c_destination_orders;
struct firing_position_ref;

// Functions defined in tu/ailibxbox/actor_moving.cpp.

struct obstacles;
struct path_state;
struct special_movement;

void actor_move_calculate_free(
    long actor_index,
    bool move_in_3d,
    union real_vector3d const * movement_direction,
    union real_vector3d const * facing_direction,
    union real_vector3d * throttle);
bool actor_move_animation_busy(long actor_index);
bool actor_impulse_submit(
    long actor_index,
    long animation,
    unsigned char disallow_default_mode,
    union real_vector3d const * alignment);
bool actor_test_movement_type(long actor_index, long movement_type);
bool actor_path_step_get_vector(long actor_index, short step_index, real_vector3d *vector_ref);
float actor_get_max_jump_speed(long actor_index, bool *infinite_jump);
bool actor_test_jump(long actor_index, union real_point3d *departure_point, union real_point3d *target_point);
bool actor_special_movement_new(long actor_index, special_movement *special);
bool actor_move_halt(long actor_index);
bool firing_position_valid(long actor_index, firing_position_ref firing_position_index, bool goal_points_only);
bool actor_moving_jump(long actor_index, real_point3d *target_point, bool force_any_velocity);
void actor_destination_update(long actor_index);
void actor_move_update(long actor_index);
long actor_get_movement_type(long actor_index);
bool steering_control2d(
    long actor_index,
    long unit_index,
    const real_vector3d *current_facing_vector,
    float yaw_angle,
    float angle_bonus,
    float urgency,
    float last_yaw_angle,
    float *yaw_out,
    real_vector3d *facing_vector_out);
bool actor_move(long actor_index, c_destination_orders *orders, path_state *cached_path_state);
float actor_moving_vehicle_desired_speed(
    long actor_index,
    long unit_index,
    const real_point2d *position,
    const real_vector2d *desired_movement_direction,
    const real_vector2d *desired_facing_vector,
    const real_vector2d *current_facing_vector,
    const real_vector2d *next_step_direction,
    float distance,
    bool nondirectional);
bool actor_path_refresh(long actor_index, bool new_destination, path_state *cached_path_state);
bool actor_move_find_evasion_direction(
    long actor_index,
    real_vector3d *target_vector,
    real_vector3d *alignment_vector,
    short *evade_direction_reference,
    float maximum_ledge_height,
    bool *evasion_is_ledge_reference);
float actor_moving_vehicle_round_turn(
    long actor_index,
    long unit_index,
    short type,
    real_point2d *position,
    real_point2d *target_point,
    real_vector2d *next_step_direction,
    obstacles *obstacle_list);

struct firing_position;
class c_cover_state_data;

extern "C" float actor_path_distance_remaining(long actor_index, short final_step_index);
extern "C" bool actor_path_find_jump(
    long actor_index,
    float *distance_sq_out,
    real_vector3d *jump_vector_out);
extern "C" bool behavior_cover_navigate_to_cover_point(
    long actor_index,
    long new_firing_position_index,
    firing_position *runtime_firing_position,
    c_cover_state_data *state_data,
    void *area_path_state,
    bool area_path_valid,
    long previous_owner);
extern "C" bool actor_moving_vehicle_test_destination(
    long actor_index,
    long unit_index,
    real_point3d *position,
    float distance,
    bool move_in_3d,
    bool *last_step_ref,
    bool *next_step_valid_ref,
    real_vector3d *next_step_direction_ref);
extern "C" bool hint_penalty_compare(long a, long b, const void *context);

struct s_hint_penalty_cache;
class c_hint_ref;
struct path_input;

// match: 0xdca18: pointer __restrict qualifier prevents alias reload
extern "C" void actor_penalty_cache_new(long actor_index, s_hint_penalty_cache *__restrict penalty_cache);
void actor_path_input_new(long actor_index, path_input *input);
bool actor_moving_jump(
    long actor_index,
    c_hint_ref *hint_ref,
    bool valid_jump_flags,
    char jump_flags,
    c_ai_point3d *ai_target_point,
    c_sector_ref sector_ref,
    bool force_any_velocity);

#endif // AI_ACTOR_MOVING_FUNCTIONS_H
