#ifndef SOUND_SOUND_EVENT_FADE_REASON_TYPES_H
#define SOUND_SOUND_EVENT_FADE_REASON_TYPES_H

enum sound_event_fade_reason
{
    _sound_fade_in_audible_again = 0,
    _sound_fade_in_loop_start,
    _sound_fade_in_loop_component,
    _sound_fade_in_alternate_loop,
    _sound_fade_out_stopped,
    _sound_fade_out_loop_forced_stop,
    _sound_fade_out_loop_by_definition,
    _sound_fade_out_inaudible,
    _sound_fade_out_dialogue_game_over_to_player,
    _sound_fade_out_cleanup_all,
    _sound_fade_crossfade_to_more_appropriate_pitch,
    k_number_of_fade_reasons
};

#endif
