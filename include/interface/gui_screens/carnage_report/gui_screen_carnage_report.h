#ifndef INTERFACE_GUI_SCREENS_CARNAGE_REPORT_GUI_SCREEN_CARNAGE_REPORT_H
#define INTERFACE_GUI_SCREENS_CARNAGE_REPORT_GUI_SCREEN_CARNAGE_REPORT_H

// Functions defined in tu/interfacelibxbox/gui_screen_carnage_report.cpp.

extern "C" int player_identifier_to_player_index(const unsigned char *player_id);
extern "C" int carnage_report_compare_teams_by_place(const void *a, const void *b);
bool parse_xml_current_page_name(void *context, wchar_t *buffer, long buffer_length);
bool parse_xml_rematch_timer(void *context, wchar_t *buffer, long buffer_length);
bool parse_xml_game_variant(void *context, wchar_t *buffer, long buffer_length);
extern "C" bool parse_xml_map_name(void *context, wchar_t *buffer, long buffer_length);
extern "C" bool parse_xml_most_valuable_player(void *context, wchar_t *buffer, long buffer_length);
extern "C" bool parse_xml_save_film_reminder(void *context, wchar_t *buffer, long buffer_length);
extern "C" bool parse_xml_difficulty(void *context, wchar_t *buffer, long buffer_length);

class c_game_results;

extern "C" const c_game_results *g_pgcr_sort_game_results;

#include "interface/c_gui_screen_widget.h"
#include "interface/gui_data.h"
#include "tag_files/string_ids.h"

struct s_player_configuration;

class c_gui_game_results_data : public c_gui_ordered_data
{
public:
    c_gui_game_results_data() : player_count(0), mvp_sorted(false) {}
    virtual void update();
    virtual void get_column_names(long *const column_names, long *column_count);
    virtual bool get_integer_value(long element_handle, long value_name, long *value);
    virtual bool get_text_value(long element_handle, long value_name, c_static_wchar_string<1024> *buffer);
    virtual bool get_player_appearance(long element_handle, s_player_appearance *appearance);
    virtual bool get_player_configuration_value(long element_handle, s_player_configuration *player_configuration);

    long m_element_handle_to_game_results_player_index_mapping[16];
    long player_count;
    long m_element_handle_to_mvp_player_index_mapping[16];
    bool mvp_sorted;

protected:
    virtual long get_current_item_count_internal();
};

class c_gui_game_results_team_data : public c_gui_ordered_data
{
public:
    c_gui_game_results_team_data() : team_count(0) {}
    virtual void get_column_names(long *const column_names, long *column_count);
    virtual void update();
    virtual bool get_integer_value(long element_handle, long value_name, long *value);
    virtual bool get_text_value(long element_handle, long value_name, c_static_wchar_string<1024> *buffer);

    long element_handle_to_game_results_team_index_mapping[16];
    long team_count;

protected:
    virtual long get_current_item_count_internal() { return team_count; }
};

struct s_medal_record
{
    unsigned char m_player_index;
    unsigned char m_medal_type;
    short count;
};

class c_gui_top_medals_data : public c_gui_ordered_data
{
public:
    c_gui_top_medals_data() : medal_count(0) {}
    virtual bool initialize(long name);
    virtual void get_column_names(long *const column_names, long *column_count);
    virtual bool get_integer_value(long element_handle, long value_name, long *value);
    virtual bool get_text_value(long element_handle, long value_name, c_static_wchar_string<1024> *buffer);

    s_medal_record m_medal_records[3];
    short medal_count;

protected:
    virtual long get_current_item_count_internal();
};

class c_gui_screen_carnage_report : public c_gui_screen_widget {
public:
    // values of c_gui_screen_carnage_report::m_mode
    enum e_pgcr_mode
    {
        _mode_none = 0,
        _mode_multiplayer,
        _mode_campaign,
        k_mode_count
    };

    c_gui_screen_carnage_report(long name);

    long m_current_page_element_handle;
    long m_mode;
    long m_mvp_index;
protected:
    void setup_pages(const c_game_results *game_results);
public:
    virtual void initialize();
    virtual void initialize_datasource();
    virtual void dispose();
    virtual void update_render_state(unsigned long current_milliseconds);
protected:
    void update_render_state_for_list(c_gui_list_widget *list_widget);
public:
    long get_current_page_name();
    virtual bool handle_list_item_chosen(const c_controller_input_message *message, long list_name,
        c_gui_list_item_widget *list_item_widget, c_gui_data *datasource);
    virtual bool handle_controller_input_message(const c_controller_input_message *message);
    virtual void update(unsigned long current_milliseconds);
    virtual c_gui_bitmap_widget *create_bitmap_widget(const s_runtime_bitmap_widget_definition *definition);

protected:
    virtual e_render_data_size get_render_data_size();
};

typedef char c_gui_screen_carnage_report_size[(sizeof(void *) != 4 || ((sizeof(c_gui_screen_carnage_report) == 0x1a98))) ? 1 : -1];

#endif // INTERFACE_GUI_SCREENS_CARNAGE_REPORT_GUI_SCREEN_CARNAGE_REPORT_H
