#ifndef AI_BEHAVIOR_STIMULUS_TYPES_H
#define AI_BEHAVIOR_STIMULUS_TYPES_H

enum e_behavior_stimulus
{
    _stimulus_surprise = 0,
    _stimulus_surprise_combat_started = 1,
    _stimulus_friendly_body = 2,
    _stimulus_shield_depleted = 3,
    _stimulus_leader_dead = 4,
    _stimulus_peer_dead = 5,
    _stimulus_last_man = 6,
    _stimulus_stuck_with_grenade = 7,
    _stimulus_super_detonation = 8,
    _stimulus_destructible_obstacle = 10,
    _stimulus_cover_friend = 11,
    _stimulus_activity = 12,
    _stimulus_changed_target = 13,
    _stimulus_cover_failed = 14,
    _stimulus_broken = 15,
    _stimulus_leader_abandoned = 16,
    _stimulus_flanked = 17,
    _stimulus_enemy_vehicle = 18,
    _stimulus_turtle = 19,
    _stimulus_flood_disperse = 20
};

#endif // AI_BEHAVIOR_STIMULUS_TYPES_H
