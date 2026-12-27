// blamlibxbox/threads.obj: from the records 0x1acb58 0x1acc40 0x1b5fe8 0x1b6060 0x1b61b0 0x1b6258 0x1b6358 0x1b6400 0x1b64f8 0x1d5da8 0x211d50 0x70b6d0 0x70b6d8 0x70b6e0
// @address 0x1201e74 g_registered_thread_index
// @compiler xdk6130
// @flags /TP /O2 /Oc
#include "game/player_control_globals.h"
#include "multithreading/threads_externs.h"
// @address 0x1201e4c g_thread_assert_arguments
// @address 0x1202026 g_thread_assert_triggered
__declspec(thread) s_thread_assert_arguments g_thread_assert_arguments;
__declspec(thread) bool g_thread_assert_triggered;
// @address 0x5b8ae8 rasterizer_device_prepare_thread_release
#include "rasterizer/rasterizer_main_globals.h"
#include "cache/restricted_memory_regions.h"
#include "cache/restricted_memory_layout.h"
#include <xtl.h>
#include <string.h>
#include <ppcintrinsics.h>
#include "multithreading/threads.h"
#include "multithreading/synchronization.h"
#include "cseries/async.h"
#include "networking/network_debug_dump.h"
#include "rasterizer/rasterizer_main_thread.h"
#include "sound/sound_xaudio_xenon.h"

#include "multithreading/registered_thread_index.h"

#if !defined(_XBOX) || defined(__clang__)
__declspec(thread) long g_registered_thread_index;
#endif

enum e_thread_priority
{
    _thread_priority_default = 0,
    _thread_priority_idle,
    _thread_priority_lowest,
    _thread_priority_below_normal,
    _thread_priority_normal,
    _thread_priority_above_normal,
    _thread_priority_highest,
    _thread_priority_time_critical
};

#include "multithreading/thread_definitions.h"
#include "cseries/cseries.h"
#include "multithreading/registered_thread_types.h"

// @address 0x3af38 k_thread_default_definitions
// @rdata 0x8203af38..0x8203b014
const s_thread_definition k_thread_default_definitions[] = {
    { "UNKNOWN_THREAD", 4, 0, _thread_priority_normal, 0, 0 },
    { "MAIN_THREAD", 0, 0, _thread_priority_normal, 0, 0 },
    { "RENDER", 2, 0x64000, _thread_priority_normal, (unsigned long (*)(void *))render_thread_loop, 0 },
    { "ASYNC_IO", 5, 0x10000, _thread_priority_normal, async_main, 0 },
    { "NET_DEBUG", 5, 0x10000, _thread_priority_normal, (unsigned long (*)(void *))network_debug_dump_update_upload_queue, 0 },
    { "AUDIO", 4, 0x10000, _thread_priority_time_critical, (unsigned long (*)(void *))sound_xaudio_xenon_run_source_update_loop, 0 },
    { "PROFILER", 5, 0x10000, _thread_priority_normal, 0, 0 },
    { "EVENT_LOGS", 4, 0x10000, _thread_priority_normal, 0, 0 },
    { "NET_BLOCK", 5, 0x10000, _thread_priority_normal, 0, 0 },
};
// @rdata-end

struct s_thread_system_globals;

#include "multithreading/synchronized_value.h"


#include "render/render_view.h"
class c_restricted_section;
static __forceinline bool threads_section_owned_by_current_thread(c_restricted_section *section);
#include "cache/restricted_memory.h"

#include "multithreading/thread_tls.h" // this thread's base of each region is declared by tls_data_arrays.h

#include "rasterizer/rasterizer.h"
static __forceinline bool threads_rasterizer_thread_owns_device() { return g_thread_owning_device.peek() == get_current_thread_index(); }



extern "C" {
// @address 0x7fc04c g_exception_time
unsigned long g_exception_time;
}

static __forceinline bool threads_section_owned_by_current_thread(c_restricted_section *section)
{
    // match: the exception path originally reads volatile section flags, including the second ownership check.
    bool owned = ((volatile unsigned long &)section->m_internal_flags & FLAG(c_restricted_section::_initialized)) && section->m_owner_thread == get_current_thread_index();
    return owned;
}

static __forceinline void threads_restricted_region_handle_crash_of_current_thread()
{
    for (long region_index = 0; region_index < 5; region_index++)
    {
        g_restricted_address[region_index] = NULL;
        if (((s_field_layout *)g_restricted_regions)[region_index].flags & 1)
            ((c_restricted_memory *)&((s_field_layout *)g_restricted_regions)[region_index])->handle_crash_of_current_thread();
    }
}

static __forceinline void thread_release_locks_and_d3d_device()
{
    if (threads_rasterizer_thread_owns_device())
    {
        rasterizer_device_prepare_thread_release(c_rasterizer::get_device());
        c_rasterizer::rasterizer_device_release_thread();
        c_view::abort_current_view_stack();
    }
    threads_restricted_region_handle_crash_of_current_thread();
    release_all_locks_owned_by_thread();
}

