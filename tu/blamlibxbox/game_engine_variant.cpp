// blamlibxbox/game_engine_variant.obj: from the records 0x243820 0x2438b0 0x243980 0x243a08 0x243c38 0x243fb8
// @flags /TP /O2 /Oc
#include <stddef.h>
#include "tag_files/tag_types.h"
#include <string.h>
#include "memory/static_arrays.h"
#include "game/game_types.h"
#include "game/game_variant.h"
#include "game/game_engine_variant.h"
#include "game/game_engine_base_variant.h"
#include "game/game_engine_traits.h"
#include "game/game_engine.h"
#include "interface/gui_screens/scoreboard/gui_screen_scoreboard.h"
#include "game/game_engine_group.h"
#include "saved_games/saved_game_file_types.h"
#include "saved_games/saved_game_files.h"
#include "game/game_engine_settings_definitions.h"
#include "game/game_engine_variant_definitions.h"
#include "game/game_engine_vip_variant.h"
#include "game/game_engine_territories_variant.h"
#include "game/game_engine_king_variant.h"
#include "game/game_options.h"
// @address 0x2543d0 ?game_engine_variant_is_valid@@YA_NPBVc_game_variant@@@Z
// @address 0x254460 ?game_engine_variant_describe_invalidity@@YAXPBVc_game_variant@@@Z
// @address 0x254530 ?game_engine_variant_validate@@YA_NPAVc_game_variant@@@Z
// @address 0x27a350 ?set@c_game_engine_ctf_variant@@QAAXPBUs_game_engine_ctf_variant_definition@@@Z
// @address 0x27bd40 ?set@c_game_engine_territories_variant@@QAAXPBUs_game_engine_territories_variant_definition@@@Z

#include "game/game_engine_string_types.h"

struct s_tag_defined_variant_entry { long name_index; long description_index; };

#include "main/main_game.h"

#include "saved_games/saved_game_files_operations.h"
#include "game/game_engine_ctf_variant.h"
#include "game/game_engine_infection_variant.h"
#include "game/game_engine_oddball_variant.h"
#include "game/game_engine_assault_variant.h"
#include "game/game_engine_variant_display.h"

#include "game/game_engine_juggernaut_variant.h"
#include "game/game_engine_sandbox_variant.h"
#include "game/game_engine_slayer.h"

bool game_engine_variant_is_valid(const c_game_variant *variant)
{
    if (main_game_globals.game_loaded_status == _game_loaded_status_map_loaded)
    {
        c_game_variant local;
        game_variant_copy_from_unsafe(&local, variant);
        return game_engine_variant_validate(&local);
    }
    return true;
}

void game_engine_variant_describe_invalidity(const c_game_variant *variant)
{
    if (!game_engine_variant_is_valid(variant))
    {
        c_game_variant local;
        local.copy_from_and_validate(variant);

        for (long offset = 0;
             offset < sizeof(local.m_variant_storage) && variant->m_variant_storage[offset] == local.m_variant_storage[offset];
             offset++)
        {
        }
    }
}

bool game_engine_variant_validate(c_game_variant *variant)
{
    bool result;
    c_game_variant local;
    local.copy_from_and_validate(variant);
    result = local.is_equal_to(variant);
    *variant = local;
    return result;
}

