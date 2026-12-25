#ifndef PHYSICS_HAVOK_MEMORY_USAGE_H
#define PHYSICS_HAVOK_MEMORY_USAGE_H

struct s_bucket_stats
{
    long bucket_size;
    long total_elements;
    long elements_in_use;
};

struct s_startup_pool_memory_usage
{
    long memory_total;
    long memory_in_use;
    int allocation_count;
    long debug_memory_size;
};
struct s_2nd_overflow_pool_memory_usage
{
    long memory_total;
    long memory_in_use;
    union { int extra; long debug_memory; };
    int allocation_count;
    long debug_memory_size;
};
struct s_runtime_pool_memory_usage
{
    long runtime_memory;
    long total_pages;
    long pages_in_use;
    long page_size;
    long current_page_free_bytes;
    float memory_usage_fraction;
    union { char records[192]; s_bucket_stats buckets[16]; };
    long debug_memory_size;
    long bucket_count;
};
struct s_havok_memory_usage
{
    union { s_runtime_pool_memory_usage runtime; s_runtime_pool_memory_usage runtime_pool_memory_usage; };
    union { s_startup_pool_memory_usage startup; s_startup_pool_memory_usage startup_pool_memory_usage; };
    union { s_startup_pool_memory_usage overflow; s_startup_pool_memory_usage overflow_pool_memory_usage; };
    union { s_2nd_overflow_pool_memory_usage second_overflow; s_2nd_overflow_pool_memory_usage second_overflow_pool_memory_usage; };
};

typedef char havok_memory_usage_size[(sizeof(s_havok_memory_usage) == 0x114) ? 1 : -1];

#endif
