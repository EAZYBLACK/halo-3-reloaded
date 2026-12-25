#ifndef INTERFACE_GUI_SELECTED_ITEM_METADATA_H
#define INTERFACE_GUI_SELECTED_ITEM_METADATA_H

#include <stddef.h>
#include "saved_games/saved_game_item_metadata_packed.h"

// Display metadata, unpacked from the saved-game record.
// Its description is wide text; the saved-game record stores UTF-8 there.
struct s_ui_saved_game_item_metadata
{
    unsigned __int64 unique_id;
    wchar_t display_name[16];
    wchar_t description[128];
    char author[16];
    long file_type;
    bool author_is_xuid_online;
    unsigned __int64 author_xuid;
    unsigned __int64 size_in_bytes;
    unsigned __int64 date;
    long length_seconds;
    long campaign_id;
    long map_id;
    long game_engine_index;
    long campaign_difficulty;
    short hopper_id;
    short campaign_survival_enabled;
    unsigned __int64 game_id;
};

typedef char gui_selected_items_block_size[(sizeof(s_ui_saved_game_item_metadata) == 0x178) ? 1 : -1];
typedef char gui_selected_items_display_name_offset[(offsetof(s_ui_saved_game_item_metadata, display_name) == 0x8) ? 1 : -1];
typedef char gui_selected_items_description_offset[(offsetof(s_ui_saved_game_item_metadata, description) == 0x28) ? 1 : -1];
typedef char gui_selected_items_author_offset[(offsetof(s_ui_saved_game_item_metadata, author) == 0x128) ? 1 : -1];
typedef char gui_selected_items_date_offset[(offsetof(s_ui_saved_game_item_metadata, date) == 0x150) ? 1 : -1];
typedef char gui_selected_items_game_id_offset[(offsetof(s_ui_saved_game_item_metadata, game_id) == 0x170) ? 1 : -1];

extern "C" void ui_saved_game_item_metadata_set(s_ui_saved_game_item_metadata *metadata, const s_saved_game_item_metadata_packed *packed);

#endif // INTERFACE_GUI_SELECTED_ITEM_METADATA_H
