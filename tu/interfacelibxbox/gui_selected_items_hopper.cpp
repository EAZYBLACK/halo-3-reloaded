// interfacelibxbox/gui_selected_items_hopper.obj: from the records 0x4f3520 0x4f35a0 0x4f3670 0x4f3678 0x4f36e8 0x4f3758 0x4f3780 0x4f3928 0x4f3968 0x4f39b8 0x4f3a88 0x4f3ab0
// @flags /TP /O2 /Oc
#include "memory/static_arrays.h"
#include <new>
// @address 0x50d3e8 ??0c_gui_hopper_selected_item@@QAA@XZ
// @address 0x1c3400 ?get_file_path@c_gui_simple_selected_item@@UBA_NPADJ@Z
// @address 0x50d468 ?initialize@c_gui_hopper_category_datasource@@UAA_NJ@Z
// @address 0x50d538 ?get_current_item_count_internal@c_gui_hopper_category_datasource@@MAAJXZ
// @address 0x50d540 ?get_text_value@c_gui_hopper_category_datasource@@UAA_NJJPAV?$c_static_wchar_string@$0EAA@@@@Z
// @address 0x50d5b0 ?get_integer_value@c_gui_hopper_category_datasource@@UAA_NJJPAJ@Z
// @address 0x50d620 ?get_string_id_value@c_gui_hopper_category_datasource@@UAA_NJJPAJ@Z
// @address 0x50d648 ?initialize@c_gui_hopper_subitem_selectable_item_datasource@@UAA_NJW4e_hopper_category_id@@@Z
// @address 0x50d7f0 ?get_current_item_count_internal@c_gui_hopper_subitem_selectable_item_datasource@@MAAJXZ
// @address 0x50d7f8 ?get_integer_value@c_gui_hopper_subitem_selectable_item_datasource@@UAA_NJJPAJ@Z
// @address 0x50d918 ?get_string_id_value@c_gui_hopper_subitem_selectable_item_datasource@@UAA_NJJPAJ@Z
// @address 0x50d940 ?get_gui_selected_item@c_gui_hopper_subitem_selectable_item_datasource@@UBAPBVc_gui_selected_item@@J@Z
// @address 0x1cfd40 ?set@?$c_static_wchar_string@$0EAA@@@QAAXPB_W@Z
#include <string.h>
#include <ppcintrinsics.h>
#include <math.h>
#include <stdlib.h>
#include "text/unicode.h"
#include "game/multiplayer_game_hopper.h"
#include "interface/user_interface_matchmaking.h"
#include "interface/gui_selected_items_hopper.h"
#include "interface/gui_data.h"
#include <stddef.h>
#include "interface/utf8_types.h"
#include "interface/hopper_category_id_types.h"
#include "tag_files/string_ids.h"

__forceinline bool gui_selected_items_hopper_get_hopper_description(unsigned short hopper_identifier, unsigned short *description)
{
    bool result = false;
    const utf8 *source = multiplayer_game_hopper_get_description(hopper_identifier);
    if (source)
    {
        ::utf8_string_to_wchar_string((utf8 const *)(const unsigned char *)source, (wchar_t *)(description), 256, (long *)(0));
        result = true;
    }
    return result;
}

c_gui_hopper_selected_item::c_gui_hopper_selected_item() :
    c_gui_simple_selected_item(_gui_selection_type_none, L"", L"", c_gui_selected_item::_special_item_type_none,
        _gui_stored_item_location_none, 0, 0)
{
    memset(&m_information, 0, sizeof(m_information));
}

bool c_gui_hopper_category_datasource::initialize(long name)
{
    long category_ids[14];
    m_name = name;
    int category_count = user_interface_matchmaking_get_category_ids(category_ids);
    m_hopper_category_count = 0;
    if (category_count > 0)
    {
        long *category_id_cursor = category_ids;
        unsigned int categories_remaining = category_count;
        do
        {
            int category_id = *category_id_cursor;
            if (user_interface_matchmaking_get_category_name(category_id, m_hopper_categories[m_hopper_category_count].name) &&
                user_interface_matchmaking_get_category_description(category_id, m_hopper_categories[m_hopper_category_count].description))
            {
                m_hopper_categories[m_hopper_category_count].category_id = category_id;
                int category_value = user_interface_matchmaking_get_category_image_index(category_id);
                m_hopper_categories[m_hopper_category_count].category_image_index = category_value;
                m_hopper_category_count++;
            }
            categories_remaining--;
            category_id_cursor++;
        } while (categories_remaining != 0);
    }
    return true;
}

