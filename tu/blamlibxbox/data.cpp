// blamlibxbox/data.obj: from the records 0x84740 0x85528 0xaae70 0xac7c0 0xd04c8 0xd61b0 0x1018a0 0x1ec160 0x1ec210 0x1ec288 0x1ec2e8 0x1ec360 0x1ec3f8 0x1ec580 0x1ec680 0x1ec740 0x1ec7b0 0x1ec830
// @flags /TP /O2
// @address 0x94740 ?data_iterator_next@@YAPAXPAUs_data_iterator@@@Z
// @address 0x95528 ?datum_delete@@YAXPAUs_data_array@@J@Z
// @address 0xbac50 ?datum_new@@YAJPAUs_data_array@@@Z
// @address 0xbc5a0 ?datum_try_and_get@@YAPAXPBUs_data_array@@J@Z
// @address 0xe02f0 ?data_next_index@@YAJPAUs_data_array@@J@Z
// @address 0x111768 ?datum_new_at_index@@YAJPAUs_data_array@@J@Z
// @address 0x1fc750 ?data_dispose@@YAXPAUs_data_array@@@Z
// @address 0x1fc7b0 ?data_initialize@@YAXPAUs_data_array@@PBDJJJPAVc_allocation_base@@@Z
// @address 0x1fc8c0 ?data_connect@@YAXPAUs_data_array@@JPAX@Z
// @address 0x1fca48 ?data_delete_all@@YAXPAUs_data_array@@@Z
// @address 0x1fcb48 ?datum_new_at_absolute_index@@YAJPAUs_data_array@@J@Z
// @address 0x1fcc08 ?datum_initialize@@YAXPAUs_data_array@@PAUs_datum_header@@@Z
// @address 0x1fcc78 ?data_next_absolute_index@@YAJPBUs_data_array@@J@Z
// @address 0x1fccf8 ?data_set_new_base_address@@YAXPAPAUs_data_array@@PAU1@@Z
// @address 0xe6000 data_iterator_next_with_byte_flags
#include "memory/data.h"
#include <ppcintrinsics.h>


#include "memory/data_inline.h"
#include "cseries/pointer_utilities.h"
#include "memory/byte_swapping_types.h"
#if !defined(_XBOX) || defined(__clang__)
#include "memory/checkpoint_array_owners.h"
s_checkpoint_array_owners g_checkpoint_array_owners;
#endif

#define BIT_VECTOR_CLEAR(vector, index) ((vector)[(index) >> 5] &= ~(1 << ((index) & 31)))


void *data_iterator_next(s_data_iterator *iterator)
{
    s_data_array *data = iterator->data;
    long absolute_index = data_next_absolute_index(data, iterator->absolute_index + 1);
    unsigned short *datum;
    if (absolute_index != -1)
    {
        datum = (unsigned short *)(data->data + absolute_index * data->size);
        iterator->absolute_index = absolute_index;
        iterator->index = (*datum << 16) | absolute_index;
    }
    else
    {
        datum = 0;
        iterator->absolute_index = iterator->data->maximum_count;
        iterator->index = -1;
    }
    return datum;
}

void datum_delete(s_data_array *data, datum_index index)
{
    // The absolute index is the low word of the datum index; as an int (not
    // an unsigned short) its word index takes srawi.
    int absolute_index = index & 0xffff;
    short *datum = (short *)(data->data + data->size * absolute_index);
    if (flag_test(data->flags, _data_array_verify_data_pattern_bit))
        memset(datum, 0xba, data->size);
    BIT_VECTOR_CLEAR((unsigned int *)data->in_use_bit_vector, absolute_index);
    *datum = 0;
    if (absolute_index < data->first_possibly_free_absolute_index)
        data->first_possibly_free_absolute_index = absolute_index;
    if (absolute_index + 1 == data->count) {
        do {
            data->count--;
            datum = (short *)((char *)datum - data->size);
        } while (data->count > 0 && *datum == 0);
    }
    data->actual_count--;
}

