// The TU supplies the two score-list key sets, the sort and rank logic, and
// the scoreboard update. Record numeric label arguments before localization.
bool limited,starting,pending_start;
int session_count;
bool game_engine_limited_lives_active() { return limited; }
bool game_engine_team_is_out_of_lives(e_game_team) { return false; }
bool game_is_finished() { return game.game_finished; }
bool game_in_progress() { return starting; }
bool simulation_starting_up() { return pending_start; }
auto scoreboard_game_engine_globals() { return &globals; }
auto game_engine_statborg_in_range() { return &tracker; }
auto game_engine_statborg_if_current() { return &tracker; }
struct Time { long time; };
Time *tls_game_time_globals() { static Time now; now.time=tick; return &now; }
void game_engine_scoring_build_score_list(s_game_engine_score_list *,long,bool);
long game_engine_scoring_get_player_compound_rank(long,long);
extern "C" long game_engine_scoring_get_team_compound_rank(long,long);

struct c_gui_screen_scoreboard { enum { _scoreboard_mode_none, _scoreboard_mode_game, _scoreboard_mode_game_film, _scoreboard_mode_session, _scoreboard_mode_session_film }; };
struct c_gui_scoreboard_data {
    enum { _player_row_type_player, _player_row_type_team_bar };
    struct s_player_row {
        long player_row_type,game_player_index,session_player_index,team_index;
        long place,score,round_score;
        bool dead,left;
    };
    long m_current_scoreboard_mode,m_player_count;
    s_player_row m_players[24];
    void update_for_scoreboard_mode(bool,bool);
    void update();
    bool add_player_internal(long,long,long,const s_player_appearance *,const wchar_t *,const wchar_t *,long,long,bool,
            long,long,long,const wchar_t *place,const wchar_t *score,const wchar_t *round_score,bool dead,bool left);
    static int scoreboard_sort_proc(const void *,const void *);
    long get_voice_for_player(long) const { return 0; }
};
constexpr long blank=-99999;
template<int N> struct c_static_wchar_string {
    wchar_t buffer[20];
    explicit c_static_wchar_string(const wchar_t *initial=L" ") { assert(*initial==L' '); set(blank); }
    void set(long n) { std::swprintf(buffer,20,L"%ld",n); }
    const wchar_t *get_string() const { return buffer; }
};
void game_engine_get_place_string(long v,c_static_wchar_string<256> *s) { s->set(v); }
void game_engine_get_score_string(long v,c_static_wchar_string<256> *s) { s->set(v); }
void scoreboard_get_team_name(long i,c_static_wchar_string<256> *s) { s->set(i); }
long scoreboard_get_session_player_index(const int *id) { return *id<session_count ? *id : NONE; }
bool user_interface_session_is_player_valid(long i) { return i<session_count; }
auto user_interface_session_get_player_data(long i) { return &roster[i].configuration; }
long simulation_get_player_netdebug_filled_bar_count(long) { return 0; }
bool user_interface_session_is_local_player(long i) { return i==0; }
long user_interface_session_get_controller_index(long) { return 0; }
int gui_scoreboard_data_compare_names(const void *,const void *) { return 0; }
long label(const wchar_t *s) { return std::wcstol(s,nullptr,10); }
bool c_gui_scoreboard_data::add_player_internal(long type,long index,long session,const s_player_appearance *,
        const wchar_t *,const wchar_t *,long,long team,bool,long,long,long,const wchar_t *place,const wchar_t *score,
        const wchar_t *round_score,bool dead,bool left) {
    assert(m_player_count<24);
    m_players[m_player_count++]={type,index,session,team,label(place),label(score),label(round_score),dead,left};
    return true;
}

auto *game_globals=&game;
constexpr int _game_results_statistic_games_completed=1,_game_results_statistic_games_won=2;
struct Standing { int writes; long score,place; };
struct FinalResults { Standing player[8],team[8]; } standings;
void game_results_set_final_player_score_and_standing(long slot,long score,long place) {
    assert(slot>=0 && slot<8);
    auto &s=standings.player[slot]; s={s.writes+1,score,place};
}
void game_results_set_final_team_score_and_standing(e_game_team team,long score,long place) {
    auto &s=standings.team[team]; s={s.writes+1,score,place};
}
