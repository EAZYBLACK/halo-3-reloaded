#ifndef PHYSICS_HAVOK_RUNTIME_POOL_H
#define PHYSICS_HAVOK_RUNTIME_POOL_H

#include "physics/havok_memory.h"

// Functions defined in tu/blamlibxbox/havok_runtime_pool.cpp.


extern "C" void *havok_runtime_pool_cache_allocate_entry(long type, unsigned long key);

struct s_havok_shape_cache_globals;
extern "C" {
extern s_havok_shape_cache_globals g_havok_runtime_pool_cache;
}

extern "C" bool havok_runtime_pool_cache_try_and_get(long type, unsigned long key, void **storage);
#endif // PHYSICS_HAVOK_RUNTIME_POOL_H