long datum_new(s_data_array *data)
{
    int result = -1;
    int absolute_index = -1;
    int index;
    int first_unallocated = data->count;

    for (index = data->first_possibly_free_absolute_index; index < data->count; index++) {
        if (!(((unsigned int *)data->in_use_bit_vector)[index >> 5] & (1 << (index & 31)))) {
            absolute_index = index;
            break;
        }
    }
    if (absolute_index == -1 && first_unallocated < data->maximum_count)
        absolute_index = first_unallocated;

    if (absolute_index != -1) {
        unsigned short *datum = (unsigned short *)(data->data + absolute_index * data->size);
        ((unsigned int *)data->in_use_bit_vector)[absolute_index >> 5] |= 1 << (absolute_index & 31);
        data->actual_count++;
        data->first_possibly_free_absolute_index = absolute_index + 1;
        if (data->count <= absolute_index)
            data->count = absolute_index + 1;
        memset(datum, 0, data->size);
        if ((unsigned short)data->next_identifier == 0xffff)
            data->next_identifier = 0x8000;
        *datum = data->next_identifier;
        data->next_identifier++;
        result = (*datum << 16) | absolute_index;
    }
    return result;
}

void *datum_try_and_get(const s_data_array *data, long datum_index)
{
    void *result = 0;
    if (datum_index != -1) {
        int absolute_index = datum_index & 0xffff;
        if (absolute_index < data->count) {
            short *datum = (short *)(data->data + data->size * absolute_index);
            int identifier = *datum;
            if (identifier != 0 && identifier == (datum_index >> 16))
                result = datum;
        }
    }
    return result;
}

long data_next_index(s_data_array *data, long index)
{
    long absolute_index = data_next_absolute_index(data, (index + 1) & 0xffff);
    long result = -1;
    if (absolute_index != -1)
        result = (*(unsigned short *)(data->data + absolute_index * data->size) << 16) | absolute_index;
    return result;
}

static __forceinline long data_next_index_with_flags(s_data_array *data, long index, long offset, unsigned char mask, unsigned char match)
{
    long result = -1;
    if (index < 0)
        return result;
    long size = 0;
    char *field = 0;
    long first_unallocated = data->count;
    if (index < first_unallocated) {
        size = data->size;
        long element_offset = size * index;
        char *elements = data->data;
        unsigned int *in_use = (unsigned int *)data->in_use_bit_vector;
        field = elements + element_offset + offset;
        do {
            __dcbt(element_offset, elements);
            if (((1 << (index & 31)) & in_use[index >> 5]) != 0 &&
                (unsigned int)(*(unsigned char *)field & (unsigned char)mask) == (unsigned char)match) {
                result = index;
                break;
            }
            index++;
            element_offset += size;
            field += size;
        } while (index < first_unallocated);
    }
    return result;
}

// @address 0xe6000 data_iterator_next_with_byte_flags
extern "C" void *data_iterator_next_with_byte_flags(s_data_iterator *iterator, long flag_offset, unsigned char flag_mask, unsigned char flag_value)
{
    s_data_array *data = iterator->data;
    long absolute_index = data_next_index_with_flags(data, iterator->absolute_index + 1, flag_offset, flag_mask, flag_value);
    void *result;
    if (absolute_index != -1) {
        unsigned short *datum = (unsigned short *)(data->data + absolute_index * data->size);
        iterator->absolute_index = absolute_index;
        iterator->index = (*datum << 16) | absolute_index;
        result = datum;
    } else {
        iterator->absolute_index = data->maximum_count;
        iterator->index = -1;
        result = 0;
    }
    return result;
}

long datum_new_at_index(s_data_array *data, long requested_index)
{
    long absolute_index = (unsigned short)requested_index;
    long identifier = requested_index >> 16;
    if (absolute_index >= 0 && absolute_index < data->maximum_count) {
        s_datum_header *datum = (s_datum_header *)(data->data + absolute_index * data->size);
        if ((unsigned short)datum->identifier == 0) {
            ((unsigned int *)data->in_use_bit_vector)[absolute_index >> 5] |= 1 << (absolute_index & 31);
            data->actual_count++;
            if (absolute_index >= data->count)
                data->count = absolute_index + 1;
            datum_initialize(data, datum);
            datum->identifier = (short)identifier;
            return ((unsigned long)datum->identifier << 16) | absolute_index;
        }
    }
    return -1;
}

