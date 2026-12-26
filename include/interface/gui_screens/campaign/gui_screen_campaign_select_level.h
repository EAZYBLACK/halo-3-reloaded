#ifndef INTERFACE_GUI_SCREENS_CAMPAIGN_GUI_SCREEN_CAMPAIGN_SELECT_LEVEL_H
#define INTERFACE_GUI_SCREENS_CAMPAIGN_GUI_SCREEN_CAMPAIGN_SELECT_LEVEL_H

// Functions defined in tu/interfacelibxbox/gui_screen_campaign_select_level.cpp.

#include "interface/c_gui_screen_widget.h"

// values of c_gui_screen_campaign_select_level::m_campaign_setup_mode
enum e_gui_campaign_level_setup_mode
{
    _campaign_level_setup_mode_replay_level = 0,
    _campaign_level_setup_mode_lobby
};

class c_gui_screen_campaign_select_level : public c_gui_screen_widget
{
public:
    __forceinline c_gui_screen_campaign_select_level(long name) :
        c_gui_screen_widget(name), m_campaign_setup_mode(_campaign_level_setup_mode_replay_level), m_campaign_id(-1)
    {
        m_map_id = -1;
    }
    virtual void post_initialize();
    virtual bool handle_list_item_chosen(const c_controller_input_message *message, long list_name,
        c_gui_list_item_widget *list_item_widget, c_gui_data *datasource);
    virtual void initialize_datasource();
    virtual bool handle_dialog_result(const c_dialog_result_message *message);
    virtual void update(unsigned long);
    virtual c_gui_bitmap_widget *create_bitmap_widget(const s_runtime_bitmap_widget_definition *definition);
    unsigned long m_campaign_setup_mode;
    long m_campaign_id, m_map_id;
};

extern "C" void gui_screen_campaign_select_level_level_chosen_immediate(c_gui_screen_campaign_select_level *screen, long controller_index);

#endif // INTERFACE_GUI_SCREENS_CAMPAIGN_GUI_SCREEN_CAMPAIGN_SELECT_LEVEL_H