// @address 0x254b68 ?game_engine_tag_defined_variant_get_strings@@YA_NW4e_game_engine_type@@JPAV?$c_static_wchar_string@$0DA@@@PAV?$c_static_wchar_string@$0BAA@@@@Z
bool game_engine_tag_defined_variant_get_strings(
    e_game_engine_type game_engine_type, long variant_index, c_static_wchar_string<48> *name, c_static_wchar_string<256> *description)
{
    bool result = false;
    const s_game_engine_settings_definition *settings = game_engine_settings_try_and_get();
    if (settings) {
        c_static_wchar_string_1024 text;
        switch (game_engine_type - 1) {
        case 1:
            if (variant_index >= 0 && variant_index < settings->slayer_definitions.count) {
                const s_tag_defined_variant_entry *entry = (const s_tag_defined_variant_entry *)((const char *)settings->slayer_definitions.address + variant_index * 80);
                text.string[0] = 0;
                game_engine_get_multiplayer_string(entry->name_index, &text);
                name->set(text.string);
                game_engine_get_multiplayer_string(entry->description_index, &text);
                description->set(text.string);
                result = true;
            }
            break;
        case 2:
            if (variant_index >= 0 && variant_index < settings->oddball_definitions.count) {
                const s_tag_defined_variant_entry *entry = (const s_tag_defined_variant_entry *)((const char *)settings->oddball_definitions.address + variant_index * 80);
                text.string[0] = 0;
                game_engine_get_multiplayer_string(entry->name_index, &text);
                name->set(text.string);
                game_engine_get_multiplayer_string(entry->description_index, &text);
                description->set(text.string);
                result = true;
            }
            break;
        case 0:
            if (variant_index >= 0 && variant_index < settings->ctf_definitions.count) {
                const s_tag_defined_variant_entry *entry = (const s_tag_defined_variant_entry *)((const char *)settings->ctf_definitions.address + variant_index * 80);
                text.string[0] = 0;
                game_engine_get_multiplayer_string(entry->name_index, &text);
                name->set(text.string);
                game_engine_get_multiplayer_string(entry->description_index, &text);
                description->set(text.string);
                result = true;
            }
            break;
        case 8:
            if (variant_index >= 0 && variant_index < settings->assault_definitions.count) {
                const s_tag_defined_variant_entry *entry = (const s_tag_defined_variant_entry *)((const char *)settings->assault_definitions.address + variant_index * 88);
                text.string[0] = 0;
                game_engine_get_multiplayer_string(entry->name_index, &text);
                name->set(text.string);
                game_engine_get_multiplayer_string(entry->description_index, &text);
                description->set(text.string);
                result = true;
            }
            break;
        case 9:
            if (variant_index >= 0 && variant_index < settings->infection_definitions.count) {
                const s_tag_defined_variant_entry *entry = (const s_tag_defined_variant_entry *)((const char *)settings->infection_definitions.address + variant_index * 92);
                text.string[0] = 0;
                game_engine_get_multiplayer_string(entry->name_index, &text);
                name->set(text.string);
                game_engine_get_multiplayer_string(entry->description_index, &text);
                description->set(text.string);
                result = true;
            }
            break;
        case 3:
            if (variant_index >= 0 && variant_index < settings->king_definitions.count) {
                const s_tag_defined_variant_entry *entry = (const s_tag_defined_variant_entry *)((const char *)settings->king_definitions.address + variant_index * 76);
                text.string[0] = 0;
                game_engine_get_multiplayer_string(entry->name_index, &text);
                name->set(text.string);
                game_engine_get_multiplayer_string(entry->description_index, &text);
                description->set(text.string);
                result = true;
            }
            break;
        case 7:
            if (variant_index >= 0 && variant_index < settings->territories_definitions.count) {
                const s_tag_defined_variant_entry *entry = (const s_tag_defined_variant_entry *)((const char *)settings->territories_definitions.address + variant_index * 76);
                text.string[0] = 0;
                game_engine_get_multiplayer_string(entry->name_index, &text);
                name->set(text.string);
                game_engine_get_multiplayer_string(entry->description_index, &text);
                description->set(text.string);
                result = true;
            }
            break;
        case 5:
            if (variant_index >= 0 && variant_index < settings->vip_definitions.count) {
                const s_tag_defined_variant_entry *entry = (const s_tag_defined_variant_entry *)((const char *)settings->vip_definitions.address + variant_index * 92);
                text.string[0] = 0;
                game_engine_get_multiplayer_string(entry->name_index, &text);
                name->set(text.string);
                game_engine_get_multiplayer_string(entry->description_index, &text);
                description->set(text.string);
                result = true;
            }
            break;
        case 6:
            if (variant_index >= 0 && variant_index < settings->juggernaut_definitions.count) {
                const s_tag_defined_variant_entry *entry = (const s_tag_defined_variant_entry *)((const char *)settings->juggernaut_definitions.address + variant_index * 84);
                text.string[0] = 0;
                game_engine_get_multiplayer_string(entry->name_index, &text);
                name->set(text.string);
                game_engine_get_multiplayer_string(entry->description_index, &text);
                description->set(text.string);
                result = true;
            }
            break;
        case 4:
        default:
            // match: 0x254b68: unreachable hint omits dead branch check
            __assume(0);
            break;
        }
    }
    return result;
}

// @address 0x2545b8 build_default_game_variant
extern "C" c_game_variant *build_default_game_variant(c_game_variant *output_variant, int game_engine_type)
{
    unsigned short storage_flags;
    c_game_variant default_variant;
    int item_metadata[64];
    int variant_name[512];
    default_variant.set_game_engine_index((e_game_engine_type)game_engine_type);
    c_game_engine_base_variant *base_variant = (c_game_engine_base_variant *)default_variant.m_variant_storage;
    *(unsigned short *)variant_name = 0;
    base_variant->get_game_engine_name((c_static_wchar_string<1024> *)variant_name);
    saved_game_item_metadata_initialize((s_saved_game_item_metadata *)item_metadata, -1,
        game_engine_index_to_saved_game_file_type((e_game_engine_type)game_engine_type), (const wchar_t *)variant_name,
        L"", 0, 0x3bc);
    storage_flags = base_variant->m_flags.m_storage;
    item_metadata[57] = game_engine_type;
    base_variant->m_flags.m_storage = (storage_flags & -2);
    game_engine_base_variant_set_metadata((s_game_engine_base_variant_metadata_view *)base_variant,
        (const s_saved_game_item_metadata *)item_metadata);
    game_variant_copy_from_unsafe(output_variant, &default_variant);
    return output_variant;
}

