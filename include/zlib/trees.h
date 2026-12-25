#ifndef ZLIB_TREES_H
#define ZLIB_TREES_H

#include "zlib/deflate.h"

// The bit-length alphabet's transmission order, defined by trees.obj.
extern "C" {
// @address 0x27974 bl_order
extern const uch bl_order[19];
}

#endif // ZLIB_TREES_H
