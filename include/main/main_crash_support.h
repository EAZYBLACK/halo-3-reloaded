#ifndef MAIN_MAIN_CRASH_SUPPORT_H
#define MAIN_MAIN_CRASH_SUPPORT_H

struct s_main_crash_report_writer;
struct s_main_block_writer;
struct s_minidump_writer;

#include "cseries/progress.h"
extern "C" unsigned char aligned_buffered_file_writer_write(s_main_crash_report_writer *writer, const void *data, long count);
extern "C" unsigned char aligned_buffered_file_writer_flush(s_main_crash_report_writer *writer);
#if !defined(_XBOX) || defined(__clang__)
extern "C" void minidump_writer_update_stream_directory(s_minidump_writer *writer, long rva, long data_size, long stream_type);
#else
extern "C" s_main_block_writer *minidump_writer_update_stream_directory(s_minidump_writer *writer, long rva, long data_size, long stream_type);
#endif
extern "C" bool minidump_writer_write_unsigned_long(s_main_block_writer *writer, unsigned long value);

extern "C" void progress_done(void);
extern "C" long progress_update_with_description(long current_amount, long total_amount, const char *optional_description);
#endif // MAIN_MAIN_CRASH_SUPPORT_H
