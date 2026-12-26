// networkinglibxbox/network_storage_queue.obj: from the records 0x959c8 0x4042a0 0x4043a8 0x404410 0x404538
// @flags /TP /O2 /Oc
#include <string.h>
#include <stdlib.h>
#include <stddef.h>
#include <ppcintrinsics.h>
#include "cseries/cseries.h"
#include "networking/logic/storage/network_storage_queue.h"
#include "networking/logic/storage/network_storage_item.h"
#include "memory/crc.h"
// @address 0x26890 k_network_storage_queue_limits
// @rdata 0x82026890..0x82026898
extern "C" {
const long k_network_storage_queue_limits[2] = { 1, 1 };
}
// @rdata-end

struct s_network_storage_queue_member {
    c_network_storage_item_interface *item_instance;
    long online_task_index;
    long buffer_size;
    s_network_storage_file_header *buffer;
    long bytes_received;
};
typedef long t_network_storage_queue[16];
static long g_network_storage_queue[2][16];
static s_network_storage_queue_member g_network_storage_queue_members[32];

static __forceinline char *network_storage_queue_lists(s_network_storage_queue_member *members)
{
#if defined(_XBOX) && !defined(__clang__)
    // match: 0x41afe8: the queue lists are addressed at -0x80 from the member array base register, not by their own lis/addi
    return (char *)members - sizeof(g_network_storage_queue);
#else
    (void)members;
    return (char *)g_network_storage_queue;
#endif
}

static __forceinline t_network_storage_queue *network_storage_queue_lists_end(s_network_storage_queue_member *members)
{
    char *const &queues = network_storage_queue_lists(members);
    return (t_network_storage_queue *)queues + 2;
}

static __forceinline s_network_storage_queue_member *network_storage_queue_get_member(long index);

static __forceinline void network_storage_queue_clear_member(
    c_network_storage_item_interface **item_instance, long *online_task_index, long *buffer_size, s_network_storage_file_header **buffer, long clear_value, long **current);

// @address 0x41afe8 ?network_storage_queue_dispose_member@@YAXJW4e_network_storage_queue_task_result@@@Z
void network_storage_queue_dispose_member(long member_index, e_network_storage_queue_task_result result_code)
{
    s_network_storage_queue_member *members = g_network_storage_queue_members;
    s_network_storage_queue_member *entry = &members[member_index];
    if (entry->item_instance != 0) {
        entry->item_instance->notify_task_completed(result_code);
        // match: 0x41afe8: zero-bit rotate preserves 32-bit GPR value
        const long clear_value = (long)_rotl(0, 0);
        long *current;
        long slot_index;
        if (entry->item_instance->get_type() == _network_storage_item_temp_buffer && entry->item_instance->get_queue_id() == -1) {
            entry->item_instance->abort_online_task();
            entry->item_instance->dispose_temp_buffer(clear_value);
            network_storage_queue_clear_member(&entry->item_instance, &entry->online_task_index, &entry->buffer_size, &entry->buffer, clear_value, &current);
        } else {
            network_storage_queue_clear_member(&entry->item_instance, &entry->online_task_index, &entry->buffer_size, &entry->buffer, clear_value, &current);
        }
        do {
            slot_index = clear_value;
            do {
                if (*current == member_index) {
                    *current = -1;
                    // match: 0x41afe8: zero-bit rotate preserves 32-bit GPR value
                    member_index = (long)_rotl(member_index, 0);
                }
                if ((long)slot_index > 0 && current[-1] == -1) {
                    current[-1] = *current;
                    *current = -1;
#ifndef HALO3_64BIT
                    // match: 0x41afe8: zero-bit rotate preserves 32-bit GPR value
                    members = (s_network_storage_queue_member *)(size_t)_rotl((unsigned long)(size_t)members, 0);
#endif
                }
                ++slot_index;
                ++current;
            } while ((long)slot_index < 16);
        } while ((ptrdiff_t)current < (ptrdiff_t)network_storage_queue_lists_end(members));
    }
}

