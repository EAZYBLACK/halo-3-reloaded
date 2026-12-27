#ifndef INTERFACE_CUSTOM_GAME_BOTS_H
#define INTERFACE_CUSTOM_GAME_BOTS_H
#include "interface/gui_screens/game_options/game_engine_category_types.h"

// A host preference, separate from the saved or replicated game variant.
extern "C" int __cdecl port_config_custom_bots(void);
extern "C" int __cdecl port_config_custom_bots_locked(void);
extern "C" void __cdecl port_config_set_custom_bots(int count);

namespace custom_game_bots
{
    enum {
        parameter = -2, // never passed to the variant setters
        name = 0x700b0000,
        description,
        choice,
        count = 16
    };

    inline bool root(long category)
    {
        // Root categories from c_gui_screen_pregame_lobby::load_game_variant_editing_screen, excluding Forge.
        return category >= _game_variant_ctf_top_category_options && category <= _game_variant_vip_top_category_options && category != _game_variant_sandbox_top_category_options;
    }
}
#endif
