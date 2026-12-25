#ifndef GAME_GAME_ENGINE_CTF_EXTERNS_H
#define GAME_GAME_ENGINE_CTF_EXTERNS_H

template<long k_maximum_count> class c_static_wchar_string;

extern "C" int game_engine_get_player_kills(int team_index);
extern "C" bool string_list_get_normal_string(long tag_index, long string, c_static_wchar_string<256> *buffer);

#endif // GAME_GAME_ENGINE_CTF_EXTERNS_H