static __forceinline s_network_storage_queue_member *network_storage_queue_get_member(long index)
{
    return &g_network_storage_queue_members[index];
}

static __forceinline void network_storage_queue_clear_member(c_network_storage_item_interface ** item_instance,
    // match: 0x41afe8: __restrict keeps the *item_instance/*online_task_index stores ahead of the *current store
    long *__restrict online_task_index, long *__restrict buffer_size, s_network_storage_file_header ** buffer, long clear_value, long **__restrict current)
{
    const long store_value = (long)clear_value;
    *buffer = (s_network_storage_file_header *)(ptrdiff_t)store_value;
    *buffer_size = store_value;
    *current = (long *)network_storage_queue_lists(g_network_storage_queue_members);
    *item_instance = (c_network_storage_item_interface *)(ptrdiff_t)store_value;
    *online_task_index = -1;
}

// @address 0x41b0f0 ?network_storage_queue_clear@@YAXXZ
void network_storage_queue_clear(void)
{
    memset(network_storage_queue_lists(g_network_storage_queue_members), -1, sizeof(g_network_storage_queue));
    for (int entry_index = 0; entry_index < 32; entry_index++) {
        s_network_storage_queue_member *entry = network_storage_queue_get_member(entry_index);
        entry->item_instance = 0;
        entry->online_task_index = -1;
        entry->buffer_size = 0;
        entry->buffer = 0;
    }
}

static __forceinline long network_storage_queue_get_unused_member_index(void)
{
    long result = -1;
    for (long index = 0; result == -1 && index < 32; index++) {
        if (g_network_storage_queue_members[index].item_instance == 0)
            result = index;
    }
    return result;
}
static __forceinline long network_storage_queue_get_unused_queue_entry_index(void)
{
    long result = -1;
    for (long index = 0; result == -1 && index < 16; index++) {
        if (g_network_storage_queue[1][index] == -1)
            result = index;
    }
    return result;
}
// @address 0x41b280 ?network_storage_queue_download_item@@YAJPAVc_network_storage_item_interface@@PAUs_network_storage_file_header@@J@Z
long network_storage_queue_download_item(c_network_storage_item_interface *item, s_network_storage_file_header *buffer, long buffer_size)
{
    long member_index = network_storage_queue_get_unused_member_index();
    long queue_entry_index = network_storage_queue_get_unused_queue_entry_index();
    if (member_index != -1 && queue_entry_index != -1) {
        g_network_storage_queue[1][queue_entry_index] = member_index;
        g_network_storage_queue_members[member_index].item_instance = item;
        g_network_storage_queue_members[member_index].online_task_index = -1;
        g_network_storage_queue_members[member_index].buffer_size = buffer_size;
        g_network_storage_queue_members[member_index].buffer = buffer;
    }
    return member_index;
}

static __forceinline long network_storage_queue_get_unused_upload_queue_entry_index(void)
{
    long result = -1;
    for (long index = 0; result == -1 && index < 16; index++) {
        if (g_network_storage_queue[0][index] == -1)
            result = index;
    }
    return result;
}
// @address 0x41b158 ?network_storage_queue_upload_item@@YAJPAVc_network_storage_item_interface@@PAUs_network_storage_file_header@@J@Z
long network_storage_queue_upload_item(c_network_storage_item_interface *item, s_network_storage_file_header *buffer, long buffer_size)
{
    long member_index = network_storage_queue_get_unused_member_index();
    long queue_entry_index = network_storage_queue_get_unused_upload_queue_entry_index();
    if (item->get_type() == _network_storage_item_read_only_buffer || item->get_type() == _network_storage_item_read_write_buffer) {
        buffer->network_storage_crc_value = 0xFFFFFFFF;
        buffer->network_storage_crc_value = crc_checksum_buffer(0xFFFFFFFF, buffer, buffer_size);
    }
    if (member_index != -1 && queue_entry_index != -1) {
        g_network_storage_queue_members[member_index].item_instance = item;
        g_network_storage_queue_members[member_index].online_task_index = -1;
        g_network_storage_queue_members[member_index].buffer_size = buffer_size;
        g_network_storage_queue_members[member_index].buffer = buffer;
        g_network_storage_queue[0][queue_entry_index] = member_index;
    }
    return member_index;
}

