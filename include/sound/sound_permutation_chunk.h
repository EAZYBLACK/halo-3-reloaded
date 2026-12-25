#ifndef SOUND_SOUND_PERMUTATION_CHUNK_H
#define SOUND_SOUND_PERMUTATION_CHUNK_H

// Cached permutation chunk: resource and cache handles, first/last sample
// bounds, and flags packed with the sample size.
struct s_sound_permutation_chunk
{
    long file_offset_internal;
    long chunk_size_and_flags;
    long cache_block_index;
    unsigned long xma2_source_buffer_sample_start;
    unsigned long xma2_source_buffer_sample_end;

    __forceinline long get_sample_size() const { return chunk_size_and_flags & 0x03ffffff; }
    __forceinline bool test_flag(long bit) const { return (chunk_size_and_flags & (1UL << (bit + 26))) != 0; }
};

#if defined(_M_PPCBE) || defined(_XBOX)
typedef char sound_permutation_chunk_size[(sizeof(s_sound_permutation_chunk) == 20) ? 1 : -1];
#endif

#endif // SOUND_SOUND_PERMUTATION_CHUNK_H
