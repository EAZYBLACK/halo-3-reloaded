#ifndef INTERFACE_SERVICE_RECORD_PANE_H
#define INTERFACE_SERVICE_RECORD_PANE_H

#include "cseries/cseries.h"
#include "interface/gui_data.h"
#include "interface/gui_screens/start_menu/start_menu_pane_screen_widget.h"
#include "tag_files/string_ids.h"

class c_gui_start_menu_hq_service_record_pane : public c_start_menu_pane_screen_widget
{
public:
    __forceinline c_gui_start_menu_hq_service_record_pane(long name) : c_start_menu_pane_screen_widget(name)
    {
        m_appearance_camera_zoom = 0.0f;
        m_appearance_camera_yaw = 0.0f;
        m_automatic_button_key = NONE;
    }
    virtual void initialize();
    virtual void update(unsigned long current_milliseconds);
    virtual void update_render_state(unsigned long current_milliseconds);
    virtual void initialize_datasource();
    virtual bool handle_list_item_chosen(const c_controller_input_message *message, long list_name,
        c_gui_list_item_widget *list_item_widget, c_gui_data *datasource);
    virtual bool handle_controller_input_message(const c_controller_input_message *message);
    virtual bool try_and_get_render_data_emblem_info(c_gui_widget *bitmap_widget, s_emblem_info *emblem_info);
    using c_start_menu_pane_screen_widget::get_owner_xuid;

protected:
    virtual bool controller_event_should_go_to_parent(const c_controller_input_message *) { return false; }
};
typedef char gui_start_menu_hq_service_record_pane_size[
    (sizeof(void *) != 4 || sizeof(c_gui_start_menu_hq_service_record_pane) == 0x1b08) ? 1 : -1];

// The pane's insignia_data datasource: one sub-datasource and its selected element per insignia column.
// Each element handle is a column index; values come from that column's selected element.
class c_gui_start_menu_hq_service_record_insignia_datasource : public c_gui_ordered_data
{
public:
    __forceinline c_gui_start_menu_hq_service_record_insignia_datasource(c_gui_data *insignia_training_data, c_gui_data *insignia_spartan_data, c_gui_data *insignia_officer_data, c_gui_data *insignia_campaign_data)
    {
        m_insignia_data[0] = insignia_training_data;
        m_insignia_data[1] = insignia_spartan_data;
        m_insignia_data[2] = insignia_officer_data;
        m_insignia_data[3] = insignia_campaign_data;
        for (long i = 0; i < 4; ++i)
            m_insignia_index[i] = -1;
    }

    virtual void get_column_names(long *const column_names, long *column_count);
    virtual bool get_integer_value(long element_handle, long value_name, long *value);
    virtual bool get_string_id_value(long element_handle, long value_name, long *value);

    void set_sub_value(long element_handle, long sub_value);

    __forceinline long get_image_id(long element_handle)
    {
        long result = -1;
        if (VALID_INDEX(element_handle, 4))
            result = m_insignia_data[element_handle]->get_name();
        return result;
    }
    __forceinline bool get_insignia_enabled(long element_handle)
    {
        bool result = false;
        if (VALID_INDEX(element_handle, 4))
        {
            long sprite_index;
            result = get_integer_value(element_handle, _string_id_global__image, &sprite_index);
        }
        return result;
    }
    __forceinline bool get_image_visible(long image_id, long element_handle)
    {
        bool result = false;
        if (VALID_INDEX(element_handle, 4))
            result = image_id == m_insignia_data[element_handle]->get_name();
        return result;
    }

protected:
    virtual long get_current_item_count_internal() { return 4; }

public:
    long m_category;
    c_gui_data *m_insignia_data[4];
    long m_insignia_index[4];
};

#endif
