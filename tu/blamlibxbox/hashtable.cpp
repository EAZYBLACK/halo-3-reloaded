// blamlibxbox/hashtable.obj: from the records 0x286f08 0x286fb0 0x2870a0 0x287140
// @flags /TP /O2 /Oc
// @address 0x2983d0 hash_table_reset
// @address 0x298478 hash_table_add
// @address 0x298568 ?hash_table_find_internal@@YAPAUs_hash_table_bucket@@PAUs_hash_table@@PBX@Z
// @address 0x298608 ?hash_table_remove@@YA_NPAUs_hash_table@@PBX@Z
#include <string.h>
#include "memory/hashtable.h"
#include "memory/hashtable_types.h"

/* the table: hash buckets, then a pool of entries (key, hash, next, then entry_size bytes) */
extern "C" void hash_table_reset(s_hash_table *table)
{
    int offset;
    int i;
    int stride;
    int header_bytes = table->number_of_buckets * (int)sizeof(s_hash_table_bucket *);
    memset(table->buckets, 0, (table->user_data_size + (int)sizeof(s_hash_table_bucket)) * table->maximum_elements + header_bytes);
    table->free_list_elements = (char *)table->buckets + header_bytes;
    stride = table->user_data_size + (int)sizeof(s_hash_table_bucket);
    table->free_list = 0;
    offset = 0;
    i = table->maximum_elements;
    if (i > 0) do {
        s_hash_table_bucket *entry = (s_hash_table_bucket *)(table->free_list_elements + offset);
        offset += stride;
        entry->next = table->free_list;
        table->free_list = entry;
        i--;
    } while ((unsigned)i != 0);
}

extern "C" void hash_table_add(s_hash_table *table)
{
    long bucket_count = table->number_of_buckets;
    long entry_stride = table->user_data_size + sizeof(s_hash_table_bucket);
    char *relocated_entries = (char *)&table->buckets[bucket_count];
    for (long bucket_index = 0; bucket_index < (long)table->number_of_buckets; ++bucket_index)
    {
        s_hash_table_bucket *bucket = table->buckets[bucket_index];
        if (bucket)
        {
            unsigned long stride = table->user_data_size + sizeof(s_hash_table_bucket);
            table->buckets[bucket_index] = (s_hash_table_bucket *)(relocated_entries +
                ((unsigned long)((char *)bucket - table->free_list_elements) / stride) * stride);
        }
    }
    if (table->free_list)
    {
        unsigned long stride = table->user_data_size + sizeof(s_hash_table_bucket);
        table->free_list = (s_hash_table_bucket *)(relocated_entries +
            ((unsigned long)((char *)table->free_list - table->free_list_elements) / stride) * stride);
    }
    char *entry_address = relocated_entries;
    for (long entry_index = 0; entry_index < table->maximum_elements; ++entry_index)
    {
        s_hash_table_bucket *entry = (s_hash_table_bucket *)entry_address;
        s_hash_table_bucket *next = entry->next;
        if (next)
        {
            unsigned long stride = table->user_data_size + sizeof(s_hash_table_bucket);
            entry->next = (s_hash_table_bucket *)(relocated_entries +
                ((unsigned long)((char *)next - table->free_list_elements) / stride) * stride);
        }
        entry_address += entry_stride;
    }
    table->free_list_elements = relocated_entries;
}

struct s_hash_table_bucket * hash_table_find_internal(struct s_hash_table * table, void const * key_to_find)
{
    s_hash_table_bucket *result = 0;
    unsigned long hash = table->hash_function(((void *)key_to_find));
    s_hash_table_bucket *node = table->buckets[hash % table->number_of_buckets];
    while (node) {
        if (hash == node->hash && table->compare_function(((void *)key_to_find), node->key)) {
            result = node;
            break;
        }
        node = node->next;
    }
    return (s_hash_table_bucket *)result;
}

bool hash_table_remove(struct s_hash_table * table, void const * key)
{
    bool result = false;
    unsigned long hash = table->hash_function((void *)key);
    unsigned long index = hash % table->number_of_buckets;
    s_hash_table_bucket *current = table->buckets[index];
    s_hash_table_bucket *previous = 0;

    while (current != 0) {
        if (table->compare_function((void *)key, current->key) != 0)
            break;
        previous = current;
        current = current->next;
    }

    if (current != 0) {
        if (previous == 0)
            table->buckets[index] = current->next;
        else
            previous->next = current->next;
        current->next = table->free_list;
        table->free_list = current;
        result = true;
    }
    return result;
}
