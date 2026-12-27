#ifndef SOUND_SOUND_DATUM_H
#define SOUND_SOUND_DATUM_H
#include "sound/sound_source_types.h"
#include "sound/sound_tracker.h"
enum e_sound_datum_flag_bits
{
    _sound_delayed_bit = 0,
    _sound_cached_bit = 1,
    _sound_inaudible_bit = 2,
    _sound_waiting_to_play_linked_permutations_bit = 3,
    _sound_force_postponement_bit = 4,
    _sound_stop_tracking_bit = 5,
    _sound_finished_streaming_bit = 6,
    _sound_fading_bit = 7,
    _sound_calculated_transmission_bit = 8,
    _sound_playing_bit = 9,
    _sound_cinematic_outro_bit = 10,
    _sound_stop_pending_bit = 11,
    NUMBER_OF_SOUND_FLAGS = 12
};

class c_sound_datum_flags
{
public:
    unsigned short m_flags;
    __forceinline void set(long bit, bool value) { if (value) m_flags |= (1 << bit); else m_flags &= ~(1 << bit); }
    __forceinline void set_unsafe(unsigned short flags) { m_flags = flags; }
    __forceinline unsigned char test(long bit) const { unsigned char result = (m_flags >> bit) & 1; return result; }
};
struct sound_datum
{
    short identifier;
    signed char type;
    unsigned char controller_synch_id;
    c_sound_datum_flags flags;
    unsigned short playback_flags;
    long playback_designator;
    long definition_index;
    long source_identifier;
    const s_sound_tracker *tracker;
    s_sound_source source;
#ifdef HALO3_64BIT
    __declspec(align(8)) char track_data[56];
#else
    char track_data[48];
#endif
    long start_time;
    float pitch;
    real_decibel gain_db;
    unsigned long random_seed;
    signed char pitch_range_index;
    signed char permutation_index;
    short chunk_index;
    signed char promotion_rule_index;
    signed char listener_index;
    signed char override_voice_index;
    signed char override_speaker_index;
    long playback_controller_index;
    short playing_channel_index;
    signed char fade_mode;
    char pending_stop_reason;
    real_decibel fade_db_reference;
    long fade_lower_time;
    long fade_upper_time;
};

#endif
