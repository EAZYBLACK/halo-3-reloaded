#ifndef INTERFACE_GUI_SCREENS_PLAYER_SELECT_GUI_PLAYER_SELECT_SCREEN_WIDGET_H
#define INTERFACE_GUI_SCREENS_PLAYER_SELECT_GUI_PLAYER_SELECT_SCREEN_WIDGET_H

#include "cseries/cseries_unicode.h"
#include "interface/gui_data.h"
#include "interface/c_gui_screen_widget.h"
#include "game/player_configuration.h"
#include "game/player_types.h"

#include "shell/shell.h"
#include "tag_files/string_ids.h"

// Functions defined in tu/interfacelibxbox/gui_player_select_screen_widget.cpp.

class c_controller_input_message;
class c_game_results;
class c_gui_list_item_widget;
class c_gui_ordered_data;
class c_gui_screen_widget;
struct s_player_identifier;
struct s_player_configuration;
class c_player_select_actions_datasource;

class c_player_select_medals_datasource : public c_gui_ordered_data
{
public:
    c_player_select_medals_datasource() : m_medal_count(0) {}
    virtual long get_current_item_count_internal();
    virtual void get_column_names(long *const column_names, long *column_count);
    virtual bool get_integer_value(long element_handle, long value_name, long *out_value);
    virtual bool get_string_id_value(long element_handle, long value_name, long *out_value);

    struct s_medal_results
    {
        short medal_type;
        short medal_count;
    };
    s_medal_results m_medal_results[58];
    short m_medal_count;
};

// The skull lists the player-select screen offers; m_skull_state: 0 locked, 1 on, 2 off.
enum e_skull_state
{
    _skull_locked = 0,
    _skull_enabled,
    _skull_disabled,
    k_skull_state_count
};

class c_gui_primary_skulls_data : public c_gui_ordered_data
{
public:
    c_gui_primary_skulls_data() { update(); }
    virtual void update();
    virtual void get_column_names(long *const column_names, long *column_count);
    virtual bool get_integer_value(long element_handle, long value_name, long *out_value);
    virtual bool get_string_id_value(long element_handle, long value_name, long *out_value);

protected:
    virtual long get_current_item_count_internal() { return 9; }

public:
    e_skull_state m_skull_state[9];
};

class c_gui_secondary_skulls_data : public c_gui_ordered_data
{
public:
    c_gui_secondary_skulls_data() { update(); }
    virtual void update();
    virtual void get_column_names(long *const column_names, long *column_count);
    virtual bool get_integer_value(long element_handle, long value_name, long *out_value);
    virtual bool get_string_id_value(long element_handle, long value_name, long *out_value);

protected:
    virtual long get_current_item_count_internal() { return 4; }

public:
    e_skull_state m_skull_state[5];
};

typedef char player_select_primary_skulls_datasource_size[(sizeof(void *) != 4 || sizeof(c_gui_primary_skulls_data) == 0x130) ? 1 : -1];
typedef char player_select_secondary_skulls_datasource_size[(sizeof(void *) != 4 || sizeof(c_gui_secondary_skulls_data) == 0x120) ? 1 : -1];

extern "C" void player_select_actions_datasource_update_actions(c_player_select_actions_datasource *datasource);
extern "C" void player_select_actions_datasource_set_player(c_player_select_actions_datasource *datasource, const s_player_identifier *target_player_id,
    const s_player_configuration *target_player_configuration);
extern "C" const long g_game_results_medal_descriptions[58];

short player_index_from_identifier(class c_game_results const * game_results, struct s_player_identifier const * identifier);
bool parse_xml_target_player_implement_count(void *context, wchar_t *buffer, long buffer_length);
extern "C" bool parse_xml_target_player_most_killed_name(void *context, wchar_t *buffer, long buffer_length);
bool online_user_is_friend(e_controller_index controller_index, unsigned __int64 user_id);

// Skull title and description string ids: [0] titles, [1] descriptions.
extern "C" const long k_primary_skull_string_ids[2][9];
extern "C" const long k_secondary_skull_string_ids[2][5];
extern "C" const long g_game_results_medal_names[58];

class c_gui_player_select_screen_widget;
struct s_emblem_info;
extern "C" void gui_player_select_screen_widget_setup_player(c_gui_player_select_screen_widget *screen);

class c_gui_player_select_screen_widget : public c_gui_screen_widget
{
public:
    c_gui_player_select_screen_widget(long name);
    virtual void initialize();
    virtual void update(unsigned long current_milliseconds);
    virtual void update_render_state(unsigned long current_milliseconds);
    virtual void initialize_datasource();
    virtual bool handle_list_item_chosen(const c_controller_input_message *message, long list_name,
        c_gui_list_item_widget *list_item_widget, c_gui_data *datasource);
    virtual bool handle_controller_input_message(const c_controller_input_message *message);
    virtual bool handle_dialog_result(const c_dialog_result_message *message);
    virtual bool try_and_get_render_data_emblem_info(c_gui_widget *bitmap_widget, s_emblem_info *emblem_info);

    friend void ::gui_player_select_screen_widget_setup_player(c_gui_player_select_screen_widget *screen);

private:
    bool set_medal_focus(short player_index);
    void update_rematch_timer();
public:
    s_player_identifier m_current_player_id;
    s_player_identifier m_target_player_id;
    s_player_configuration m_target_player_configuration;
    bool m_target_player_configuration_valid;
    bool m_full_details;
    long m_implement_of_destruction;
    long m_killed_most_player_index;
    unsigned short m_killed_count;
    long m_killed_most_by_player_index;
    unsigned short m_killed_by_count;
};

typedef char gui_player_select_screen_widget_size[(sizeof(void *) != 4 || sizeof(c_gui_player_select_screen_widget) == 7104) ? 1 : -1];


#endif // INTERFACE_GUI_SCREENS_PLAYER_SELECT_GUI_PLAYER_SELECT_SCREEN_WIDGET_H
