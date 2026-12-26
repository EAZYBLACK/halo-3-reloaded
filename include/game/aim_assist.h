#ifndef GAME_AIM_ASSIST_H
#define GAME_AIM_ASSIST_H

#include "game/game_types.h"
#include "cseries/cseries_wrapped.h"
#include "math/real_math_types.h"
#include "cseries/cseries.h"
#include "units/unit_control.h"
#include <string.h>

enum e_aim_assist_flags { _aim_assist_compute_only_for_target_lead_vector_bit = 0, _aim_assist_compute_target_lead_vector_bit = 1 };  // names: player_control

// bits of aim_assist_parameters::weapon_flags
enum e_aim_assist_parameters_flags
{
    _aim_assist_parameters_unused_bit = 0,
    _aim_assist_parameters_clamp_magnetism_to_max_bit,
    _aim_assist_parameters_move_towards_target_bit,
    _aim_assist_parameters_human_tracking_bit,
    _aim_assist_parameters_plasma_tracking_bit,
    _aim_assist_parameters_prefers_human_tracking_bit,
    _aim_assist_parameters_weapon_has_strict_deviation_angle_bit
};

struct aim_assist_parameters
{
    c_flags<e_aim_assist_flags, unsigned char, 2> flags;
    bool melee_only;
    float primary_autoaim_angle, primary_autoaim_distance, primary_autoaim_falloff_distance;
    float magnetism_angle, magnetism_distance, magnetism_falloff_distance;
    float deviation_angle;
    unsigned long weapon_flags;
    float secondary_autoaim_angle, secondary_autoaim_distance, secondary_autoaim_falloff_distance;
    float lock_on_distance;
    real_point3d position;
};

// bits of s_aim_assist_target::lock_on_flags
enum
{
    _target_lock_on_human_bit = 0,
    _target_lock_on_plasma_bit
};

struct s_aim_assist_target
{
    long object_index;
    long model_target_index;
    real_point3d position;
    real_vector3d velocity;
    float radius;
    real_vector3d cone_axis;
    float cone_angle;
    bool friendly_target;
    real_vector3d vector;
    real_vector3d direction;
    float distance, angle, primary_autoaim_level, secondary_autoaim_level, magnetism_level;
    long lock_on_flags;
    float lock_on_distance;
};

// Functions defined in tu/blamlibxbox/aim_assist.cpp.

class c_bitstream;
union real_point3d;
union real_vector3d;
struct s_aim_assist_targeting_result;

void aim_assist_targeting_encode(c_bitstream *bitstream, const s_aim_assist_targeting_result *aim_assist);
void aim_assist_get_target_position(long target_object_index, long target_model_index, union real_point3d * target_position_out);
bool player_aim_projectile(long player_index, const s_aim_assist_targeting_result *targeting, long projectile_definition_index,
    bool primary_weapon, const real_point3d *position, const real_point3d *common_position, real_vector3d *aim_direction);
long player_aim_assist_get_player_under_crosshair(long output_user_index);

struct real_matrix4x3;
struct s_model_target;

extern "C" bool aim_assist_teamless_vehicle_should_be_aimed_at(long vehicle_index,long localized_physics_object_index,long ignore_object_index,long ignore_team_index,bool *friendly_target);
extern "C" bool aim_assist_teamless_vehicle_has_passenger(long vehicle_index,long ignore_team_index,bool *has_friendly_passenger);
void pill_compute_autoaim_target(union real_point3d const * pill_base, union real_vector3d const * height, float width,
    union real_point3d const * aim_point, union real_vector3d const * aim_vector, union real_point3d * target);
int compare_targets(const void *vt0, const void *vt1);
bool aim_assist_clear_line_of_sight(const real_point3d *source_point, const real_point3d *destination_point, float target_radius,
    long ignore_object_index, long target_object_index, bool is_melee_only);
extern "C" bool aim_assist_retrieve_targeting_info(const s_aim_assist_targeting_result *targeting_result,
    long *object_index, long *model_target_index, const s_model_target **model_target,
    real_matrix4x3 *primary_model_target_matrix, real_matrix4x3 *secondary_model_target_matrix, bool *secondary_target_matrix_valid);
long unit_ignore_object_index_get(long unit_index);
bool aim_assist_object_should_be_aimed_at(long object_index,long localized_physics_object_index,long ignore_object_index,e_game_team ignore_team_index,bool *friendly_target);

struct s_aim_assist_target;

bool aim_assist_from_targeting(const aim_assist_parameters *query, const real_point3d *position, const real_vector3d *vector, long localized_physics_object_index,
    long ignore_object_index, e_game_team ignore_team_index, const s_aim_assist_targeting_result *targeting_result, s_aim_assist_target *target);
extern "C" bool aim_assist_build_target(const aim_assist_parameters *query, long object_index, long localized_physics_object_index,
    bool friendly_object, long model_target_index, const s_model_target *model_target, const real_matrix4x3 *primary_model_target_matrix,
    const real_matrix4x3 *secondary_model_target_matrix, const real_point3d *position, const real_vector3d *vector, s_aim_assist_target *target);

struct aim_assist_parameters;
struct s_cluster_reference;
template<typename, long> class c_static_array;

long find_aim_assist_targets(const aim_assist_parameters *, s_cluster_reference, const real_point3d *, const real_vector3d *, long,
    long, e_game_team, c_static_array<s_aim_assist_target, 64> &);
long find_aim_assist_targets_recursive(const aim_assist_parameters *, long, const real_point3d *, const real_vector3d *, float, float,
    float, long, long, e_game_team, long, c_static_array<s_aim_assist_target, 64> &);
long aim_assist_compute_targets_from_object(const aim_assist_parameters *, long, long, bool, const real_point3d *,
    const real_vector3d *,
    long, c_static_array<s_aim_assist_target, 64> &);
extern "C" float k_3rd_person_player_deviation_angle;

extern const aim_assist_parameters *qsort_aim_assist_query;

__forceinline void aim_assist_targeting_clear(s_aim_assist_targeting_result *targeting)
{
    memset(targeting, 0, sizeof(*targeting));
    targeting->object_index = NONE;
    targeting->model_target_index = NONE;
    targeting->player_index = NONE;
}

#endif // GAME_AIM_ASSIST_H
