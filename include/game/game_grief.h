#ifndef GAME_GAME_GRIEF_H
#define GAME_GAME_GRIEF_H

extern "C" bool game_grief_can_eject(long player_index);

void game_grief_record_betrayal(long betraying_player_index);

void game_grief_initialize(void);
void game_grief_dispose(void);
void game_grief_initialize_for_new_map(void);

#endif // GAME_GAME_GRIEF_H
