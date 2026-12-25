#ifndef INTERFACE_GUI_PROPERTY_VALUE_DATASOURCE_H
#define INTERFACE_GUI_PROPERTY_VALUE_DATASOURCE_H

#include "interface/gui_data.h"
#include "memory/static_arrays.h"
#include <stddef.h>

struct s_property_integer_string_id_pair { long string_id; long string_id_value; };
struct c_gui_property_value_datasource : c_gui_ordered_data {
    __forceinline c_gui_property_value_datasource(long name) : m_property(name), number_of_possible_options(0) {}
    virtual bool initialize(long name);
    virtual void get_column_names(long *const column_names, long *column_count);
    virtual bool get_integer_value(long element_handle, long value_name, long *value);
    virtual bool get_element(long element_handle, void *element, long element_size);
    virtual bool get_text_value(long element_handle, long value_name, c_static_wchar_string<1024> *buffer);
    virtual bool get_string_id_value(long element_handle, long value_name, long *value);
    s_property_integer_string_id_pair m_possible_options[32];
    long m_property;
    long number_of_possible_options;
    bool use_real_mode;
    float range_min;
    float range_max;
protected:
    virtual long get_current_item_count_internal();
};

typedef char gui_property_value_range_min_offset[(sizeof(void *) != 4 || offsetof(c_gui_property_value_datasource, range_min) == 0x218) ? 1 : -1];
typedef char gui_property_value_size[(sizeof(void *) != 4 || sizeof(c_gui_property_value_datasource) == 0x220) ? 1 : -1];

#endif
