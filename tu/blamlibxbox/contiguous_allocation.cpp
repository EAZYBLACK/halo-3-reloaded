// hand-merged from the records 0x2a6108 0x2a6200 0x2a62f0 0x2a6320 0x2a6360 0x2a6378 0x2a63d0 0x2a6418
// @flags /TP /O2 /Oc
#include "memory/raw_storage_buffer.h"
#include "memory/allocation_description.h"
#include "memory/wrapped_arrays.h"
#include "memory/wrapped_flags.h"
#include "memory/data.h"
#include "memory/basic_buffer.h"
#include "memory/contiguous_allocation.h"
#include "memory/no_allocation.h"
#include "bink/allocation_description_types.h"
// Allocate lists of descriptions together in a single contiguous buffer
// @address 0x2b7a38 ?allocate_list_contiguous@@YA_NPAVc_allocation_base@@V?$c_wrapped_array@Us_allocation_description@@@@PBDPAPAXPAK@Z
// @address 0x2b7b30 ?allocate_list_contiguous@@YA_NPAVc_allocation_base@@V?$c_wrapped_array@Us_allocation_description_holder@@@@PBDPAPAXPAK@Z
// @address 0x2b7c20 ?get_unaligned_size@c_buffer_allocation_description@@UBAKXZ
// @address 0x2b7c50 ?assign_storage@c_buffer_allocation_description@@UBAXAAVc_raw_storage_buffer_iterator@@@Z
// @address 0x2b7c90 ?get_unaligned_size@c_wrapped_flags_allocation_description@@UBAKXZ
// @address 0x2b7ca8 ?assign_storage@c_wrapped_flags_allocation_description@@UBAXAAVc_raw_storage_buffer_iterator@@@Z
// @address 0x2b7d00 ?get_unaligned_size@c_data_array_allocation_description@@UBAKXZ
// @address 0x2b7d48 ?assign_storage@c_data_array_allocation_description@@UBAXAAVc_raw_storage_buffer_iterator@@@Z

struct s_data_array;
class c_allocation_base;



bool allocate_list_contiguous(c_allocation_base *allocator, c_wrapped_array<s_allocation_description> allocation_list, const char *type,
    void **out_allocation_base, unsigned long *out_total_size)
{
    bool success = false;
    unsigned long total_size = 0;
    s_allocation_description *end = allocation_list.end();
    for (s_allocation_description *it = allocation_list.begin(); it != end; ++it) {
        total_size += it->unaligned_size;
    }
    void *buffer = allocator->allocate(total_size, 0);
    if (buffer) {
        void *address = buffer;
        for (long index = 0; index < allocation_list.count(); index++) {
            void *aligned = align_pointer(address, allocation_list[index].alignment_bits);
            address = offset_pointer(aligned, allocation_list[index].count * allocation_list[index].element_size);
            *allocation_list[index].destination = aligned;
        }
        *out_allocation_base = buffer;
        if (out_total_size) {
            *out_total_size = total_size;
        }
        success = true;
    }
    return success;
}

bool allocate_list_contiguous(c_allocation_base *allocator, c_wrapped_array<s_allocation_description_holder> allocation_list, const char *type,
    void **out_allocation_base, unsigned long *out_total_size)
{
    char *base = 0;
    bool result = false;
    unsigned long total = 0;
    s_allocation_description_holder *h;
    for (h = allocation_list.begin(); h != allocation_list.end(); h++)
        total += h->description.get_unaligned_size();
    base = (char *)allocator->allocate(total, 0);
    if (base) {
        c_raw_storage_buffer_iterator range(base, total);
        for (int i = 0; i < allocation_list.count(); i++)
            allocation_list[i].description.assign_storage(range);
        *out_allocation_base = base;
        result = true;
    }
    return result;
}

unsigned long c_buffer_allocation_description::get_unaligned_size() const
{
    return m_size ? (1 << m_alignment_bits) + m_size - 1 : 0;
}

void c_buffer_allocation_description::assign_storage(c_raw_storage_buffer_iterator &storage_buffer) const
{
    m_destination->set_buffer(storage_buffer.get_array_elements_explicit(m_size, m_alignment_bits, 1), m_size);
}

unsigned long c_wrapped_flags_allocation_description::get_unaligned_size() const
{
    return ((m_bit_count + 31) >> 5) * sizeof(unsigned long) + 3;
}

void c_wrapped_flags_allocation_description::assign_storage(c_raw_storage_buffer_iterator &storage_buffer) const
{
    unsigned long *bits = storage_buffer.get_array_elements<unsigned long>((m_bit_count + 31) >> 5);
    m_destination->set_bits(bits, m_bit_count);
}

unsigned long c_data_array_allocation_description::get_unaligned_size() const
{
    return data_allocation_size(m_maximum_count, m_size, m_alignment_bits) + 3;
}

void c_data_array_allocation_description::assign_storage(c_raw_storage_buffer_iterator &storage_buffer) const
{
    s_data_array *data = (s_data_array *)storage_buffer.get_array_elements_explicit(
        data_allocation_size(m_maximum_count, m_size, m_alignment_bits), 2, 1);
    data_initialize(data, m_name, m_maximum_count, m_size, m_alignment_bits, &g_no_allocation_storage);
    *m_out_data_array = data;
}