static __forceinline void thread_copy_assert_arguments(_EXCEPTION_POINTERS *exception_pointers)
{
    if (exception_pointers && exception_pointers->ExceptionRecord)
    {
        memcpy(exception_pointers->ExceptionRecord->ExceptionInformation, &g_thread_assert_arguments, sizeof(g_thread_assert_arguments));
        exception_pointers->ExceptionRecord->NumberParameters = 4;
    }
}

// @address 0x1e5c00 ?handle_crash_of_current_thread@c_restricted_memory@@QAAXXZ
void c_restricted_memory::handle_crash_of_current_thread()
{
    if ((m_internal_flags & FLAG(_initialized)) != 0) {
        long current_slot;
        if (m_mirror_read_in_progress.peek() != 0)
            current_slot = m_mirror_read_position.peek() % m_mirror_count;
        else
            current_slot = -1;
        long mirror_count = m_mirror_count;
        long mirror_index = 0;
        if (mirror_count > 0) {
            do {
                c_restricted_section *section = m_mirrors[mirror_index].restricted_section;
                if (section != 0 && (section->m_internal_flags & FLAG(c_restricted_section::_initialized)) != 0) {
                    if (threads_section_owned_by_current_thread(section)) {
                        if (mirror_index == current_slot)
                            unlock_mirror_internal(false);
                        else
                            section->unlock();
                    }
                }
                mirror_index++;
            } while (mirror_index < mirror_count);
        }
        c_restricted_section *primary = m_primary_section;
        if (threads_section_owned_by_current_thread(primary))
            primary->unlock();
    }
}

// @address 0x1bcb38 build_exception_information
extern "C" void build_exception_information(_EXCEPTION_POINTERS *exception_pointers, s_exception_information *exception_information)
{
    if (exception_information != NULL) {
        memset(exception_information, 0, sizeof(s_exception_information));
        if (exception_pointers != NULL) {
            exception_information->thread_id = GetCurrentThreadId();
            exception_information->context = *exception_pointers->ContextRecord;
            exception_information->exception_code = exception_pointers->ExceptionRecord->ExceptionCode;
            exception_information->exception_flags = exception_pointers->ExceptionRecord->ExceptionFlags;
            exception_information->exception_address = exception_pointers->ExceptionRecord->ExceptionAddress;
            if (exception_pointers->ExceptionRecord->ExceptionInformation != NULL) {
                unsigned long count = exception_pointers->ExceptionRecord->NumberParameters;
                if (count >= 4)
                    count = 4;
                exception_information->parameter_count = count;
                memcpy(exception_information->parameters, exception_pointers->ExceptionRecord->ExceptionInformation, count * sizeof(ULONG_PTR));
            }
            exception_information->ready.set(1);
        }
    }
}

// @address 0x1bcc20 cache_exception_information
extern "C" void cache_exception_information(_EXCEPTION_POINTERS *exception_information)
{
    if (g_exception_caching_in_progress.set(1) == 0)
    {
        long state = g_exception_information.ready.peek();
        if (state == 0)
        {
            build_exception_information(exception_information, &g_exception_information);
            g_exception_information.ready.set(1);
            g_exception_time = GetTickCount();
        }
    }
}

// @address 0x1c5fc8 ?SetThreadName@@YAXKPBD@Z
void SetThreadName(unsigned long thread_id, const char *thread_name)
{
    s_thread_name_info info;
    info.type = 0x1000;
    info.name = thread_name;
    info.thread_id = thread_id;
    info.flags = 0;
    __try
    {
        RaiseException(0x406D1388, 0, sizeof(info) / sizeof(unsigned long), (const ULONG_PTR *)&info);
    }
    __except (EXCEPTION_CONTINUE_EXECUTION)
    {
    }
}

// @address 0x1c6040 ?thread_execution_crash_handler@@YAHPAU_EXCEPTION_POINTERS@@J@Z
int thread_execution_crash_handler(_EXCEPTION_POINTERS *exception_information, long thread_index)
{
    g_crashed_thread_signal[thread_index].set(1);
    thread_release_locks_and_d3d_device();
    if (g_thread_assert_triggered)
    {
        thread_copy_assert_arguments(exception_information);
        if (exception_information->ExceptionRecord)
            exception_information->ExceptionRecord->ExceptionCode = 'asrt';
    }
    cache_exception_information(exception_information);
    for (;;)
        Sleep(1000);
    return EXCEPTION_CONTINUE_SEARCH;
}

