#ifndef CSERIES_ASYNC_GLOBALS_H
#define CSERIES_ASYNC_GLOBALS_H

#include "cseries/async_queue.h"

struct s_async_globals
{
    long global_id;
    s_async_queue_element free_list_blocks[25];
    s_async_queue_element *free_list;
    s_async_queue_element *work_list;
    s_async_queue_element *current_thread;
    long cached_tasks_in_queue;
};

typedef char async_globals_work_list_offset[(sizeof(void *) != 4 || offsetof(s_async_globals, work_list) == 0x1e80) ? 1 : -1];
extern "C" s_async_globals async_globals;

struct s_async_task_buffer_globals
{
    char default_async_buffer[32768];
    long offset;
    void *active_buffer;
    long active_buffer_size;
};
extern "C" s_async_task_buffer_globals g_async_task_buffer;

#endif
