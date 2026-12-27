#ifndef CACHE_CACHE_FILES_WINDOWS_DEPENDENCIES_H
#define CACHE_CACHE_FILES_WINDOWS_DEPENDENCIES_H

#include "cache/cache_files_globals_types.h"
#include "cache/cache_file_runtime_globals.h"
struct s_map_file_table {
  long map_file_index_start;
  long map_file_index_end;
  long size;
};
extern "C" const s_map_file_table g_map_file_table[5];

#endif // CACHE_CACHE_FILES_WINDOWS_DEPENDENCIES_H
