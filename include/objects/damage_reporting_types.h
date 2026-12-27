#ifndef OBJECTS_DAMAGE_REPORTING_TYPES_H
#define OBJECTS_DAMAGE_REPORTING_TYPES_H

// Weapon reporting types used by multiplayer kill notifications.
enum e_damage_reporting_type
{
    _damage_reporting_type_unknown = 0,
    _damage_reporting_type_falling_damage,
    _damage_reporting_type_collision_damage,
    _damage_reporting_type_melee,
    _damage_reporting_type_explosion,
    _damage_reporting_type_magnum_pistol,
    _damage_reporting_type_plasma_pistol,
    _damage_reporting_type_needler,
    _damage_reporting_type_excavator,
    _damage_reporting_type_smg,
    _damage_reporting_type_plasma_rifle,
    _damage_reporting_type_battle_rifle,
    _damage_reporting_type_carbine,
    // Weapon-streak categories counted by c_game_statborg::record_player_kill.
    _damage_reporting_type_shotgun,
    _damage_reporting_type_sniper_rifle,
    _damage_reporting_type_beam_rifle,
    _damage_reporting_type_assault_rifle,
    _damage_reporting_type_spike_rifle,
    _damage_reporting_type_flak_cannon,
    _damage_reporting_type_missile_launcher,
    _damage_reporting_type_rocket_launcher,
    _damage_reporting_type_spartan_laser,
    _damage_reporting_type_brute_shot,
    _damage_reporting_type_flame_thrower,
    _damage_reporting_type_sentinal_gun,
    _damage_reporting_type_energy_blade,
    _damage_reporting_type_gravity_hammer,
    _damage_reporting_type_frag_grenade,
    _damage_reporting_type_plasma_grenade,
    _damage_reporting_type_claymore_grenade,
    _damage_reporting_type_firebomb_grenade,
    _damage_reporting_type_flag,
    _damage_reporting_type_bomb,
    _damage_reporting_type_bomb_explosion,
    _damage_reporting_type_ball,
    _damage_reporting_type_human_turret,
    _damage_reporting_type_plasma_cannon,
    _damage_reporting_type_plasma_mortar,
    _damage_reporting_type_plasma_turret,
    // Vehicle categories (names from g_damage_reporting_type_string_list).
    _damage_reporting_type_banshee,
    _damage_reporting_type_ghost,
    _damage_reporting_type_mongoose,
    _damage_reporting_type_scorpion,
    _damage_reporting_type_scorpion_gunner,
    _damage_reporting_type_spectre_driver,
    _damage_reporting_type_spectre_gunner,
    _damage_reporting_type_warthog_driver,
    _damage_reporting_type_warthog_gunner,
    _damage_reporting_type_warthog_gunner_gauss,
    _damage_reporting_type_wraith,
    _damage_reporting_type_wraith_antiinfantry,
    _damage_reporting_type_tank,
    _damage_reporting_type_chopper,
    _damage_reporting_type_hornet,
    _damage_reporting_type_mantis,
    _damage_reporting_type_mauler,
    _damage_reporting_type_sentinel_beam,
    _damage_reporting_type_sentinel_rpg,
    _damage_reporting_type_teleporter,
    _damage_reporting_type_proximity_mine,
    _damage_reporting_type_elephant_turret,
    k_damage_reporting_type_count
};

// damage_reporting_info keeps one of these in its two lowest bits, and the damage type above them
enum e_damage_reporting_modifier
{
    _damage_reporting_modifier_none = 0,
    _damage_reporting_modifier_headshot,
    _damage_reporting_modifier_silent_melee_or_attached_damage,
    _damage_reporting_modifier_collision_damage,
    k_damage_reporting_modifier_count
};

#endif // OBJECTS_DAMAGE_REPORTING_TYPES_H