// @address 0x1fc628 ?data_new@@YAPAUs_data_array@@PBDJJJPAVc_allocation_base@@@Z
s_data_array *data_new(const char *name, long maximum_count, long size, long alignment_bits, c_allocation_base *allocation)
{
    s_data_array *data = (s_data_array *)allocation->allocate(data_allocation_size(maximum_count, size, alignment_bits), name);
    if (data) {
        data_initialize(data, name, maximum_count, size, alignment_bits, allocation);
        data->flags |= FLAG(_data_array_protection_bit);
    }
    return data;
}

// @address 0x1fc6d8 ?data_new_disconnected@@YAPAXPBDJJJPAVc_allocation_base@@@Z
void *data_new_disconnected(const char *name, long maximum_count, long size, long alignment_bits, c_allocation_base *allocation)
{
#ifdef HALO3_64BIT
    void *data = allocation->allocate((long)(sizeof(s_data_array) + (((maximum_count + 31) >> 5) << 2)), name);
#else
    void *data = allocation->allocate((((maximum_count + 31) >> 5) + 21) << 2, name);
#endif
    if (data != 0)
        data_initialize_disconnected((s_data_array *)data, name, maximum_count, size, 0, allocation, (char *)data + sizeof(s_data_array));
    return data;
}

void data_dispose(s_data_array *data)
{
#if !defined(_XBOX) || defined(__clang__)
    g_checkpoint_array_owners.forget(data);
#endif
    c_allocation_base *allocator = data->allocation;
    memset(data, 0, sizeof(*data));
    if (allocator)
        allocator->deallocate(data);
}

static __forceinline char *data_align_storage(s_data_array *data, long alignment_bits)
{
    return (char *)align_pointer(data + 1, alignment_bits);
}

void data_initialize(s_data_array *data, const char *name, long maximum_count, long size,
                     long alignment_bits, c_allocation_base *allocation)
{
    char *storage = data_align_storage(data, alignment_bits);
    char *end = storage + maximum_count * size;
    data_initialize_disconnected(data, name, maximum_count, size, alignment_bits, allocation, end);
    data->data = storage;
    data->offset_to_data = storage - (char *)data;
    data->flags &= ~FLAG(_data_array_disconnected_bit);
    data->flags &= ~FLAG(_data_array_can_disconnect_bit);
    memset(data->in_use_bit_vector, 0, ((maximum_count + 31) >> 5) * 4);
}

void data_connect(s_data_array *data, long maximum_count, void *datums)
{
    data->flags &= ~FLAG(_data_array_disconnected_bit);
    data->maximum_count = maximum_count;
    data->offset_to_data = (char *)datums - (char *)data;
    data->data = (char *)datums;
    data->valid = 1;
    data->count = 0;
    data->actual_count = 0;
    data->first_possibly_free_absolute_index = data->maximum_count;
    strncpy((char *)&data->next_identifier, data->name, 2);
    byte_swap_memory(&data->next_identifier, 1, _2byte);
    data->next_identifier |= 0x8000;
    short inverted = ~data->next_identifier;
    data->isolated_next_identifier = inverted | 0x8000U;
    for (long i = 0; i < data->maximum_count; i++)
    {
        short *datum = (short *)(data->data + i * data->size);
        bool in_use = *datum != 0;
        if (flag_test(data->flags, _data_array_verify_data_pattern_bit) && !in_use)
        {
            memset(datum, 0xba, data->size);
            *datum = 0;
        }
        if (in_use)
            ((unsigned int *)data->in_use_bit_vector)[i >> 5] |= 1UL << (i & 31);
        else
            ((unsigned int *)data->in_use_bit_vector)[i >> 5] &= ~(1UL << (i & 31));
        if (in_use)
        {
            data->count = i + 1;
            data->actual_count++;
        }
        else if (i < data->first_possibly_free_absolute_index)
            data->first_possibly_free_absolute_index = i;
    }
}

