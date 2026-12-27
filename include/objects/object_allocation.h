#ifndef OBJECTS_OBJECT_ALLOCATION_H
#define OBJECTS_OBJECT_ALLOCATION_H

#include "cache/restricted_memory_region_types.h"
#include "objects/objects.h"
#include "objects/object_broadphase.h"
#include "interface/first_person_weapons.h"
#include "cache/restricted_memory.h"

void adopt_old_object_render_message_queue(void *old_base_address);
void set_memory_pool_address(void *new_address);
void __tls_set_g_collideable_first_data_allocator(void *new_address);
void __tls_set_g_collideable_data_reference_allocator(void *new_address);
void __tls_set_g_collideable_cluster_reference_allocator(void *new_address);
void __tls_set_g_noncollideable_first_data_allocator(void *new_address);
void __tls_set_g_noncollideable_data_reference_allocator(void *new_address);
void __tls_set_g_noncollideable_cluster_reference_allocator(void *new_address);
void __tls_set_g_damage_globals_allocator(void *new_address);

template<long k_region_index, void (*k_adopt_function)(void *), void (*k_post_copy_function)(void *),
    void (*k_set_allocator_function)(void *)>
class t_restricted_allocation_manager;

template<> void *t_restricted_allocation_manager<k_game_state_shared_region,
    static_cast<void (*)(void *)>(0),
    static_cast<void (*)(void *)>(0),
    &__tls_set_g_object_header_data_allocator>::allocate(unsigned int size, const char *name);
template<> void t_restricted_allocation_manager<k_game_state_shared_region,
    static_cast<void (*)(void *)>(0),
    static_cast<void (*)(void *)>(0),
    &__tls_set_g_object_header_data_allocator>::deallocate(void *address);

void __tls_set_g_object_message_queue_allocator(void *new_address);
typedef t_restricted_allocation_manager<k_game_state_shared_region,
    &adopt_old_object_render_message_queue,
    static_cast<void (*)(void *)>(0),
    &__tls_set_g_object_message_queue_allocator>
    t_object_render_message_queue_allocation_manager;
extern t_object_render_message_queue_allocation_manager g_object_message_queue_allocator;
typedef t_restricted_allocation_manager<k_game_state_shared_region,
    static_cast<void (*)(void *)>(0),
    static_cast<void (*)(void *)>(0),
    &__tls_set_g_object_globals_allocator>
    t_object_broadphase_data_allocation_manager;
extern t_object_broadphase_data_allocation_manager g_object_globals_allocator;
typedef t_restricted_allocation_manager<k_game_state_shared_region,
    static_cast<void (*)(void *)>(0),
    static_cast<void (*)(void *)>(0),
    &__tls_set_g_object_header_data_allocator>
    t_object_data_allocation_manager;
extern t_object_data_allocation_manager g_object_header_data_allocator;
typedef t_restricted_allocation_manager<k_game_state_shared_region,
    static_cast<void (*)(void *)>(0),
    static_cast<void (*)(void *)>(0),
    &__tls_set_g_object_name_list_allocator>
    t_object_name_list_allocation_manager;
extern t_object_name_list_allocation_manager g_object_name_list_allocator;
typedef t_restricted_allocation_manager<k_game_state_render_region,
    static_cast<void (*)(void *)>(0),
    static_cast<void (*)(void *)>(0),
    &__tls_set_g_object_render_data_allocator>
    t_object_render_data_allocation_manager;
extern t_object_render_data_allocation_manager g_object_render_data_allocator;
typedef t_restricted_allocation_manager<k_game_state_shared_region,
    static_cast<void (*)(void *)>(0),
    static_cast<void (*)(void *)>(0),
    &set_memory_pool_address>
    t_object_memory_pool_allocation_manager;
extern t_object_memory_pool_allocation_manager g_object_memory_pool_allocator;
typedef t_restricted_allocation_manager<k_game_state_shared_region,
    static_cast<void (*)(void *)>(0),
    static_cast<void (*)(void *)>(0),
    &__tls_set_g_collideable_first_data_allocator>
    t_collideable_first_data_allocation_manager;
extern t_collideable_first_data_allocation_manager g_collideable_first_data_allocator;
typedef t_restricted_allocation_manager<k_game_state_shared_region,
    static_cast<void (*)(void *)>(0),
    static_cast<void (*)(void *)>(0),
    &__tls_set_g_collideable_data_reference_allocator>
    t_collideable_data_reference_allocation_manager;
extern t_collideable_data_reference_allocation_manager g_collideable_data_reference_allocator;
typedef t_restricted_allocation_manager<k_game_state_shared_region,
    static_cast<void (*)(void *)>(0),
    static_cast<void (*)(void *)>(0),
    &__tls_set_g_collideable_cluster_reference_allocator>
    t_collideable_cluster_reference_allocation_manager;
extern t_collideable_cluster_reference_allocation_manager g_collideable_cluster_reference_allocator;
typedef t_restricted_allocation_manager<k_game_state_shared_region,
    static_cast<void (*)(void *)>(0),
    static_cast<void (*)(void *)>(0),
    &__tls_set_g_noncollideable_first_data_allocator>
    t_noncollideable_first_data_allocation_manager;
extern t_noncollideable_first_data_allocation_manager g_noncollideable_first_data_allocator;
typedef t_restricted_allocation_manager<k_game_state_shared_region,
    static_cast<void (*)(void *)>(0),
    static_cast<void (*)(void *)>(0),
    &__tls_set_g_noncollideable_data_reference_allocator>
    t_noncollideable_data_reference_allocation_manager;
extern t_noncollideable_data_reference_allocation_manager g_noncollideable_data_reference_allocator;
typedef t_restricted_allocation_manager<k_game_state_shared_region,
    static_cast<void (*)(void *)>(0),
    static_cast<void (*)(void *)>(0),
    &__tls_set_g_noncollideable_cluster_reference_allocator>
    t_noncollideable_cluster_reference_allocation_manager;
extern t_noncollideable_cluster_reference_allocation_manager g_noncollideable_cluster_reference_allocator;
typedef t_restricted_allocation_manager<k_game_state_update_region,
    static_cast<void (*)(void *)>(0),
    static_cast<void (*)(void *)>(0),
    &__tls_set_g_damage_globals_allocator>
    t_damage_globals_allocation_manager;
extern t_damage_globals_allocation_manager g_damage_globals_allocator;

#endif // OBJECTS_OBJECT_ALLOCATION_H