// @address 0x1c6190 initialize_thread
extern "C" int initialize_thread(int thread_index)
{
    int result = 1;
    const s_thread_definition *definition = &k_thread_default_definitions[thread_index];
    set_current_thread_index(thread_index);
    __try
    {
        result = definition->start_routine(definition->user_parameter);
    }
    __except (thread_execution_crash_handler(GetExceptionInformation(), thread_index))
    {
    }
    return result;
}

// @address 0x1c6238 ?initialize_thread_management@@YAXXZ
void initialize_thread_management()
{
    SetThreadName(GetCurrentThreadId(), "MAIN_THREAD");
    for (int thread_index = 0; thread_index < 9; thread_index++) {
        g_thread_globals.thread_handle[thread_index] = (void *)-1;
        g_crashed_thread_signal[thread_index].set(0);
        g_exit_thread_signal[thread_index].set(0);
    }
    g_thread_globals.thread_handle[k_thread_unknown] = (void *)-1;
    set_current_thread_index(k_thread_main);
    g_thread_globals.thread_id[0] = -1;
    g_thread_globals.thread_handle[k_thread_main] = (void *)-2;
    g_thread_globals.thread_id[1] = GetCurrentThreadId();
    g_thread_system_initialized.set(1);
}

// 0x1b6358
void thread_set_priority(long thread_index, e_thread_priority priority)
{
    long priority_value = priority;
    if (priority_value == _thread_priority_default)
        priority_value = k_thread_default_definitions[thread_index].default_priority;

    long native_priority;
    switch (priority_value - 1) {
    case 0:
        native_priority = -15;
        break;
    case 1:
        native_priority = -2;
        break;
    case 2:
        native_priority = -1;
        break;
    case 3:
        native_priority = 0;
        break;
    case 4:
        native_priority = 1;
        break;
    case 5:
        native_priority = 2;
        break;
    case 6:
        native_priority = 15;
        break;
    default:
        // match: 0x1c6338: without this the switch gains a cmplwi-6/bgt range check, a 0x60 frame, and bl+epilogue instead of the tail call
        __assume(0);
    }
    SetThreadPriority((HANDLE)g_thread_globals.thread_handle[thread_index], native_priority);
}

// @address 0x1c63e0 ?start_thread@@YAXJ@Z
void start_thread(long thread_index)
{
    g_exit_thread_signal[thread_index].set(0);
    g_crashed_thread_signal[thread_index].set(0);
    if (k_thread_default_definitions[thread_index].start_routine) {
        int thread_id;
        HANDLE handle = CreateThread(0, k_thread_default_definitions[thread_index].stack_size,
            (LPTHREAD_START_ROUTINE)initialize_thread,
            reinterpret_cast<void *>(static_cast<intptr_t>(thread_index)), 0, (unsigned long *)&thread_id);
        const char *name = k_thread_default_definitions[thread_index].name;
        g_thread_globals.thread_handle[thread_index] = handle;
        g_thread_globals.thread_id[thread_index] = thread_id;
        g_thread_globals.thread_user_data[thread_index] = 0;
        SetThreadName(g_thread_globals.thread_id[thread_index], name);
        XSetThreadProcessor((HANDLE)g_thread_globals.thread_handle[thread_index], k_thread_default_definitions[thread_index].processor_index);
        thread_set_priority(thread_index, _thread_priority_default);
    }
}

// 0x1b64f8
bool wait_for_thread_to_exit(long thread_index, unsigned long millisecond_timeout)
{
    g_exit_thread_signal[thread_index].set(1);
    void *handle = (void *)g_thread_globals.thread_handle[thread_index];
    if (millisecond_timeout != 0xFFFFFFFFUL)
        return wait_for_single_object_internal(handle, millisecond_timeout);
    if (handle != 0) {
        unsigned long result = WaitForSingleObjectEx(handle, 0xFFFFFFFFUL, 0);
        if (result != 0)
            return result == 128;
    }
    return true;
}

// @address 0x222710 ?__tls_set_g_player_control_globals_allocator@@YAXPAX@Z
void __tls_set_g_player_control_globals_allocator(void *new_address)
{
    player_control_globals = static_cast<s_player_control_globals *>(new_address);
}




const char *get_registered_thread_name(long thread_index)
{
    (void)&get_thread_name_from_thread_id;
    return k_thread_default_definitions[thread_index].name;
}

__forceinline const char *get_thread_name_from_thread_id(unsigned long thread_id)
{
    const char *name = "unknown thread";
    for (unsigned long thread_index = 0; thread_index < 9; thread_index++)
    {
        if (g_thread_globals.thread_id[thread_index] == thread_id)
        {
            name = get_registered_thread_name(thread_index);
            break;
        }
    }
    return name;
}

c_interlocked_long g_exit_thread_signal[9];
c_interlocked_long g_crashed_thread_signal[9];
c_interlocked_long g_thread_system_initialized;

// @address 0x8c3f60 g_thread_globals
s_thread_system_globals g_thread_globals;

