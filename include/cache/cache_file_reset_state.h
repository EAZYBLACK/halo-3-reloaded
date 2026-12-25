#ifndef CACHE_CACHE_FILE_RESET_STATE_H
#define CACHE_CACHE_FILE_RESET_STATE_H

#include "cache/cache_file_runtime_globals.h"
#include "shell/utility_drive.h"

// Map copies are switched on but there is no hard drive to put them on.
__forceinline bool cache_files_missing_utility_drive()
{
    return CACHE_FILES_ENABLED && !g_utility_drive_mounted;
}

#endif
