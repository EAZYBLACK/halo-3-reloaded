// blamlibxbox/async.obj: from the records 0x815a8 0x84f90 0x8db10 0x19e920 0x19ea00 0x19eac8 0x19eb80 0x19ed68 0x19ed90 0x19eee0 0x19efc0 0x1f45a0 0x4785f8
// @compiler xdk6130
// @flags /TP /O2 /Oc
// @address 0x1aea38 work_list_remove
#include <ppcintrinsics.h>
#include "multithreading/synchronized_value.h"
#include "multithreading/thread_tls.h"
#include <string.h>
#include "cseries/crt_xdk.h"
// @address 0x5a0010 SetThreadPriority
// @address 0x5b45d0 SwitchToThread
#include "multithreading/synchronization.h"
#include "cseries/async.h"
#include "cseries/async_helpers.h"
#include "cseries/async_queue.h"
#include "cseries/async_xoverlapped.h"
#include "multithreading/threads.h"
// match: 0x33bd78: this unit has to declare exceptions_update before sound_idle (found by image check)
#include "main/main.h"
#include "sound/sound_manager.h"

#include "multithreading/synchronized_value.h"
#include "cseries/compare_tasks_data_types.h"


#include "cseries/async_globals.h"
#include "multithreading/synchronization_types.h"
#include "cseries/async_xoverlapped_types.h"
#include "multithreading/thread_system_globals.h"
#include "memory/tls_globals.h"

#include "interface/user_interface_content_globals.h"


#include "cache/cache_files_pending_load_types.h"
// @address 0x1fde58 ?async_compare_tasks@@YA_NPIAUs_compare_tasks_data@@P6A?AW4e_async_completion@@PAUs_async_task@@@Z2W4e_async_priority@@3PBU3@4@Z
// match: 0x1ae890: pointer __restrict qualifier prevents alias reload
#include "cseries/async_compare.h"
// @address 0x9fe260 cache_file_copy_globals
#include "cache/cache_files_pending_load.h"
#include "cache/cache_files_windows.h"
#include "multithreading/registered_thread_types.h"


static __forceinline bool async_test_completion_flag(c_synchronized_long *completion_flag)
{
    return completion_flag->peek() != 0;
}



static __forceinline void internal_mutex_release(long mutex_id)
{
    _InterlockedDecrement(&g_synch_globals.mutex[mutex_id].lock_count.value);
    ReleaseMutex(g_synch_globals.mutex[mutex_id].handle);
}
static __forceinline long async_tasks_in_queue()
{
    long count = 0;
    internal_mutex_take(k_mutex_async_work_list);
    for (s_async_queue_element *task = async_globals.work_list; task; task = task->next)
        count++;
    internal_mutex_release(k_mutex_async_work_list);
    return count;
}
void async_idle()
{
    async_globals.cached_tasks_in_queue = async_tasks_in_queue();
}

bool simple_yield_function(c_synchronized_long *completion_flag)
{
    return async_test_completion_flag(completion_flag);
}



// @address 0x9da98 user_interface_session_is_verifying_strings
extern "C" bool user_interface_session_is_verifying_strings(void)
{
    bool result = false;
    bool busy = false;
    busy = busy || g_ui_session_globals.tasks[0].state != 0;
    busy = busy || g_ui_session_globals.tasks[1].state != 0;
    busy = busy || g_ui_session_globals.tasks[2].state != 0;
    if (busy)
    {
        if (!g_ui_session_globals.was_busy)
        {
            g_ui_session_globals.started = GetTickCount();
        }
        unsigned long now = GetTickCount();
        g_ui_session_globals.was_busy = busy;
        if (now > g_ui_session_globals.started + 500)
        {
            result = true;
        }
    }
    else
    {
        g_ui_session_globals.was_busy = busy;
    }
    return result;
}

static __forceinline void async_work_list_remove(s_async_queue_element *task)
{
    if (async_globals.work_list == task)
    {
        async_globals.work_list = task->next;
    }
    else
    {
        s_async_queue_element *previous = async_globals.work_list;
        s_async_queue_element **next = &previous->next;
        while (previous->next != task)
        {
            previous = *next;
            next = &previous->next;
        }
        previous->next = task->next;
    }
}

