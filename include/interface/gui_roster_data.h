#include "interface/user_interface_matchmaking_progress.h"
#ifndef INTERFACE_GUI_ROSTER_DATA_H
#define INTERFACE_GUI_ROSTER_DATA_H

// Functions defined in tu/interfacelibxbox/gui_roster_data.cpp.

#include "interface/gui_data.h"
#include "game/player_configuration.h"
#include "game/player_identifier_types.h"
#include "shell/shell.h"

class c_gui_roster_data;
class c_gui_game_details;
extern "C" void gui_roster_data_merge_duplicate_rows(c_gui_roster_data *roster);
extern "C" void gui_active_roster_data_calculate_group_aggregates_for_sorting(c_gui_roster_data *roster);

static __forceinline void gui_roster_data_add_slot(c_gui_roster_data *roster, int type);

enum e_roster_data_column
{
    _roster_data_column_player_row_type = 0x103a8,
    _roster_data_column_player_index = 0x10014,
    _roster_data_column_team_index = 0x116,
    _roster_data_column_base_color = 0x10127,
    _roster_data_column_controller_index = 0x10016,
    _roster_data_column_voice_output = 0x101eb,
    _roster_data_column_button_x = 0x1004f,
    _roster_data_column_name = 0x2ae,
    _roster_data_column_service_tag = 0x103cd,
    _roster_data_column_press_a_to_join = 0x118,
    _roster_data_column_looking_for_player = 0x103c2,
    _roster_data_column_player_found = 0x103c5,
    _roster_data_column_experience = 0x103bc,
    _roster_data_column_skill_level = 0x103ba,
    _roster_data_column_party_bar_length = 0x103cb,
    _roster_data_column_special_status = 0x103d7,
    _roster_data_column_bungienet_user = 0x103da,
    _roster_data_column_matchmaking = 0x10073, // TU2 (12070)
};

class c_gui_roster_data : public c_gui_ordered_data {
public:
    enum e_player_row_type { _player_row_player, _player_row_joinable_controller = 3 };
    enum e_voice_talking_state
    {
        _voice_state_none,
        _voice_state_has_voice,
        _voice_state_talking,
        _voice_state_away_in_private_chat,
        _voice_state_muted
    };
    static e_voice_talking_state get_voice_for_player(e_controller_index driving_controller_index, long session_player_index);
    struct s_player_row {
        e_player_row_type player_row_type;
        long session_player_index;
        s_player_identifier player_identifier;
        bool player_identifier_valid;
        s_player_configuration player_configuration;
        bool player_configuration_valid;
        long skill;
        long experience;
        long machine_index;
        long squad_join_sequence_number;
        unsigned __int64 squad_nonce;
        long leader_team;
        e_controller_index local_controller_index;
        e_voice_talking_state voice_state;
        long party_bar_length;
        bool is_leader;
        bool show_teams;
        long special_status;
        // TU2 (12070): set when the squad's UI game mode is matchmaking (_gui_game_setup_mode_matchmaking). Read back as the
        // "matchmaking" column (0x10073), and picks which of the player's two ranks the rank column shows.
        bool in_matchmaking;
        long party_skill;
        long party_experience;
    };
    friend class c_gui_game_details;
    friend void gui_roster_data_merge_duplicate_rows(c_gui_roster_data *roster);
    friend void gui_active_roster_data_calculate_group_aggregates_for_sorting(c_gui_roster_data *roster);
    friend void gui_roster_data_add_slot(c_gui_roster_data *roster, int type);
    virtual void get_column_names(long *const column_names, long *column_count);
    virtual bool get_integer_value(long element_handle, long value_name, long *value);
    virtual bool get_text_value(long element_handle, long value_name, c_static_wchar_string<1024> *value);
    virtual bool get_player_appearance(long element_handle, s_player_appearance *appearance);
    virtual bool get_player_identifier_value(long element_handle, s_player_identifier *player_identifier);
    virtual bool get_player_configuration_value(long element_handle, s_player_configuration *player_configuration);
protected:
    c_gui_roster_data(e_controller_index driving_controller);
    virtual long get_current_item_count_internal();
    s_player_row *add_player_internal(e_player_row_type row_type, long player_index,
        const s_player_identifier *identifier, const s_player_configuration *configuration,
        e_controller_index controller, e_voice_talking_state voice, long flags, bool use_team_overrides,
        bool matchmaking);
    void update_matchmaking_slots(void);
    long m_matchmaking_last_known_good_extra_slots_searching;
    long m_matchmaking_last_known_good_extra_slots_found;
    s_player_row m_players[16];
    long m_player_count;
    e_controller_index m_driving_controller;
    bool m_pause_updating;
};

class c_gui_squad_roster_data : public c_gui_roster_data {
public:
    c_gui_squad_roster_data(e_controller_index controller_index);
    virtual void update();
private:
    static void update_player_with_squad_session_state(s_player_row *row);
    void update_press_a_to_join_slots();
};


extern "C" long g_experience_rank_icon_element_handles[14][4];
#if !defined(_XBOX) || defined(__clang__)
extern "C" bool network_squad_session_boot_player(int, int);
#else
// Xbox codegen copies the result before testing its low byte.
extern "C" int network_squad_session_boot_player(int, int);
#endif

extern "C" long user_interface_session_get_controller_index(long player_index);
extern "C" bool user_interface_networking_should_show_skill(void);

#endif // INTERFACE_GUI_ROSTER_DATA_H
