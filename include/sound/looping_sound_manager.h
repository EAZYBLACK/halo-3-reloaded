#ifndef SOUND_LOOPING_SOUND_MANAGER_H
#define SOUND_LOOPING_SOUND_MANAGER_H

// Functions defined in tu/blamlibxbox/looping_sound_manager.cpp.

#include "sound/sound_event_callbacks.h"

enum e_looping_sound_flag
{
    _looping_sound_use_alternate_bit = 0,
    _looping_sound_play_to_completion_bit,
    _looping_sound_dont_play_details_bit,
    _looping_sound_ignore_inaudible_fade_in_bit,
    _looping_sound_is_music_bit,
    k_number_of_looping_sound_flags
};

struct s_sound_source;

void stop_looping_sounds_by_sound_class(long sound_class);
void looping_sound_manager_reset();
float looping_sound_try_to_get_mouth_apeture(long definition_index, long identifier, long controller_identifier, const s_sound_source *in_source);
void process_looping_sounds(bool game_sound_updated_this_frame);

struct loop_impulse_sound_tracking_data;
struct looping_sound_datum;
struct looping_sound_definition;
struct looping_sound_detail;
struct looping_sound_track_datum;
struct s_cache_file_sound_definition;
struct s_sound_impulse_definition;

long looping_sound_find_sound(long looping_sound_index, long definition_index, long override_pitch_range_index, short track_index);
bool track_loop_detail_impulse_sound(long looping_sound_index, long definition_index, const loop_impulse_sound_tracking_data *track_data, s_sound_source *source);
bool are_detail_sounds_equivalent(const loop_impulse_sound_tracking_data *lhs_track_data, const loop_impulse_sound_tracking_data *rhs_track_data);
bool track_loop_track_sound(long looping_sound_index, long sound_definition_index, const void *context, s_sound_source *out_source);
bool looping_sound_update_output_properties(long source_identifier, long definition_index, const void *update_data, s_sound_output_parameters *output_parameters);
void looping_sound_stop(long looping_sound_identifier, long sound_datum_index, e_sound_event_stop_reason unused_stop_reason);
unsigned long looping_sound_track_get_range_permutation_flags(s_cache_file_sound_definition *definition, looping_sound_definition *loop_definition,
    looping_sound_datum *looping_sound, long track_index, short range_index, bool reset_flags);
void looping_sound_track_set_range_permutation_flags(s_cache_file_sound_definition *definition, looping_sound_definition *loop_definition,
    looping_sound_datum *looping_sound, long track_index, short range_index, short new_permutation_index, unsigned long new_range_permutation_flags);
long looping_sound_track_get_last_playing_permutation_index(s_cache_file_sound_definition *definition, looping_sound_definition *loop_definition,
    long pitch_range_index);
long looping_sound_find(long definition_index, long sound_identifier);
bool sound_commit_looping_definition(struct looping_sound_datum * looping_sound, struct looping_sound_track_datum * track, long sound_index, unsigned long * in_out_random_seed);
bool detail_sound_build_impulse_definition(looping_sound_detail *detail_definition, long loop_index, s_sound_impulse_definition *out_impulse_definition);

enum e_looping_sound_refresh_state
{
    _looping_sound_refresh_start = 0,
    _looping_sound_refresh_loop = 1,
    _looping_sound_refresh_stop = 2,
    NUMBER_OF_LOOPING_SOUND_REFRESH_STATES = 3
};

bool sound_refresh_looping(long definition_index, unsigned long flags, long identifier, long controller_identifier, long playback_designator,
    const s_sound_source *source, e_looping_sound_refresh_state state, unsigned long loop_flags, float force_stop_time);

#endif // SOUND_LOOPING_SOUND_MANAGER_H
