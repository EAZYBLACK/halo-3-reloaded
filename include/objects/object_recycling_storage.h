#ifndef OBJECTS_OBJECT_RECYCLING_STORAGE_H
#define OBJECTS_OBJECT_RECYCLING_STORAGE_H

extern "C" __declspec(thread) void *g_recycling_volumes;

// The volume lists g_recycling_volumes points at: the free/active heads and sixteen volumes.
struct s_recycling_volume { long previous_volume, next_volume, trigger_volume_index, max_object_count, ending_tick; };
struct s_recycling_volumes { long recycling_volume_list_top, recycling_volume_free_list_top; s_recycling_volume recycling_volume_members[16]; };
typedef char recycling_volumes_size[(sizeof(s_recycling_volumes) == 328) ? 1 : -1];

#endif