long c_gui_hopper_category_datasource::get_current_item_count_internal()
{
    return m_hopper_category_count;
}

bool c_gui_hopper_category_datasource::get_text_value(long element_handle, long value_name, c_static_wchar_string<1024> *buffer)
{
    bool succeeded = false;
    if (element_handle >= 0 && element_handle < m_hopper_category_count &&
        (value_name == _string_id_global__title || value_name == _string_id_global__description))
    {
        const unsigned short *field_text = value_name != _string_id_global__title ?
            m_hopper_categories[element_handle].description : m_hopper_categories[element_handle].name;
        buffer->set((const wchar_t *)field_text);
        succeeded = true;
    }
    return succeeded;
}

bool c_gui_hopper_category_datasource::get_integer_value(long element_handle, long value_name, long *value)
{
    bool result = false;
    *value = -1;
    if (element_handle >= 0 && element_handle < m_hopper_category_count)
    {
        if (value_name != _string_id_global__category)
        {
            if (value_name == _string_id_gui__image_index)
            {
                *value = m_hopper_categories[element_handle].category_image_index;
                result = true;
            }
        }
        else
        {
            *value = m_hopper_categories[element_handle].category_id;
            result = true;
        }
    }
    return result;
}

bool c_gui_hopper_category_datasource::get_string_id_value(long element_handle, long value_name, long *value)
{
    bool found = false;
    if (value_name == _string_id_gui__image_name) {
        *value = _string_id_gui__hopper_category_image;
        found = true;
    }
    return found;
}

bool c_gui_hopper_subitem_selectable_item_datasource::initialize(long name, e_hopper_category_id hopper_category_id)
{
    m_name = name;
    m_hopper_count = 0;
    if ((int)hopper_category_id != -1) {
        unsigned short hopper_ids[32];
        long hopper_count = ::user_interface_matchmaking_get_hopper_ids((e_hopper_category_id)(long)hopper_category_id, (unsigned short *)(hopper_ids));
        m_hopper_count = 0;
        for (long index = 0; index < hopper_count; index++) {
            s_hopper_information information;
            if (!::user_interface_matchmaking_get_hopper_information(hopper_ids[index], &information)) continue;
            if (!information.is_visible) continue;
            unsigned short description[256];
            const wchar_t *text = L" ";
            if (gui_selected_items_hopper_get_hopper_description(information.hopper_identifier, description))
                text = (const wchar_t *)description;
            c_gui_hopper_selected_item item((const wchar_t *)information.name, text, &information);
            m_hoppers[m_hopper_count] = item;
            m_hoppers[m_hopper_count].set_enabled(information.is_visible && information.is_playable);
            m_hopper_count = m_hopper_count + 1;
        }
    }
    return true;
}

long c_gui_hopper_subitem_selectable_item_datasource::get_current_item_count_internal()
{
    return m_hopper_count;
}

bool c_gui_hopper_subitem_selectable_item_datasource::get_integer_value(long element_handle, long value_name, long *value)
{
    bool result = false;
    *value = -1;
    if (element_handle >= 0 && element_handle < m_hopper_count && value_name == _string_id_gui__image_index)
    {
        *value = m_hoppers[element_handle].m_information.image_index;
        result = true;
    }
    return result;
}

extern "C" bool user_interface_matchmaking_get_cached_hopper_population(unsigned short hopper_id, long *out_population);

static long append_unsigned_decimal_wchar(unsigned long value, wchar_t *out, long pos, long cap)
{
    wchar_t digits[16];
    long count = 0;
    do
    {
        digits[count++] = (wchar_t)(L'0' + (value % 10));
        value /= 10;
    } while (value != 0 && count < (long)(sizeof(digits) / sizeof(digits[0])));
    while (count > 0 && pos + 1 < cap)
        out[pos++] = digits[--count];
    return pos;
}

