#ifndef SAVED_GAMES_GAME_STATE_COMPRESSION_TYPES_H
#define SAVED_GAMES_GAME_STATE_COMPRESSION_TYPES_H

enum e_game_state_proc_state
{
    _game_state_proc_state_none = 0,
    _game_state_proc_state_loading,
    _game_state_proc_state_saving,
    k_game_state_proc_state_count
};

enum e_game_state_compression_level
{
    _game_state_compression_level_fast = 0,
    _game_state_compression_level_best
};

#endif // SAVED_GAMES_GAME_STATE_COMPRESSION_TYPES_H
