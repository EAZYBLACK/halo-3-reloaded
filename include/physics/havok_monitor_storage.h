#ifndef PHYSICS_HAVOK_MONITOR_STORAGE_H
#define PHYSICS_HAVOK_MONITOR_STORAGE_H
#include "phys/phys_monitor_stream.h"
#ifdef HALO3_64BIT
#include "phys/phys_dispatcher.h"
#endif
class phys_rigid_body;
struct s_havok_globals
{
    phys_rigid_body *environment_bodies[16];
    long gamestate_disconnection_level;
    long rigid_bodies_connected_to_world_count;
    long last_time_object_rigid_bodies_added_to_world;
    long can_modify_state;
    bool rigid_bodies_active;
    bool environment_active;
    bool disable_rebuilding_environment_mopp;
    bool garbage_collection_locked;
    bool inside_simulation_step;
    bool broadphase_attachment_disabled;
    __declspec(align(8)) char thread_memory_buffer[sizeof(phys_thread_memory)];
#ifdef HALO3_64BIT
    __declspec(align(8)) char render_thread_memory_buffer[sizeof(phys_thread_memory)];
    __declspec(align(8)) char render_monitor_stream_buffer[sizeof(phys_monitor_stream)];
#else
    char render_thread_memory_buffer[816];
    char render_monitor_stream_buffer[20];
#endif
    __declspec(align(16)) char render_thread_memory_stack[65536];
    char thread_monitor_stream_buffer[1][sizeof(phys_monitor_stream)];
    long thread_monitor_stream_buffer_count;
#ifdef HALO3_64BIT
    __declspec(align(8)) char collision_dispatcher_buffer[sizeof(phys_dispatcher)];
#else
    char collision_dispatcher_buffer[7440];
#endif
    bool collision_dispatcher_buffer_initialized;
};
typedef char havok_thread_memory_buffer_offset[(sizeof(void *) != 4 || ((offsetof(s_havok_globals, thread_memory_buffer) == 0x58))) ? 1 : -1];
typedef char havok_render_thread_memory_buffer_offset[(sizeof(void *) != 4 || ((offsetof(s_havok_globals, render_thread_memory_buffer) == 0x388))) ? 1 : -1];
typedef char havok_render_thread_memory_stack_offset[(sizeof(void *) != 4 || ((offsetof(s_havok_globals, render_thread_memory_stack) == 0x6d0))) ? 1 : -1];
extern "C" s_havok_globals g_havok_globals;
#endif
