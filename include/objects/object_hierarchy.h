#ifndef OBJECTS_OBJECT_HIERARCHY_H
#define OBJECTS_OBJECT_HIERARCHY_H

#include "objects/object_header.h"

static __forceinline bool flags_test(unsigned long flags, long bit)
{
    return (flags & (1UL << bit)) != 0;
}

static __forceinline long object_get_root_object(long object_index)
{
    while (object_index != -1)
    {
        object_datum *object = (object_datum *)object_get_and_verify_type(object_index, ~0);
        if (!flags_test(object->flags, _object_created_with_parent_bit))
            break;
        object_index = object->parent_object_index;
    }
    return object_index;
}

#endif
