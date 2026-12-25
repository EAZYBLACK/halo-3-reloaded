// interfacelibxbox/gui_selected_items_saved_film.obj: from the records 0x221c08 0x221c88 0x4ee2b0 0x4ee330 0x4ee3f0 0x4ee5e0 0x4ee618 0x4ee738 0x4ee7a8 0x4ee8b0 0x4ee960 0x4ee9d0 0x4ee9d8 0x4eea00 0x4eeab8 0x4eec00 0x4eec20 0x4eed78 0x4ef070 0x4ef0f8 0x4ef218 0x4ef250 0x4ef260 0x4ef3f0 0x4ef490 0x4ef638 0x4ef650 0x4ef768
// @flags /TP /O2 /Oc
// @address 0x28f7d8 ??0s_blf_saved_film@@QAA@XZ
#include <stddef.h>
#include "shell/utility_drive.h"
// @address 0x8c3f05 g_utility_drive_mounted
#include "game/map_variant.h"
// @address 0x1bea30 ?file_location_get_full_path@@YAXFPBDPADJ@Z
// @address 0x486018 ?get_alpha_is_internal_beta@@YA_NXZ
// @address 0x1cfd40 ?set@?$c_static_wchar_string@$0EAA@@@QAAXPB_W@Z
// @address 0x94f90 ?simple_yield_function@@YA_NPAVc_synchronized_long@@@Z
// @address 0x9a3c0 ?ustrnzcpy@@YAPA_WPA_WPB_WJ@Z
// @address 0x5081f8 ?get_film_details@c_gui_saved_film_selected_item@@QBA_NPAUgame_options@@PAJ1@Z
// @address 0x5083e8 ?get_file_path@c_gui_saved_film_selected_item@@UBA_NPADJ@Z
// @address 0x508420 ?initialize@c_gui_saved_film_category_datasource@@UAA_NJ@Z
// @address 0x5085b0 ?add_category@c_gui_saved_film_category_datasource@@AAAXJJW4e_saved_film_category@@J@Z
// @address 0x5086b8 ?get_integer_value@c_gui_saved_film_category_datasource@@UAA_NJJPAJ@Z
// @address 0x508768 ?get_text_value@c_gui_saved_film_category_datasource@@UAA_NJJPAV?$c_static_wchar_string@$0EAA@@@@Z
// @address 0x5087d8 ?get_current_item_count_internal@c_gui_saved_film_category_datasource@@MAAJXZ
// @address 0x5087e0 ?get_string_id_value@c_gui_saved_film_category_datasource@@UAA_NJJPAJ@Z
// @address 0x508808 ??0c_gui_saved_film_subitem_datasource@@QAA@HH@Z
// @address 0x499350 ?get_screen_by_screen_index@c_window_manager@@QAAPAVc_gui_screen_widget@@J@Z
// @address 0x5080b8 ??0c_gui_saved_film_selected_item@@QAA@XZ
// @address 0x4a8fe0 ??0c_gui_simple_selected_item@@QAA@W4e_gui_selected_item_type@@PB_W1W4e_special_item_type@c_gui_selected_item@@W4e_gui_selected_item_location@@JJ@Z
// @address 0x5091f8 ??4c_gui_saved_film_selected_item@@QAAAAV0@ABV0@@Z
// @address 0x509020 ?get_gui_selected_item@c_gui_saved_film_subitem_datasource@@UBAPBVc_gui_selected_item@@J@Z
// @address 0x508e78 ?get_text_value@c_gui_saved_film_subitem_datasource@@UAA_NJJPAV?$c_static_wchar_string@$0EAA@@@@Z
// @address 0x295f80 content_catalogue_content_item_get_saved_game_metadata
// @address 0x508b80 ?get_integer_value@c_gui_saved_film_subitem_datasource@@UAA_NJJPAJ@Z
#include <ppcintrinsics.h>
#include <math.h>
#include <stdlib.h>
#include <ppcintrinsics.h>
#include "memory/static_arrays.h"
#include "interface/gui_data.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#include "text/unicode.h"
#include "tag_files/files_windows.h"
#include "interface/user_interface.h"
#include "cseries/async.h"
#include "shell/shell_types.h"
#include "game/game_variant.h"
#include "interface/gui_selected_items_saved_film.h"
#include "interface/gui_selected_items.h"
#include "saved_games/saved_game_files.h"
#include "tag_files/file_reference.h"
#include "tag_files/string_ids.h"
#include "saved_games/saved_game_file_category_types.h"
#include "saved_games/saved_game_item_metadata.h"

