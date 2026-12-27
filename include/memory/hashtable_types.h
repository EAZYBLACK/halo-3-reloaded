#ifndef MEMORY_HASHTABLE_TYPES_H
#define MEMORY_HASHTABLE_TYPES_H

#include "memory/static_arrays.h"
#include <stddef.h>

class c_allocation_base;

struct s_hash_table_bucket
{
    void *key;
    unsigned long hash;
    s_hash_table_bucket *next;
};

// March hash_table_new (82c780f0) sets the name at +0 and allocator at +0x34.
struct s_hash_table
{
    c_static_string<32> name;
    unsigned long number_of_buckets;            /* buckets */
    int maximum_elements;
    int user_data_size;
    unsigned long (*hash_function)(void *);
    unsigned char (*compare_function)(void *, void *);
    c_allocation_base *allocation;
    char *free_list_elements;
    s_hash_table_bucket *free_list;      /* free list */
    s_hash_table_bucket *buckets[1];
};

#if defined(_M_PPCBE) || defined(_XBOX)
typedef char hash_table_bucket_size[(sizeof(void *) != 4 || (sizeof(s_hash_table_bucket) == 12)) ? 1 : -1];
typedef char hash_table_size[(sizeof(void *) != 4 || (sizeof(s_hash_table) == 0x44)) ? 1 : -1];
typedef char hash_table_number_of_buckets_offset[(offsetof(s_hash_table, number_of_buckets) == 0x20) ? 1 : -1];
typedef char hash_table_allocation_offset[(sizeof(void *) != 4 || (offsetof(s_hash_table, allocation) == 0x34)) ? 1 : -1];
typedef char hash_table_free_list_elements_offset[(sizeof(void *) != 4 || (offsetof(s_hash_table, free_list_elements) == 0x38)) ? 1 : -1];
typedef char hash_table_buckets_offset[(sizeof(void *) != 4 || (offsetof(s_hash_table, buckets) == 0x40)) ? 1 : -1];
#endif

#endif // MEMORY_HASHTABLE_TYPES_H
