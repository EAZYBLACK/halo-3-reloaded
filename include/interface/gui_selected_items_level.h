#ifndef INTERFACE_GUI_SELECTED_ITEMS_LEVEL_H
#define INTERFACE_GUI_SELECTED_ITEMS_LEVEL_H

#include "interface/gui_data.h"
#include "interface/gui_simple_selected_item.h"
#include "game/game_types.h"

class c_gui_level_selected_item : public c_gui_simple_selected_item
{
public:
    __forceinline long get_special_item_type() const { return m_special_item_type; }
    __forceinline long get_sort_key() const { return m_campaign_id; }
    __forceinline e_map_id get_map_id() const { return m_map_id; }
    __forceinline c_gui_level_selected_item() :
        c_gui_simple_selected_item(_gui_selection_type_none, L"", L"",
            c_gui_selected_item::_special_item_type_none, _gui_stored_item_location_none, 0, 0)
    {
        m_campaign_id = -1;
        m_map_id = _map_id_none;
        m_level_is_locked = 0;
        m_insertion_point = 0;
    }
    __forceinline c_gui_level_selected_item(const c_gui_level_selected_item &other) :
        c_gui_simple_selected_item(other)
    {
        m_campaign_id = other.m_campaign_id;
        m_map_id = other.m_map_id;
        m_level_is_locked = other.m_level_is_locked;
        m_insertion_point = other.m_insertion_point;
    }
    c_gui_level_selected_item(const wchar_t *name, const wchar_t *description, long campaign_id, e_map_id map_id, unsigned char locked, long special_type);
    c_gui_level_selected_item &operator=(const c_gui_level_selected_item &other);
    friend class c_gui_level_subitem_selectable_item_datasource;
    friend class c_gui_level_category_datasource;
public:
    long m_campaign_id;
    e_map_id m_map_id;
    union
    {
        unsigned char m_level_is_locked;
        bool m_locked;
    };
    unsigned short m_insertion_point;
};

typedef char gui_level_selected_item_size[(sizeof(void *) != 4 || ((sizeof(c_gui_level_selected_item) == 0x1a0))) ? 1 : -1];

class c_gui_level_subitem_selectable_item_datasource : public c_gui_ordered_data
{
public:
    struct s_level
    {
        wchar_t name[48];
        c_gui_level_selected_item item;
        __forceinline s_level() {}
    };
    c_gui_level_subitem_selectable_item_datasource();
    // Initializes the level entries for the given controller, name, and campaign.
    virtual bool initialize(long controller_index, long name, long campaign_id);
    virtual void get_column_names(long *const column_names, long *column_count);
    virtual bool get_string_id_value(long element_handle, long value_name, long *value);
    virtual bool get_integer_value(long element_handle, long value_name, long *value);
    virtual const c_gui_selected_item *get_gui_selected_item(long element_handle) const;
protected:
    virtual long get_current_item_count_internal();
public:
    virtual bool get_text_value(long element_handle, long value_name, c_static_wchar_string<1024> *buffer);
public:
    s_level m_levels[64];    // 512 bytes each
    long m_level_count;
};
typedef char gui_level_list_entry_size[(sizeof(void *) != 4 || ((sizeof(c_gui_level_subitem_selectable_item_datasource::s_level) == 0x200))) ? 1 : -1];

class c_gui_level_category_datasource : public c_gui_ordered_data
{
public:
    c_gui_level_category_datasource();
    virtual void get_column_names(long *const column_names, long *column_count);
    virtual bool get_text_value(long element_handle, long value_name, c_static_wchar_string<1024> *buffer);
    virtual bool get_integer_value(long element_handle, long value_name, long *value);
    virtual bool initialize(long name);
protected:
    virtual long get_current_item_count_internal();
    c_gui_level_selected_item m_levels[64];
    long m_level_count;
};


// Functions defined in tu/interfacelibxbox/gui_selected_items_level.cpp.

class c_gui_level_subitem_selectable_item_datasource;
class c_gui_level_selected_item;

extern "C" int __cdecl level_selected_item_sort_proc(const void *element_a, const void *element_b);

#endif // INTERFACE_GUI_SELECTED_ITEMS_LEVEL_H
