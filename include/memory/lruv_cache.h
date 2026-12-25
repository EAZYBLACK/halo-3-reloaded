#ifndef MEMORY_LRUV_CACHE_H
#define MEMORY_LRUV_CACHE_H

// Functions defined in tu/blamlibxbox/lruv_cache.cpp.

class c_allocation_base;
class c_font_cache_base;
struct s_lruv_cache;

void lruv_idle(s_lruv_cache *cache);
s_lruv_cache *lruv_new(const char *name, long page_count, long page_size_bits, long maximum_block_count,
	void *callback_context, void (*delete_block_proc)(void *, long, bool), bool (*locked_block_proc)(void *, long),
	unsigned char (*usage_block_proc)(void *, long), c_allocation_base *allocator, long unknown);
void lruv_delete(s_lruv_cache *cache);
void lruv_flush(s_lruv_cache *cache);
extern "C" void lruv_block_delete(s_lruv_cache *cache, long block_index, bool purge);
extern "C" void hardware_cache_free_character(c_font_cache_base *glyph_font_cache, int hardware_character_index);
extern "C" long lruv_block_new(s_lruv_cache *cache, long datum_index, unsigned long size_in_bytes, long minimum_age);
extern "C" long lruv_block_new_at_index_and_page(s_lruv_cache *cache, long force_datum_index, long page_index, unsigned long size_in_bytes);

struct s_lruv_cache_hole;

void lruv_setup(s_lruv_cache *cache, const char *name, long page_size_bits, void *callback_context,
	void (*delete_block_proc)(void *, long, bool), bool (*locked_block_proc)(void *, long),
	unsigned char (*usage_block_proc)(void *, long), c_allocation_base *allocation, long unknown);
extern "C" void lruv_block_initialize(s_lruv_cache *cache, const s_lruv_cache_hole *hole, long desired_page_count, long new_block_index);

#endif // MEMORY_LRUV_CACHE_H
