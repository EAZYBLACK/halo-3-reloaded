// interfacelibxbox/gui_selected_items_difficulty.obj: from the records 0x2219b0 0x221ab8 0x221ac0 0x221b20 0x221b28 0x221b30 0x221b38 0x4e9020 0x4eb608 0x4eb6c0 0x4eb750 0x4eb758 0x4eb848 0x4eb8b8 0x4eb910 0x4eb9a8 0x4eb9d0
// @flags /TP /O2 /Oc
#include <stddef.h>
#include "cseries/cseries.h"
#include "game/game_types.h"
#include "interface/gui_data.h"
#include "interface/gui_roster_data.h"
#include "interface/user_interface_networking_externs.h"
#include "memory/static_arrays.h"
#include "interface/gui_selected_items.h"
#include "interface/gui_simple_selected_item.h"
#include "interface/gui_selected_items_difficulty.h"
#include "tag_files/string_ids.h"
// @address 0x505650 ?get_column_names@c_gui_difficulty_category_datasource@@UAAXQAJPAJ@Z
// @address 0x5056c0 ?get_integer_value@c_gui_difficulty_category_datasource@@UAA_NJJPAJ@Z
// @address 0x5057b0 ?get_string_id_value@c_gui_difficulty_category_datasource@@UAA_NJJPAJ@Z
// @address 0x505410 ?find_title_and_description@c_gui_difficulty_selected_item@@SA_NW4e_campaign_difficulty_level@@PAV?$c_static_wchar_string@$0EAA@@@1@Z


typedef char difficulty_item_size[(sizeof(void *) != 4 || (sizeof(c_gui_difficulty_selected_item) == 0x198)) ? 1 : -1];
typedef char difficulty_item_value_offset[(sizeof(void *) != 4 || (offsetof(c_gui_difficulty_selected_item, m_difficulty) == 0x190)) ? 1 : -1];
typedef char difficulty_items_offset[(sizeof(void *) != 4 || (offsetof(c_gui_difficulty_category_datasource, m_difficulties) == 0x110)) ? 1 : -1];
typedef char difficulty_item_count_offset[(sizeof(void *) != 4 || (offsetof(c_gui_difficulty_category_datasource, m_difficulty_count) == 0x770)) ? 1 : -1];

struct s_gui_selected_item_file_info
{
    long valid;
    long size;
};

// @address 0x2324f8 ?get_location@c_gui_simple_selected_item@@UBA?AW4e_gui_selected_item_location@@XZ
e_gui_selected_item_location c_gui_simple_selected_item::get_location() const
{
    return m_location;
}

// @address 0x232600 ?get_title@c_gui_simple_selected_item@@UBAPB_WXZ
const wchar_t *c_gui_simple_selected_item::get_title() const
{
    return m_metadata.display_name;
}

// @address 0x232608 ?get_description@c_gui_simple_selected_item@@UBAPB_WXZ
const wchar_t *c_gui_simple_selected_item::get_description() const
{
    return m_metadata.description;
}

// @address 0x2324e0 ?is_valid@c_gui_simple_selected_item@@UBA_NXZ
bool c_gui_simple_selected_item::is_valid() const
{
    return m_selection_type != _gui_selection_type_none;
}

// @address 0x232668 ?get_is_new@c_gui_simple_selected_item@@UBA_NXZ
bool c_gui_simple_selected_item::get_enabled() const
{
    return m_enabled;
}

// @address 0x232670 ?get_is_new@c_gui_simple_selected_item@@UBA_NXZ
bool c_gui_simple_selected_item::get_corrupt() const
{
    return m_corrupt;
}

// @address 0x232678 ?get_is_new@c_gui_simple_selected_item@@UBA_NXZ
bool c_gui_simple_selected_item::get_is_new() const
{
    return m_is_new;
}

// @address 0x232680 gui_selected_item_get_file_info
extern "C" void gui_selected_item_get_file_info(void *item, long type, s_gui_selected_item_file_info *info)
{
    (void)item;
    if (type == 1)
    {
        info->valid = 1;
        info->size = 0x96000;
        return;
    }
    info->size = 0;
    info->valid = 0;
}

// @address 0x502ca0 ?get_current_item_count_internal@c_gui_roster_data@@MAAJXZ
long c_gui_roster_data::get_current_item_count_internal()
{
    return m_player_count;
}

