#ifndef OBJECTS_OBJECT_RECYCLING_H
#define OBJECTS_OBJECT_RECYCLING_H

#include "objects/recycling_methods_types.h"
#include "cache/restricted_memory_regions.h"
#include "math/real_math_types.h"

enum e_recycling_object_flag_bits
{
    _recycling_object_waiting = 0,
    _recycling_object_onscreen,
    _recycling_object_active_only
};

class c_recycling_tolerance_flags
{
public:
    __forceinline c_recycling_tolerance_flags() { clear(); }
    __forceinline void clear() { value = 0; }
    __forceinline void set(long bit, bool enabled) { if (enabled) value |= 1 << bit; else value &= ~(1 << bit); }
    __forceinline bool test(long bit) const { return ((unsigned long)value >> bit) & 1; }
    long value;
};
struct s_recycling_group { short identifier; short member_count; long first_member; real_point3d world_position; };

struct s_recycling_entry { unsigned long score; long index; real_rectangle3d bounding_box; };

struct s_recycling_workspace { bool membership_updated; long group_count; s_recycling_entry group_list[128]; };

struct s_recycling_filter_functions {
    const char *name;
    long tolerance_flags_mask;
    long working_memory_set;
    void (*init_function)(long, void *, long);
    long (*function)(long, void *, long, bool *, char *, long);
    long additional_parameter;
};


extern "C" long k_recycling_free_memory_critical;
extern "C" long k_recycling_free_memory_trigger;
extern "C" long k_recycling_free_memory_target;
extern "C" const float k_recycling_group_split_threshold;
extern "C" s_recycling_filter_functions g_recycling_filter_functions[10];
extern float k_recycling_min_group_distance_squared;

// Functions defined in tu/objectslibxbox/object_recycling.cpp.

extern "C" c_recycling_tolerance_flags recycling_get_target_flags(c_recycling_tolerance_flags breach_flags);
void object_recycling_group_remove_object(long object_index);
void object_recycling_reset_volume_list();
extern "C" void object_recycling_system_add_volume(long trigger_volume_index, long max_object_count, long duration);


extern "C" long find_worst_object_in_group(long filter_flags,s_recycling_group *recycling_group,long current_time);
void __tls_set_g_recycling_groups_allocator(void *new_address);
extern "C" long recycle_worst_object_available(long filter_flags, s_recycling_workspace *working_memory, long working_memory_size, bool *more_to_release, char *description, long description_length);
void objects_recycling_group_process(s_recycling_workspace *recycling_workspace, long list_index);
void objects_recycling_update_membership(s_recycling_workspace *recycling_workspace);
void prepare_recycling_group_list(s_recycling_workspace *recycling_workspace);
void objects_recycling_update(e_recycling_methods method);

void __tls_set_g_recycling_volumes_allocator(void *new_address);
typedef t_restricted_allocation_manager<k_game_state_update_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_recycling_groups_allocator> c_recycling_groups_allocator;
typedef t_restricted_allocation_manager<k_game_state_update_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_recycling_volumes_allocator> c_recycling_volumes_allocator;
// Allocators defined in tu/objectslibxbox/object_recycling.cpp (March object_recycling.obj
// defines both under these C++ spellings; objects.cpp views them through these objects).
extern c_recycling_groups_allocator g_recycling_groups_allocator;
extern c_recycling_volumes_allocator g_recycling_volumes_allocator;
extern "C" void *recycling_volumes_reserve_memory(c_recycling_volumes_allocator *allocation,
    const char *name, const char *type, unsigned int size, long alignment_bits);

#endif // OBJECTS_OBJECT_RECYCLING_H
