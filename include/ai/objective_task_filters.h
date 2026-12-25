#ifndef AI_OBJECTIVE_TASK_FILTERS_H
#define AI_OBJECTIVE_TASK_FILTERS_H

// Task filters whose predicates are shared by objective squad assignment.
// Actor and vehicle filter names follow the actor type and type_name string_id each one tests.
enum e_objective_filter
{
    _objective_filter_none = 0,
    _objective_filter_leader = 1,
    _objective_filter_no_leader = 2,
    _objective_filter_arbiter = 3,
    _objective_filter_player_in_my_vehicle = 4,
    _objective_filter_infantry = 7,
    _objective_filter_strength_above_25 = 8,
    _objective_filter_strength_above_50 = 9,
    _objective_filter_strength_above_75 = 10,
    _objective_filter_strength_below_25 = 11,
    _objective_filter_strength_below_50 = 12,
    _objective_filter_strength_below_75 = 13,
    _objective_filter_team_human = 14,
    _objective_filter_team_covenant = 15,
    _objective_filter_team_flood = 16,
    _objective_filter_team_sentinel = 17,
    _objective_filter_team_heretic = 18,
    _objective_filter_team_prophet = 19,
    _objective_filter_elite = 20,
    _objective_filter_jackal = 21,
    _objective_filter_grunt = 22,
    _objective_filter_hunter = 23,
    _objective_filter_marine = 24,
    _objective_filter_combat_form = 25,
    _objective_filter_carrier_form = 26,
    _objective_filter_sentinel = 27,
    _objective_filter_brute = 28,
    _objective_filter_prophet = 29,
    _objective_filter_bugger = 30,
    _objective_filter_pureform = 31,
    _objective_filter_guardian = 32,
    _objective_filter_sniper = 33,
    _objective_filter_vehicle = 34,
    _objective_filter_scorpion = 35,
    _objective_filter_ghost = 36,
    _objective_filter_warthog = 37,
    _objective_filter_spectre = 38,
    _objective_filter_wraith = 39,
    _objective_filter_phantom = 40,
    _objective_filter_pelican = 41,
    _objective_filter_banshee = 42,
    _objective_filter_hornet = 43,
    _objective_filter_chopper = 44,
    _objective_filter_mauler = 45,
    _objective_filter_mongoose = 46
};

#endif // AI_OBJECTIVE_TASK_FILTERS_H
