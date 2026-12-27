#ifndef GAME_GAME_LSP_STATISTICS_EXTERNS_H
#define GAME_GAME_LSP_STATISTICS_EXTERNS_H

#include "cseries/async_xoverlapped.h"
#include "memory/tls_globals.h"

struct display_statistics;
struct game_options;
struct s_campaign_metagame_runtime_globals;
struct s_campaign_metagame_runtime_globals_secondary;
struct s_blffile_webstats_multiplayer_game_result;
class c_game_results;
class c_game_variant;

extern "C" void store_local_info(display_statistics *local_info);
extern "C" unsigned __int64 game_variant_get_unique_id(const c_game_variant *variant);
#include "game/map_variant_files.h"
extern "C" void store_game(s_blffile_webstats_multiplayer_game_result *webstats,
    const c_game_results *game_results);

extern "C" {

bool game_lsp_submit_campaign_result(game_options *options, s_campaign_metagame_runtime_globals *metagame_primary,
    s_campaign_metagame_runtime_globals_secondary *metagame_secondary);
}

#endif // GAME_GAME_LSP_STATISTICS_EXTERNS_H
