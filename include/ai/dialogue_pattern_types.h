#ifndef AI_DIALOGUE_PATTERN_TYPES_H
#define AI_DIALOGUE_PATTERN_TYPES_H

// Object filters used by the adlg vocalization patterns.
enum e_dialogue_object_filter
{
    _pattern_cause_type_none = 0,
    _pattern_cause_type_player = 1,
    _pattern_cause_type_actor = 2,
    _pattern_cause_type_biped = 3,
    _pattern_cause_type_body = 4,
    _pattern_cause_type_vehicle = 5,
    _pattern_cause_type_projectile = 6,
    _pattern_cause_type_player_or_actor = 7,
    _pattern_cause_type_turret = 8,
    _pattern_cause_type_unit_in_vehicle = 9,
    _pattern_cause_type_unit_in_turret = 10,
    _pattern_cause_type_unit_carrying_turret = 11,
    _pattern_cause_type_driver = 12,
    _pattern_cause_type_gunner = 13,
    _pattern_cause_type_passenger = 14,
    _pattern_cause_type_postcombat = 15,
    _pattern_cause_type_postcombat_won = 16,
    _pattern_cause_type_postcombat_lost = 17,
    _pattern_cause_type_player_masterchief = 18,
    _pattern_cause_type_player_dervish = 19,
    _pattern_cause_type_heretic = 20,
    _pattern_cause_type_majorly_scary = 21,
    _pattern_cause_type_last_man_in_vehicle = 22,
    _pattern_cause_type_male = 23,
    _pattern_cause_type_female = 24,
    _pattern_cause_type_grenade = 25,
    _pattern_cause_type_stealth = 26,
    _pattern_cause_type_flood = 27,
    _pattern_cause_type_pureform = 28,
    _pattern_cause_type_player_in_empty_vehicle = 29
};

// Speaker selection for vocalization_pattern::speaker_type. Value 3 is unhandled;
// the speaker stays NONE.
enum e_dialogue_speaker_type
{
    _speaker_type_subject = 0,
    _speaker_type_cause = 1,
    _speaker_type_friend = 2,
    _speaker_type_enemy = 4,
    _speaker_type_vehicle = 5,
    _speaker_type_joint = 6,
    _speaker_type_task = 7,
    _speaker_type_leader = 8,
    _speaker_type_joint_leader = 9,
    _speaker_type_clump = 10,
    _speaker_type_peer = 11,
    _speaker_type_none = 12
};

// Speaker behavior filter for vocalization_pattern::speaker_behavior.
enum e_dialogue_speaker_behavior
{
    _speaker_behavior_any = 0,
    _speaker_behavior_combat,
    _speaker_behavior_engage,
    _speaker_behavior_search,
    _speaker_behavior_cover,
    _speaker_behavior_retreat,
    _speaker_behavior_follow,
    _speaker_behavior_shoot,
    _speaker_behavior_clump_idle,
    _speaker_behavior_clump_combat,
    _speaker_behavior_fought_brutes,
    _speaker_behavior_fought_flood
};

// Listener selection for vocalization_pattern::listener_type. Only 0, 1, 3 and 12
// are handled; any other value leaves the listener NONE.
enum e_dialogue_listener_type
{
    _dialogue_listener_unit = 0,
    _dialogue_listener_target = 1,
    _dialogue_listener_target_prop = 3,
    _dialogue_listener_none = 12
};

// Range tests for pattern_match_spatial, shared by
// vocalization_pattern::spatial_relation and the event unit/target relations.
// Value 0 skips the test.
enum e_dialogue_spatial_relation
{
    _pattern_spatial_none = 0,
    _pattern_spatial_extremely_near = 1,
    _pattern_spatial_near = 2,
    _pattern_spatial_medium = 3,
    _pattern_spatial_far = 4,
    _pattern_spatial_extremely_far = 5,
    _pattern_spatial_in_front_of = 6,
    _pattern_spatial_behind = 7,
    _pattern_spatial_above = 8,
    _pattern_spatial_below = 9,
    _pattern_spatial_few = 10,
    _pattern_spatial_in_combat_range = 11
};

// Vocalization actions for s_dialogue_vocalization::action. Each value selects the
// animation g_involuntary_vocalization_names[action] plays, directed at the target
// through setup_animation (1, 3, 4, 5, 6, 7, 9) or submitted as an impulse (2, 8, 10, 11).
enum e_dialogue_action
{
    _dialogue_animation_none = 0,
    _dialogue_animation_shakefist = 1,
    _dialogue_animation_cheer = 2,
    _dialogue_animation_surprise_front = 3,
    _dialogue_animation_surprise_back = 4,
    _dialogue_animation_taunt = 5,
    _dialogue_animation_brace = 6,
    _dialogue_animation_point = 7,
    _dialogue_animation_hold = 8,
    _dialogue_animation_wave = 9,
    _dialogue_animation_advance = 10,
    _dialogue_animation_fallback = 11
};

#endif // AI_DIALOGUE_PATTERN_TYPES_H
