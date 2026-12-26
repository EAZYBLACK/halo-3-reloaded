#ifndef EFFECTS_EFFECTS_H
#define EFFECTS_EFFECTS_H

#include "effects/event_status_types.h"
#include "math/real_math_types.h"

enum
{
    _effect_camera_mode_independent = 0,
    _effect_camera_mode_first_person_only,
    _effect_camera_mode_third_person_only,
    _effect_camera_mode_both,
    NUMBER_OF_EFFECT_CAMERA_MODES
};

// Functions defined in tu/blamlibxbox/effects.cpp.

class c_beam_system;
struct effect_datum;
struct event_datum;
struct real_matrix4x3;
union real_point3d;
union real_vector3d;
struct s_cluster_reference;
struct s_effect_creation_data;
struct s_effect_message;
struct s_effect_vector;

const event_datum *effect_get_event(const effect_datum *effect, long event_block_index);
void __tls_set_g_decal_system_allocator(void *new_address);
void build_gravity_effect_vectors(const real_point3d *point, s_effect_vector effect_vectors[2]);
void __tls_set_g_command_script_allocator(void *new_address);
void effect_stop(long effect_index, bool and_delete);
void effect_delete_internal(long effect_index, bool detach);
float effect_real_random_range(const char *purpose, bool potentially_deterministic, const effect_datum *effect, float lower_bound, float upper_bound);
bool effect_ping(long effect_index, long effect_definition_index, float scale_a, float scale_b, bool force_restart);
void effect_creation_data_initialize(s_effect_creation_data *effect_creation_data);
void effect_random_translational_velocity(const char *purpose, bool potentially_deterministic, const effect_datum *effect, const real_vector3d *forward,
    real_vector3d *direction, real_vector3d *velocity, float lower_bound, float upper_bound, float cone_angle, unsigned long a_scale_flags, unsigned long b_scale_flags);
void effect_get_node_matrix(const effect_datum *effect, short node_designator, real_matrix4x3 *node_matrix);
bool effect_update_attached_sound(long effect_index, real_point3d *out_position, real_vector3d *out_direction, float *out_scale);
void effect_handle_deleted_object(long effect_index);
void effect_destroy(long effect_index, bool remove_pending_messages);
void effects_reset();
void effect_send_relocated_messages(long effect_index, bool restarted);
void effect_update_beam_system(c_beam_system *beam_system, float delta_time);
bool dangerous_effects_near_player();
void effects_object_model_state_changed(long object_index);
void effects_notify_first_person(long user_index, long object_index, bool first_person);
void build_common_effect_vectors(const real_point3d *point, const real_vector3d *forward, const real_vector3d *normal, s_effect_vector *effect_vectors);
void effects_frame_advance(float dt);
void effects_update();
long effect_new_from_creation_data(const s_effect_creation_data *creation_data);
void effect_refresh_location(long effect_index, const s_cluster_reference *cluster_ref);
void effect_handle_deleted_atmosphere(long effect_index);
void handle_effect_render_message(s_effect_message *message, long user_param);

struct real_plane3d;
class c_particle_system_definition;
class c_light_volume_system;
class c_contrail_system;
typedef c_contrail_system s_effect_update_location;
struct s_location;

extern "C" void effect_queue_message(const s_effect_message *message);
void effects_notify_unit_user_change(long unit_index, long user_index, bool first_person);
long effect_location_get_next_valid_index(const effect_datum *effect, long location_index, short type);
void effect_ping_from_child_projectile(long effect_index, const real_vector3d *vector);
void effect_update_weather_occlusion(const c_particle_system_definition *particle_system_definition);
extern "C" int material_effect_create_effects(const long *effect_indices, const real_point3d *origin, const real_vector3d *forward,
    const real_vector3d *normal, const s_location *location, const real_plane3d *location_constraint_plane);
extern "C" void effect_update_contrail_system(s_effect_update_location *contrail_system, float delta_time);
extern "C" void light_volume_system_query_effect(c_light_volume_system *system, float delta_time);
extern "C" void effects_render_pass(long user_index, long pass);

struct effect_part_definition;
struct effect_definition;

void __tls_set_g_event_data_allocator(void *new_address);
void __tls_set_g_effect_message_queue_allocator(void *new_address);
extern "C" long event_allocate(const effect_definition *definition);
void effect_start_event(long effect_index, long event_datum_index);
void effect_delete_locations(long effect_index);
bool effect_update_object(long effect_index);
extern "C" void event_generate_accelerations(effect_datum *effect, long event_datum_index, float delta_time);
void effect_start(long effect_index);
void adopt_old_effect_render_message_queue(void *old_base_address);
extern "C" void effect_send_restart_message(long effect_index);
extern "C" void effect_send_event_restart_message(long effect_index, long event_datum_index);
void effect_send_sample_lightmap_message(long effect_index);
extern "C" void effect_get_location_from_object(effect_datum *effect);
struct s_game_non_bsp_zone_set;
class c_scenario_resource_registry;
extern "C" void effects_prepare_for_non_bsp_zone_set_switch(const s_game_non_bsp_zone_set *old_non_bsp_zone_set, const s_game_non_bsp_zone_set *new_non_bsp_zone_set,
    c_scenario_resource_registry *pending_zone_registry);
extern "C" void effect_generate_lens_flares(long effect_index, long user_index);
void event_create_particle_systems(long effect_index, long event_datum_index);
extern "C" void effect_update_contrail_locations(const effect_datum *effect, s_effect_update_location *contrail_system, float delta_time);
extern "C" void handle_effect_reverse_messages();
void event_generate_parts(long effect_index, long event_datum_index, bool state_change_generation);
void event_generate_part(long effect_index, long event_datum_index, unsigned char *conical_distribution_index, const effect_part_definition *part_definition,
    long location_datum_index, bool force_unattached, const real_matrix4x3 *part_to_world, float scale);

union real_point2d;

bool effect_ping_from_impact(long effect_index, float scale_a, float scale_b, const real_matrix4x3 *matrix,
    const real_vector3d *velocity, const real_point2d *coordinates, const real_plane3d *plane);
extern "C" void effect_update_parent_particle(effect_datum *effect);
const real_argb_color effect_get_lightmap_tint(long lightprobe_index);
e_event_status effect_get_event_status(long effect_index, long event_block_index, unsigned short event_counter, float *age);

class c_tag_index;
struct s_damage_owner;
union real_rgb_color;
struct effect_vector_field;

long effect_new_attached_from_marker_name(c_tag_index definition_index, const s_damage_owner *damage_owner, long damage_reporting_info,
    long object_index, short node_index, long marker_name, float scale_a, float scale_b, const real_rgb_color *change_color,
    const effect_vector_field *impulse_field, long overload_behavior_flags, long deterministic);


class c_tag_index;
long effect_new_weather(c_tag_index definition_index);

extern "C" void effects_initialize(void);
void effects_dispose(void);
void effects_initialize_for_new_map(void);
void effects_dispose_from_old_map(void);
void effects_initialize_for_new_structure_bsp(unsigned long activating_structure_bsp_mask);
extern "C" void effects_dispose_from_old_structure_bsp(unsigned long deactivating_structure_bsp_mask);
#endif // EFFECTS_EFFECTS_H
