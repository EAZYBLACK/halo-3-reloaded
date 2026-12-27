#ifndef CACHE_XBOX_SOUND_CACHE_H
#define CACHE_XBOX_SOUND_CACHE_H

enum
{
    _sound_cache_entry_loading_bit = 0,
    _sound_cache_entry_available_bit,
    _sound_cache_entry_added_reference_bit,
    _sound_cache_entry_failed_to_start_io_bit
};

// Functions defined in tu/blamlibxbox/xbox_sound_cache.cpp.

struct s_sound_permutation_chunk;

unsigned long _sound_cache_sound_request(long tag_index, s_sound_permutation_chunk *sound, unsigned long request_flags);
void sound_cache_new(void);
void sound_cache_flush_all_sound_guaranteed(void);
extern "C" void sound_cache_sound_finished(s_sound_permutation_chunk *sound_permutation_chunk);
extern "C" bool sound_cache_locked_block_proc(void *client_data, long block_index);
void sound_cache_delete_block_proc(void *unused_context, long block_index, bool deleting_during_block_alloc);
extern "C" void sound_cache_start_loading_sound(long tag_index, s_sound_permutation_chunk *sound, bool *out_failed_to_start);

#endif // CACHE_XBOX_SOUND_CACHE_H
