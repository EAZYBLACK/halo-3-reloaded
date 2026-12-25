#ifndef CSERIES_ASYNC_XOVERLAPPED_GLOBALS_H
#define CSERIES_ASYNC_XOVERLAPPED_GLOBALS_H

#include <xtl.h>
#include "cseries/async_xoverlapped.h"

struct s_task_slot
{
    XOVERLAPPED overlapped;
    c_overlapped_task *task;
    unsigned long calling_result;
    bool cancelled;
};

struct s_overlapped_globals
{
    s_task_slot overlapped[64];
    long last_task_launching_time;
    unsigned long last_task_polling_time;
    bool launched_task_this_frame;
    bool polled_tasks_this_frame;
    bool debug_render;
};

extern "C" s_overlapped_globals g_overlapped_globals;

#endif