static bool format_compact_hopper_population(long population, wchar_t *out, long cap)
{
    if (population < 0 || !out || cap < 8)
        return false;
    long pos = 0;
    unsigned long value = (unsigned long)population;
    if (value < 1000)
    {
        pos = append_unsigned_decimal_wchar(value, out, pos, cap);
    }
    else if (value < 10000)
    {
        unsigned long whole = value / 1000;
        unsigned long tenths = (value % 1000) / 100;
        pos = append_unsigned_decimal_wchar(whole, out, pos, cap);
        if (tenths != 0 && pos + 2 < cap)
        {
            out[pos++] = L'.';
            out[pos++] = (wchar_t)(L'0' + tenths);
        }
        if (pos + 1 < cap)
            out[pos++] = L'k';
    }
    else if (value < 1000000)
    {
        unsigned long whole = value / 1000;
        pos = append_unsigned_decimal_wchar(whole, out, pos, cap);
        if (pos + 1 < cap)
            out[pos++] = L'k';
    }
    else if (value < 10000000)
    {
        unsigned long whole = value / 1000000;
        unsigned long tenths = (value % 1000000) / 100000;
        pos = append_unsigned_decimal_wchar(whole, out, pos, cap);
        if (tenths != 0 && pos + 2 < cap)
        {
            out[pos++] = L'.';
            out[pos++] = (wchar_t)(L'0' + tenths);
        }
        if (pos + 1 < cap)
            out[pos++] = L'm';
    }
    else
    {
        unsigned long whole = value / 1000000;
        pos = append_unsigned_decimal_wchar(whole, out, pos, cap);
        if (pos + 1 < cap)
            out[pos++] = L'm';
    }
    out[pos] = 0;
    return pos > 0;
}

bool c_gui_hopper_subitem_selectable_item_datasource::get_text_value(long element_handle, long value_name, c_static_wchar_string<1024> *buffer)
{
    bool found = false;
    if (element_handle >= 0 && element_handle < m_hopper_count)
    {
        switch (value_name)
        {
        case _string_id_global__title:
            buffer->set(m_hoppers[element_handle].get_title());
            {
                const s_hopper_information *info = m_hoppers[element_handle].get_hopper_information();
                long population = -1;
                if (info && user_interface_matchmaking_get_cached_hopper_population(info->hopper_identifier, &population) && population >= 0)
                {
                    wchar_t pop_text[32];
                    if (format_compact_hopper_population(population, pop_text, (long)(sizeof(pop_text) / sizeof(pop_text[0]))))
                    {
                        wchar_t split_marker[2] = { (wchar_t)0xE406, 0 };
                        buffer->append(split_marker);
                        buffer->append(pop_text);
                    }
                }
            }
            found = true;
            break;
        case _string_id_global__description:
            unsigned short description[256];
            if (gui_selected_items_hopper_get_hopper_description(m_hoppers[element_handle].get_hopper_information()->hopper_identifier, description))
            {
                buffer->set((const wchar_t *)description);
            }
            else
            {
                buffer->set(L" ");
            }
            found = true;
            break;
        }
    }
    return found;
}

bool c_gui_hopper_subitem_selectable_item_datasource::get_string_id_value(long element_handle, long value_name, long *value)
{
    bool found = false;
    if (value_name == _string_id_gui__image_name) {
        *value = _string_id_gui__hopper_image;
        found = true;
    }
    return found;
}

const c_gui_selected_item * c_gui_hopper_subitem_selectable_item_datasource::get_gui_selected_item(long element_handle) const
{
    const c_gui_selected_item *result = 0;
    if (element_handle >= 0 && element_handle < m_hopper_count)
        result = &m_hoppers[element_handle];
    return result;
}

// @address 0x50a118 ?get_column_names@c_gui_hopper_category_datasource@@UAAXQAJPAJ@Z
void c_gui_hopper_category_datasource::get_column_names(long *const column_names, long *column_count)
{
    *column_count = 0;
    column_names[0] = _string_id_global__category;
    column_names[++*column_count] = _string_id_global__title;
    column_names[++*column_count] = _string_id_global__description;
    ++*column_count;
}
