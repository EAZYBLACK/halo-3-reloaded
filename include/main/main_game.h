#ifndef MAIN_MAIN_GAME_H
#define MAIN_MAIN_GAME_H

#include <stddef.h>
#include "game/game_options.h"

// Functions defined in tu/blamlibxbox/main_game.cpp.

bool main_game_goto_next_level(void);
void main_menu_launch(void);
void main_game_unload_and_prepare_for_next_game(const game_options *next_game_options);
void main_game_load_panic();
void main_game_reset_map(bool use_new_random_seed);
bool main_game_change_immediate(const game_options *options);
extern "C" void main_menu_launch_force(void);
extern "C" void game_dispose_from_old_structure_bsp(int deactivating_structure_bsp_mask);
extern "C" void main_game_change(const game_options *options);
void main_menu_build_game_options(game_options *options);
void data_mine_insert_single_player_game_options(char const * event_name);
extern "C" void loading_basic_progress_enable(const char *map_name);
extern "C" unsigned char main_game_load_map(game_options *options);

// values of s_main_game_globals::game_loaded_status
enum
{
    _game_loaded_status_none = 0,
    _game_loaded_status_map_loading,
    _game_loaded_status_map_loaded,
    _game_loaded_status_map_loaded_failure,
    _game_loaded_status_map_unloading,
    _game_loaded_status_map_reloading,
    _game_loaded_status_pregame,
    k_game_loaded_status_count
};

// The main game globals (main_game.obj's main_game_globals, dynamic initializer 0x707ac8).
struct s_main_game_globals
{
    ~s_main_game_globals() {}
    long map_memory_configuration;
    long game_loaded_status;
    char game_loaded_scenario_path[260];
    bool map_reset_in_progress;                       // March main_game_reset_in_progress() reads +268
    bool map_advance_pending;
    bool map_change_pending;
    bool map_change_pending_unload;
    unsigned long map_change_initiate_time;
    long map_change_timer;                       // zeroed with the change flags when a change completes (March main_game_change_update)
    game_options pending_game_options;
};

// @address 0x980668 main_game_globals
extern "C" s_main_game_globals main_game_globals;

__forceinline bool main_game_reset_in_progress() { return main_game_globals.map_reset_in_progress; }

typedef char main_game_globals_offset_map_advance_pending[(offsetof(s_main_game_globals, map_advance_pending) == 0x10d) ? 1 : -1];
typedef char main_game_globals_offset_map_reset_in_progress[(offsetof(s_main_game_globals, map_reset_in_progress) == 0x10c) ? 1 : -1];
typedef char main_game_globals_offset_pending_game_options[(offsetof(s_main_game_globals, pending_game_options) == 0x118) ? 1 : -1];
typedef char main_game_globals_offset_map_change_pending_unload[(offsetof(s_main_game_globals, map_change_pending_unload) == 0x10f) ? 1 : -1];
typedef char main_game_globals_size_check[(sizeof(s_main_game_globals) == 0xf928) ? 1 : -1];


// Shared declarations used by main_game.cpp.
enum e_map_memory_configuration;

struct main_game_callback { void (*dispose)(void); void (*initialize)(e_map_memory_configuration configuration); };

extern "C" const main_game_callback k_main_game_map_memory_callbacks[8];
extern "C" char debug_load_panic_to_main_menu;
extern "C" long g_main_game_previous_game_mode;

#endif // MAIN_MAIN_GAME_H
