#include "interface/user_interface_matchmaking_progress.h"
#ifndef INTERFACE_GUI_ROSTER_DATA_H
#define INTERFACE_GUI_ROSTER_DATA_H

// Functions defined in tu/interfacelibxbox/gui_roster_data.cpp.

#include "interface/gui_data.h"
#include "game/player_configuration.h"
#include "game/player_identifier_types.h"
#include "shell/shell.h"
#include "tag_files/string_ids.h"

class c_gui_roster_data;
class c_gui_game_details;
extern "C" void gui_roster_data_merge_duplicate_rows(c_gui_roster_data *roster);
extern "C" void gui_active_roster_data_calculate_group_aggregates_for_sorting(c_gui_roster_data *roster);

static __forceinline void gui_roster_data_add_slot(c_gui_roster_data *roster, int type);

class c_gui_roster_data : public c_gui_ordered_data {
public:
    // values of c_gui_roster_data::s_player_row::special_status
    enum e_special_status
    {
        _special_status_none = 0,
        _special_status_error,
        _special_status_party_up_undecided_leader,
        _special_status_party_up_chosen_leader,
        _special_status_party_up_chosen_member
    };

    enum e_player_row_type
    {
        _player_row_type_player = 0,
        _player_row_type_found,
        _player_row_type_searching,
        _player_row_type_press_a_to_join
    };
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
