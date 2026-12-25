#ifndef GAME_GAME_ENGINE_GLOBALS_MESSAGES_H
#define GAME_GAME_ENGINE_GLOBALS_MESSAGES_H

// Messages queued for process_game_engine_globals_messages; the one type sets or clears a
// user's bit in the game engine globals' pending flags.
enum e_game_engine_globals_message_type
{
    k_fade_to_black_cache_latch = 0,
};

void post_game_engine_globals_message(e_game_engine_globals_message_type message_type, char user_index, short message_parameter);

#endif // GAME_GAME_ENGINE_GLOBALS_MESSAGES_H
