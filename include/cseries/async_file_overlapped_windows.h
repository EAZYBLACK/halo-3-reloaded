#ifndef CSERIES_ASYNC_FILE_OVERLAPPED_WINDOWS_H
#define CSERIES_ASYNC_FILE_OVERLAPPED_WINDOWS_H

#include <stddef.h>
#include "multithreading/synchronized_value.h"

// What simple_read_file_ex_completion_routine reports about one ReadFileEx or WriteFileEx call.
// The caller clears done and fills in bytes_requested before it starts the call.
struct s_simple_read_file_ex_overlapped_result
{
    c_synchronized_long done;
    unsigned long error_code;
    unsigned long bytes_transferred;
    unsigned long bytes_requested;
};

// An OVERLAPPED whose event slot holds the place to report to.
struct s_async_read_context
{
    unsigned long internal;
    unsigned long internal_high;
    unsigned long offset;
    unsigned long offset_high;
    s_simple_read_file_ex_overlapped_result *completion;
};

typedef char async_read_completion_size[(sizeof(s_simple_read_file_ex_overlapped_result) == 0x10) ? 1 : -1];
typedef char async_read_completion_requested_offset[(offsetof(s_simple_read_file_ex_overlapped_result, bytes_requested) == 0xc) ? 1 : -1];
typedef char async_read_context_size[(sizeof(void *) != 4 || ((sizeof(s_async_read_context) == 0x14))) ? 1 : -1];
typedef char async_read_context_completion_offset[(offsetof(s_async_read_context, completion) == 0x10) ? 1 : -1];

extern "C" void simple_read_file_ex_completion_routine(
    unsigned long error_code, unsigned long bytes_transferred, s_async_read_context *context);

#endif // CSERIES_ASYNC_FILE_OVERLAPPED_WINDOWS_H
