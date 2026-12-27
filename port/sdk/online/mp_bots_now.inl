// One turn of one bot: everything it knows and decides on this tick. The steps run in the order they stand here, each
// in a file of its own (mp_bots_step_*.inl). A step reads what the ones before it found out and fills in its own part.
// What has to be remembered for the next tick is not here but in s_bot_brain.

// Whose turn it is. Taken before the turn begins: from then on the match is what it was a reaction ago (s_bot_turn).
struct s_bot_self {
    const long player_absolute_index;
    s_data_array *players = {};  // everyone in the match
    player_datum *me = {};  // this bot's player
    long my_player_index = {};  // the player's full handle, for the engine's own functions
    long now_tick = {};  // the match's clock, 30 a second
    unit_datum *my_unit = {};  // its body, 0 while dead

    explicit s_bot_self(long bot) : player_absolute_index(bot) {}
    bool take(); // false: nobody there to play for
};

struct s_bot_now : s_bot_self {
    player_action *const action; // the inputs the turn is for

    s_bot_now(const s_bot_self &self, player_action *out) : s_bot_self(self), action(out) {}

    // The steps. The two that say false end the turn: a dead bot, or one in a vehicle. `acts` says whether with inputs.
    bool begin();
    void look();
    void track();
    bool objective();
    void survive();
    void pickup();
    void choose();
    void decide();
    void weigh_everything();
    void travel();
    void route();
    void aim();
    void turn();
    void steer();
    void unstick();
    void avoid();
    void air();
    void edge();
    void act();
    void report();
    bool acts = false;
    bool over(bool with_inputs) { acts = with_inputs; return false; }

    // What goes with a choice (mp_bots_step_options.inl).
    void fight_where();
    void shift_spot();
    void patrol();
    void weigh_contact();
    float task_worth();
    bool job_splits_hunt();
    bool job_posts();
    float job_worth();
    s_plan_ctx plan_view(bool heard, const real_point3d &heard_pos);
    void pad_in_reach();
    void start_record();

    // The parts of decide() (mp_bots_step_decide.inl).
    bool one_mind = {};  // decide() rather than weigh_everything()
    s_choice &choice();
    bool keeps_task(const s_bot_task &offered);
    int standing_offers(s_offer *o);
    s_offer ground_offer();
    int far_offers(s_offer *o, int n, int room, const s_plan_ctx &pc, s_plan_find *found, bool after_fight);
    int keep_errand(s_choice &c, const s_offer *o, int n, const s_plan_ctx &pc, bool busy);
    bool passes_by(s_choice &c);
    int manner(const s_errand &e) const;
    void look_again(s_choice &c, int why, s_offer *o, int n, const s_plan_ctx &pc);
    void follow(s_choice &c);
    void publish_choice(const s_choice &c);

    // Is there ground that way, and jumping onto it (mp_bots_footing.inl).
    float drop_toward(float world_yaw, float dist, float max_drop);
    bool ground_toward(float world_yaw, float dist, float max_drop);
    bool jump_lands(float going, int *dbg);
    void do_jump(int reason, long cooldown, bool forced = false);
    float walk_toward(const real_point3d &target, float stop_within);
    void defer_lane();

    // What it remembers from tick to tick.
    s_bot_brain &brain = g_brains[player_absolute_index];
    decltype(g_horizon[0]) &horizon = g_horizon[player_absolute_index & 15];
    const decltype(g_director.order[0]) &order = g_director.order[player_absolute_index & 15];
    s_bot_stand &stand = g_bot_stand[player_absolute_index & 15];
    const decltype(g_director.advice[0]) &advice = g_director.advice[player_absolute_index & 15];
    const decltype(g_director.advice[0].order) &job = g_director.advice[player_absolute_index & 15].order;
    decltype(g_journey_pursuit[0]) &settled = g_journey_pursuit[player_absolute_index & 15];
    decltype(brain.motion.response) &response = brain.motion.response;

    // ---- begin: itself
    float dt = {};  // seconds in a tick
    s_bot_temper temper = {};  // its leanings this tick (mp_bots_character.inl)
    s_bot_skill_profile skill = {};  // what its hands can do, by tier
    real_point3d my_pos = {};  // its feet
    real_point3d my_eye = {};  // its eyes
    float sensing_yaw = {}, sensing_pitch = {};  // where it was looking as the tick began
    bool in_vehicle = {};
    long primary_weapon_index = {};
    signed char cur_wslot = {};  // the slot of the weapon in hand
    weapon_datum *primary_weapon = {};  // what is in its hand, 0 for nothing
    long primary_def_index = {};
    bool holding_melee_only = {};  // a sword, a hammer, or a flag, a bomb or a ball
    float weapon_age = {};  // how much of a battery is gone, 0 to 1
    float weapon_heat = {};
    bool primary_empty = {};  // nothing left for it at all
    bool needs_reload = {};  // the magazine is empty
    bool low_mag = {};
    bool can_zoom_wep = {};
    bool scoped_wep = {};
    s_bot_weapon_use wep_use = {};  // what the weapon in hand is good for
    s_bot_weapon_use other_use = {};  // and the one on its back
    float wep_reach = {};  // how far off the weapon in hand still counts
    float wep_ideal = {};  // how far off it is best
    short other_wslot = {};  // the slot of the one on its back, -1 for none
    long other_def_index = {};
    bool other_has_shots = {};
    int carried_count = {};  // weapons it carries
    float cur_shield = {};  // 0 to 1 and over
    float previous_shield = {};  // last turn's reading, on the same reaction delay
    float cur_body = {};
    bool can_recharge = {};  // this game type gives shields back
    bool took_damage = {};  // since its last turn
    bool recently_hit = {};  // in the last second and a half
    bool weapon_sense = {}, grenade_sense = {}, melee_sense = {}, blade_sense = {}, hurt_sense = {};  // experiments (_bot_ab_*)

