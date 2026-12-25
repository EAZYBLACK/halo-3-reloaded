#ifndef INTERFACE_GUI_SCREENS_MATCHMAKING_GUI_SCREEN_MATCHMAKING_SEARCHING_H
#define INTERFACE_GUI_SCREENS_MATCHMAKING_GUI_SCREEN_MATCHMAKING_SEARCHING_H

#include <stddef.h>
#include "cseries/cseries.h"
#include "interface/c_gui_screen_widget.h"
#include "networking/session/network_session_parameter_matchmaking_types.h"
#include "networking/logic/network_session_interface.h"
#include "networking/logic/storage/dynamic_matchmaking_hopper_statistics_types.h"
#include "networking/logic/storage/network_http_buffer_downloader.h"
#include "networking/logic/storage/network_http_blf_simple_downloader.h"

class c_gui_list_item_widget;

enum e_parse_xml_stat
{
    _xml_stat_their_skill_minimum = 0,
    _xml_stat_their_skill_range,
    _xml_stat_their_skill_dynamic,
    _xml_stat_their_size_minimum,
    _xml_stat_their_size_range,
    _xml_stat_their_size_dynamic,
    _xml_stat_hopper_name,
    _xml_stat_hopper_population,
    _xml_stat_current_players,
    _xml_stat_games_found,
    _xml_stat_possible_matches,
    _xml_stat_need_more_player_count,
    _xml_stat_want_more_player_count,
    _xml_stat_give_up_timer,
    _xml_stat_search_preference,
    _xml_stat_party_leader
};

#include "networking/logic/life_cycle/life_cycle_matchmaking_progress.h"

struct s_matchmaking_tips
{
    long tip_count;
    unsigned char tips[40][256];
};

struct gui_screen_matchmaking_searching_tip_downloader
{
    __forceinline gui_screen_matchmaking_searching_tip_downloader() :
        downloader(), last_attempt_index(downloader.get_attempt_index()), last_chunk_data(0), last_data_length(0)
    {
    }
    long get_data(const s_matchmaking_tips **data);
    c_http_stored_buffer_downloader<10401> downloader;
    long last_attempt_index;
    const s_matchmaking_tips *last_chunk_data;
    unsigned long last_data_length;
};

class c_gui_screen_matchmaking_searching : public c_gui_screen_widget
{
public:
    __forceinline c_gui_screen_matchmaking_searching(long name) :
        c_gui_screen_widget(name), m_hopper_stats_downloader(), m_tips_downloader(), m_last_tip_update_time(0), m_current_tip_index(NONE), m_assembling_progress_ratio(0.0f)
    {
        memset(&m_current_progress, 0, sizeof(m_current_progress));
    }
    virtual void dispose();
    virtual c_gui_list_widget *create_list_widget(const s_list_widget_block *definition);
    virtual e_gui_location get_gui_location() const { return _gui_location_matchmaking_searching; }
    virtual bool handle_dialog_result(const c_dialog_result_message *message);
    virtual bool handle_controller_input_message(const c_controller_input_message *message);
    virtual void initialize();
    virtual void post_initialize();
    virtual void initialize_datasource();
    virtual bool handle_list_item_chosen(
        const c_controller_input_message *message, long list_name, c_gui_list_item_widget *list_item, c_gui_data *data);
    virtual void update(unsigned long time);
protected:
    virtual e_render_data_size get_render_data_size();
public:

    const s_life_cycle_matchmaking_progress *get_current_matchmaking_progress() const { return &m_current_progress; }
    const s_matchmaking_single_hopper_statistics *get_hopper_statistics() const
    {
        const s_matchmaking_single_hopper_statistics *statistics = 0;
        if (m_statistics_current_hopper_id != 0xffff && m_statistics_current_hopper_id == network_squad_session_get_hopper())
            statistics = &m_statistics_current_statistics;
        return statistics;
    }

    union
    {
        s_life_cycle_matchmaking_progress m_current_progress;
        struct
        {
            char progress_prefix[0x8c];
            long m_ping_current;
        };
    };
    c_http_blf_simple_downloader<s_dynamic_matchmaking_hopper_statistics> m_hopper_stats_downloader;
    gui_screen_matchmaking_searching_tip_downloader m_tips_downloader;
    unsigned long m_last_tip_update_time;
    long m_current_tip_index;
    unsigned short m_statistics_current_hopper_id;
    s_matchmaking_single_hopper_statistics m_statistics_current_statistics;
    long m_ping_pong_last_progress_type;
    long m_last_searching_queries_submitted;
    long m_last_searching_pings_queued;
    long m_last_assembling_replies_sent;
    long m_last_assembling_pongs_queued;
    float m_assembling_progress_ratio;

private:
    void update_status();
    void update_tips();
    void update_ping_pong();
    void update_progress(unsigned long time);
};

// Functions defined in tu/interfacelibxbox/gui_screen_matchmaking_searching.cpp.

bool parse_xml_their_skill_minimum(void *context, wchar_t *buffer, long buffer_length);

#endif // INTERFACE_GUI_SCREENS_MATCHMAKING_GUI_SCREEN_MATCHMAKING_SEARCHING_H