// @address 0x1ae890 ?work_list_add_internal_assumes_locked_does_not_set_id_does_not_resume@@YAXPAUs_async_queue_element@@@Z
void work_list_add_internal_assumes_locked_does_not_set_id_does_not_resume(s_async_queue_element *async_queue_element)
{
    s_compare_tasks_data compare_data = {};
    if (!async_globals.work_list)
    {
        async_globals.work_list = async_queue_element;
        async_queue_element->next = 0;
        return;
    }
    s_async_queue_element *head = async_globals.work_list;
    e_async_priority priority = async_queue_element->priority;
    if (priority > head->priority)
    {
        async_queue_element->next = head;
        async_globals.work_list = async_queue_element;
        return;
    }
    s_async_queue_element *previous = head;
    while (previous->next)
    {
        if (async_compare_tasks(&compare_data, async_queue_element->callback, previous->next->callback, priority, previous->next->priority,
                &async_queue_element->work, &previous->next->work))
        {
            async_queue_element->next = previous->next;
            previous->next = async_queue_element;
            return;
        }
        previous = previous->next;
    }
    previous->next = async_queue_element;
    async_queue_element->next = 0;
}

extern "C" void work_list_remove(s_async_queue_element *task)
{
    internal_mutex_take(k_mutex_async_work_list);
    async_work_list_remove(task);
    task->id = -1;
    internal_mutex_release(k_mutex_async_work_list);
}

// @address 0x7fc6a0 g_async_task_buffer
s_async_task_buffer_globals g_async_task_buffer;

static __forceinline void async_task_buffer_initialize()
{
    g_async_task_buffer.offset = 0;
    g_async_task_buffer.active_buffer = &g_async_task_buffer;
    g_async_task_buffer.active_buffer_size = 32768;
}

// @address 0x1aeaf0 ?async_initialize@@YAXXZ
void async_initialize(void)
{
    s_async_globals *pool = &async_globals;
    memset(pool->free_list_blocks, 0, sizeof(pool->free_list_blocks));
    for (long i = 0; i < 25; i++)
    {
        pool->free_list_blocks[i].next = &pool->free_list_blocks[i + 1];
        pool->free_list_blocks[i].id = -1;
    }
    pool->free_list_blocks[24].next = 0;
    pool->free_list = pool->free_list_blocks;
    pool->work_list = 0;
    async_task_buffer_initialize();
    ::start_thread(k_thread_async_io);
    SetThreadPriority(g_thread_globals.thread_handle[k_thread_async_io], 1);
}


// @address 0x1ae970 ?work_list_add@@YAJPAUs_async_queue_element@@@Z
long work_list_add(s_async_queue_element *async_queue_element)
{
    s_async_globals *pool = &async_globals;
    internal_mutex_take(k_mutex_async_work_list);
    work_list_add_internal_assumes_locked_does_not_set_id_does_not_resume(async_queue_element);
    long task_index = async_queue_element - async_globals.free_list_blocks;
    async_queue_element->id = task_index;
    async_queue_element->id = (pool->global_id << 8) | task_index;
    pool->global_id = pool->global_id + 1;
    long task_id = async_queue_element->id;
    internal_mutex_release(k_mutex_async_work_list);
    internal_semaphore_release(k_semaphore_async_work);
    return task_id;
}



// @address 0x1aecd8 ?async_main@@YAKPAX@Z
unsigned long async_main(void *)
{
    async_work_function();
    return 0;
}

