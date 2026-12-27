#ifndef OBJECTS_REFERENCE_LISTS_H
#define OBJECTS_REFERENCE_LISTS_H

// Functions defined in tu/objectslibxbox/reference_lists.cpp that other units call.

#include "memory/data.h"
#include "memory/data_typed_access.h"
#include "memory/datum_index.h"
#include "cseries/crt_xdk.h"

struct data_reference
{
    short identifier;
    short padding;
    long datum_index;
    long next_reference_index;
};
typedef char data_reference_size[(sizeof(data_reference) == 12) ? 1 : -1];

void reference_list_remove(s_data_array *references, long *first_reference_index, long datum_index);
s_data_array *reference_list_new(const char *name, long payload_size, long maximum_count, c_allocation_base *allocator);

static __forceinline void reference_list_update_payload(
    s_data_array *array, long *first_reference_index, long datum_index, long payload_size, const void *payload)
{
    long reference_index = *first_reference_index;
    void *destination;
    while (reference_index != -1) {
        long absolute_index = datum_index_to_absolute_index(reference_index);
        void *allocation = datum_get_absolute(array, absolute_index);
        data_reference *element = (data_reference *)allocation;
        if (element->datum_index == datum_index) {
            destination = element + 1;
            memcpy(destination, payload, payload_size);
            break;
        } else {
            reference_index = element->next_reference_index;
        }
    }
}

static __forceinline void reference_list_add(s_data_array *array, long *first_reference_index, long datum_index, long payload_size, const void *payload)
{
    long index = datum_new(array);
    if (index != -1) {
        long absolute_index = datum_index_to_absolute_index(index);
        void *allocation = datum_get_absolute(array, absolute_index);
        data_reference *element = (data_reference *)allocation;
        element->datum_index = datum_index;
        element->next_reference_index = *first_reference_index;
        *first_reference_index = index;
        if (payload)
            memcpy(element + 1, payload, payload_size);
    }
}

#endif // OBJECTS_REFERENCE_LISTS_H