void data_delete_all(s_data_array *data)
{
    data->count = 0;
    data->actual_count = 0;
    data->first_possibly_free_absolute_index = 0;
    strncpy((char *)&data->next_identifier, data->name, 2);
    byte_swap_memory(&data->next_identifier, 1, _2byte);
    data->next_identifier |= 0x8000;
    data->isolated_next_identifier = (short)~data->next_identifier;
    data->isolated_next_identifier |= 0x8000U;
    if (flag_test(data->flags, _data_array_verify_data_pattern_bit))
        memset(data->data, 0xba, data->size * data->maximum_count);
    for (long index = 0; index < data->maximum_count; ++index)
        *(short *)(data->data + index * data->size) = 0;
    memset(data->in_use_bit_vector, 0, ((data->maximum_count + 31) >> 5) * 4);
}

long datum_new_at_absolute_index(s_data_array *data, long absolute_index)
{
    if (absolute_index >= 0 && absolute_index < data->maximum_count) {
        s_datum_header *datum = (s_datum_header *)(data->data + absolute_index * data->size);
        if ((unsigned short)datum->identifier == 0) {
            ((unsigned int *)data->in_use_bit_vector)[absolute_index >> 5] |= 1 << (absolute_index & 31);
            data->actual_count++;
            if (absolute_index >= data->count)
                data->count = absolute_index + 1;
            datum_initialize(data, datum);
            return ((unsigned long)(unsigned short)datum->identifier << 16) | absolute_index;
        }
    }
    return -1;
}

void datum_initialize(s_data_array *data, s_datum_header *header)
{
    memset(header, 0, data->size);
    if (data->next_identifier == -1)
        data->next_identifier = (short)0x8000;
    header->identifier = data->next_identifier++;
}

void data_set_new_base_address(s_data_array **pointer_to_set, s_data_array *new_address)
{
    if (new_address != 0) {
        if (new_address->offset_to_data != 0) {
            char *rebased_address = (char *)new_address + new_address->offset_to_data;
            if (new_address->data != rebased_address)
                new_address->data = rebased_address;
        } else {
            new_address->data = 0;
        }
        if (new_address->offset_to_bit_vector != 0) {
            char *rebased_address = (char *)new_address + new_address->offset_to_bit_vector;
            if (new_address->in_use_bit_vector != rebased_address)
                new_address->in_use_bit_vector = rebased_address;
        } else {
            new_address->in_use_bit_vector = 0;
        }
    }
    *pointer_to_set = new_address;
}

// 0x1ec7b0
static __forceinline bool data_in_use_bit_test(const unsigned long *vector, long index)
{
    return (vector[(index) >> 5] & (1 << ((index) & 31))) != 0;
}

// data_next_index: the first allocated datum at or after the absolute index, or -1.
long data_next_absolute_index(const s_data_array *data, long absolute_index)
{
    long result = -1;
    if (absolute_index >= 0 && absolute_index < data->count) {
        unsigned long *in_use = (unsigned long *)data->in_use_bit_vector;
        char *elements = data->data;
        do {
            __dcbt(absolute_index * data->size, elements);
            if (data_in_use_bit_test(in_use, absolute_index)) {
                result = absolute_index;
                break;
            }
            absolute_index++;
        } while (absolute_index < data->count);
    }
    return result;
}

// @address 0x1fc828 data_initialize_disconnected
void data_initialize_disconnected(s_data_array *data, const char *name, long maximum_count, long size, long alignment_bits, c_allocation_base *allocation, char *in_use_bit_vector)
{
    memset(data, 0, sizeof(*data));
    csstrnzcpy(data->name, name, sizeof(data->name));
    data->maximum_count = maximum_count;
    data->size = size;
    data->alignment_bits = (unsigned char)alignment_bits;
    data->signature = 0x64407440;
    data->data = 0;
    data->offset_to_data = 0;
    data->valid = 0;
    data->in_use_bit_vector = in_use_bit_vector;
    data->offset_to_bit_vector = in_use_bit_vector - (char *)data;
    data->allocation = allocation;
    data->flags |= (FLAG(_data_array_can_disconnect_bit) | FLAG(_data_array_disconnected_bit));
#if !defined(_XBOX) || defined(__clang__)
    g_checkpoint_array_owners.remember(data);
#endif
}

