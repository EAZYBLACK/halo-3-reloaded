#ifndef CAMERA_OBSERVER_H
#define CAMERA_OBSERVER_H

#include "cache/restricted_memory_region_types.h"
#include "objects/object_type_enums.h"
#include "math/real_constant_pool.h"

extern "C" const float k_observer_default_aspect_ratio;
#include "physics/collision_test_flags.h"

// Functions defined in tu/blamlibxbox/observer.cpp.

union real_point3d;
struct s_observer;
struct s_observer_command;
struct s_observer_result;

const s_observer_result *observer_try_and_get_camera(long user_index);
bool valid_world_real_point3d(real_point3d *point);
void observer_adopt_global_update_list();
void observer_initialize_for_saved_game(long game_state_proc_flags);
void observer_initialize_after_load_saved_game(long game_state_proc_flags);
void __tls_set_g_sound_class_data_allocator(void *new_address);
void __tls_set_g_observer_gamestate_globals_allocator(void *new_address);
void observer_validate_camera_command(s_observer_command *command);
void observer_clear(s_observer *observer);
void observer_update(float elapsed);

// The field of view cameras use when nothing narrows it (March: observer_suggested_field_of_view() returns it).
extern float k_default_horizontal_field_of_view;

union real_vector3d;

void __tls_set_g_observer_globals_allocator(void *new_address);
void observer_fix_focus_position_to_safe_position(long user_index, union real_point3d * focus_position, long primary_ignore_object_index,
    long secondary_ignore_object_index, union real_point3d const * safe_position);
extern "C" void observer_penetration_check_volume(real_point3d *focus_position, const real_vector3d *forward, const real_point3d *safe_position, float focus_distance, float volume_distance);
void observer_update_polynomial(long user_index);
void observer_update_velocities(long user_index);
extern "C" void observer_update_positions(long user_index);
extern "C" void observer_compute_result(long user_index, float *focus);
extern "C" void observer_perform_collision(long user_index, float *focus, float elapsed);

// Named allocator objects owned by this unit.
template<long, void (*)(void *), void (*)(void *), void (*)(void *)>
class t_restricted_allocation_manager;
extern t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_observer_globals_allocator> g_observer_globals_allocator;
extern t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_observer_gamestate_globals_allocator> g_observer_gamestate_globals_allocator;

class c_map_variant;
struct s_variant_multiplayer_object_properties_definition;

s_collision_test_flags observer_collision_flags_get(int user_index);
extern "C" long map_variant_create_object(c_map_variant *map_variant, long object_definition_index, long creation_origin, long desired_map_variant_index,
    const real_point3d *position, const real_vector3d *forward, const real_vector3d *up, long scenario_datum_index,
    e_object_type object_type, const s_variant_multiplayer_object_properties_definition *multiplayer_properties, short additional_variant_flags);

struct s_observer_update;

extern s_observer_update global_observer_update_list[4];
extern "C" float k_observer_field_of_view_minimum;
extern "C" float k_observer_field_of_view_maximum;
extern "C" float k_distance_max;

void observer_initialize();
void observer_dispose();
void observer_initialize_for_new_map();
void observer_dispose_from_old_map();
void observer_initialize_for_new_structure_bsp(unsigned long activating_structure_bsp_mask);
void observer_dispose_from_old_structure_bsp(unsigned long structure_bsp_mask);
void observer_initialize_before_saved_game(long game_state_proc_flags);

#endif // CAMERA_OBSERVER_H