#include "interface/gui_selected_items_saved_film_externs.h"
#include "saved_games/content_catalogue_iteration.h"
#include "saved_games/content_item_types.h"
#include "interface/gui_screens/start_menu/panes/game_editor/start_menu_game_editor.h"
// @address 0x3eb74 ??_7c_gui_saved_screenshot_selected_item@@6B@
// @address 0x3eb74 ??_7c_gui_saved_film_selected_item@@6B@

#include "saved_games/content_catalogue_types.h"
#include "saved_games/saved_game_item_metadata_packed.h"
#include "saved_games/saved_film_recording_types.h"
#include "multithreading/synchronized_value.h"
// match: 0x5081f8: get_film_details was tuned against non-initializing workspace flags.
// Keep this unit's flag parameters and fields on one private type until that function is re-matched.

struct s_saved_film_workspace {
    bool invalid;
    gui_selected_items_saved_film_synchronized_long saved_complete;
    gui_selected_items_saved_film_synchronized_long saved_success;
    gui_selected_items_saved_film_synchronized_long builtin_success;
    gui_selected_items_saved_film_synchronized_long builtin_complete;
    __declspec(align(16)) char file_path[256];
    s_blf_saved_film film;
};

   /* ustrnzcpy */

#include "interface/c_gui_screen_widget.h"
#include "interface/user_interface_window_manager.h"



#include "interface/gui_simple_selected_item.h"
#include "saved_games/autosave_queue_types.h"

   /* g_window_manager */

// c_static_wchar_string<1024>::set declared in the template

// @address 0x57750 ??_7c_gui_saved_film_subitem_datasource@@6B@
// @address 0x5088c0 ??_Gc_gui_saved_film_subitem_datasource@@UAAPAXI@Z
// @address 0x5088c0 ??_Ec_gui_saved_film_subitem_datasource@@UAAPAXI@Z

#include <new>
#include "saved_games/saved_game_file_types.h"

// The enumeration writes a full queue item; the trailing bytes are never read here.
struct s_saved_film_scratch { s_saved_game_queue_item item; char trailing_bytes[8]; };

// @address 0x2327d0 ??0c_gui_saved_screenshot_selected_item@@QAA@PBUs_saved_game_item_metadata_packed@@PBD_K2W4e_gui_selected_item_location@@JPBUs_file_reference@@_N@Z
c_gui_saved_screenshot_selected_item::c_gui_saved_screenshot_selected_item(const s_saved_game_item_metadata_packed *metadata,
    const char *author_name, unsigned __int64 creation_date, unsigned __int64 file_size,
    e_gui_selected_item_location, long controller, const s_file_reference *reference, bool corrupt) :
    c_gui_simple_selected_item(_gui_selected_item_screenshot, metadata, _gui_stored_item_location_saved_game_file, corrupt, false)
{
    m_controller_index = controller;
    memset(&m_file_reference, 0, sizeof(m_file_reference));
    m_date = creation_date;
    m_size_in_bytes = file_size;
    m_list_item_index = -1;
    memcpy(&m_file_reference, reference, offsetof(s_file_reference, handle));
    csstrnzcpy(m_author, author_name, sizeof(m_author));
}

