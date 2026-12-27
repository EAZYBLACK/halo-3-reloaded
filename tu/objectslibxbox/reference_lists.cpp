// objectslibxbox/reference_lists.obj: from the records 0xe3468 0x35df98
// @compiler xdk6130
// @flags /TP /O2 /Oc
#include "memory/data.h"
#include "objects/reference_lists.h"

void reference_list_remove(s_data_array *references, long *first_reference_index, long datum_index)
{
    while (*first_reference_index != -1)
    {
        data_reference *reference = DATUM_GET(references, data_reference, *first_reference_index);
        if (reference->datum_index == datum_index)
        {
            long next_reference = reference->next_reference_index;
            ::datum_delete(references, *first_reference_index);
            *first_reference_index = next_reference;
            return;
        }
        first_reference_index = &reference->next_reference_index;
    }
}

// @address 0x373e78 ?reference_list_new@@YAPAUs_data_array@@PBDJJPAVc_allocation_base@@@Z
s_data_array *reference_list_new(const char *name, long payload_size,
    long maximum_count, c_allocation_base *allocator)
{
    char reference_name[256];
    s_data_array *result;
    csnzprintf(reference_name, sizeof(reference_name), "%s reference", name);
    if (payload_size + sizeof(data_reference) == 32)
    {
        result = data_new(reference_name, maximum_count,
            payload_size + sizeof(data_reference), 5, allocator);
    }
    else
    {
        result = data_new(reference_name, maximum_count,
            payload_size + sizeof(data_reference), 0, allocator);
    }
    return result;
}
