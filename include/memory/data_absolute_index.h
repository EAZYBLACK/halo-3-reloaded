#ifndef MEMORY_DATA_ABSOLUTE_INDEX_H
#define MEMORY_DATA_ABSOLUTE_INDEX_H

#include "memory/data_types.h"

static __forceinline void *datum_try_and_get_absolute(const s_data_array *data, long absolute_index)
{
    void *result = 0;
    if (absolute_index != -1)
    {
        if (absolute_index >= 0 && absolute_index < data->first_unallocated)
        {
            s_datum_header *datum = (s_datum_header *)(data->data + absolute_index * data->size);
            if (datum->identifier != 0)
                result = datum;
        }
    }
    return result;
}
static __forceinline long datum_absolute_index_to_index(const s_data_array *data, long absolute_index)
{
    long result = -1;
    if (absolute_index != -1)
    {
        const s_datum_header *datum = (const s_datum_header *)(data->data + data->size * absolute_index);
        result = ((unsigned short)datum->identifier << 16) | absolute_index;
    }
    return result;
}
#endif
