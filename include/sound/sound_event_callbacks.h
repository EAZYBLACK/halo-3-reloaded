#ifndef SOUND_SOUND_EVENT_CALLBACKS_H
#define SOUND_SOUND_EVENT_CALLBACKS_H
#include <stddef.h>
// Order and names from the March 2007 debug table k_stopped_sound_reasons (sound_manager_events.obj).
// The sound manager also stops sounds with reasons 19 and 20, which that table does not name.
enum e_sound_event_stop_reason
{
    _sound_event_stop_reason_unknown = 0,
    _sound_event_stop_reason_scripting,
    _sound_event_stop_reason_ended,
    _sound_event_stop_reason_refresh_stopped,
    _sound_event_stop_reason_fade_out,
    _sound_event_stop_reason_too_many_same_attached_to_object,
    _sound_event_stop_reason_too_many_same_playing,
    _sound_event_stop_reason_no_free_channel,
    _sound_event_stop_reason_killed_by_loop,
    _sound_event_stop_reason_preempted_less_important,
    _sound_event_stop_reason_all,
    _sound_event_stop_reason_dialogue_game_over,
    _sound_event_stop_reason_dialogue_game_over_to_player,
    _sound_event_stop_reason_preempted_speech,
    _sound_event_stop_reason_not_cached,
    _sound_event_stop_reason_promotion,
    _sound_event_stop_reason_not_valid_for_platform,
    _sound_stopped_mismatched_format_for_loop,
    _sound_event_stop_reason_not_playable_anymore,
    _sound_stopped_failed_to_initiate_read,
    _sound_event_stop_reason_cinematic_skipped,
};
struct s_cache_file_sound_permutation;
struct s_sound_output_parameters;
struct s_sound_source;

#endif
