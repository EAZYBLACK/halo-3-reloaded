#ifndef GAME_MULTIPLAYER_GAME_HOPPER_GLOBALS_H
#define GAME_MULTIPLAYER_GAME_HOPPER_GLOBALS_H

#include "game/multiplayer_game_hopper.h"
#include "game/multiplayer_game_hopper_download_storage.h"
#include "networking/logic/storage/network_http_blf_simple_downloader.h"

struct s_multiplayer_game_hopper_globals_base
{
  __forceinline s_multiplayer_game_hopper_globals_base(s_multiplayer_game_hopper_globals *self)
  {
    // match: 0x2b7e58: preserve the global address across member constructors.
    __assume(self == &multiplayer_game_hopper_globals);
  }
};

// The matchmaking playlists: the five files they are downloaded in, each with what became of it, and what the files hold.
struct s_multiplayer_game_hopper_globals : s_multiplayer_game_hopper_globals_base
{
  const c_hopper_configuration *current_hopper_configuration;
  const s_game_set_entry *current_game;
  bool configuration_valid;
  bool configuration_failed;
  long configuration_attempt_index;
  c_http_blf_simple_downloader<s_hopper_configuration_table> configuration_downloader;
  bool description_valid;
  bool description_failed;
  long description_attempt_index;
  c_http_blf_simple_downloader<s_game_hopper_description_table> description_downloader;
  bool game_set_valid;
  bool game_set_failed;
  long game_set_attempt_index;
  c_http_blf_simple_downloader<s_game_set> game_set_downloader;
  bool game_variant_valid;
  bool game_variant_failed;
  c_http_blf_simple_downloader<c_game_variant> game_variant_downloader;
  bool map_variant_valid;
  bool map_variant_failed;
  c_http_blf_simple_downloader<c_map_variant> map_variant_downloader;
  c_game_variant game_variant;
  __declspec(align(8)) c_map_variant map_variant;
  s_hopper_configuration_table configuration_table;
  s_game_hopper_description_table description_table;
  s_game_set game_set;
  s_multiplayer_game_hopper_globals();
  __forceinline ~s_multiplayer_game_hopper_globals() {}
};

#define HOPPER_GLOBALS_OFFSET(name, field, offset) \
    typedef char name[(sizeof(void *) != 4 || offsetof(s_multiplayer_game_hopper_globals, field) == offset) ? 1 : -1]
HOPPER_GLOBALS_OFFSET(hopper_globals_configuration_downloader_offset, configuration_downloader, 0x10);
HOPPER_GLOBALS_OFFSET(hopper_globals_description_downloader_offset, description_downloader, 0x5bec);
HOPPER_GLOBALS_OFFSET(hopper_globals_game_set_downloader_offset, game_set_downloader, 0xad34);
HOPPER_GLOBALS_OFFSET(hopper_globals_game_variant_downloader_offset, game_variant_downloader, 0xf878);
HOPPER_GLOBALS_OFFSET(hopper_globals_map_variant_downloader_offset, map_variant_downloader, 0x10a1c);
HOPPER_GLOBALS_OFFSET(hopper_globals_game_variant_offset, game_variant, 0x1f9e8);
HOPPER_GLOBALS_OFFSET(hopper_globals_map_variant_offset, map_variant, 0x1fc50);
HOPPER_GLOBALS_OFFSET(hopper_globals_configuration_table_offset, configuration_table, 0x2dce0);
HOPPER_GLOBALS_OFFSET(hopper_globals_description_table_offset, description_table, 0x32978);
HOPPER_GLOBALS_OFFSET(hopper_globals_game_set_offset, game_set, 0x36b7c);
#undef HOPPER_GLOBALS_OFFSET
typedef char hopper_globals_size_check[(sizeof(void *) != 4 || sizeof(s_multiplayer_game_hopper_globals) == 0x3a780) ? 1 : -1];

__forceinline const c_hopper_configuration *multiplayer_game_hoppers_get_current_hopper_configuration()
{
  return multiplayer_game_hopper_globals.current_hopper_configuration;
}

#endif
