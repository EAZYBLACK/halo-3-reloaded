#ifndef GAME_GAME_ENGINE_CTF_H
#define GAME_GAME_ENGINE_CTF_H

#include "game/game_types.h"


#include "game/game_engine_default.h"

struct s_static_spawn_zone;
struct s_multiplayer_weapon_tracker;

// c_ctf_engine adds ten CTF-specific virtuals after the base game-engine virtuals,
// declared below in that order (79 static_spawn_zone_is_valid_for_player .. 88 verify_state).
class c_ctf_engine : public c_game_engine {
public:
    virtual long get_type() const;
    virtual void get_hud_interface_state(long player_index, struct game_engine_interface_state *interface_state) const;
    virtual bool initialize_for_new_map() const;
    virtual void dispose_from_old_map() const;
    virtual bool initialize_for_new_round() const;
    virtual bool validate_team_designator_for_new_map(e_multiplayer_team_designator team_designator_index) const;
    virtual void player_activated(long player_index) const;
    virtual void game_starting() const;
    virtual void submit_nav_points(long user_index, long named_player_index) const;
    virtual bool build_player_nav_point(long user_index, long target_player_index, long named_player_index, bool name_only, s_chud_navpoint *navpoint) const;
    virtual void update() const;
    virtual void player_update(long player_index) const;
    virtual void apply_game_engine_traits_for_player(long player_index, c_player_traits *traits) const;
    virtual void assemble_spawn_influencers_for_player(long player_index, s_netgame_goal_influencer *influencers, long *in_out_count) const;
    virtual long compare_teams(e_game_team team_a, e_game_team team_b) const;
    virtual bool allow_weapon_pickup(long player_index, long weapon_index) const;
    virtual long object_get_emblem_player(long object_index) const;
    virtual void multiplayer_weapon_register(long weapon_index) const;
    virtual void multiplayer_weapon_picked_up(long weapon_index, long unit_index) const;
    virtual void multiplayer_weapon_dropped(long weapon_index, long unit_index) const;
    virtual long get_time_left_in_ticks(long time, bool during_update, bool allow_overtime) const;
    virtual e_game_team get_defending_team_index() const;
    virtual void player_killed_player(long killing_player_index, long killing_object_index, long dead_player_index, bool friendly_fire,
        c_flags<e_game_engine_kill_flags, long, 24> special_kill_flags, long consecutive_kill_count) const;
    virtual long player_killed_player_get_kill_message(long killing_player_index, long dead_player_index, bool friendly_fire) const;
    virtual bool test_flag(long flag) const;
    virtual void prepare_for_new_state(long new_state) const;
    virtual e_simulation_entity_type get_simulation_entity_type() const;
    virtual void promote_to_simulation_authority() const;
    virtual void recover_state_before_promotion() const;
    virtual void build_simulation_baseline(long state_data_size, void *state_data) const;
    virtual void build_simulation_update(unsigned long *update_mask, long state_data_size, void *state_data) const;
    virtual bool apply_simulation_update(unsigned long update_mask, long state_data_size, const void *state_data) const;
    virtual bool enable_lead_change_messages() const;
    virtual void emit_game_start_event(long player_index) const;

    virtual bool static_spawn_zone_is_valid_for_player(long player_index, const s_static_spawn_zone *spawn_zone) const;
    virtual long get_object_definition_index() const;
    virtual void process_player_holding_object(long player_index, long object_id) const;
    virtual bool update_object(const s_multiplayer_weapon_tracker *object_tracker) const;
    virtual void initialize_object_data(long object_id) const;
    virtual short get_sudden_death_time() const;
    virtual void emit_object_returned_event(long object_id, bool returned_by_player) const;
    virtual bool object_should_exist(long object_id) const;
    // True when the object's team is near it; other teams are ignored.
    virtual bool sudden_death_proximity_check(long weapon_index, float radius) const;
    virtual bool verify_state() const;

    static bool team_flag_is_away(e_multiplayer_team_designator team_designator, long *flag_weapon_index);
};
// Functions defined in tu/blamlibxbox/game_engine_ctf.cpp.

struct s_chud_navpoint;

bool ensure_all_flags_exist(void);
bool ctf_engine_build_flag_nav_point(s_chud_navpoint *navpoint, long weapon_index, bool is_flag, bool enemy_flag, bool at_home);
bool team_near_object(long object_index, float radius, bool check_friendly_team);

struct game_engine_interface_state;

extern "C" void get_shared_hud_interface_state(long player_index, game_engine_interface_state *interface_state);
extern "C" bool team_has_object(long team_index);

class c_area;
union real_point3d;

void create_all_flags(void);
void flag_reset(long weapon_index, bool defused);
void side_switch_ctf_generate_side_event(long audience_player_index);
extern "C" bool player_within_distance_of_position(long player_index, const real_point3d *position, float squared_distance);
extern "C" bool player_in_enemy_area(long player_index, c_area **area);
void create_flag(long flag_identifier);
void player_score(long player_index, e_game_team scored_upon_team_index);
void side_switch_ctf_switch_sides(e_game_team new_defensive_team_index);

extern c_ctf_engine internal_ctf_engine;

#endif // GAME_GAME_ENGINE_CTF_H