// @address 0x1aed00 ?async_work_function@@YAXXZ
void async_work_function(void)
{
    if (g_exit_thread_signal[get_current_thread_index()] != 1) {
        c_synchronized_long *tr11;
        int tr3;
        s_synchronization_globals *synchronization = &g_synch_globals;
        do {
            internal_semaphore_take(k_semaphore_async_work);
#if !defined(_XBOX) || defined(__clang__)
            // Shutdown also signals this semaphore. Do not start another
            // callback after its owner has finished disposing the queue.
            if (g_exit_thread_signal[get_current_thread_index()] == 1)
                break;
#endif
            internal_mutex_take(k_mutex_async_work_list);
            s_async_queue_element *tr30;
            tr30 = async_globals.work_list;
            _InterlockedDecrement(&synchronization->mutex[k_mutex_async_work_list].lock_count.value);
            ReleaseMutex(synchronization->mutex[k_mutex_async_work_list].handle);
            async_globals.current_thread = tr30;
            if (tr30 != 0) {
                tr3 = tr30->callback(&tr30->work);
                if (tr3 != _async_completion_retry) {
                    if (tr3 == _async_completion_done) {
                        tr11 = async_globals.current_thread->done;
                        if (tr11 != 0) {
                            __lwsync();
                            _InterlockedExchange((long *)tr11, 1);
                        }
                    }
                    work_list_remove((s_async_queue_element *)async_globals.current_thread);
                    tr30 = async_globals.current_thread;
                    internal_mutex_take(k_mutex_async_free_list);
                    tr30->next = async_globals.free_list;
                    async_globals.free_list = tr30;
                    _InterlockedDecrement(&synchronization->mutex[k_mutex_async_free_list].lock_count.value);
                    ReleaseMutex(synchronization->mutex[k_mutex_async_free_list].handle);
                } else {
                    internal_semaphore_release(k_semaphore_async_work);
                    Sleep(0);
                }
            }
        } while (g_exit_thread_signal[get_current_thread_index()] != 1);
    }
}

// @address 0x1aee50 ?async_task_change_priority@@YA_NJW4e_async_priority@@@Z
bool async_task_change_priority(long task_id, e_async_priority new_priority)
{
    s_async_globals *pool = &async_globals;
    bool result = false;
    internal_mutex_take(k_mutex_async_work_list);
    long task_index = (unsigned char)task_id;
    if (task_index >= 0 && (unsigned long)task_index < 25) {
        s_async_queue_element *async_queue_element = &pool->free_list_blocks[task_index];
        if (async_queue_element->id == task_id) {
            async_work_list_remove(async_queue_element);
            async_queue_element->priority = new_priority;
            work_list_add_internal_assumes_locked_does_not_set_id_does_not_resume(async_queue_element);
            result = true;
        }
    }
    internal_mutex_release(k_mutex_async_work_list);
    return result;
}


// @address 0x204b00 ?terminate@c_cache_file_copy_optional_cache_callback@@UAAXPBX@Z
void c_cache_file_copy_optional_cache_callback::terminate(const void *)
{
    if (cache_file_copy_globals.buffer != 0)
    {
        async_task_change_priority(cache_file_copy_globals.copy_task_id, _async_priority_blocking_generic);
        do
        {
            __lwsync();
            _InterlockedExchange(&cache_file_copy_globals.copy_abort_signal.value, 1);
            cache_file_copy_globals.release_buffer = 1;
            cache_files_copy_do_work();
        } while (cache_file_copy_globals.buffer != 0);
    }
}

// @address 0x48f570 user_interface_networking_memory_dispose
extern "C" void user_interface_networking_memory_dispose(void)
{
    for (int i = 0; i < 3; i++)
    {
        overlapped_task_block_until_finished((c_overlapped_task *)&g_ui_session_globals.tasks[i].task);
    }
}


// @address 0x1aef30 internal_async_yield_until_done
extern "C" bool internal_async_yield_until_done(
    c_synchronized_long *done, bool (*yield_function)(c_synchronized_long *), bool idle, bool with_idle, long file, long line)
{
    bool finished = yield_function(done);
    if (!finished)
    {
        while (!(finished = yield_function(done)))
        {
            SwitchToThread();
            if (g_crashed_thread_signal[k_thread_async_io].peek() == 1)
                exceptions_update();
            if (idle)
                sound_idle();
            main_loop_pregame();
        }
    }
    return finished;
}

// @address 0x7f0f90 async_globals
#if !defined(_XBOX) || defined(__clang__)
s_async_globals async_globals;
#endif


// @address 0x91ac8 cache_files_copy_do_work
// @address 0x96bb2c ?g_crashed_thread_signal@@3PAVc_interlocked_long@@A