c_gui_saved_film_selected_item::c_gui_saved_film_selected_item() :
    c_gui_simple_selected_item(_gui_selected_item_none, L"", L"",
        c_gui_selected_item::_special_item_type_none, _gui_selected_item_location_none, 0, 0)
{
    controller_index = -1;
    memset(&file_reference, 0, sizeof(file_reference));
    m_sort_key = 0;
    m_saved_film_category = _saved_film_category_none;
}

// @address 0x232750 ??0c_gui_saved_screenshot_selected_item@@QAA@XZ
c_gui_saved_screenshot_selected_item::c_gui_saved_screenshot_selected_item() :
    c_gui_simple_selected_item(_gui_selected_item_none, L"", L"",
        c_gui_selected_item::_special_item_type_none, _gui_selected_item_location_none, 0, 0)
{
    m_controller_index = -1;
    memset(&m_file_reference, 0, sizeof(m_file_reference));
    m_list_item_index = -1;
}

// @address 0x508138 ??0c_gui_saved_film_selected_item@@QAA@PBUs_saved_game_item_metadata_packed@@W4e_saved_film_category@@W4e_gui_selected_item_location@@JPBUs_file_reference@@J_N4@Z
c_gui_saved_film_selected_item::c_gui_saved_film_selected_item(const s_saved_game_item_metadata_packed *metadata,
    e_saved_film_category category, e_gui_selected_item_location location, long controller,
    const s_file_reference *reference, long, bool corrupt, bool created) :
    c_gui_simple_selected_item(_gui_selected_item_film, metadata, location, corrupt, created)
{
    controller_index = controller;
    memset(&file_reference, 0, sizeof(file_reference));
    m_saved_film_category = category;
    m_sort_key = 0;
    memcpy(&file_reference, reference, offsetof(s_file_reference, handle));
}

bool c_gui_saved_film_selected_item::get_film_details(game_options *options, long *length_in_ticks, long *snippet_start_tick) const
{
    bool result = false;
    s_saved_film_workspace work;
    if (get_location() != 1) {
        const s_file_reference *reference = &this->file_reference;
        work.builtin_success.value = 0;
        work.builtin_complete.value = 0;
        file_location_get_full_path(reference->location, reference->path, work.file_path, sizeof(work.file_path));
        int task = async_read_entire_file(work.file_path, &work.film, sizeof(work.film), 0, 8, 5, &work.builtin_success, &work.builtin_complete);
        if (task != -1) {
            internal_async_yield_until_done(&work.builtin_complete, simple_yield_function, 0, 0, 0, 0);
            if (work.builtin_success.peek() == 1) {
                work.invalid = false;
                if (blf_saved_film_copy_to_and_validate(&work.film, options, length_in_ticks, snippet_start_tick, &work.invalid))
                    result = true;
            }
        }
    } else {
        c_content_catalogue *catalogue = &content_catalogues().user_catalogues[this->controller_index];
        int content_item = content_catalogue_content_item_try_and_get_from_file_reference(catalogue, &this->file_reference);
        if (content_item != -1 && ((unsigned char)content_catalogue_content_item_mount(catalogue, content_item, 1))) {
            work.saved_success.value = 0;
            work.saved_complete.value = 0;
            int task = saved_game_files_read(this->controller_index, content_item, &work.film,
                sizeof(work.film), &work.saved_success, &work.saved_complete);
            if (task != -1) {
                internal_async_yield_until_done(&work.saved_complete, simple_yield_function, 0, 0, 0, 0);
                if (work.saved_success.peek() == 1) {
                    work.invalid = false;
                    if (blf_saved_film_copy_to_and_validate(&work.film, options, length_in_ticks, snippet_start_tick, &work.invalid))
                        result = true;
                }
            }
            content_catalogue_content_item_unmount(catalogue, content_item, 1);
        }
    }
    return result;
}

bool c_gui_saved_film_selected_item::get_file_path(char *buffer, long size) const
{
    const s_file_reference *reference = &file_reference;
    file_location_get_full_path((unsigned short)reference->location, reference->path, buffer, size);
    return 1;
}

bool c_gui_saved_film_category_datasource::initialize(long datasource_name)

