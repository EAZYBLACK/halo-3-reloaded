#pragma once

#if !defined(_XBOX) || defined(__clang__)
extern "C" void __cdecl port_perf_map(int map_id, int game_mode);
#endif
