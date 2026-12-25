#ifndef CACHE_CACHE_FILE_BULK_READER_H
#define CACHE_CACHE_FILE_BULK_READER_H

// Functions defined in tu/blamlibxbox/cache_file_bulk_reader.cpp.

#include "cseries/async_types.h"

extern "C" void asynchronous_io_arena_dispose(void);

class c_asynchronous_io_arena;

extern "C" c_asynchronous_io_arena g_cache_file_io_arena;

#endif // CACHE_CACHE_FILE_BULK_READER_H