{
  unsigned char internal_beta;
  
  m_name = datasource_name;
  c_gui_saved_film_category_datasource *ds = this;
  ds->add_category(_string_id_recent_films, _string_id_recent_films_description, _saved_film_category_recent_films, 0);
  if (g_utility_drive_mounted) {
    ds->add_category(_string_id_file_share_owner, _string_id_file_share_owner_description, _saved_film_category_none, 1);
  }
  internal_beta = get_alpha_is_internal_beta();
  if (internal_beta == '\0') {
    ds->add_category(_string_id_film_clip, _string_id_film_clip_description, _saved_film_category_film_clip, 2);
    ds->add_category(_string_id_campaign_film, _string_id_campaign_film_description, _saved_film_category_campaign_film, 2);
  }
  ds->add_category(_string_id_multiplayer_film, _string_id_multiplayer_film_description, _saved_film_category_multiplayer_film, 2);
  internal_beta = get_alpha_is_internal_beta();
  if (internal_beta == '\0') {
    ds->add_category(_string_id_editor_film, _string_id_editor_film_description, _saved_film_category_editor_film, 2);
  }
  return 1;
}

// @address 0x508540 ?get_column_names@c_gui_saved_film_category_datasource@@UAAXQAJPAJ@Z
void c_gui_saved_film_category_datasource::get_column_names(long *const column_names, long *count)
{
    *count = 0;
    column_names[0] = _string_id_category;
    *count = *count + 1;
    column_names[*count] = _string_id_title;
    *count = *count + 1;
    column_names[*count] = _string_id_description;
    *count = *count + 1;
    column_names[*count] = _string_id_special_status;
    *count = *count + 1;
}

void c_gui_saved_film_category_datasource::add_category(long title_id, long description_id, e_saved_film_category category, long mode)
{
    c_static_wchar_string<1024> title;
    c_static_wchar_string<1024> description;
    c_gui_screen_widget *screen = g_window_manager.get_screen_by_screen_index(m_owner_screen_index);
    if (m_saved_film_count < 7 && screen->get_string_by_string_id(title_id, &title) && screen->get_string_by_string_id(description_id, &description))
    {
        title.copy_to(m_saved_films[m_saved_film_count].name, 48);
        description.copy_to(m_saved_films[m_saved_film_count].description, 256);
        m_saved_films[m_saved_film_count].category = category;
        m_saved_films[m_saved_film_count].special_item_type = mode;
        m_saved_film_count++;
    }
}

bool c_gui_saved_film_category_datasource::get_integer_value(long element_handle, long value_name, long *value_address)
{
    bool result = false;
    *value_address = -1;
    if (element_handle >= 0 && element_handle < m_saved_film_count)
    {
        switch (value_name)
        {
        case _saved_film_string_special_status:
            result = true;
            *value_address = m_saved_films[element_handle].special_item_type;
            break;
        case _saved_film_string_image_index:
        {
            result = true;
            long category_mode = m_saved_films[element_handle].special_item_type;
            if (category_mode == 0)
                *value_address = 0;
            else if (category_mode == 1)
                result = *value_address = 1;
            else
                *value_address = m_saved_films[element_handle].category;
            break;
        }
        case _saved_film_string_category:
            result = true;
            *value_address = m_saved_films[element_handle].category;
            break;
        }
    }
    return result;
}

bool c_gui_saved_film_category_datasource::get_text_value(long category_entry_index, long field_id, c_static_wchar_string<1024> *out_string)
{
    bool success = false;
    if (category_entry_index >= 0 && category_entry_index < m_saved_film_count)
    {
        if (field_id != _saved_film_string_title)
        {
            if (field_id == _saved_film_string_description)
            {
                out_string->set(m_saved_films[category_entry_index].description);
                success = true;
            }
        }
        else
        {
            out_string->set(m_saved_films[category_entry_index].name);
            success = true;
        }
    }
    return success;
}

long c_gui_saved_film_category_datasource::get_current_item_count_internal()
{
    return m_saved_film_count;
}

