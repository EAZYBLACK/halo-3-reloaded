#ifndef INTERFACE_FIRST_PERSON_WEAPONS_EXTERNS_H
#define INTERFACE_FIRST_PERSON_WEAPONS_EXTERNS_H

// External dependencies used by first_person_weapons.
#include "cache/restricted_memory_region_types.h"
#include "camera/director.h"

void adopt_old_object_render_message_queue(void *);
extern "C" bool first_person_handle_raising_weapon(unsigned long user_index, long hs_ticks);

#include "cache/restricted_memory_layout.h"
#include "interface/first_person_weapons.h"

void __tls_set_g_first_person_weapons_allocator(void *new_address);
typedef t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_first_person_weapons_allocator> first_person_weapons_allocation_manager;
void __tls_set_g_first_person_weapon_orientations_allocator(void *new_address);
typedef t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_first_person_weapon_orientations_allocator> first_person_weapon_orientations_allocation_manager;

class c_animation_manager;
template<long k_maximum_count> class c_static_flags;
struct render_model_definition;
struct real_orientation;

void object_apply_function_overlay_node_orientations(long function_object_index, const render_model_definition *render_model,
    c_animation_manager *animation_manager, const c_static_flags<255> *node_mask, long node_orientations_count, real_orientation *node_orientations);

#endif // INTERFACE_FIRST_PERSON_WEAPONS_EXTERNS_H
