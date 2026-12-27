#ifndef INTERFACE_CUSTOM_GAME_BOTS_H
#define INTERFACE_CUSTOM_GAME_BOTS_H

// A host preference, separate from the saved or replicated game variant.
extern "C" int __cdecl port_config_custom_bots(void);
extern "C" int __cdecl port_config_custom_bots_locked(void);
extern "C" void __cdecl port_config_set_custom_bots(int count);
// Bot Difficulty (port_config_bot_difficulty), another host preference, listed beneath Bot Count.
extern "C" int __cdecl port_config_bot_difficulty(void);
extern "C" int __cdecl port_config_bot_difficulty_locked(void);
extern "C" void __cdecl port_config_set_bot_difficulty(int level);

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
        // Root categories from c_gui_screen_pregame_lobby::load_game_options, excluding Forge.
        return category >= 159 && category <= 168 && category != 163;
    }
}

namespace custom_game_bot_difficulty
{
    enum {
        parameter = -3, // never passed to the variant setters
        name = 0x700b0100,
        description,
        choice,
        count = 7 // Auto, Easy, Normal, Heroic, Legendary, Mythic, Mixed: port_config_bot_difficulty's order
    };
}
#endif
