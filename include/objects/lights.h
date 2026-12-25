#ifndef OBJECTS_LIGHTS_H
#define OBJECTS_LIGHTS_H

// Functions defined in tu/objectslibxbox/lights.cpp.

struct light_datum;
struct light_geometry;
union real_point3d;
union real_vector3d;
struct render_camera;
struct s_scenario_light;
struct visibility_projection;

void light_disconnect_from_map(long light_index);
void light_reconnect_to_map(long light_index);
bool light_adjust_position_from_attachment_last_minute(light_datum *light, const render_camera *camera);
void lights_update(void);
void light_build_intermediate_geometry(const real_point3d *position, const real_point3d *target_position,
    const real_vector3d *forward, const real_vector3d *up, float size_modifier, long gel_bitmap_index, light_geometry *geometry);
long light_new_unattached(long definition_index, long object_index, short node_index,
    const real_point3d *position, const real_vector3d *forward, const real_vector3d *up, float scale);
long light_new_from_scenario(long definition_index, long scenario_light_index, bool create_lightmap_lights, const s_scenario_light *scenario_light_object);
void light_update_state(long light_index);
bool light_build_render_geometry(long light_index, light_geometry *geometry);
void light_delete_internal(long light_index, bool maintain_unattached_list);
void __tls_set_g_spawner_globals_allocator(void *new_address);
void light_build_visibility_projections(const real_vector3d *forward, const real_vector3d *left,
    const light_geometry *geometry, visibility_projection *projections, short *projection_count);
bool light_theoretically_produces_light(long light_index, long rendering_user_index, long);

struct real_matrix4x3;
struct s_cinematic_light_globals;
struct s_sh_light_state;

extern "C" long lights_find_cinematic_object_entry(s_cinematic_light_globals *cinematic, long object_index, bool add);
extern "C" void cinematic_lights_destroy(void);
extern "C" void cinematic_light_object_off(long object_index);
extern "C" void apply_cinematic_sh_lighting(s_sh_light_state *cinematic_sh_lighting, long cinematic_lighting_tag, const real_matrix4x3 *camera_matrix);
void lights_initialize_for_new_structure_bsp(unsigned long activating_structure_bsp_mask);
void lights_dispose_from_old_structure_bsp(unsigned long deactivating_structure_bsp_mask);
extern "C" void cinematic_light_object_internal(long object_index, long marker_id, long cinematic_lighting_tag, real_matrix4x3 *camera_matrix);
extern "C" void light_submit_lens_flares(long light_index, long user_index);
void force_orthogonal(real_vector3d *forward, real_vector3d *up);
void light_get_geometry(long light_index, light_geometry *geometry);
void __tls_set_g_lights_game_globals_allocator(void *new_address);
void __tls_set_g_light_first_data_allocator(void *new_address);
void __tls_set_g_light_data_reference_allocator(void *new_address);
void __tls_set_g_light_cluster_reference_allocator(void *new_address);
void __tls_set_g_light_data_allocator(void *new_address);
void __tls_set_g_light_render_data_allocator(void *new_address);
void __tls_set_g_lights_game_globals_allocator(void *new_address);
bool light_find_valid_point(const real_point3d *position, const real_point3d *target_position, real_point3d *out_valid_position, float *out_offset_distance);
long lights_add_structure_bsp_marker_lights(long structure_bsp_index, long marker_index);
void light_set_active_bit(long light_index, bool active);
bool light_get_frustum_points(long light_index, real_point3d *out_points, long max_points);
void light_update_bounding_sphere(long light_index);
void light_calculate_lod_bounding_sphere(long light_index);
extern "C" bool light_adjust_position_from_attachment(light_datum *light);
void lights_initialize(void);

class c_player_view;
extern "C" void light_prepare_for_window(long light_index, long player_window_index, const real_matrix4x3 *camera, float fov_scale);
struct s_lights_attachment_definition;
union real_euler_angles2d;
extern "C" void cinematic_light_globals_dynamic_light_destroy(s_cinematic_light_globals *globals, long dynamic_light_state_index);
extern "C" void cinematic_light_direction_get_direction(const real_euler_angles2d *angles, const real_matrix4x3 *camera_matrix, real_vector3d *light_forward, real_vector3d *light_up);
extern "C" long light_new_from_attachment(const s_lights_attachment_definition *definition, const real_point3d *origin,
    const real_matrix4x3 *matrix, long object_index, long marker_name);
#endif // OBJECTS_LIGHTS_H