bool c_gui_saved_film_category_datasource::get_string_id_value(long element_handle, long string_id, long *result)
{
    bool found = false;
    if (string_id == _string_id_image_name) {
        *result = _string_id_film_category_image;
        found = true;
    }
    return found;
}

c_gui_saved_film_subitem_datasource::c_gui_saved_film_subitem_datasource(int index,
    int cat) : c_gui_ordered_data(), m_saved_film_count(0),m_category(cat),m_controller_index(index),m_enumeration_complete(false) {}

// 0x4eed78
bool c_gui_saved_film_subitem_datasource::get_integer_value(long element_handle, long value_name, long *value)
{
    bool valid = false;
    *value = -1;
    if (element_handle >= 0 && element_handle < this->m_saved_film_count) {
        switch (value_name) {
        case _saved_film_string_locked:
            *value = this->items[element_handle].get_location() ? -1 : 0;
            valid = true;
            break;
        case _saved_film_string_game_engine_index: {
            const s_ui_saved_game_item_metadata *item = &this->items[element_handle].m_metadata;
            if (item->campaign_id == -1)
                *value = item->game_engine_index;
            else
                *value = -1;
            valid = true;
            break;
        }
        case _saved_film_string_map_id: {
            const s_ui_saved_game_item_metadata *item = &this->items[element_handle].m_metadata;
            *value = item->map_id;
            valid = true;
            break;
        }
        case _saved_film_string_corrupt_file:
            *value = -(this->items[element_handle].get_corrupt() == 0);
            valid = true;
            break;
        case _saved_film_string_item_saved: {
            c_gui_saved_film_selected_item *item = &this->items[element_handle];
            if (item->get_location() == 2) {
                s_ui_saved_game_item_metadata metadata;
                const unsigned __int64 *unique_id = (const unsigned __int64 *)item->get_metadata(&metadata);
                *value = (unsigned char)saved_game_files_does_file_exist(this->m_controller_index, *unique_id);
                valid = true;
            } else {
                *value = 1;
                valid = true;
            }
            break;
        }
        case _saved_film_string_image_index: {
            c_gui_saved_film_selected_item *item = &this->items[element_handle];
            s_ui_saved_game_item_metadata metadata;
            long file_type = ((const s_ui_saved_game_item_metadata *)item->get_metadata(&metadata))->file_type;
            if (file_type != 11) {
                if (file_type == 12) {
                    *value = 1;
                    valid = true;
                }
            } else {
                *value = 0;
                valid = true;
            }
            break;
        }
        case _saved_film_string_map_image_type: {
            c_gui_saved_film_selected_item *item = &this->items[element_handle];
            s_ui_saved_game_item_metadata metadata;
            long file_type = ((const s_ui_saved_game_item_metadata *)item->get_metadata(&metadata))->file_type;
            if (file_type != 11) {
                if (file_type == 12) {
                    *value = 4;
                    valid = true;
                }
            } else {
                *value = 3;
                valid = true;
            }
            break;
        }
        case _saved_film_string_new:
            *value = -(this->items[element_handle].get_is_new() == 0);
            valid = true;
            break;
        }
    }
    return valid;
}

typedef char saved_film_subitem_m_autosave_enumerator_offset[(sizeof(void *) != 4 || ((offsetof(c_gui_saved_film_subitem_datasource, m_autosave_enumerator) == 0x19ba8) )) ? 1 : -1];
typedef char saved_film_screen_queue_offset[(sizeof(void *) != 4 || ((offsetof(c_gui_saved_film_subitem_datasource, m_autosave_enumerator) == 0x19ba8) )) ? 1 : -1];

// @address 0x508a08 ?update@c_gui_saved_film_subitem_datasource@@UAAXXZ
void c_gui_saved_film_subitem_datasource::update()
{
    if (this->m_category == 1) {
        gui_saved_film_subitem_datasource_update_autosave_enumeration(this);
        return;
    }
    gui_saved_film_subitem_datasource_update_content_enumeration(this);
}

