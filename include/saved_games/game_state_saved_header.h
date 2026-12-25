#ifndef SAVED_GAMES_GAME_STATE_SAVED_HEADER_H
#define SAVED_GAMES_GAME_STATE_SAVED_HEADER_H

struct game_state_header;

extern "C" bool game_state_header_valid_for_saving(const game_state_header *header);

#endif // SAVED_GAMES_GAME_STATE_SAVED_HEADER_H
