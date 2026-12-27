#ifndef CACHE_SYNCHRONIZATION_SEMAPHORE_TYPES_H
#define CACHE_SYNCHRONIZATION_SEMAPHORE_TYPES_H

enum e_synchronization_semaphore
{
    k_invalid_semaphore = -1,
    k_semaphore_async_work = 0,
    k_semaphore_event_rw_lock,
    k_semaphore_resource_threading_access_rw_lock,
    k_semaphore_simple_resource_cache_publish_rw_lock,
    k_semaphore_bink_memory,
    k_total_synchronization_semaphores
};

#endif // CACHE_SYNCHRONIZATION_SEMAPHORE_TYPES_H
