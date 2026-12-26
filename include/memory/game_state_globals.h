#ifndef MEMORY_GAME_STATE_GLOBALS_H
#define MEMORY_GAME_STATE_GLOBALS_H

#include <stddef.h>
#include "saved_games/game_state_header_types.h"
#include "saved_games/game_state_compressed_buffer_types.h"

struct s_game_state_globals
{
    __forceinline s_game_state_globals()
    {
        game_state_compressor.initialize();
    }
    __forceinline ~s_game_state_globals() {}
    bool initialized;
    bool allocations_locked;
    bool saved_game_valid;
    bool fallback_valid;
    long runtime_saved_game_storage_count;
    long current_saved_game_index;
    game_state_header saved_game_header[2];
    unsigned long game_time_at_last_save;
    short number_of_bad_reverts;
    // Address of the game-state header.
    char *base_address;
    long : 32;                       // no March 2007 code reads these bytes
    long : 32;
    long guard_page_size;            // game_state_shell_gobble_first_physical_allocation's out_guard_page_size

    unsigned long allocation_size_checksum;   // built up by the allocation callbacks; game_state_initialize_for_new_map copies it to the header
    long revert_time;                // the game time game_state_set_revert_time stores
    game_state_header *header;
    bool loaded_from_persistent_storage; // game_state_is_blocking_due_to_shitty_hard_drive reads it in March
    c_game_state_compressor game_state_compressor;
};

extern s_game_state_globals game_state_globals;

typedef char game_state_globals_game_state_compressor_offset[(sizeof(void *) != 4 || offsetof(s_game_state_globals, game_state_compressor) == 0x1f368) ? 1 : -1];

#if defined(_M_PPCBE) || defined(_XBOX)
typedef char game_state_globals_header_offset[(offsetof(s_game_state_globals, base_address) == 0x1f348) ? 1 : -1];
typedef char game_state_globals_headers_offset[
    offsetof(s_game_state_globals, saved_game_header) == 0x10 ? 1 : -1];
typedef char game_state_globals_size_check[(sizeof(void *) != 4 || (sizeof(s_game_state_globals) == 0x1f388)) ? 1 : -1];
#endif

#endif
