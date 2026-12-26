// OBJ: from the records 0x222f78 0x222fa0 0x222fc8 0x223098
// @compiler xdk6130
// @flags /TP /O2 /Oc
#include "shell/shell.h"
#include "game/game_globals_storage.h"
#include <stdlib.h>
#include <string.h>
#include "game/game.h"
#include "main/game_preferences.h"
#include "networking/network_configuration.h"
#include "cseries/crt_xdk.h"
#include "memory/tls_globals.h"
#include "game/player_mapping_types.h"
#include "interface/user_interface_controller.h"
#include "networking/network_configuration_types.h"

#include "game/game_grief.h"
#include "game/game_grief_types.h"
#include "interface/user_interface_controller_globals.h"
#include "game/game_variant_inline.h"
#include "memory/datum_index.h"
#include "game/game_engine_base_variant.h"
// @address 0x80974c game_grief_globals
s_game_grief_globals game_grief_globals;

// @address 0x90608 GetTickCount
// @address 0x907a0 ?game_is_playback@@YA_NXZ
// @address 0x129c28 global_preferences_get_eviction_count
// @address 0x129ba0 ?global_preferences_get_betrayal_count@@YAJXZ
// @address 0x1af658 global_preferences_set_betrayal_count
// @address 0x486ba8 ?user_interface_controller_update_network_properties@@YAXW4e_controller_index@@@Z

static inline game_options *game_grief_options_get()
{
    return &tls_game_globals()->options;
}

static inline bool game_grief_betrayal_booting_enabled(const c_game_variant *variant)
{
    return _rotl(variant->social_options_flags, 32 - c_game_engine_social_options::_betrayal_booting_enabled_bit) & 1;
}

// @address 0x233b20 ?game_grief_initialize@@YAXXZ
void game_grief_initialize(void)
{
    memset(&game_grief_globals, 0, offsetof(s_game_grief_globals, time_of_last_forgiveness_ms));
    game_grief_globals.time_of_last_forgiveness_ms = 0;
    memset(game_grief_globals.betrayal_boot_ui_active_for_user, 0, sizeof(game_grief_globals.betrayal_boot_ui_active_for_user));
}

// @address 0x233de8 ?game_grief_dispose@@YAXXZ
void game_grief_dispose(void)
{
}

// @address 0x233b48 ?game_grief_initialize_for_new_map@@YAXXZ
void game_grief_initialize_for_new_map(void)
{
    game_grief_globals.time_of_last_forgiveness_ms = 0;
    for (long player_index = 0; player_index < 4; player_index++) {
        game_grief_globals.betrayal_boot_ui_active_for_user[player_index] = false;
    }
}

// @address 0x233b70 ?game_grief_record_betrayal@@YAXJ@Z
void game_grief_record_betrayal(long betraying_player_index)
{
    if (!game_is_playback()) {
        long index = tls_player_mapping_globals()->player_input_controller_mapping[datum_index_to_absolute_index(betraying_player_index)];
        long count = global_preferences_get_betrayal_count();
        game_grief_globals.time_of_last_betrayal_ms = GetTickCount();
        count++;
        if ((float)count >= g_network_configuration.betrayal_cutoff && index != -1) {
            g_user_interface_controller_globals.controllers[index].griefer = true;
            user_interface_controller_update_network_properties((e_controller_index)index);
        }
        global_preferences_set_betrayal_count(count);
    }
}

// @address 0x233c40 game_grief_can_eject
extern "C" bool game_grief_can_eject(long)
{
    bool result = false;
    if (!game_is_playback()) {
        bool betrayal_booting_enabled = true;
        if (current_game_variant()) {
            game_options *current_options = game_grief_options_get();
            long mode = current_options->game_mode;
            c_game_variant *variant = &current_options->multiplayer_variant;
            if (mode != _game_mode_multiplayer) variant = 0;
            betrayal_booting_enabled = game_grief_betrayal_booting_enabled(variant);
        }
        if (betrayal_booting_enabled &&
            global_preferences_get_eviction_count() <= g_network_configuration.ejection_cutoff &&
            game_grief_globals.time_of_last_forgiveness_ms <= 0)
        {
            result = true;
        }
    }
    return result;
}
