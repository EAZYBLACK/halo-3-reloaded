#ifndef MULTITHREADING_REGISTERED_THREAD_TYPES_H
#define MULTITHREADING_REGISTERED_THREAD_TYPES_H

enum e_registered_threads
{
    k_thread_unknown = 0,
    k_thread_main,
    k_thread_render,
    k_thread_async_io,
    k_thread_netdebug,
    k_thread_audio,
    k_thread_profiler,
    k_thread_event_logs,
    k_thread_network_block_detection,
    k_registered_thread_count
};

#endif // MULTITHREADING_REGISTERED_THREAD_TYPES_H
