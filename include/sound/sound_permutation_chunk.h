#ifndef SOUND_SOUND_PERMUTATION_CHUNK_H
#define SOUND_SOUND_PERMUTATION_CHUNK_H

enum e_sound_chunk_flag_bit
{
    _sound_chunk_address_valid_bit,
    _sound_chunk_using_tag_cache_bit,
    _sound_chunk_can_transition_bit,
    _sound_chunk_use_xma_start_bit,
    _sound_chunk_use_xma_end_bit,
    _sound_chunk_use_xma2_bit
};

// The flags of a sound chunk in the top 6 bits, its size in the low 26.
class c_sound_chunk_flags_and_sample_size
{
public:
    __forceinline long get_flags() const { return m_designator >> 26; }
    __forceinline long get_sample_size() const { return m_designator & 0x03ffffff; }
    __forceinline void set_flags(long flags) { m_designator = (get_sample_size() & 0x03ffffff) | ((flags << 26) & 0xfc000000); }

    unsigned long m_designator;
};

// One chunk of a recording: where it is in the map file, how big it is, which block of the sound cache holds it, and
// which samples it covers. The file offset is -1 until the chunk is loaded.
struct s_sound_permutation_chunk
{
    long file_offset_internal;
    c_sound_chunk_flags_and_sample_size chunk_size_and_flags;
    long cache_block_index;
    long xma2_source_buffer_sample_start;
    long xma2_source_buffer_sample_end;

    __forceinline long get_sample_size() const { return chunk_size_and_flags.get_sample_size(); }
    __forceinline bool test_flag(e_sound_chunk_flag_bit bit) const { return (chunk_size_and_flags.get_flags() & (1 << bit)) != 0; }
    __forceinline void set_flag(e_sound_chunk_flag_bit bit, bool set)
    {
        long value = chunk_size_and_flags.get_flags();
        if (set)
            value |= 1 << bit;
        else
            value &= ~(1 << bit);
        chunk_size_and_flags.set_flags(value);
    }
};

#if defined(_M_PPCBE) || defined(_XBOX)
typedef char sound_permutation_chunk_size[(sizeof(s_sound_permutation_chunk) == 20) ? 1 : -1];
#endif

#endif // SOUND_SOUND_PERMUTATION_CHUNK_H
