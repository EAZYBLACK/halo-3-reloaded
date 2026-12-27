#pragma once

#if !defined(_XBOX) || defined(__clang__)
extern "C" void __cdecl port_perf_map(int map_id, int game_mode);
extern "C" void __cdecl port_perf_match_begin(int map_id);
extern "C" void __cdecl port_perf_match_end(void);
extern "C" void __cdecl port_perf_match_flush(void);
#endif