// @address 0x508a28 ?get_column_names@c_gui_saved_film_subitem_datasource@@UAAXQAJPAJ@Z
void c_gui_saved_film_subitem_datasource::get_column_names(long *const column_names, long *column_count)
{
    *column_count = 0;
    column_names[(*column_count)++] = _string_id_title;
    column_names[(*column_count)++] = _string_id_description;
    column_names[(*column_count)++] = _string_id_locked;
    column_names[(*column_count)++] = _string_id_game_engine_index;
    column_names[(*column_count)++] = _string_id_map_id;
    column_names[(*column_count)++] = _string_id_item_saved;
    column_names[(*column_count)++] = _string_id_image_name;
    column_names[(*column_count)++] = _string_id_no_hdd;
    column_names[(*column_count)++] = _string_id_no_items;
    column_names[(*column_count)++] = _string_id_item_can_be_saved;
    column_names[(*column_count)++] = _string_id_item_built_in;
    column_names[(*column_count)++] = _string_id_item_options;
}

// 0x4ef070

bool c_gui_saved_film_subitem_datasource::get_text_value(long index, long string_id, c_static_wchar_string<1024> *string)
{
    bool result = false;
    if (index >= 0 && index < this->m_saved_film_count) {
        s_ui_saved_game_item_metadata metadata;
        result = ui_saved_game_item_metadata_get_metadata_text(this->items[index].get_metadata(&metadata), string_id, string);
    }
    return result;
}

// 0x4ef0f8
// @address 0x508f00 ?get_string_id_value@c_gui_saved_film_subitem_datasource@@UAA_NJJPAJ@Z
bool c_gui_saved_film_subitem_datasource::get_string_id_value(long context, long string_id, long *result)
{
    bool found = false;
    if (string_id == _string_id_image_name) {
        *result = _string_id_film_image;
        found = true;
    } else if (string_id == _string_id_no_hdd) {
        *result = _string_id_recent_films_no_hdd;
        found = true;
    } else if (string_id == _string_id_no_items) {
        *result = this->m_category == 1 ? _string_id_recent_films_no_items : _string_id_recent_films_no_items_in_category;
        found = true;
    } else if (string_id == _string_id_item_can_be_saved) {
        *result = _string_id_film_can_be_saved;
        found = true;
    } else if (string_id == _string_id_item_saved) {
        *result = _string_id_film_saved;
        found = true;
    } else if (string_id == _string_id_item_built_in) {
        *result = _string_id_film_built_in;
        found = true;
    } else if (string_id == _string_id_item_options) {
        *result = _string_id_film_options;
        found = true;
    }
    return found;
}

const c_gui_selected_item *c_gui_saved_film_subitem_datasource::get_gui_selected_item(long index) const
{
    const c_gui_saved_film_subitem_datasource *self = this;
    const c_gui_saved_film_selected_item *result = 0;
    if (index >= 0) {
        if (index < self->m_saved_film_count) {
            result = &self->items[index];
        }
    }
    return (const c_gui_selected_item *)result;
}

// @address 0x509058 ?get_current_item_count_internal@c_gui_saved_film_subitem_datasource@@MAAJXZ
long c_gui_saved_film_subitem_datasource::get_current_item_count_internal()
{
    return m_saved_film_count;
}

// 0x4ef3f0
c_gui_saved_film_selected_item &c_gui_saved_film_selected_item::operator=(const c_gui_saved_film_selected_item &other)
{
    m_selection_type = other.m_selection_type;
    m_special_item_type = other.m_special_item_type;
    m_location = other.m_location;
    m_enabled = other.m_enabled;
    m_corrupt = other.m_corrupt;
    m_is_new = other.m_is_new;
    m_metadata = other.m_metadata;
    controller_index = other.controller_index;
    file_reference = other.file_reference;
    m_sort_key = other.m_sort_key;
    m_saved_film_category = other.m_saved_film_category;
    return *this;
}

