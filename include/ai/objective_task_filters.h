#ifndef AI_OBJECTIVE_TASK_FILTERS_H
#define AI_OBJECTIVE_TASK_FILTERS_H

// Task filters whose predicates are shared by objective squad assignment.
// Actor and vehicle filter names follow the actor type and type_name string_id each one tests.
enum e_objective_filter
{
    _objective_filter_none = 0,
    _objective_filter_leader,
    _objective_filter_no_leader,
    _objective_filter_arbiter,
    _objective_filter_player_in_my_vehicle,
    _objective_filter_sighted_player,
    _objective_filter_sighted_enemy,
    _objective_filter_infantry,
    _objective_filter_strength_above_25,
    _objective_filter_strength_above_50,
    _objective_filter_strength_above_75,
    _objective_filter_strength_below_25,
    _objective_filter_strength_below_50,
    _objective_filter_strength_below_75,
    _objective_filter_team_human,
    _objective_filter_team_covenant,
    _objective_filter_team_flood,
    _objective_filter_team_sentinel,
    _objective_filter_team_heretic,
    _objective_filter_team_prophet,
    _objective_filter_elite,
    _objective_filter_jackal,
    _objective_filter_grunt,
    _objective_filter_hunter,
    _objective_filter_marine,
    _objective_filter_combat_form,
    _objective_filter_carrier_form,
    _objective_filter_sentinel,
    _objective_filter_brute,
    _objective_filter_prophet,
    _objective_filter_bugger,
    _objective_filter_pureform,
    _objective_filter_guardian,
    _objective_filter_sniper,
    _objective_filter_vehicle,
    _objective_filter_scorpion,
    _objective_filter_ghost,
    _objective_filter_warthog,
    _objective_filter_spectre,
    _objective_filter_wraith,
    _objective_filter_phantom,
    _objective_filter_pelican,
    _objective_filter_banshee,
    _objective_filter_hornet,
    _objective_filter_chopper,
    _objective_filter_mauler,
    _objective_filter_mongoose,
    k_objective_filter_count
};

#endif // AI_OBJECTIVE_TASK_FILTERS_H
