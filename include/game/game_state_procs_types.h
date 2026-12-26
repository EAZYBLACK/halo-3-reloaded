#ifndef GAME_GAME_STATE_PROCS_TYPES_H
#define GAME_GAME_STATE_PROCS_TYPES_H

enum e_game_state_revert_bit
{
    _game_state_revert_by_scripting_bit = 0,
    _game_state_revert_keep_playing_cinematic_outros_bit
};

enum e_game_state_proc_flags
{
    _flush_physics_environment_bit = 0,
    _flush_networking_bit,
    _rebuild_players_bit,
    _doesnt_effect_location_after_death_bit,
    _restored_by_scripting_bit,
    _keep_playing_cinematic_outros_bit,
    _dont_cancel_pending_game_save_bit,
    _dont_rebuild_havok_bit,
    _use_insecure_signature_bit,
    _defer_writing_signature_bit,
    _disable_campaign_metagame_bit
};

#endif // GAME_GAME_STATE_PROCS_TYPES_H