bool c_gui_difficulty_selected_item::find_title_and_description(
    e_campaign_difficulty_level difficulty, c_static_wchar_string<1024> *title, c_static_wchar_string<1024> *description)
{
    bool found = false;
    long title_id = NONE;
    long description_id = NONE;
    switch (difficulty) {
    case _campaign_difficulty_level_easy: title_id = _string_id_global__easy; description_id = _string_id_gui__easy_description; break;
    case _campaign_difficulty_level_normal: title_id = _string_id_global__normal; description_id = _string_id_gui__normal_description; break;
    case _campaign_difficulty_level_hard: title_id = _string_id_global__heroic; description_id = _string_id_gui__heroic_description; break;
    case _campaign_difficulty_level_impossible: title_id = _string_id_global__legendary; description_id = _string_id_gui__legendary_description; break;
    }
    if (title_id != NONE && description_id != NONE) {
        user_interface_global_string_get(title_id, (unsigned short *)title);
        user_interface_global_string_get(description_id, (unsigned short *)description);
        found = true;
    }
    return found;
}

// @address 0x57450 ??_7c_gui_difficulty_category_datasource@@6B@
// @address 0x57c0c ??_7c_gui_difficulty_selected_item@@6B@
// @address 0x5040a8 ??_Gc_gui_difficulty_category_datasource@@UAAPAXI@Z
// @address 0x5040a8 ??_Ec_gui_difficulty_category_datasource@@UAAPAXI@Z

// @address 0x5054c8 ??0c_gui_difficulty_category_datasource@@QAA@XZ
c_gui_difficulty_category_datasource::c_gui_difficulty_category_datasource()
{
    m_difficulty_count = 0;
}

long c_gui_difficulty_category_datasource::get_current_item_count_internal()
{
    return m_difficulty_count;
}

// @address 0x505560 ?initialize@c_gui_difficulty_category_datasource@@UAA_NJ@Z
bool c_gui_difficulty_category_datasource::initialize(long name)
{
    c_static_wchar_string<1024> difficulty_title;
    c_static_wchar_string<1024> difficulty_description;
    long difficulty = _campaign_difficulty_level_easy;
    m_name = name;
    m_difficulty_count = 0;
    do
    {
        if ((unsigned char)c_gui_difficulty_selected_item::find_title_and_description((e_campaign_difficulty_level)difficulty,
                &difficulty_title, &difficulty_description))
        {
            long index = m_difficulty_count;
            m_difficulty_count = index + 1;
            m_difficulties[index] = c_gui_difficulty_selected_item(difficulty_title.get_string(),
                difficulty_description.get_string(), static_cast<e_campaign_difficulty_level>(difficulty),
                c_gui_selected_item::_special_item_type_none);
        }
        difficulty = difficulty + 1;
    } while (difficulty < k_campaign_difficulty_levels_count);
    return 1;
}

void c_gui_difficulty_category_datasource::get_column_names(long *const column_names, long *column_count)
{
    *column_count = 0;
    column_names[*column_count] = _string_id_global__category;
    ++*column_count;
    column_names[*column_count] = _string_id_global__title;
    ++*column_count;
    column_names[*column_count] = _string_id_global__description;
    ++*column_count;
    column_names[*column_count] = _string_id_gui__image_index;
    ++*column_count;
}

bool c_gui_difficulty_category_datasource::get_integer_value(long element_handle, long value_name, long *value)
{
    bool result = false;
    *value = NONE;
    if (element_handle >= 0 && element_handle < m_difficulty_count)
    {
        if (value_name != _string_id_global__category)
        {
            if (value_name == _string_id_gui__image_index)
            {
                *value = m_difficulties[element_handle].get_difficulty();
                result = true;
            }
        }
        else
        {
            *value = m_difficulties[element_handle].get_difficulty();
            result = true;
        }
    }
    return result;
}

bool c_gui_difficulty_category_datasource::get_text_value(long element_handle, long value_name, c_static_wchar_string<1024> *buffer)
{
    bool found = false;
    if (element_handle >= 0 && element_handle < m_difficulty_count)
    {
        switch (value_name)
        {
        case _string_id_global__title:
            buffer->set(m_difficulties[element_handle].get_title());
            found = true;
            break;
        case _string_id_global__description:
            buffer->set(m_difficulties[element_handle].get_description());
            found = true;
            break;
        }
    }
    return found;
}

bool c_gui_difficulty_category_datasource::get_string_id_value(long element_handle, long value_name, long *value)
{
    bool found = false;
    if (value_name == _string_id_gui__image_name) {
        *value = _string_id_gui__difficulty_image;
        found = true;
    }
    return found;
}

const c_gui_selected_item *c_gui_difficulty_category_datasource::get_gui_selected_item(long element_handle) const
{
    return &m_difficulties[element_handle];
}
