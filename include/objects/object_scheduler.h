#ifndef OBJECTS_OBJECT_SCHEDULER_H
#define OBJECTS_OBJECT_SCHEDULER_H

#include "cache/restricted_memory.h"
#include "cache/restricted_memory_regions.h"
#include "memory/static_arrays.h"

// Functions defined in tu/objectslibxbox/object_placement.cpp.

// One object's reservation: it does its costly update every `frequency` ticks, on the ticks its phase falls on.
struct s_object_schedule
{
    float cost;
    long object_index;
    long last_reservation_time;
    short phase_index;
    short frequency;
};

struct s_object_schedule_globals
{
    s_object_schedule schedules[32];
    float update_cost[30];              // the cost already reserved in each tick of a second
    c_static_flags<32> schedules_in_use;
};

typedef char object_schedule_size[(sizeof(s_object_schedule) == 0x10) ? 1 : -1];
typedef char object_schedule_globals_size[(sizeof(s_object_schedule_globals) == 0x27c) ? 1 : -1];

struct c_schedule_iterator
{
    int next();

    int m_dword_index;
    c_static_flags_no_init<32> m_schedules_in_use;
};

extern "C" { extern __declspec(thread) s_object_schedule_globals *g_object_schedule_globals; }

void __tls_set_g_object_schedule_globals_allocator(void *new_address);
typedef t_restricted_allocation_manager<k_game_state_update_region,
    static_cast<void (*)(void *)>(0),
    static_cast<void (*)(void *)>(0),
    &__tls_set_g_object_schedule_globals_allocator> object_schedule_globals_allocation_manager;
template<>
void *t_restricted_allocation_manager<k_game_state_update_region,
    static_cast<void (*)(void *)>(0),
    static_cast<void (*)(void *)>(0),
    &__tls_set_g_object_schedule_globals_allocator>::reserve_memory(
    const char *name, const char *type, unsigned int size, long alignment_bits);
template<>
void t_restricted_allocation_manager<k_game_state_update_region,
    static_cast<void (*)(void *)>(0),
    static_cast<void (*)(void *)>(0),
    &__tls_set_g_object_schedule_globals_allocator>::deallocate(void *memory);
extern object_schedule_globals_allocation_manager g_object_schedule_globals_allocator;

void object_scheduler_initialize(void);
void object_scheduler_dispose(void);
void object_scheduler_initialize_for_new_map(void);
extern "C" void object_scheduler_update(void);
// Reserves a phase for the object; -1 when none is left or it updates every tick.
extern "C" long object_scheduler_update_phase_index(long object_index, long frequency, float cost);
extern "C" long object_scheduler_optimal_phase_index_calculate(long current_phase_index, long frequency, float cost);

#endif // OBJECTS_OBJECT_SCHEDULER_H
