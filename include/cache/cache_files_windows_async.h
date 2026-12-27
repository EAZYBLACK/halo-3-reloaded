#ifndef CACHE_CACHE_FILES_WINDOWS_ASYNC_H
#define CACHE_CACHE_FILES_WINDOWS_ASYNC_H

extern "C" { extern bool async_allocate_file_space(const char *path, void *handle, unsigned long size, __int64 *free_space_used); }
extern "C" { extern long cache_map_file_nuke(long map_file_index, long category, long priority, unsigned char *out_success_signal, void *out_nuke_signal); }

#endif // CACHE_CACHE_FILES_WINDOWS_ASYNC_H
