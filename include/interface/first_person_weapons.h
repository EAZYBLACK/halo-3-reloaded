#ifndef INTERFACE_FIRST_PERSON_WEAPONS_H
#define INTERFACE_FIRST_PERSON_WEAPONS_H
#include "cache/restricted_memory_region_types.h"

// Functions defined in tu/interfacelibxbox/first_person_weapons.cpp.

class c_model_animation;
struct object_marker;
struct real_matrix4x3;
union real_point3d;
union real_vector3d;
struct render_first_person_model;

void __tls_set_g_first_person_weapon_orientations_allocator(void *new_address);
void __tls_set_g_first_person_weapons_allocator(void *new_address);
long first_person_weapon_find_user_index_from_weapon(long weapon_index);
long first_person_weapon_get_weapon_slot(long user_index, long weapon_index);
long first_person_weapon_state_from_message(short message_type);
void first_person_weapons_update_camera_estimate(long user_index);
void first_person_weapon_build_model(long object_index, long render_model_index, unsigned long flags, const real_matrix4x3 *root_matrix, long animation_graph_node_count,
    const real_matrix4x3 *animation_graph_node_matrices, long *model_node_indices_to_animation_node_indices, render_first_person_model *model);
short first_person_weapon_get_markers_by_string_id(long weapon_index, long marker_name, struct object_marker * markers, short maximum_marker_count);
const c_model_animation *weapon_get_deterministic_first_person_animation(long weapon_index, long animation_name, long *out_sound_definition_index);
short weapon_get_deterministic_first_person_animation_duration_ticks(long weapon_index, long animation_name, short mode);
void first_person_weapon_suspend_weapon_attachment(long unit_index, bool suspend);
bool first_person_handle_lowering_weapon_on_unit(unsigned long user_index, long hs_ticks);
bool first_person_weapon_adjust_light(long object_index, long marker_name, real_point3d *position, real_vector3d *forward, real_vector3d *vector2);
bool first_person_weapon_attach(long user_index, long unit_index, bool force_rebuild);
void first_person_weapon_update(long user_index);
extern "C" void first_person_weapons_initialize_for_new_map();
extern "C" void first_person_end_custom_animation_on_unit(long unit_index);
extern "C" void process_first_person_weapon_ik(long user_index, render_first_person_model *first_person_arms_model, render_first_person_model *first_person_weapon_model);

struct s_animation_event_data;
struct s_owner;

extern "C" void first_person_weapons_deallocate(s_owner *self);
void first_person_weapon_start_interpolation(long user_index, long weapon_slot, float interpolation_time);
extern "C" void first_person_weapon_clear_animations(long user_index, long weapon_slot);
extern "C" bool first_person_weapon_state_makes_weapon_busy(long animation_name);
extern "C" bool first_person_custom_animation_running_on_unit(long unit_index);
void first_person_primary_animation_event_callback(const s_animation_event_data *event_data, long user_param);
extern "C" bool first_person_setup_custom_animation_on_unit(long unit_index, long animation_graph_index, long animation_name_id, unsigned char put_away_weapon);
extern "C" void handle_first_person_animation_event_callback(long user_index, const s_animation_event_data *event_data, long weapon_slot);
void first_person_weapon_build_node_matrices(long user_index, long weapon_slot);

struct first_person_weapon_attachment;

void first_person_weapon_attach_weapon_slot(long user_index, long slot_index, const first_person_weapon_attachment *attachment, bool force);

// Named allocator objects owned by first_person_weapons.obj.
template<long, void (*)(void *), void (*)(void *), void (*)(void *)>
class t_restricted_allocation_manager;
extern t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_first_person_weapons_allocator> g_first_person_weapons_allocator;
extern t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_first_person_weapon_orientations_allocator> g_first_person_weapon_orientations_allocator;

enum e_unit_messages;

void first_person_weapon_handle_message(long unit_index, long weapon_index, e_unit_messages unit_message, long weapon_slot);

extern "C" { extern __declspec(thread) void *g_first_person_weapon_orientation_data; }

#endif // INTERFACE_FIRST_PERSON_WEAPONS_H