static __forceinline char *game_engine_variant_begin_built_in(c_game_variant *game_variant, long type)
{
    build_default_game_variant(game_variant, type);
    char *storage = game_variant->m_variant_storage;
    ((c_game_engine_base_variant *)storage)->m_flags.m_storage &= ~FLAG(_built_in_variant_bit);
    return storage;
}

// @address 0x2547e8 ?game_engine_tag_defined_variant_get_built_in_variant@@YA_NW4e_game_engine_type@@JPAVc_game_variant@@@Z
bool game_engine_tag_defined_variant_get_built_in_variant(e_game_engine_type game_engine_type, long variant_index, c_game_variant *game_variant)
{
    bool result = false;
    const s_game_engine_settings_definition *settings = game_engine_settings_try_and_get();
    if (settings) {
        switch (game_engine_type - 1) {
        case 1:
            if (variant_index >= 0 && variant_index < settings->slayer_definitions.count) {
                const void *definition = (const char *)settings->slayer_definitions.address + variant_index * 80;
                char *storage = game_engine_variant_begin_built_in(game_variant, _game_engine_type_slayer);
                ((c_game_engine_slayer_variant *)storage)->set((const s_game_engine_slayer_variant_definition *)definition);
                result = true;
            }
            break;
        case 2:
            if (variant_index >= 0 && variant_index < settings->oddball_definitions.count) {
                const void *definition = (const char *)settings->oddball_definitions.address + variant_index * 80;
                char *storage = game_engine_variant_begin_built_in(game_variant, _game_engine_type_oddball);
                ((c_game_engine_oddball_variant *)storage)->set((const s_game_engine_oddball_variant_definition *)definition);
                result = true;
            }
            break;
        case 0:
            if (variant_index >= 0 && variant_index < settings->ctf_definitions.count) {
                const void *definition = (const char *)settings->ctf_definitions.address + variant_index * 80;
                char *storage = game_engine_variant_begin_built_in(game_variant, _game_engine_type_ctf);
                ((c_game_engine_ctf_variant *)storage)->set((const s_game_engine_ctf_variant_definition *)definition);
                result = true;
            }
            break;
        case 8:
            if (variant_index >= 0 && variant_index < settings->assault_definitions.count) {
                const void *definition = (const char *)settings->assault_definitions.address + variant_index * 88;
                char *storage = game_engine_variant_begin_built_in(game_variant, _game_engine_type_assault);
                ((c_game_engine_assault_variant *)storage)->set((const s_game_engine_assault_variant_definition *)definition);
                result = true;
            }
            break;
        case 9:
            if (variant_index >= 0 && variant_index < settings->infection_definitions.count) {
                const void *definition = (const char *)settings->infection_definitions.address + variant_index * 92;
                char *storage = game_engine_variant_begin_built_in(game_variant, _game_engine_type_infection);
                ((c_game_engine_infection_variant *)storage)->set((const s_game_engine_infection_variant_definition *)definition);
                result = true;
            }
            break;
        case 3:
            if (variant_index >= 0 && variant_index < settings->king_definitions.count) {
                const void *definition = (const char *)settings->king_definitions.address + variant_index * 76;
                char *storage = game_engine_variant_begin_built_in(game_variant, _game_engine_type_king);
                ((c_game_engine_king_variant *)storage)->set((const s_game_engine_king_variant_definition *)definition);
                result = true;
            }
            break;
        case 4:
            if (variant_index >= 0 && variant_index < settings->sandbox_definitions.count) {
                const void *definition = (const char *)settings->sandbox_definitions.address + variant_index * 68;
                char *storage = game_engine_variant_begin_built_in(game_variant, _game_engine_type_sandbox);
                ((c_game_engine_sandbox_variant *)storage)->set((const s_game_engine_sandbox_variant_definition *)definition);
                result = true;
            }
            break;
        case 7:
            if (variant_index >= 0 && variant_index < settings->territories_definitions.count) {
                const void *definition = (const char *)settings->territories_definitions.address + variant_index * 76;
                char *storage = game_engine_variant_begin_built_in(game_variant, _game_engine_type_territories);
                ((c_game_engine_territories_variant *)storage)->set((const s_game_engine_territories_variant_definition *)definition);
                result = true;
            }
            break;
        case 5:
            if (variant_index >= 0 && variant_index < settings->vip_definitions.count) {
                const void *definition = (const char *)settings->vip_definitions.address + variant_index * 92;
                char *storage = game_engine_variant_begin_built_in(game_variant, _game_engine_type_vip);
                ((c_game_engine_vip_variant *)storage)->set((const s_game_engine_vip_variant_definition *)definition);
                result = true;
            }
            break;
        case 6:
            if (variant_index >= 0 && variant_index < settings->juggernaut_definitions.count) {
                const void *definition = (const char *)settings->juggernaut_definitions.address + variant_index * 84;
                char *storage = game_engine_variant_begin_built_in(game_variant, _game_engine_type_juggernaut);
                ((c_game_engine_juggernaut_variant *)storage)->set((const s_game_engine_juggernaut_variant_definition *)definition);
                result = true;
            }
            break;
        }
    }
    return result;
}