    // ---- look: who is in view
    bool team_game = {};
    long best_enemy_handle = {};  // the enemy it is dealing with, NONE for nobody
    long best_enemy_unit_index = {};
    unit_datum *best_enemy_unit = {};
    float best_enemy_dist = {};
    s_bot_threat best_threat = {};  // how dangerous he is and what he is doing
    long cur_target_unit_index = {};  // the one it was dealing with last turn, if he is still in view
    unit_datum *cur_target_unit = {};
    float cur_target_dist = {};
    s_bot_threat cur_target_threat = {};
    int enemies_visible_count = {};
    real_point3d vis_enemy_pos[3] = {};  // where the first few of them are
    int vis_enemy_cnt = {};
    bool has_enemy_area = {};  // roughly where the enemy is, by its picture of the match
    real_point3d enemy_area_pos = {};
    float enemy_area_dist = {};
    int pic_watch_count = {};  // places an enemy may come from
    real_point3d pic_watch_pos[4] = {};
    float pic_watch_weight[4] = {};
    bool radar_read = {};  // looked at the motion tracker this turn
    int radar_dots = {};
    long radar_best_handle = {};
    real_point3d radar_best_pos = {};
    int my_place = {};  // the place on the map it is in, -1 for unknown (mp_bots_places.inl)
    long hitter_abs = {};  // who hit it last, NONE when long ago
    bool hit_by_other = {};  // somebody else than the one it is dealing with
    bool hitter_in_view = {};
    bool hurt_watch = {};  // hit from somewhere it has not found out yet
    bool threat_sense = {}, places_sense = {}, answer_sense = {};  // experiments (_bot_ab_*)
    bool test_journey = {}, movement_only = {};  // scripted walking tests

    // ---- track: the target it settled on
    bool lost_target_now = {};  // he went out of view this turn
    real_point3d enemy_pos = {};  // where he is, as this bot knows it
    real_vector3d enemy_vel = {};
    long enemy_vehicle_index = {};
    float foe_shield = {};
    bool enemy_weak = {};  // his shield is as good as gone
    s_bot_weapon_use enemy_wep_use = {};

    // ---- objective: what is asked of it
    const s_multiplayer_weapon_tracker *carried = {};  // the flag, bomb or ball in its hands
    int reasoning = {};  // which policy is on (HALO3_BOT_BRAIN, BRAIN.md)
    s_bot_task task = {};  // what the game or its team asks of it. A copy: the one kept is brain.task
    float pursuit_drive = {};  // how set it is on an Oddball holder who has settled somewhere
    bool vehicles_on = {};
    real_point3d board_look = {};  // the seat it means to get into
    int squad_slot = {};
    bool team_sense = {};  // its team works as one (mp_bots_team.inl)
    int team_side = {};
    int duty = {};  // the job its team gave it
    const s_team_plan *duties = {};  // everybody's jobs, 0 when it has none itself
    bool interaction = {};  // the job is one done on the spot: defusing, returning a flag
    bool close_clock = {};  // and only just in time
    float task_dist = {};  // how far off its objective is
    bool task_inside = {};  // standing where the objective asks
    bool task_goto = {};  // the objective is somewhere to get to
    bool task_roam = {};  // the objective is a place or a teammate to stay around
    float fight_odds = {};  // how the fight it is in should go, 0 to 1
    bool unsupported = {};  // badly, and nothing keeps it there
    int focus = {};  // the objective or the fight comes first
    bool objective_focus = {};  // the objective does
    bool pass_contact = {};  // an enemy in view who is to be left behind

    // ---- survive: staying alive
    s_stand_view stand_view = {};  // what choosing somewhere to fight from goes by
    bool know_threat = {};
    bool retreating = {};  // breaking off a losing fight
    bool running_to_cover = {};  // and has cover to run to
    bool rush_big = {};  // going for the vehicle it cannot hurt, to board it
    s_brain_answer reasoning_answer = {};

    // ---- pickup: something lying about
    real_point3d pickup_pos = {};  // the weapon or equipment it wants
    bool want_pickup = {};
    bool pickup_detour = {};  // worth leaving the way for
    float held_value = {}, other_value = {};  // what its own two are worth

