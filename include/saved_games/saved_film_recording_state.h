#ifndef SAVED_GAMES_SAVED_FILM_RECORDING_STATE_H
#define SAVED_GAMES_SAVED_FILM_RECORDING_STATE_H

// The steps of cutting a clip out of a film: record it, preview it, then name it and save it.
enum e_saved_film_snippet_state
{
    _saved_film_snippet_state_none,
    _saved_film_snippet_state_recording_waiting_for_seek,
    _saved_film_snippet_state_recording_waiting_for_start,
    _saved_film_snippet_state_recording,
    _saved_film_snippet_state_recorded_and_ready,
    _saved_film_snippet_state_previewing_waiting_for_seek,
    _saved_film_snippet_state_previewing,
    _saved_film_snippet_state_commiting_invoking_title_keyboard,
    _saved_film_snippet_state_commiting_waiting_title_keyboard,
    _saved_film_snippet_state_commiting_invoking_description_keyboard,
    _saved_film_snippet_state_commiting_waiting_description_keyboard,
    _saved_film_snippet_state_commiting_initiate_creation,
    _saved_film_snippet_state_commiting_wait_for_creation,
    _saved_film_snippet_state_commiting_initiate_metadata_update,
    _saved_film_snippet_state_commiting_wait_for_metadata_update,
    _saved_film_snippet_state_resetting,
    k_number_of_saved_film_snippet_states,
};

// Why a film's playback was given up.
enum e_saved_film_playback_abort_reason
{
    _saved_film_playback_abort_reason_none,
    _saved_film_playback_abort_simulation_failed_to_read,
    _saved_film_playback_abort_snippet_failed_to_update,
    _saved_film_playback_abort_snippet_failed_to_update_after_simulation,
    _saved_film_playback_abort_snippet_failed_to_start_recording,
    _saved_film_playback_abort_snippet_failed_to_stop_recording,
    _saved_film_playback_abort_snippet_failed_to_start_preview,
    _saved_film_playback_abort_snippet_failed_to_stop_preview,
    _saved_film_playback_abort_snippet_failed_to_delete,
    _saved_film_playback_abort_snippet_failed_to_commit,
    _saved_film_playback_history_failed_to_write,
    _saved_film_playback_history_failed_to_write_record,
    _saved_film_playback_history_failed_to_revert,
    _saved_film_playback_history_failed_to_revert_by_index,
    _saved_film_playback_failed_to_load_gamestate_for_party,
    _saved_film_playback_map_signature_failed,
    k_saved_film_playback_abort_reason_count,
};

// Which way a skip goes: to the checkpoint before or after the present tick.
enum e_saved_film_revert_type
{
    _saved_film_revert_none,
    _saved_film_revert_backwards,
    _saved_film_revert_forwards,
};

#endif