// @address 0x509440 ?is_busy@c_gui_saved_film_subitem_datasource@@UAA_NXZ
bool c_gui_saved_film_subitem_datasource::is_busy()
{
    return m_enumeration_complete == false;
}


extern "C" {
// @address 0x509458 gui_saved_film_subitem_datasource_film_matches_category
bool gui_saved_film_subitem_datasource_film_matches_category(const c_gui_saved_film_subitem_datasource *screen, const s_saved_game_item_metadata_packed *entry)
{
    switch (screen->m_category) {
    case 1:
        return true;
    case 2:
        return s_saved_game_item_metadata::get_file_type_from_saved_game_type((e_saved_game_file_type)entry->file_type) == _saved_game_file_category_clip;
    case 3:
        return s_saved_game_item_metadata::get_file_type_from_saved_game_type((e_saved_game_file_type)entry->file_type) == _saved_game_file_category_film
            && entry->campaign_id != -1;
    case 5:
        return s_saved_game_item_metadata::get_file_type_from_saved_game_type((e_saved_game_file_type)entry->file_type) == _saved_game_file_category_film
            && entry->campaign_id == -1 && entry->game_engine_index == 5;
    case 4:
    default:
        return s_saved_game_item_metadata::get_file_type_from_saved_game_type((e_saved_game_file_type)entry->file_type) == _saved_game_file_category_film
            && entry->campaign_id == -1 && entry->game_engine_index != 5;
    }
}
}
// 0x4ef490

// @address 0x509298 gui_saved_film_subitem_datasource_update_content_enumeration
extern "C" void gui_saved_film_subitem_datasource_update_content_enumeration(c_gui_saved_film_subitem_datasource *screen)
{
    s_saved_game_item_metadata_packed entry;
    s_file_reference reference;
    if (screen->m_enumeration_complete)
        return;
    c_content_catalogue *catalogue = &content_catalogues().user_catalogues[screen->m_controller_index];
    if (!content_catalogue_has_storage_device(catalogue))
        return;
    if (!(_rotl(catalogue->m_flags.value, 31) & 1))
        return;
    int index = content_catalogue_first_content_item_index(catalogue);
    {
        while (index != -1) {
            if (screen->m_saved_film_count >= 151)
                break;
            if (content_catalogue_content_item_get_saved_game_metadata(catalogue, index, &entry)) {
                if (entry.file_type == 11 || entry.file_type == 12) {
                    if (gui_saved_film_subitem_datasource_film_matches_category(screen, &entry) &&
                        content_catalogue_content_item_get_game_file_reference(catalogue, index,
                            (s_file_reference *)&reference))
                    {
                        long slot = screen->m_saved_film_count++;
                        screen->items[slot] = c_gui_saved_film_selected_item(&entry,
                            static_cast<e_saved_film_category>(screen->m_category), _gui_stored_item_location_saved_game_file,
                            screen->m_controller_index, &reference, 0, content_catalogue_content_item_is_corrupt(catalogue, index),
                            content_catalogue_content_item_is_new(catalogue, index));
                    }
                }
            }
            index = content_catalogue_next_content_item_index(catalogue, index);
        }
    }
    qsort(screen->items, screen->m_saved_film_count, sizeof(c_gui_saved_film_selected_item), (int (*)(const void *, const void *))saved_film_sort_proc);
    screen->m_enumeration_complete = 1;
}

// @address 0x509570 saved_film_sort_proc
extern "C" int saved_film_sort_proc(const c_gui_saved_film_selected_item *item_a, const c_gui_saved_film_selected_item *item_b)
{
    int result;
    s_ui_saved_game_item_metadata metadata_a;
    s_ui_saved_game_item_metadata metadata_b;
    item_a->get_metadata(&metadata_a);
    item_b->get_metadata(&metadata_b);
    unsigned __int64 sort_key_b = item_b->m_sort_key;
    unsigned __int64 sort_key_a = item_a->m_sort_key;
    if (sort_key_a < sort_key_b)
        result = 1;
    else if (sort_key_a > sort_key_b)
        result = -1;
    else if (metadata_a.date > metadata_b.date)
        result = -1;
    else if (metadata_a.date < metadata_b.date)
        result = 1;
    else
        result = wcscmp(item_a->get_title(), item_b->get_title());
    return result;
}

