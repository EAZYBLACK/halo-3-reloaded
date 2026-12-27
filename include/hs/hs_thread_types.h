#ifndef HS_HS_THREAD_TYPES_H
#define HS_HS_THREAD_TYPES_H

enum e_hs_thread_type
{
    _hs_thread_type_script = 0,
    _hs_thread_type_global_initialize,
    _hs_thread_type_runtime_evaluate,
    _hs_thread_type_runtime_internal_evaluate,
    _hs_thread_type_command_script,
    NUMBER_OF_HS_THREAD_TYPES
};

// bits of hs_thread::ai_flags
enum
{
    _hs_thread_ai_abort_on_damage_bit = 0,
    _hs_thread_ai_abort_on_alert_bit,
    _hs_thread_ai_abort_on_combat_status_bit,
    _hs_thread_ai_abort_on_vehicle_exit_bit,
    _hs_thread_ai_cleanup_bit
};

// bits of hs_thread::flags
enum
{
    _hs_thread_in_function_call_bit = 0,
    _hs_thread_latent_sleep_bit,
    _hs_thread_display_expression_bit,
    _hs_thread_hide_display_bit,
    _hs_thread_verbose_bit,
    _hs_thread_woken_bit,
    _hs_thread_terminate_bit,
    _hs_thread_abort_bit
};

// A script thread: the datum of the "det hs thread" and "non-det hs thread" arrays (0x524 bytes). Names follow
// hs_runtime.cpp; March hs_node_gc deletes the threads whose type is _hs_thread_type_runtime_evaluate.
struct hs_thread
{
    unsigned short identifier;
    short script_index;
    short cleanup_script_index;
    short padding6;
    long sleep_until;
    long latent_sleep_until;
    short stack;
    short padding12;
    long result;
    long tracking_index;
    unsigned char type;
    unsigned char flags;
    unsigned char ai_flags;
    unsigned char ai_data;
    long ai_index;
    char stack_data[0x500];
};

typedef char hs_thread_result_offset[(((unsigned long)&((hs_thread *)0)->result) == 0x14) ? 1 : -1];
typedef char hs_thread_index_offset[(((unsigned long)&((hs_thread *)0)->tracking_index) == 0x18) ? 1 : -1];
typedef char hs_thread_abort_offset[(((unsigned long)&((hs_thread *)0)->ai_data) == 0x1f) ? 1 : -1];
typedef char hs_thread_ai_index_offset[(((unsigned long)&((hs_thread *)0)->ai_index) == 0x20) ? 1 : -1];
typedef char hs_thread_size[(sizeof(hs_thread) == 0x524) ? 1 : -1];

#endif // HS_HS_THREAD_TYPES_H