    // ---- choose: what to do, and where
    real_point3d nav_target = {};  // where to go. From route on: the next point on the way there
    bool has_nav_target = {};
    int intent_kind = {};  // _intent_*: which of its wishes won
    int mode = {};  // _bot_mode_*
    bool holding = {};  // staying there
    bool to_fight_spot = {};  // it is somewhere to fight from
    bool approach_by_route = {};  // closing in by the way round
    bool task_through = {};  // the objective comes before this fight: keeps going, shooting on the way
    real_point3d heard_at = {};  // gunfire it can hear
    bool has_action_spot = {};
    bool radar_hunt = {};  // going after a dot on the motion tracker
    bool likes_high_ground = {};
    float stand_ideal = {};  // how far off it means to fight this one
    bool stands_ground = {};
    real_point3d engage_target = {};  // where to fight the enemy in view from
    bool engage_to_fight_spot = {};  // it is somewhere better than here
    bool engage_approach_route = {};  // and there is no straight way to him
    bool roam_ready = {};  // a round of its post or of the map: there is somewhere to go
    bool roam_is_hold = {};  // or to stay
    real_point3d roam_target = {};
    bool not_worth_it = {};  // the enemy in view is far off and minds his own business
    bool finish_runup = {};  // in the last strides before a jump towards the objective
    bool want_task_through = {};  // the objective before the enemy in view
    bool on_runway = {};  // in the run-up to a jump
    bool can_coach = {};
    s_record_frame *record = {};  // this turn in the play recording, 0 when there is none

    // ---- travel: on the way there
    bool delivery = {};  // on the way with the flag or the bomb
    bool hurry = {};  // the clock is running out
    bool under_pressure = {};  // being shot at on the way
    bool look_where_going = {};  // carrying: eyes on the way, not on the enemy
    bool rush_look = {};  // eyes on the vehicle it means to board

    // ---- route: how to get there
    bool travel_with_contact = {};  // keeps going with an enemy in view
    bool route_active = {};
    real_point3d travel_destination = {};  // where the whole way leads
    bool on_ground = {};
    int bot_slot = {};
    float tx_speed = {}, tx_gravity = {};  // this player's traits
    s_motion_tx_phys tx_phys = {};  // how far and high it can jump
    s_motion_tx_exec tx_exec = {};  // the jump or drop it is at (mp_bots_motion_tx.inl)
    bool has_tx_exec = {};
    bool tx_aborted = {}, tx_landed = {}, tx_committed = {};
    bool waiting_landing = {};  // somebody stands where it would come down
    int observed_lane = {};
    const s_nav_lane *tracked_lane = {};
    bool was_entering = {}, valid_lane = {};
    bool riding_lift = {};
    s_spawn_input spawn_input = {};  // the way out of a spawn that no waypoint leads from
    bool spawn_exit = {};
    bool direct_entry = {};  // straight into the area, the last few steps

    // ---- aim: where to look
    bool reaction_ready = {};  // its reaction time to this enemy has passed
    float hand_yaw = {}, hand_pitch = {};  // how far off the point it aims at its hand is just now
    float desired_yaw = {}, desired_pitch = {};  // where it wants to look (brain.yaw is where it does)
    bool wants_cover_flush = {};  // a grenade after somebody who ducked out of view
    bool flush_arc_ok = {};
    bool has_grenade = {};
    s_bot_grenade_info nade_info = {};
    float last_known_dist = {};
    s_unit_weapon_set desired_weapons = {};  // goes into the inputs as it is
    short desired_grenade = {};
    short desired_zoom = {};

    // ---- turn: turning there
    float max_step = {};  // the furthest it can turn in a tick

    // ---- steer: the stick
    float move_fwd = {}, move_left = {};  // the stick, against where it is looking
    float move_yaw_basis = {};  // ... which was here when they were worked out
    unsigned long flags = {};  // the inputs that are held: bit 0 crouch, 1 jump, 4 equipment, 5 melee, 6 lunge, 18 trigger, 28 grenade, 29 reload
    unsigned short button_flags = {};  // and the ones that are pressed: bit 0 and 2 action and reload, 1 held action
    real_vector3d moved_vec = {};  // how far it moved since the last tick
    float floor_bottom_here = {};  // nothing below this is a floor
    float moved_up = {};  // how far up of that
    int move_branch = {};  // what is moving it (the list is in the steer step)
    bool dodging = {}, sidestepping = {}, escaping = {};  // from a grenade, out of a vehicle's way, out of where it is stuck
    bool waiting_screen = {};  // stopped behind cover for a teammate to catch up
    bool diverting = {};  // a step aside on the way, under fire
    bool trying_to_travel = {};  // means to get somewhere this tick: standing still is being stuck
    bool active_phys_cross = {};  // lined up for a jump or in the middle of one
    int moving_lane = {};  // the measured crossing it is on, 0 for none

    // ---- unstick: getting nowhere
    bool on_portal_ride = {};  // on a lift or thrown by a man cannon
    bool walking_route = {};  // on its feet and following a route

    // ---- act: the trigger
    float primary_trigger = {};
};
