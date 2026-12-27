#ifndef GAME_GAME_ACHIEVEMENTS_TYPES_H
#define GAME_GAME_ACHIEVEMENTS_TYPES_H

enum e_achievement
{
    k_invalid_achievement = -1,

    _achievement_complete_mission_jungle = 0,
    _achievement_complete_mission_base,
    _achievement_complete_mission_outskirts,
    _achievement_complete_mission_voi,
    _achievement_complete_mission_floodvoi,
    _achievement_complete_mission_wasteland,
    _achievement_complete_mission_citadel,
    _achievement_complete_mission_highcharity,
    _achievement_complete_mission_halo,
    _achievement_complete_campaign_normal,
    _achievement_complete_campaign_heroic,
    _achievement_complete_campaign_legendary,
    _achievement_complete_access_all_terminals,
    _achievement_campaign_metagame_guerilla,
    _achievement_campaign_metagame_demon,
    _achievement_campaign_metagame_cavalier,
    _achievement_campaign_metagame_askar,
    _achievement_campaign_metagame_exterminator,
    _achievement_campaign_metagame_ranger,
    _achievement_campaign_metagame_vanguard,
    _achievement_campaign_metagame_orpheus,
    _achievement_campaign_metagame_reclaimer,
    _achievement_iron_skull,
    _achievement_black_eye_skull,
    _achievement_tough_luck_skull,
    _achievement_catch_skull,
    _achievement_fog_skull,
    _achievement_famine_skull,
    _achievement_thunderstorm_skull,
    _achievement_tilt_skull,
    _achievement_mythic_skull,
    _achievement_spartan_recruit,
    _achievement_spartan_graduate,
    _achievement_spartan_officer,
    _achievement_extra_crispy,
    _achievement_mvp,
    // 36..48 named by k_online_achievement_ids (ids 0x24 0x25 0x2a 0x2b 0x2c 0x2d 0x26 0x35 0x2e 0x23 0x30 0x28 0x31)
    _achievement_triple_kill,
    _achievement_overkill,
    _achievement_kill_frenzy,
    _achievement_triple_sword_kill,
    _achievement_mongoose_splatter,
    _achievement_melee_kill_x5,
    _achievement_sticky_x5,
    _achievement_reboard_vehicle,
    _achievement_needler_kill_x5,
    _achievement_laser_or_missile_kill_banshee,
    _achievement_headshot_kill_x10,
    _achievement_tripmine_vehicle_kill,
    _achievement_full_vehicle_kill,

    // TU2 (12070): the map pack and Vidmaster achievements (online ids 0x3f..0x5c). Names from the title's
    // achievement table; no script name refers to them (k_achievement_name_ids holds -1).
    _achievement_dlc_vidmaster_challenge_alpha,
    _achievement_dlc_double_double,
    _achievement_dlc_alas_poor_yorick,
    _achievement_dlc_came_from_behind,
    _achievement_dlc_defend_this,
    _achievement_dlc_flag_dropped,
    _achievement_dlc_road_rage,
    _achievement_dlc_look_both_ways,
    _achievement_dlc_hammer_time,
    _achievement_dlc_pull,
    _achievement_dlc_blades_of_fury,
    _achievement_dlc_ghost_patrol,
    _achievement_dlc_post_mortem,
    _achievement_dlc_get_the_horns,
    _achievement_dlc_awww_too_bad,
    _achievement_dlc_killtacular,
    _achievement_dlc_have_fun_respawning,
    _achievement_dlc_save_this_film,
    _achievement_dlc_delicious_brains,
    _achievement_dlc_zombie_repeller,
    _achievement_dlc_tank_dropper,
    _achievement_dlc_assembly_skull,
    _achievement_dlc_citadel_skull,
    _achievement_dlc_heretic_skull,
    _achievement_dlc_longshore_skull,
    _achievement_dlc_orbital_skull,
    _achievement_dlc_sandbox_skull,
    _achievement_dlc_vidmaster_challenge_beta,
    _achievement_dlc_vidmaster_challenge_lightswitch,
    _achievement_dlc_vidmaster_challenge_7_on_7,

    k_launch_and_dlc_achievement_count
};

typedef char game_achievements_count_check[(k_launch_and_dlc_achievement_count == 79) ? 1 : -1];

// String identifiers indexed by e_achievement.
extern "C" const long k_achievement_name_ids[k_launch_and_dlc_achievement_count];

#endif // GAME_GAME_ACHIEVEMENTS_TYPES_H
