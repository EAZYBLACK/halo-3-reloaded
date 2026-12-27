#ifndef ITEMS_PROJECTILES_H
#define ITEMS_PROJECTILES_H

enum e_projectile_material_responses
{
    _projectile_response_detonate = 0,
    _projectile_response_fizzle,
    _projectile_response_overpenetrate,
    _projectile_response_attach,
    _projectile_response_bounce,
    _projectile_response_bounce_dud,
    _projectile_response_fizzle_ricochet,
    k_projectile_material_responses_count
};

// Functions defined in tu/objectslibxbox/projectiles.cpp.

union real_point3d;
union real_vector3d;
struct s_location;
struct s_collision_test_flags;

float projectile_definition_get_velocity_multiplier(long tag_index);
bool projectile_aim_linear(float base_velocity, const real_point3d *origin, const real_point3d *target_point,
    real_vector3d *result_aim_vector, float *result_velocity, float *result_time, float *result_distance);
bool projectile_aim(long projectile_definition_index, const real_point3d *origin, const real_point3d *target_point, float *override_velocity_max,
    float *target_velocity_min, float *target_ballistic_fraction_min, float *forced_velocity, bool lob, real_vector3d *result_aim_vector,
    float *result_velocity, float *result_time, float *result_distance, bool *result_linear);
void projectile_accelerate(long projectile_index, const real_vector3d *acceleration, const real_vector3d *unit_left_vector);
void projectile_attach(long projectile_index, long parent_index, short parent_node_index, const real_point3d *position, const s_location *location, bool attach_for_distributed_networking);
bool projectile_aim_ballistic(float base_velocity, float gravity_scale, const real_point3d *origin, const real_point3d *target_point,
    float *result_velocity_min, float *target_ballistic_fraction_min, float *forced_velocity, bool lob, real_vector3d *result_aim_vector,
    float *result_velocity, float *result_time, float *result_distance, float *result_vertical_velocity, float *result_horizontal_velocity);
bool projectile_estimate_collision_along_arc(long object_index, float prediction_time, long prediction_tests, s_collision_test_flags collision_flags, bool render_debug, real_point3d *collision_point_out,
    float *time_estimate_out);
bool dangerous_projectiles_near_player(long *dangerous_object_index);
void projectile_detonate(long projectile_index, long collision_object_index, bool first_collision, float time_left);

struct s_damage_owner;
struct s_effect_vector;

extern "C" long projectile_count_attached_to_object_for_supercombine(long object_index, long projectile_definition_index, long *first_attached_projectile_index_out, long *detonatable_object_index);
extern "C" float projectile_estimate_time_to_target(long projectile_definition_index, float target_distance);
extern "C" void equipment_definition_handle_pickup(long player_index, long equipment_definition_index);
extern "C" void projectile_detonation_effect(long projectile_definition_index, const real_point3d *projectile_origin, const real_vector3d *projectile_forward,
    const real_vector3d *non_airborne_normal, const s_damage_owner *damage_owner, unsigned char damage_reporting_info, bool super_detonation, bool airborne,
    const s_location *location, const s_effect_vector *override_forward_vector);

struct collision_result;

bool projectile_collision(long projectile_index, collision_result *collision, real_point3d *position,
    real_vector3d *velocity, real_vector3d *relative_velocity, float time, long collision_count, bool *detonate);
void projectile_initial_update(long projectile_index, bool use_seed, unsigned short supplied_seed, bool *distributed, unsigned short *result_seed);



class c_global_material_type;
struct projectile_definition;
struct s_projectile_material_response_definition;

const s_projectile_material_response_definition *projectile_definition_find_material_response(projectile_definition *definition,
    c_global_material_type root_global_material_type);
extern s_projectile_material_response_definition default_projectile_material_response;
extern long global_projectile_last_damaged_ultimate_parent_index;

extern "C" const float k_projectiles_angular_velocity_scale;

class c_global_material_type;
extern "C" void projectile_impact_detonation_effect(long projectile_definition_index, float material_effect_scale, float material_effect_error, const real_vector3d *impact_direction_normal,
    const real_point3d *collision_point, const real_vector3d *collision_plane_normal, c_global_material_type material_type, bool collision_type_is_object, long collision_object_index,
    long collision_node_index, bool detonation_timer_started, bool generated_from_impact);

extern "C" void projectile_material_detonation_effect(long projectile_definition_index, const real_point3d *origin, const real_vector3d *forward,
    const s_damage_owner *damage_owner, c_global_material_type hit_global_material, const real_vector3d *normal, const s_location *location);

#endif // ITEMS_PROJECTILES_H