// @address 0x509068 gui_saved_film_subitem_datasource_update_autosave_enumeration
extern "C" void gui_saved_film_subitem_datasource_update_autosave_enumeration(c_gui_saved_film_subitem_datasource *screen)
{
    if (!screen->m_enumeration_complete)
    {
        s_saved_film_scratch scratch;
        s_saved_game_queue *queue = &screen->m_autosave_enumerator.queue;
        for (;;)
        {
            long write_count = queue->m_enumerated_file_count.value;
            __lwsync();
            long read_count = queue->m_dequeued_item_count.value;
            __lwsync();
            bool has_items = write_count > read_count;
            if (!has_items || !autosave_queue_enumerator_dequeue_item(queue, &scratch.item))
                break;
            if (scratch.item.state == 1 &&
                gui_saved_film_subitem_datasource_film_matches_category(screen, &scratch.item.metadata))
            {
                if (screen->m_saved_film_count < 151)
                {
                    long slot = screen->m_saved_film_count++;
                    screen->items[slot] = c_gui_saved_film_selected_item(&scratch.item.metadata,
                        static_cast<e_saved_film_category>(screen->m_category), _gui_stored_item_location_autosave_queue,
                        screen->m_controller_index, &scratch.item.file, 0, false, false);
                }
            }
        }
        qsort(screen->items, screen->m_saved_film_count, sizeof(c_gui_saved_film_selected_item), (int (*)(const void *, const void *))saved_film_sort_proc);
        bool busy = queue->m_state.peek() != 0 && queue->m_state.peek() != 3;
        if (!busy)
        {
            long write_count = queue->m_enumerated_file_count.value;
            __lwsync();
            long read_count = queue->m_dequeued_item_count.value;
            __lwsync();
bool has_more = write_count > read_count;
if (!has_more)
                screen->m_enumeration_complete = 1;
        }
    }
}

typedef char saved_film_workspace_completion_offset[(offsetof(s_saved_film_workspace, saved_complete) == 4) ? 1 : -1];

typedef char saved_film_item_metadata_offset[(sizeof(void *) != 4 || ((offsetof(c_gui_saved_film_selected_item, m_metadata) == 0x18))) ? 1 : -1];
typedef char saved_film_item_file_offset[(sizeof(void *) != 4 || (offsetof(c_gui_saved_film_selected_item, file_reference) == 0x194)) ? 1 : -1];
typedef char saved_film_category_special_item_type_offset[(offsetof(s_film_category, special_item_type) == 0x264) ? 1 : -1];

typedef char saved_film_m_autosave_enumerator_offset[(sizeof(void *) != 4 || (offsetof(c_gui_saved_film_subitem_datasource, m_autosave_enumerator) == 0x19ba8)) ? 1 : -1];
typedef char saved_film_item_size[(sizeof(void *) != 4 || ((sizeof(c_gui_saved_film_selected_item) == 0x2b8))) ? 1 : -1];
typedef char saved_film_async_find_data_offset[(sizeof(void *) != 4 || ((offsetof(s_saved_game_queue, m_find_file_data) == 0x3680))) ? 1 : -1];
typedef char saved_film_async_task_offset[(sizeof(void *) != 4 || ((offsetof(s_saved_game_queue, thread_id) == 0x3a08))) ? 1 : -1];
typedef char saved_film_async_done_offset[(sizeof(void *) != 4 || ((offsetof(s_saved_game_queue, done) == 0x3a0c))) ? 1 : -1];
typedef char saved_film_async_m_async_cancelled_offset[(sizeof(void *) != 4 || ((offsetof(s_saved_game_queue, m_async_cancelled) == 0x3a10))) ? 1 : -1];
