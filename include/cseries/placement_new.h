#ifndef CSERIES_PLACEMENT_NEW_H
#define CSERIES_PLACEMENT_NEW_H
#include <stddef.h>

// The standard <new> header brings its own; whichever comes first is used.
#ifndef __PLACEMENT_NEW_INLINE
#define __PLACEMENT_NEW_INLINE
inline void *operator new(size_t size, void *memory)
{
    return memory;
}
#endif

#endif