static __forceinline long *network_storage_queue_get_slots(s_network_storage_queue_member *members, const long &queue_index)
{
    const unsigned long &word_offset = queue_index * (sizeof(t_network_storage_queue) / sizeof(long));
    char *const &queues = network_storage_queue_lists(members);
    const unsigned long &byte_offset = word_offset * sizeof(long);
    return (long *)(queues + byte_offset);
}
// @address 0xa5768 ?network_storage_queue_update@@YAXXZ
void network_storage_queue_update(void)
{
    const long *limits = k_network_storage_queue_limits;
    s_network_storage_queue_member *members = g_network_storage_queue_members;
    for (long queue_index = 0; queue_index < 2; ++queue_index) {
        long limit = limits[queue_index];
        long *slots = network_storage_queue_get_slots(members, queue_index);
        BLAM_ASSUME(members == g_network_storage_queue_members);
        long active_task_count = 0;
        unsigned long queue_changed = 4;
        long *scan = slots;
        do {
            for (long scan_index = 0; scan_index < 4; ++scan_index) {
                long member_index = scan[scan_index];
                if (member_index != -1) {
                    s_network_storage_queue_member *member = network_storage_queue_get_member(member_index);
                if (member->online_task_index != -1)
                    ++active_task_count;
                }
            }
            scan += 4;
            --queue_changed;
        } while (queue_changed != 0);
        for (long slot_index = 0; slot_index < 16; ++slot_index) {
            if (active_task_count >= limit || (unsigned char)queue_changed)
                break;
            long member_index = slots[slot_index];
            if (member_index == -1)
                continue;
            s_network_storage_queue_member *entry = network_storage_queue_get_member(member_index);
            bool postponed = false;
            if (entry->online_task_index != -1)
                continue;
            long result = 0;
            long task = -1;
            switch (queue_index) {
            case _network_storage_upload_queue:
                result = 1;
                break;
            case _network_storage_download_queue: {
                short status = entry->item_instance->get_type();
                if (status == _network_storage_item_package_file)
                    result = 1;
                else {
                    if (status == _network_storage_item_temp_buffer) {
                        postponed = true;
                        queue_changed = true;
                    }
                    if (!postponed)
                        result = 1;
                }
                break;
            }
            }
            if (postponed)
                continue;
            if (result == 0) {
                entry->online_task_index = task;
                result = 1;
                ++active_task_count;
                continue;
            }
            e_network_storage_queue_task_result task_result;
            switch (result - 2) {
            case 0:
                task_result = _network_storage_queue_task_result_service_error;
                break;
            case 1:
                task_result = _network_storage_queue_task_result_permission_error;
                break;
            case 2:
                task_result = _network_storage_queue_task_result_location_error;
                break;
            case 3:
                task_result = _network_storage_queue_task_result_file_not_found;
                break;
            default:
                task_result = _network_storage_queue_task_result_unknown_error;
                break;
            }
            network_storage_queue_dispose_member(member_index, task_result);
            if (slot_index + 1 < 16)
                --slot_index;
            queue_changed = true;
        }
#ifndef HALO3_64BIT
        // match: 0xa5768: zero-bit rotate preserves 32-bit GPR value
        limits = (const long *)(size_t)_rotl((unsigned long)(size_t)limits, 0);
        // match: 0xa5768: zero-bit rotate preserves 32-bit GPR value
        members = (s_network_storage_queue_member *)(size_t)_rotl((unsigned long)(size_t)members, 0);
#endif
    }
}
