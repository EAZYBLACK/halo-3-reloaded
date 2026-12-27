// blamlibxbox/game_results.obj: from the records 0xd3f88 0x244308 0x244720 0x244b10 0x244bb8 0x244d00 0x244e28 0x244ea0 0x244f60 0x245008 0x2450e0 0x245168 0x245250 0x245320 0x2453f8 0x2459e8 0x245fb8 0x2467b8 0x246e60 0x246f70 0x247028 0x2470a0 0x247160 0x247260 0x2472f8 0x2473e8 0x247518 0x247650 0x247720 0x247838 0x247d80 0x24a710 0x2a64c8 0x2f45f0
// @flags /TP /O2 /Oc
#include "game/game_results_externs.h"
#include "game/game_results_player_data.h"
#include "game/game_results_replicator.h"
#include "game/game_globals_storage.h"
#include "game/game_engine_infection_variant.h"
#include <time.h>
#include "memory/tls_data_arrays.h"
#include "memory/tls_globals.h"
#include "game/game_results_event_carry_types.h"
#include "game/game_achievements_types.h"
#include "game/game_achievements.h"
#include "game/game_results_statistic_globals.h"
#include "game/game_results_medal_info.h"
#include "memory/data_types.h"
#include <stdlib.h>
#include "math/real_math_types.h"
#include "memory/bitstream.h"
#include "game/game_types.h"
#include "game/player_types.h"
#include "game/game_options.h"
#include "shell/shell.h"
#include "game/game_results_team_statistics_types.h"
#include "game/game_results_team_data_types.h"
#include <string.h>
#include <stddef.h>
#include "cseries/cseries.h"
#include "game/game.h"
#include "game/game_engine.h"
#include "objects/objects.h"
#include "game/game_engine_scoring.h"
#include "game/game_engine_score_types.h"
#include "game/game_engine_util.h"
#include "game/game_results.h"
#include "networking/session/network_session.h"
#include "game/game_engine_team.h"
#include "networking/session/network_session_membership.h"
#include "simulation/simulation_globals.h"
#include "game/game_results_damage_statistic_types.h"
#include "game/game_results_damage_type_description_types.h"
#include "networking/transport/transport_security_globals.h"
#include "networking/network_globals.h"
#include "game/game_results_damage_statistics_types.h"
#include "game/game_results_player_vs_player_statistic_types.h"
#include "game/game_results_damage_breakdown_types.h"
#include "game/game_results_statistic_shared_types.h"
#include "interface/user_interface_session.h"
#include "game/game_results_statistics_types.h"
#include "xbox/xnet.h"
#include "game/game_results_statistic_types.h"
#include "game/game_results_types.h"
#include "networking/session/network_session_types.h"
#include "simulation/simulation_view.h"
#include "simulation/simulation_world_types.h"
#include "simulation/simulation_watcher_types.h"
#include "game/game_results_storage_types.h"
#include "game/players_globals.h"
#include "memory/data_absolute_index.h"
#include "game/game_results_finalized.h"
#include "memory/gameplay_tls_globals.h"
#include "game/game_results_network_statistics.h"
#include "game/game_engine_infection_globals.h"
#include "game/game_results_incremental_storage.h"
#include "game/game_results_packet.h"
#include "xbox/xam_user.h"
#include "networking/session/network_session_parameter_observer.h"
#include "game/game_engine_scoring_globals.h"
#include "game/game_results_incremental_update.h"
#include "memory/datum_index.h"
#include "game/game_state_accessors.h"
#include "game/game_engine_sandbox.h"
#include "networking/network_configuration.h"
#include "networking/network_configuration_types.h"
#include "networking/online/online_achievements.h"
#include "main/levels.h"
#include "game/player_mapping_types.h"
#include "units/unit_types.h"
#include "items/weapon_definitions.h"
#include "tag_files/tag_groups.h"
#include "objects/damage_reporting_types.h"
#include "objects/object_header_access.h"
#include "game/game_simulation_types.h"
// @address 0xa5078 ?user_interface_get_interactive_session@@YA_NPAPAVc_network_session@@@Z
// @address 0xa9e58 ?object_get_origin@@YAPATreal_point3d@@JPAT1@@Z
// @address 0x907a0 ?game_is_playback@@YA_NXZ
// @address 0x2bc098 ?game_conditions_allow_achievement@@YA_NJW4e_achievement@@@Z
// @address 0x219388 ?game_engine_adjust_player_score@@YA_NJJ@Z
// @address 0x258290 game_results_award_achievements_from_finalized_results
// @address 0xa56040 ?g_current_game_results@@3Vc_game_results@@A
// @address 0x8e609c ?g_game_results_globals@@3U0@A
// @address 0x258478 post_game_carnage_mvp_sort_proc
// @address 0x258158 game_results_respond_to_single_achievement_update
// @address 0x2bbf50 ?game_grant_achievement_to_local_player@@YAXW4e_controller_index@@W4e_achievement@@_N@Z
// @address 0x255768 ?game_results_statistic_increment@@YAXJW4e_game_team@@W4e_game_results_statistic@@J@Z
// @address 0x2558b0 ?game_results_statistic_set@@YAXJW4e_game_team@@W4e_game_results_statistic@@J@Z
// @address 0x255b10 ?game_results_player_vs_player_statistic_increment@@YAXJJW4e_game_results_player_vs_player_statistic@@J@Z
// @address 0x257bd8 ?get_machine_index@c_game_results@@QBAJPBUs_machine_identifier@@@Z
// @address 0x257c50 ?get_host_machine_index@c_game_results@@QBAJXZ
// @address 0x257d10 ?fixup_player_machine_references@c_game_results@@QAAXXZ
// @address 0x257e10 ?game_results_count_damage_statistic@@YAJJW4e_game_results_damage_statistic@@W4e_game_results_damage_breakdown_type@@@Z
// @address 0x257ea8 ?game_results_get_maximum_rounds_completed@@YAJXZ
// @address 0x30a438 award_last_human_bonus
// @address 0x2bbdf8 game_grant_achievement_to_player

// @address 0x765118 ?g_game_results_statistic_definitions@@3PAUs_integer_statistic_definition@@A
s_integer_statistic_definition g_game_results_statistic_definitions[k_game_results_statistic_count] = {
    { "games-played", _integer_statistic_aggregate_operation_sum, 0, 1, 1 },
    { "games-completed", _integer_statistic_aggregate_operation_sum, 0, 1, 1 },
    { "games-won", _integer_statistic_aggregate_operation_sum, 0, 1, 1 },
    { "games-tied", _integer_statistic_aggregate_operation_sum, 0, 1, 1 },
    { "rounds-completed", _integer_statistic_aggregate_operation_sum, 0, 32, 6 },
    { "rounds-won", _integer_statistic_aggregate_operation_sum, 0, 32, 6 },
    { "in-round-score", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "in-game-total-score", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "kills", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "assists", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "deaths", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "betrayals", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "suicides", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "most-kills-in-a-row", _integer_statistic_aggregate_operation_sum, 0, 255, 8 },
    { "seconds-alive", _integer_statistic_aggregate_operation_sum, 0, 32767, 15 },
    { "ctf-flag-scores", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "ctf-flag-grabs", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "ctf-flag-carrier-kills", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "ctf-flag-returns", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "assault-bomb-arms", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "assault-bomb-grabs", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "assault-bomb-disarms", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "assault-bomb-detonations", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "oddball-time-with-ball", _integer_statistic_aggregate_operation_sum, 0, 32767, 15 },
    { "oddball-unused", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "oddball-kills-as-carrier", _integer_statistic_aggregate_operation_sum, 0, 32767, 15 },
    { "oddball-ball-carrier-kills", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "king-time-on-hill", _integer_statistic_aggregate_operation_sum, 0, 32767, 15 },
    { "king-total-control-time", _integer_statistic_aggregate_operation_sum, 0, 32767, 15 },
    { "king-unused", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "king-unused", _integer_statistic_aggregate_operation_sum, 0, 32767, 15 },
    { "unused", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "unused", _integer_statistic_aggregate_operation_minimum, 0, 32767, 15 },
    { "unused", _integer_statistic_aggregate_operation_minimum, 0, 32767, 15 },
    { "vip-takedowns", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "vip-kills-as-vip", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "vip-guard-time", _integer_statistic_aggregate_operation_sum, 0, 32767, 15 },
    { "vip-time-as-vip", _integer_statistic_aggregate_operation_sum, 0, 32767, 15 },
    { "vip-lives-as-vip", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "juggernaut-kills", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "juggernaut-kills-as-juggernaut", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "juggernaut-total-control-time", _integer_statistic_aggregate_operation_sum, 0, 32767, 15 },
    { "juggernaut-unused", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "juggernaut-unused", _integer_statistic_aggregate_operation_maximum, 0, 32767, 15 },
    { "territories-owned", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "territories-captures", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "territories-ousts", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "territories-time-in-territory", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "infection-zombie-kills", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "infection-infections", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "infection-time-as-human", _integer_statistic_aggregate_operation_sum, 0, 32767, 15 },
};

// @address 0x765448 ?g_game_results_damage_statistic_definitions@@3PAUs_integer_statistic_definition@@A
s_integer_statistic_definition g_game_results_damage_statistic_definitions[5] = {
    { "damage-kills", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "damage-deaths", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "damage-betrayals", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "damage-suicides", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "damage-headshots", _integer_statistic_aggregate_operation_sum, 0, 32767, 15 },
};

// @address 0x765498 ?g_game_results_player_vs_player_statistic_definitions@@3PAUs_integer_statistic_definition@@A
s_integer_statistic_definition g_game_results_player_vs_player_statistic_definitions[k_game_results_player_vs_player_statistic_count] = {
    { "player-vs-player-kills", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "player-vs-player-deaths", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
};

// @address 0x7654b8 ?g_game_results_medal_statistic_definitions@@3PAUs_integer_statistic_definition@@A
s_integer_statistic_definition g_game_results_medal_statistic_definitions[58] = {
    { "medeal-extermination", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "medeal-perfection", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "medeal-multiple-kill-2", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "medeal-multiple-kill-3", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "medeal-multiple-kill-4", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "medeal-multiple-kill-5", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "medeal-multiple-kill-6", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "medeal-multiple-kill-7", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "medeal-multiple-kill-8", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "medeal-multiple-kill-9", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "medeal-multiple-kill-10", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "medeal-5-kills-in-a-row", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "medeal-10-kills-in-a-row", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "medeal-15-kills-in-a-row", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "medeal-20-kills-in-a-row", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "medeal-25-kills-in-a-row", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "medeal-30-kills-in-a-row", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "medeal-sniper-kill-5", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "medeal-sniper-kill-10", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "medeal-shotgun-kill-5", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "medeal-shotgun-kill-10", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "medeal-collision-kill-5", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "medeal-collision-kill-10", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "medeal-sword-kill-5", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "medeal-sword-kill-10", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "medeal-juggernaut-kill-5", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "medeal-juggernaut-kill-10", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "medeal-zombie-kill-5", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "medeal-zombie-kill-10", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "medeal-human-kill-5", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "medeal-human-kill-10", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "medeal-human-kill-15", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "medeal-koth-kill-5", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "medeal-shotgun-kill-sword", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "medeal-vehicle-impact-kill", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "medeal-vehicle-hijack", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "medeal-aircraft-hijack", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "medeal-deadplayer-kill", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "medeal-player-kill-spreeplayer", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "medeal-spartanlaser-kill", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "medeal-stickygrenade-kill", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "medeal-sniper-kill", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "medeal-bashbehind-kill", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "medeal-bash-kill", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "medeal-flame-kill", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "medeal-driver-assist-gunner", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "medeal-assault-bomb-planted", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "medeal-assault-player-kill-carrier", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "medeal-vip-player-kill-vip", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "medeal-juggernaut-player-kill-juggernaut", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "medeal-oddball-carrier-kill-player", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "medeal-ctf-flag-captured", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "medeal-ctf-flag-player-kill-carrier", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "medeal-ctf-flag-carrier-kill-player", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "medeal-infection-survive", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "unused1", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "unused2", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
    { "unused3", _integer_statistic_aggregate_operation_sum, 0, 1023, 10 },
};

// @address 0x765858 ?g_game_results_achievement_statistic_definitions@@3PAUs_integer_statistic_definition@@A
s_integer_statistic_definition g_game_results_achievement_statistic_definitions[49] = {
    { "_achievement_complete_mission_jungle", _integer_statistic_aggregate_operation_maximum, 0, 1, 1 },
    { "_achievement_complete_mission_base", _integer_statistic_aggregate_operation_maximum, 0, 1, 1 },
    { "_achievement_complete_mission_outskirts", _integer_statistic_aggregate_operation_maximum, 0, 1, 1 },
    { "_achievement_complete_mission_voi", _integer_statistic_aggregate_operation_maximum, 0, 1, 1 },
    { "_achievement_complete_mission_floodvoi", _integer_statistic_aggregate_operation_maximum, 0, 1, 1 },
    { "_achievement_complete_mission_wasteland", _integer_statistic_aggregate_operation_maximum, 0, 1, 1 },
    { "_achievement_complete_mission_citadel", _integer_statistic_aggregate_operation_maximum, 0, 1, 1 },
    { "_achievement_complete_mission_highcharity", _integer_statistic_aggregate_operation_maximum, 0, 1, 1 },
    { "_achievement_complete_mission_halo", _integer_statistic_aggregate_operation_maximum, 0, 1, 1 },
    { "_achievement_complete_campaign_normal", _integer_statistic_aggregate_operation_maximum, 0, 1, 1 },
    { "_achievement_complete_campaign_heroic", _integer_statistic_aggregate_operation_maximum, 0, 1, 1 },
    { "_achievement_complete_campaign_legendary", _integer_statistic_aggregate_operation_maximum, 0, 1, 1 },
    { "_achievement_complete_access_all_terminals", _integer_statistic_aggregate_operation_maximum, 0, 1, 1 },
    { "_achievement_campaign_metagame_guerilla", _integer_statistic_aggregate_operation_maximum, 0, 1, 1 },
    { "_achievement_campaign_metagame_demon", _integer_statistic_aggregate_operation_maximum, 0, 1, 1 },
    { "_achievement_campaign_metagame_cavalier", _integer_statistic_aggregate_operation_maximum, 0, 1, 1 },
    { "_achievement_campaign_metagame_askar", _integer_statistic_aggregate_operation_maximum, 0, 1, 1 },
    { "_achievement_campaign_metagame_exterminator", _integer_statistic_aggregate_operation_maximum, 0, 1, 1 },
    { "_achievement_campaign_metagame_ranger", _integer_statistic_aggregate_operation_maximum, 0, 1, 1 },
    { "_achievement_campaign_metagame_vanguard", _integer_statistic_aggregate_operation_maximum, 0, 1, 1 },
    { "_achievement_campaign_metagame_orpheus", _integer_statistic_aggregate_operation_maximum, 0, 1, 1 },
    { "_achievement_campaign_metagame_reclaimer", _integer_statistic_aggregate_operation_maximum, 0, 1, 1 },
    { "_achievement_iron_skull", _integer_statistic_aggregate_operation_maximum, 0, 1, 1 },
    { "_achievement_black_eye_skull", _integer_statistic_aggregate_operation_maximum, 0, 1, 1 },
    { "_achievement_tough_luck_skull", _integer_statistic_aggregate_operation_maximum, 0, 1, 1 },
    { "_achievement_catch_skull", _integer_statistic_aggregate_operation_maximum, 0, 1, 1 },
    { "_achievement_fog_skull", _integer_statistic_aggregate_operation_maximum, 0, 1, 1 },
    { "_achievement_famine_skull", _integer_statistic_aggregate_operation_maximum, 0, 1, 1 },
    { "_achievement_thunderstorm_skull", _integer_statistic_aggregate_operation_maximum, 0, 1, 1 },
    { "_achievement_tilt_skull", _integer_statistic_aggregate_operation_maximum, 0, 1, 1 },
    { "_achievement_mythic_skull", _integer_statistic_aggregate_operation_maximum, 0, 1, 1 },
    { "_achievement_spartan_recruit", _integer_statistic_aggregate_operation_maximum, 0, 1, 1 },
    { "_achievement_spartan_graduate", _integer_statistic_aggregate_operation_maximum, 0, 1, 1 },
    { "_achievement_spartan_officer", _integer_statistic_aggregate_operation_maximum, 0, 1, 1 },
    { "_achievement_extra_crispy", _integer_statistic_aggregate_operation_maximum, 0, 1, 1 },
    { "_achievement_mvp", _integer_statistic_aggregate_operation_maximum, 0, 1, 1 },
    { "_achievement_triple_kill", _integer_statistic_aggregate_operation_maximum, 0, 1, 1 },
    { "_achievement_overkill", _integer_statistic_aggregate_operation_maximum, 0, 1, 1 },
    { "_achievement_kill_frenzy", _integer_statistic_aggregate_operation_maximum, 0, 1, 1 },
    { "_achievement_triple_sword_kill", _integer_statistic_aggregate_operation_maximum, 0, 1, 1 },
    { "_achievement_mongoose_splatter", _integer_statistic_aggregate_operation_maximum, 0, 1, 1 },
    { "_achievement_melee_kill_x5", _integer_statistic_aggregate_operation_maximum, 0, 1, 1 },
    { "_achievement_sticky_x5", _integer_statistic_aggregate_operation_maximum, 0, 1, 1 },
    { "_achievement_reboard_vehicle", _integer_statistic_aggregate_operation_maximum, 0, 1, 1 },
    { "_achievement_needler_kill_x5", _integer_statistic_aggregate_operation_maximum, 0, 1, 1 },
    { "_achievement_laser_or_missle_kill_banshee", _integer_statistic_aggregate_operation_maximum, 0, 1, 1 },
    { "_achievement_headshot_kill_x10", _integer_statistic_aggregate_operation_maximum, 0, 1, 1 },
    { "_achievement_tripmine_vehicle_kill", _integer_statistic_aggregate_operation_maximum, 0, 1, 1 },
    { "_achievement_full_vehicle_kill", _integer_statistic_aggregate_operation_maximum, 0, 1, 1 },
};


struct s_game_results_incremental;

namespace {
static __forceinline void players_get_machines(unsigned long *machine_valid_mask, s_machine_identifier *machine_identifiers)
{
    const players_global_data *storage = (const players_global_data *)tls_players_globals();
    *machine_valid_mask = storage->machine_valid_mask;
    memcpy(machine_identifiers, storage->machine_identifiers, sizeof(storage->machine_identifiers));
}
}




// @address 0x8e609c ?g_game_results_globals@@3U0@A
struct g_game_results_globals g_game_results_globals;
c_game_results g_current_game_results;

// @address 0x343e0 ?g_game_results_medal_info@@3QBUs_medal_info@@B
// @rdata 0x820343e0..0x820346a4
const s_medal_info g_game_results_medal_info[58] = {
    { _medal_class_special, 2, 0 }, // 0
    { _medal_class_special, 1, 0 }, // 1
    { _medal_class_multikill, 1, 0 }, // 2
    { _medal_class_multikill, 2, 0 }, // 3
    { _medal_class_multikill, 3, 0 }, // 4
    { _medal_class_multikill, 4, 0 }, // 5
    { _medal_class_multikill, 5, 0 }, // 6
    { _medal_class_multikill, 6, 0 }, // 7
    { _medal_class_multikill, 7, 0 }, // 8
    { _medal_class_multikill, 8, 0 }, // 9
    { _medal_class_multikill, 9, 0 }, // 10
    { _medal_class_spree, 1, 0 }, // 11
    { _medal_class_spree, 2, 0 }, // 12
    { _medal_class_spree, 3, 0 }, // 13
    { _medal_class_spree, 4, 0 }, // 14
    { _medal_class_spree, 5, 0 }, // 15
    { _medal_class_spree, 6, 0 }, // 16
    { _medal_class_role_spree, 1, 0 }, // 17
    { _medal_class_role_spree, 2, 0 }, // 18
    { _medal_class_role_spree, 1, 0 }, // 19
    { _medal_class_role_spree, 2, 0 }, // 20
    { _medal_class_role_spree, 1, 0 }, // 21
    { _medal_class_role_spree, 2, 0 }, // 22
    { _medal_class_role_spree, 1, 0 }, // 23
    { _medal_class_role_spree, 2, 0 }, // 24
    { _medal_class_role_spree, 1, 0 }, // 25
    { _medal_class_role_spree, 2, 0 }, // 26
    { _medal_class_role_spree, 1, 0 }, // 27
    { _medal_class_role_spree, 2, 0 }, // 28
    { _medal_class_role_spree, 1, 0 }, // 29
    { _medal_class_role_spree, 2, 0 }, // 30
    { _medal_class_role_spree, 3, 0 }, // 31
    { _medal_class_role_spree, 1, 0 }, // 32
    { _medal_class_circumstance, 0, 0 }, // 33
    { _medal_class_finesse, 0, 0 }, // 34
    { _medal_class_circumstance, 0, 0 }, // 35
    { _medal_class_circumstance, 0, 0 }, // 36
    { _medal_class_circumstance, 0, 0 }, // 37
    { _medal_class_circumstance, 0, 0 }, // 38
    { _medal_class_finesse, 0, 0 }, // 39
    { _medal_class_finesse, 0, 0 }, // 40
    { _medal_class_finesse, 0, 0 }, // 41
    { _medal_class_finesse, 0, 0 }, // 42
    { _medal_class_finesse, 0, 0 }, // 43
    { _medal_class_finesse, 0, 0 }, // 44
    { _medal_class_circumstance, 0, 0 }, // 45
    { _medal_class_objectives, 0, 0 }, // 46
    { _medal_class_objectives, 0, 0 }, // 47
    { _medal_class_objectives, 0, 0 }, // 48
    { _medal_class_objectives, 0, 0 }, // 49
    { _medal_class_objectives, 0, 0 }, // 50
    { _medal_class_objectives, 0, 0 }, // 51
    { _medal_class_objectives, 0, 0 }, // 52
    { _medal_class_objectives, 0, 0 }, // 53
    { _medal_class_objectives, 0, 0 }, // 54
    { _medal_class_objectives, 0, 0 }, // 55
    { _medal_class_objectives, 0, 0 }, // 56
    { _medal_class_objectives, 0, 0 }, // 57
};

// @address 0x345b0 ?g_game_results_damage_type_descriptions@@3QBUe_game_results_damage_type_description@@B
const e_game_results_damage_type_description g_game_results_damage_type_descriptions[61] = {
    { _game_results_damage_breakdown_type_none }, // 0
    { _game_results_damage_breakdown_type_none }, // 1
    { _game_results_damage_breakdown_type_none }, // 2
    { _game_results_damage_breakdown_type_melee }, // 3
    { _game_results_damage_breakdown_type_none }, // 4
    { _game_results_damage_breakdown_type_weapon }, // 5
    { _game_results_damage_breakdown_type_weapon }, // 6
    { _game_results_damage_breakdown_type_weapon }, // 7
    { _game_results_damage_breakdown_type_weapon }, // 8
    { _game_results_damage_breakdown_type_weapon }, // 9
    { _game_results_damage_breakdown_type_weapon }, // 10
    { _game_results_damage_breakdown_type_weapon }, // 11
    { _game_results_damage_breakdown_type_weapon }, // 12
    { _game_results_damage_breakdown_type_weapon }, // 13
    { _game_results_damage_breakdown_type_weapon }, // 14
    { _game_results_damage_breakdown_type_weapon }, // 15
    { _game_results_damage_breakdown_type_weapon }, // 16
    { _game_results_damage_breakdown_type_weapon }, // 17
    { _game_results_damage_breakdown_type_weapon }, // 18
    { _game_results_damage_breakdown_type_weapon }, // 19
    { _game_results_damage_breakdown_type_weapon }, // 20
    { _game_results_damage_breakdown_type_weapon }, // 21
    { _game_results_damage_breakdown_type_weapon }, // 22
    { _game_results_damage_breakdown_type_weapon }, // 23
    { _game_results_damage_breakdown_type_weapon }, // 24
    { _game_results_damage_breakdown_type_melee }, // 25
    { _game_results_damage_breakdown_type_melee }, // 26
    { _game_results_damage_breakdown_type_grenade }, // 27
    { _game_results_damage_breakdown_type_grenade }, // 28
    { _game_results_damage_breakdown_type_grenade }, // 29
    { _game_results_damage_breakdown_type_grenade }, // 30
    { _game_results_damage_breakdown_type_melee }, // 31
    { _game_results_damage_breakdown_type_melee }, // 32
    { _game_results_damage_breakdown_type_none }, // 33
    { _game_results_damage_breakdown_type_melee }, // 34
    { _game_results_damage_breakdown_type_weapon }, // 35
    { _game_results_damage_breakdown_type_weapon }, // 36
    { _game_results_damage_breakdown_type_weapon }, // 37
    { _game_results_damage_breakdown_type_weapon }, // 38
    { _game_results_damage_breakdown_type_vehicle }, // 39
    { _game_results_damage_breakdown_type_vehicle }, // 40
    { _game_results_damage_breakdown_type_vehicle }, // 41
    { _game_results_damage_breakdown_type_vehicle }, // 42
    { _game_results_damage_breakdown_type_vehicle }, // 43
    { _game_results_damage_breakdown_type_vehicle }, // 44
    { _game_results_damage_breakdown_type_vehicle }, // 45
    { _game_results_damage_breakdown_type_vehicle }, // 46
    { _game_results_damage_breakdown_type_vehicle }, // 47
    { _game_results_damage_breakdown_type_vehicle }, // 48
    { _game_results_damage_breakdown_type_vehicle }, // 49
    { _game_results_damage_breakdown_type_vehicle }, // 50
    { _game_results_damage_breakdown_type_vehicle }, // 51
    { _game_results_damage_breakdown_type_vehicle }, // 52
    { _game_results_damage_breakdown_type_vehicle }, // 53
    { _game_results_damage_breakdown_type_vehicle }, // 54
    { _game_results_damage_breakdown_type_vehicle }, // 55
    { _game_results_damage_breakdown_type_weapon }, // 56
    { _game_results_damage_breakdown_type_weapon }, // 57
    { _game_results_damage_breakdown_type_none }, // 58
    { _game_results_damage_breakdown_type_none }, // 59
    { _game_results_damage_breakdown_type_weapon }, // 60
};
// @rdata-end

// @address 0x80b964 g_pgcr_sort_game_results
extern "C" {
const c_game_results *g_pgcr_sort_game_results = 0;
}

// @address 0x11bcbc7 g_game_results_player_left
extern "C" {
bool g_game_results_player_left = false;
}


static __forceinline bool game_results_get_game_recording() { return g_game_results_globals.recording; }


static __forceinline bool stats_available(void)
{
    return g_current_game_results.initialized && g_current_game_results.finalized;
}
static __forceinline bool game_results_player_exists(long player_absolute_index)
{
    return g_current_game_results.players[player_absolute_index].exists;
}
__forceinline long game_results_statistic_get_direct(long player_absolute_index, e_game_team team_index, e_game_results_statistic statistic)
{
    c_game_results *game_results = &g_current_game_results;
    long value = NONE;

    if (player_absolute_index != NONE)
    {
        value = game_results->statistics.player[player_absolute_index].statistics[statistic].value;
    }
    if (team_index >= 0 && team_index < k_maximum_teams)
    {
        value = game_results->statistics.team[team_index].statistics[statistic].value;
    }
    return value;
}

// @address 0x2552d0 ?game_results_notify_player_indices_changed@@YAXXZ
void game_results_notify_player_indices_changed()
{
    if (game_results_get_game_recording() && !game_results_get_game_finalized()) {
        c_game_results *game_results = &g_current_game_results;
        long old_player_indices[16];
        long new_player_indices[16];
        for (long player_index = 0; player_index < 16; ++player_index) {
            old_player_indices[player_index] = NONE;
            new_player_indices[player_index] = NONE;
        }
        for (long player_index = 0; player_index < 16; ++player_index) {
            player_datum *player = (player_datum *)datum_try_and_get_absolute(player_data, player_index);
            if (player) {
                for (long old_player_index = 0; old_player_index < 16; ++old_player_index) {
                    if (game_results->players[old_player_index].exists &&
                        memcmp(player->player_identifier.identifier,
                game_results->players[old_player_index].identifier, sizeof(player->player_identifier.identifier)) == 0)
                    {
                        if (new_player_indices[old_player_index] == NONE) {
                            new_player_indices[old_player_index] = player_index;
                            old_player_indices[player_index] = old_player_index;
                        }
                        break;
                    }
                }
            }
        }
        s_game_results_player_data old_player_data[16];
        memcpy(old_player_data, game_results->players, sizeof(old_player_data));
        for (long player_index = 0; player_index < 16; ++player_index) {
            player_datum *player = (player_datum *)datum_try_and_get_absolute(player_data, player_index);
            long old_player_index = old_player_indices[player_index];
            if (player) {
                if (old_player_index == NONE) {
                    game_results->players[player_index].exists = true;
                    memcpy(game_results->players[player_index].identifier, player->player_identifier.identifier, sizeof(player->player_identifier.identifier));
                    game_results->players[player_index].configuration = player->configuration;
                    game_results->players[player_index].standing = NONE;
                    game_results->players[player_index].machine_index = NONE;
                } else {
                    game_results->players[player_index] = old_player_data[old_player_index];
                }
            }
        }
        s_game_results_player_statistics old_player_statistics[16];
        memcpy(old_player_statistics, game_results->statistics.player, sizeof(old_player_statistics));
        for (long player_index = 0; player_index < 16; ++player_index) {
            long old_player_index = old_player_indices[player_index];
            if (old_player_index == NONE)
                memset(&game_results->statistics.player[player_index], 0, sizeof(s_game_results_player_statistics));
            else
                game_results->statistics.player[player_index] = old_player_statistics[old_player_index];
        }
        unsigned short old_player_vs_player_statistics[16][16][2];
        memcpy(old_player_vs_player_statistics, game_results->statistics.pvp_stats, sizeof(old_player_vs_player_statistics));
        for (long player_index = 0; player_index < 16; ++player_index) {
            for (long opponent_index = 0; opponent_index < 16; ++opponent_index) {
                long old_opponent_index = old_player_indices[opponent_index];
                long old_player_index = old_player_indices[player_index];
                if (old_opponent_index != NONE && old_player_index != NONE)
                    memcpy(game_results->statistics.pvp_stats[player_index][opponent_index],
                        old_player_vs_player_statistics[old_player_index][old_opponent_index], sizeof(unsigned short) * 2);
                else
                    memset(game_results->statistics.pvp_stats[player_index][opponent_index], 0, sizeof(unsigned short) * 2);
            }
        }
        for (unsigned long event_index = 0; event_index < 1000; ++event_index) {
            s_game_results_event *event = &game_results->events[event_index];
            for (long index = 0; index < 2; ++index) {
                long old_player_index = event->player_indices[index];
                if (old_player_index != NONE && old_player_index >= 0 && old_player_index < 16)
                    event->player_indices[index] = (signed char)new_player_indices[old_player_index];
                else
                    event->player_indices[index] = NONE;
            }
        }
        game_results->fixup_player_machine_references();
    }
}

// @address 0x2556c0 ?game_results_notify_active_teams_changed@@YAXXZ
void game_results_notify_active_teams_changed()
{
    if (game_results_get_game_recording() && !game_results_get_game_finalized()) {
        c_game_results *game_results = &g_current_game_results;
        for (e_game_team team = _campaign_team_default; team < k_maximum_teams; team = (e_game_team)(team + 1)) {
            s_game_results_team_data *team_data = &game_results->teams.team[team];
            bool team_active = game_engine_is_team_ever_active(team);
            if (team_active && !team_data->exists)
                team_data->exists = true;
        }
    }
}

void game_results_statistic_increment(long player_absolute_index, e_game_team team_index, e_game_results_statistic statistic, long amount)
{
    if (g_game_results_globals.recording && !g_game_results_globals.recording_paused) {
        int minimum = g_game_results_statistic_definitions[statistic].minimum_value;
        int maximum = g_game_results_statistic_definitions[statistic].maximum_value;
        if (player_absolute_index != NONE && g_current_game_results.players[player_absolute_index].exists) {
            s_integer_statistic *stat = &g_current_game_results.statistics.player[player_absolute_index].statistics[statistic];
            int value = stat->value + amount;
            stat->value = MIN(MAX(value, minimum), maximum);
        }
        if (team_index >= 0 && (unsigned long)team_index < k_maximum_teams && g_current_game_results.teams.team[team_index].exists) {
            s_integer_statistic *stat = &g_current_game_results.statistics.team[team_index].statistics[statistic];
            int value = stat->value + amount;
            stat->value = MIN(MAX(value, minimum), maximum);
        }
    }
}

void game_results_statistic_set(long player_absolute_index, e_game_team team_index, e_game_results_statistic statistic, long value)
{
  if (g_game_results_globals.recording && !g_game_results_globals.recording_paused) {
    long minimum = g_game_results_statistic_definitions[statistic].minimum_value;
    long maximum = g_game_results_statistic_definitions[statistic].maximum_value;
    if (player_absolute_index != NONE) {
      unsigned short *entry = &g_current_game_results.statistics.player[player_absolute_index].values[statistic];
      *entry = (*entry & 1) | (MIN(MAX(value, minimum), maximum) << 1);
    }
    if (team_index >= 0 && (unsigned long)team_index < k_maximum_teams && g_current_game_results.teams.team[team_index].exists) {
      unsigned short *entry = &g_current_game_results.statistics.team[team_index].values[statistic];
      *entry = (*entry & 1) | (MIN(MAX(value, minimum), maximum) << 1);
    }
  }
}

// @address 0x2559d8 ?game_results_set_final_player_score_and_standing@@YAXJJJ@Z
void game_results_set_final_player_score_and_standing(long player_absolute_index, long score, long standing)
{
    if (game_results_get_game_recording() && !game_results_get_game_finalized() && player_absolute_index != NONE &&
        g_current_game_results.players[player_absolute_index].exists)
    {
        g_current_game_results.players[player_absolute_index].score = (short)score;
        g_current_game_results.players[player_absolute_index].standing = (signed char)standing;
    }
}

// @address 0x255a50 ?game_results_set_final_team_score_and_standing@@YAXW4e_game_team@@JJ@Z
void game_results_set_final_team_score_and_standing(e_game_team team_index, long score, long standing)
{
    if (game_results_get_game_recording() && !game_results_get_game_finalized() && team_index >= 0 && (unsigned long)team_index < k_maximum_teams &&
        g_current_game_results.teams.team[team_index].exists)
    {
        long value;
        if (score > -32768 && score < 32767)
            value = score;
        else if (score <= -32768)
            value = -32768;
        else
            value = 32767;
        g_current_game_results.teams.team[team_index].score = (short)value;
        g_current_game_results.teams.team[team_index].standing = (signed char)standing;
    }
}

void game_results_player_vs_player_statistic_increment(
    long subject_player_absolute_index, long reference_player_absolute_index, e_game_results_player_vs_player_statistic statistic, long amount)
{
  if (g_game_results_globals.recording && !g_game_results_globals.recording_paused) {
    long minimum = g_game_results_player_vs_player_statistic_definitions[statistic].minimum_value;
    long maximum = g_game_results_player_vs_player_statistic_definitions[statistic].maximum_value;
    unsigned short *entry = &g_current_game_results.statistics.pvp_stats[subject_player_absolute_index][reference_player_absolute_index][statistic];
    long value = (*entry >> 1) + 1;
    *entry = (*entry & 1) | (MIN(MAX(value, minimum), maximum) << 1);
  }
}

// @address 0x255bb8 game_results_damage_statistic_increment
extern "C" void game_results_damage_statistic_increment(long player_absolute_index, long statistic, long damage_type, long amount)
{
    if (g_game_results_globals.recording && !g_game_results_globals.recording_paused) {
        s_game_results_damage_statistics *stats = &g_current_game_results.statistics.player[player_absolute_index].damage_statistics[damage_type];
        stats->valid = true;
        s_integer_statistic *value = &g_current_game_results.statistics.player[player_absolute_index].damage_statistics[damage_type].statistics[statistic];
        long minimum = g_game_results_damage_statistic_definitions[statistic].minimum_value;
        long maximum = g_game_results_damage_statistic_definitions[statistic].maximum_value;
        value->value = MIN(MAX(value->value + 1, minimum), maximum);
    }
}

// @address 0x255c90 ?game_results_insert_event@@YAXPBUs_game_results_event@@@Z
void game_results_insert_event(const s_game_results_event *event)
{
    if (game_results_get_game_recording() && !g_game_results_globals.recording_paused) {
        long event_index = g_game_results_globals.next_game_event_index;
        g_current_game_results.events[event_index] = *event;
        g_game_results_globals.next_game_event_index = (unsigned long)(event_index + 1) % 1000;
    }
}


static __forceinline unsigned long game_results_get_system_seconds()
{
    return (unsigned long)_time64(0);
}

static __forceinline long game_results_tracked_damage_type(unsigned char damage_reporting_info)
{
    return damage_reporting_info >> 2;
}

// @address 0x255d18 ?game_results_insert_kill_event@@YAXJJE@Z
void game_results_insert_kill_event(long killing_player_index, long dead_player_index, unsigned char damage_reporting_info)
{
    if (game_results_get_game_recording() && !g_game_results_globals.recording_paused) {
        bool positions_valid = true;
        s_game_results_event event;
        memset(&event.player_indices[0], 0, sizeof(event) - offsetof(s_game_results_event, player_indices));
        event.type = _game_results_event_type_kill;
        event.player_indices[0] = (signed char)killing_player_index;
        event.player_indices[1] = (signed char)dead_player_index;
        unsigned long now = game_results_get_system_seconds();
        event.kill.kill_type = game_results_tracked_damage_type(damage_reporting_info);
        event.kill.time = now - g_current_game_results.start_time;
        positions_valid = positions_valid && game_results_get_player_position(killing_player_index, &event.kill.positions[0]);
        positions_valid = positions_valid && game_results_get_player_position(dead_player_index, &event.kill.positions[1]);
        if (positions_valid)
            game_results_insert_event(&event);
    }
}

// @address 0x255e00 ?game_results_insert_carry_event@@YAXJW4e_game_results_event_carry_type@@J@Z
void game_results_insert_carry_event(long player_index, e_game_results_event_carry_type carry_type, long weapon_index)
{
    if (game_results_get_game_recording() && !g_game_results_globals.recording_paused) {
        unsigned long now = game_results_get_system_seconds();
        if (now - g_game_results_globals.game_event_timer > 1) {
            s_game_results_event event;
            memset(&event.player_indices[0], 0, sizeof(event) - offsetof(s_game_results_event, player_indices));
            event.player_indices[0] = (signed char)player_index;
            event.type = _game_results_event_type_carry;
            event.player_indices[1] = NONE;
            unsigned long seconds = game_results_get_system_seconds();
            event.carry.type = carry_type;
            event.carry.weapon_index = weapon_index;
            event.carry.time = seconds - g_current_game_results.start_time;
            if (game_results_get_player_position(player_index, &event.carry.position))
                game_results_insert_event(&event);
            g_game_results_globals.game_event_timer = now;
        }
    }
}

// @address 0x257a10 ?get_first_unreferenced_machine_index@c_game_results@@QAAJXZ
long c_game_results::get_first_unreferenced_machine_index()
{
    long result = NONE;
    unsigned long referenced_machines = 0;
    unsigned long player_machine_valid_mask;
    s_machine_identifier player_machines[16];
    players_get_machines(&player_machine_valid_mask, player_machines);
    for (long player_index = 0; player_index < 16; ++player_index) {
        s_game_results_player_data *result_player_data = &players[player_index];
        player_datum *player = (player_datum *)datum_try_and_get_absolute(player_data, player_index);
        if (player) {
            if (player->machine_index != NONE)
                result_player_data->machine_index = (signed char)get_machine_index(&player_machines[player->machine_index]);
        }
        if (result_player_data->exists && result_player_data->machine_index != NONE)
            referenced_machines |= 1 << result_player_data->machine_index;
    }
    for (unsigned long machine_index = 0; machine_index < 16; ++machine_index) {
        if ((referenced_machines & (1 << machine_index)) == 0) {
            result = machine_index;
            break;
        }
    }
    return result;
}

// @address 0x257b20 ?add_machine@c_game_results@@QAAJPBUs_machine_identifier@@@Z
long c_game_results::add_machine(const s_machine_identifier *machine_identifier)
{
    long machine_index = NONE;
    for (unsigned long index = 0; index < 16; ++index)
    {
        if (!entries[index].valid)
        {
            machine_index = index;
            break;
        }
    }
    if (machine_index == NONE)
        machine_index = get_first_unreferenced_machine_index();
    if (machine_index != NONE)
    {
        memset(&entries[machine_index], 0, sizeof(entries[machine_index]));
        entries[machine_index].valid = true;
        entries[machine_index].identifier = *machine_identifier;
    }
    return machine_index;
}

// @address 0x257f98 game_results_notify_machine_left_gracefully (guessed name)
// TU2: a machine that leaves mid-game is marked excluded in the current game results.
void game_results_notify_machine_left_gracefully(const s_machine_identifier *identifier)
{
    if (!g_game_results_globals.recording || g_current_game_results.finalized)
        return;
    for (unsigned long i = 0; i < 16; i++) {
        s_entry *entry = &g_current_game_results.entries[i];
        if (entry->valid != 0 && memcmp(entry->key, identifier->identifier, sizeof(identifier->identifier)) == 0) {
            entry->excluded = 1;
            return;
        }
    }
}

long c_game_results::get_machine_index(const s_machine_identifier *machine_identifier) const
{
    long result = -1;
    for (unsigned long i = 0; i < 16 && result == -1; i++) {
        const s_entry *entry = &this->entries[i];
        if (entry->valid != 0 && memcmp(entry->key, machine_identifier->identifier, sizeof(machine_identifier->identifier)) == 0)
            result = i;
    }
    return result;
}

long c_game_results::get_host_machine_index() const
{
    long result = -1;
    for (unsigned int i = 0; i < 16 && result == -1; i++) {
        const unsigned char *entry = (const unsigned char *)&g_current_game_results + 0xeff0 + i * 22;
        if (entry[6] != 0 && entry[8] != 0)
            result = i;
    }
    return result;
}

void c_game_results::fixup_player_machine_references(void)
{
    s_machine_identifier machines[16];
    const players_global_data *storage = (const players_global_data *)tls_players_globals();
    memcpy(machines, storage->machine_identifiers, sizeof(machines));
    unsigned long player_index = 0;
    signed char *machine_index = &this->players[0].machine_index;
    do {
        s_data_array *array = player_data;
        if (player_index != 0xffffffff && 0 <= (int)player_index && (int)player_index < array->count) {
            player_datum *reference = (player_datum *)(array->data + array->size * player_index);
            if (reference->identifier != 0 && reference->machine_index != NONE && *machine_index == NONE) {
                signed char result = (signed char)this->get_machine_index(&machines[reference->machine_index]);
                *machine_index = result;
                if (result == NONE) {
                    result = (signed char)this->add_machine(&machines[reference->machine_index]);
                    *machine_index = result;
                }
            }
        }
        player_index = player_index + 1;
        machine_index += sizeof(s_game_results_player_data);
    } while (player_index < 0x10);
}

long game_results_count_damage_statistic(long absolute_player_index, e_game_results_damage_statistic damage_statistic, e_game_results_damage_breakdown_type breakdown_type)
{
  long result = 0;
  if (stats_available()) {
    const unsigned short *values = g_current_game_results.statistics.player[absolute_player_index].values;
    for (long i = 0; i < 61; i++) {
      if (breakdown_type == _game_results_damage_breakdown_type_any || g_game_results_damage_type_descriptions[i].breakdown_type == breakdown_type)
        result += values[159 + damage_statistic + i * 6] >> 1;
    }
  }
  return result;
}

long game_results_get_maximum_rounds_completed(void)
{
    long maximum_rounds_completed = 0;
    for (long player_absolute_index = 0; player_absolute_index < 16; player_absolute_index++)
    {
        if (game_results_player_exists(player_absolute_index))
        {
            long rounds_completed = game_results_statistic_get_direct(player_absolute_index, _game_team_none, _game_results_statistic_rounds_completed);
            maximum_rounds_completed = MAX(maximum_rounds_completed, rounds_completed);
        }
    }
    return maximum_rounds_completed;
}



// @address 0x258028 game_results_get_player_position
unsigned char game_results_get_player_position(long player_index, real_point3d *position_out)
{
    bool result = false;
    player_datum *player = &((player_datum *)player_data->data)[datum_index_to_absolute_index(player_index)];
    long unit_index = -1;
    if (player->unit_index != -1)
        unit_index = player->unit_index;
    else if (player->dead_unit_index != -1)
        unit_index = player->dead_unit_index;
    if (unit_index != -1) {
        object_get_origin(unit_index, position_out);
        result = true;
    }
    return result;
}


typedef char game_results_player_team_offset[(offsetof(s_game_results_player_data, configuration.host.team_index) == 248) ? 1 : -1];
typedef char game_results_player_score_offset[(offsetof(s_game_results_player_data, score) == 300) ? 1 : -1];


static __forceinline long game_results_sort_statistic(
    const s_game_results_player_statistics *first,
    const s_game_results_player_statistics *second,
    e_game_results_statistic statistic)
{
    unsigned long second_value = second->statistics[statistic].value;
    unsigned long first_value = first->statistics[statistic].value;
    long result = 0;
    if (first_value > second_value)
        result = -1;
    else if (first_value < second_value)
        result = 1;
    return result;
}

static __forceinline long game_results_sort_statistic_alt(
    const s_game_results_player_statistics *first,
    const s_game_results_player_statistics *second,
    e_game_results_statistic statistic)
{
    unsigned long first_value;
    unsigned long second_value;
    second_value = second->statistics[statistic].value;
    first_value = first->statistics[statistic].value;
    long result = 0;
    if (second_value > first_value)
        result = -1;
    else if (second_value < first_value)
        result = 1;
    return result;
}

extern "C" {
}

static __forceinline const unsigned char *game_results_player_machine_key(const s_game_results_player_data *player)
{
    signed char machine_index = player->machine_index;
    const unsigned char *results = (const unsigned char *)&g_current_game_results;
    if (results[0xeff6 + machine_index * 22])
        return results + 0xeff0 + machine_index * 22;
    return 0;
}

// 0x247518
extern "C" void game_results_respond_to_single_achievement_update(long game_results_absolute_player_index, e_achievement achievement)
{
    s_game_results_player_data *player = &g_current_game_results.players[game_results_absolute_player_index];
    if (player->exists) {
        if ((signed char)player->machine_index >= 0 && (unsigned char)player->machine_index < 16) {
            long index = game_options_get_game_options_player_index_from_player_identifier(player->identifier, game_results_player_machine_key(player));
            if (index >= 0 && (unsigned long)index < 16) {
                game_player_options *options_player = &tls_game_globals()->options.players[index];
                if (options_player->valid && options_player->controller_index >= 0 && options_player->controller_index < k_number_of_controllers) {
                    if (memcmp(options_player->machine_identifier.identifier,
                        &g_transport_security_globals.local_unique_identifier, sizeof(options_player->machine_identifier.identifier)) == 0)
                        game_grant_achievement_to_local_player((e_controller_index)options_player->controller_index, achievement, false);
                }
            }
        }
    }
}

// @address 0x258360 post_game_carnage_players_sort_proc
extern "C" int post_game_carnage_players_sort_proc(const void *a, const void *b)
{
    int result = 0;
    long first_index = *(const long *)a;
    long second_index = *(const long *)b;
    const s_game_results_player_data *first_player = &g_pgcr_sort_game_results->players[first_index];
    const s_game_results_player_data *second_player = &g_pgcr_sort_game_results->players[second_index];
    if (g_pgcr_sort_game_results->teams_enabled)
    {
        long second_team = ((const s_game_results_player_data *)second_player)->configuration.host.team_index;
        long first_team = ((const s_game_results_player_data *)first_player)->configuration.host.team_index;
        long first_standing = g_pgcr_sort_game_results->teams.team[first_team].standing;
        long second_standing = g_pgcr_sort_game_results->teams.team[second_team].standing;
        if (first_standing < second_standing)
            result = -1;
        else if (first_standing > second_standing)
            result = 1;
        else if (first_team < second_team)
            result = -1;
        else if (first_team > second_team)
            result = 1;
    }
    if (result == 0)
    {
        if (first_player->standing < second_player->standing)
            result = -1;
        else if (first_player->standing > second_player->standing)
            result = 1;
        else if ((intptr_t)a < (intptr_t)b)
            result = -1;
        else if ((intptr_t)a > (intptr_t)b)
            result = 1;
    }
    return result;
}

extern "C" int post_game_carnage_mvp_sort_proc(const void *a, const void *b)
{
    int result = 0;
    long first_index = *(const long *)a;
    long second_index = *(const long *)b;
    const s_game_results_player_data *first_player = &g_pgcr_sort_game_results->players[first_index];
    const s_game_results_player_statistics *first_stats = &g_pgcr_sort_game_results->statistics.player[first_index];
    const s_game_results_player_data *second_player = &g_pgcr_sort_game_results->players[second_index];
    const s_game_results_player_statistics *second_stats = &g_pgcr_sort_game_results->statistics.player[second_index];
    if ((bool)g_pgcr_sort_game_results->teams_enabled)
    {
        switch (g_pgcr_sort_game_results->game_variant.get_game_engine_index())
        {
        case _game_engine_type_ctf:
            result = game_results_sort_statistic(first_stats, second_stats, _game_results_statistic_ctf_flag_scores);
            if (result == 0)
            {
                result = carnage_players_compare_teamplay_performance(
                    (const s_game_results_player_data *)first_player, (const s_game_results_player_data *)second_player);
                if (result == 0)
                {
                    result = game_results_sort_statistic(first_stats, second_stats, _game_results_statistic_ctf_flag_grabs);
                    if (result == 0)
                    {
                        result = game_results_sort_statistic(first_stats, second_stats, _game_results_statistic_ctf_flag_returns);
                        if (result == 0)
                            result = game_results_sort_statistic(first_stats, second_stats, _game_results_statistic_kills);
                    }
                }
            }
            break;

        case _game_engine_type_slayer:
            result = game_results_sort_statistic(first_stats, second_stats, _game_results_statistic_kills);
            if (result == 0)
            {
                result = carnage_players_compare_teamplay_performance(
                    (const s_game_results_player_data *)first_player, (const s_game_results_player_data *)second_player);
                if (result == 0)
                {
                    result = -game_results_sort_statistic_alt(first_stats, second_stats, _game_results_statistic_deaths);
                    if (result == 0)
                        result = game_results_sort_statistic(first_stats, second_stats, _game_results_statistic_assists);
                }
            }
            break;

        case _game_engine_type_oddball:
            result = game_results_sort_statistic(first_stats, second_stats, _game_results_statistic_oddball_time_with_ball);
            if (result == 0)
            {
                result = carnage_players_compare_teamplay_performance(
                    (const s_game_results_player_data *)first_player, (const s_game_results_player_data *)second_player);
                if (result == 0)
                    result = game_results_sort_statistic(first_stats, second_stats, _game_results_statistic_kills);
            }
            break;

        case _game_engine_type_king:
            result = game_results_sort_statistic(first_stats, second_stats, _game_results_statistic_king_time_in_hill);
            if (result == 0)
            {
                result = carnage_players_compare_teamplay_performance(
                    (const s_game_results_player_data *)first_player, (const s_game_results_player_data *)second_player);
                if (result == 0)
                    result = game_results_sort_statistic(first_stats, second_stats, _game_results_statistic_kills);
            }
            break;

        case _game_engine_type_vip:
            result = game_results_sort_statistic(first_stats, second_stats, _game_results_statistic_vip_takedowns);
            if (result == 0)
            {
                result = carnage_players_compare_teamplay_performance(
                    (const s_game_results_player_data *)first_player, (const s_game_results_player_data *)second_player);
                if (result == 0)
                {
                    result = game_results_sort_statistic(first_stats, second_stats, _game_results_statistic_vip_time_as_vip);
                    if (result == 0)
                        result = game_results_sort_statistic(first_stats, second_stats, _game_results_statistic_kills);
                }
            }
            break;

        case _game_engine_type_juggernaut:
            result = game_results_sort_statistic(first_stats, second_stats, _game_results_statistic_juggernaut_juggernaut_kills);
            break;

        case _game_engine_type_territories:
            result = game_results_sort_statistic(first_stats, second_stats, _game_results_statistic_territories_captured);
            if (result == 0)
            {
                result = carnage_players_compare_teamplay_performance(
                    (const s_game_results_player_data *)first_player, (const s_game_results_player_data *)second_player);
                if (result == 0)
                    result = game_results_sort_statistic(first_stats, second_stats, _game_results_statistic_kills);
            }
            break;

        case _game_engine_type_assault:
            result = game_results_sort_statistic(first_stats, second_stats, _game_results_statistic_assault_bomb_detonations);
            if (result == 0)
            {
                result = carnage_players_compare_teamplay_performance(
                    (const s_game_results_player_data *)first_player, (const s_game_results_player_data *)second_player);
                if (result == 0)
                {
                    result = game_results_sort_statistic(first_stats, second_stats, _game_results_statistic_assault_bomb_disarms);
                    if (result == 0)
                        result = game_results_sort_statistic(first_stats, second_stats, _game_results_statistic_kills);
                }
            }
            break;

        case _game_engine_type_infection:
            result = game_results_sort_statistic(first_stats, second_stats, _game_results_statistic_infection_zombie_kills);
            if (result == 0)
                result = game_results_sort_statistic(first_stats, second_stats, _game_results_statistic_kills);
            break;
        }
    }
    return result;
}

// @address 0x2589c0 carnage_players_compare_teamplay_performance
int carnage_players_compare_teamplay_performance(const s_game_results_player_data *player_a, const s_game_results_player_data *player_b)
{
    int result = 0;
    float a_denominator = (float)g_pgcr_sort_game_results->teams.team[player_a->configuration.host.team_index].score;
    float b_denominator = (float)g_pgcr_sort_game_results->teams.team[player_b->configuration.host.team_index].score;
    float a_ratio = a_denominator > 0.0f ? (float)player_a->score / a_denominator : 0.0f;
    float b_ratio = 0.0f;
    if (b_denominator > 0.0f)
        b_ratio = (float)player_b->score / b_denominator;
    if (a_ratio > b_ratio)
        result = -1;
    else if (a_ratio < b_ratio)
        result = 1;
    return result;
}




// @address 0x80b968 g_game_results_network_statistics


// @address 0x25bb48 game_results_update_network_statistics
void game_results_update_network_statistics(void)
{
    c_network_session *session = NULL;
    g_game_results_network_statistics.squad = false;
    g_game_results_network_statistics.group = false;
    memset(g_game_results_network_statistics.peers, 0, sizeof(g_game_results_network_statistics.peers));

    if (user_interface_get_interactive_session(&session))
    {
        bool in_game = (unsigned long)session->m_local_state >= _network_session_state_peer_established && (unsigned long)session->m_local_state < _network_session_state_election;
        if (in_game)
        {
            g_game_results_network_statistics.squad = session->m_session_type == _network_session_type_squad;
            g_game_results_network_statistics.group = session->m_session_type == _network_session_type_group;

            const c_network_session_membership *membership = session->get_session_membership();
            for (long peer_index = membership->get_first_peer();
                 peer_index != -1;
                 peer_index = membership->get_next_peer(peer_index))
            {
                s_game_results_network_peer_statistics *peer_stats = &g_game_results_network_statistics.peers[peer_index];
                const s_network_session_peer *peer = membership->get_peer(peer_index);

                peer_stats->valid = 1;
                peer_stats->has_gamestate_bonus = peer->properties.has_hard_drive;
                peer_stats->party_nonce = peer->party_nonce;
                peer_stats->secure_address = peer->secure_address;
                peer_stats->peer_version = peer->network_version_number;
                peer_stats->downstream_bandwidth = peer->properties.peer_estimated_downstream_bandwidth_bps;
                peer_stats->upstream_bandwidth = peer->properties.peer_estimated_upstream_bandwidth_bps;
                peer_stats->nat_type = peer->properties.peer_nat_type;
                peer_stats->peer_connectivity_mask = peer->properties.peer_connectivity.peer_to_peer_connectivity_mask;
                peer_stats->peer_probe_mask = peer->properties.peer_connectivity.peer_to_peer_probed_mask;
            }
        }
    }
}

// @address 0x8e6434 infection_variant

extern "C" void award_last_human_bonus(long player_index)
{
    int medal_data[4];
    game_engine_adjust_player_score(player_index, infection_variant->m_last_man_bonus_points);
    if (player_index != -1) {
        medal_data[0] = 0;
        ::game_engine_award_medal(_game_results_medal_infection_survive, (unsigned short)player_index, (int)player_index, -1, (int *)(medal_data));
    }
}


extern "C" void game_grant_achievement_to_player(short player_index, e_achievement achievement)
{
    if (game_is_playback())
        return;
    bool skip = false;
    if (tls_game_globals()->options.game_simulation == _game_simulation_distributed_client)
        skip = true;
    if (skip)
        return;
    unsigned short player = (unsigned short)player_index;
    player_datum *players = &((player_datum *)player_data->data)[player];
    long index = game_options_get_game_options_player_index_from_player_identifier(players->player_identifier.identifier, players->machine_identifier.identifier);
    if ((unsigned long)index > 15)
        return;
    if (!game_conditions_allow_achievement(index, achievement))
        return;
    if (player_is_on_local_machine(player))
        game_grant_achievement_to_local_player((e_controller_index)players->machine_controller_index, achievement, true);
    if (tls_game_globals()->options.game_mode != _game_mode_multiplayer)
        return;
    bool skip_simulation = false;
    if (tls_game_globals()->options.game_simulation == _game_simulation_distributed_client)
        skip_simulation = true;
    if (skip_simulation)
        return;
    // TU2: the game results only keep the original 49 achievements; the map pack and Vidmaster ones
    // are not recorded.
    if ((unsigned long)achievement > _achievement_full_vehicle_kill)
        return;
    if (!g_game_results_globals.recording || g_game_results_globals.recording_paused)
        return;
    if (!g_current_game_results.players[player].exists)
        return;
    unsigned short *values = &g_current_game_results.statistics.player[0].values[109];
    long value_index = player * 524 + achievement;
    values[value_index] = (values[value_index] & 1) | 2;
    game_results_respond_to_single_achievement_update(player, achievement);
}


// PC link: unify incremental replication with g_current_game_results (on Xbox both share 0xa33f80).
static_assert(sizeof(c_game_results) == sizeof(s_game_results),
    "c_game_results and s_game_results size must match");
static_assert(offsetof(c_game_results, initialized) == offsetof(s_game_results, initialized),
    "initialized offset must match");
static_assert(offsetof(c_game_results, finalized) == offsetof(s_game_results, finalized),
    "finalized offset must match");
static_assert(offsetof(c_game_results, started) == offsetof(s_game_results, started),
    "summary_valid offset must match");
static_assert(offsetof(c_game_results, start_time) == offsetof(s_game_results, start_time),
    "end_reason offset must match");
static_assert(offsetof(c_game_results, finished) == offsetof(s_game_results, finished),
    "finish_valid offset must match");
static_assert(offsetof(c_game_results, finish_time) == offsetof(s_game_results, finish_time) &&
    offsetof(c_game_results, finish_time) == 0x428,
    "finish_value offset must match 0x428");
static_assert(offsetof(c_game_results, players) == offsetof(s_game_results, players) &&
    offsetof(c_game_results, players) == 0x430,
    "players offset must match 0x430");
static_assert(offsetof(c_game_results, teams) == offsetof(s_game_results, teams),
    "teams offset must match");
static_assert(offsetof(c_game_results, statistics) == offsetof(s_game_results, statistics),
    "statistics offset must match");
static_assert(offsetof(c_game_results, entries) == offsetof(s_game_results, machines),
    "entries offset must match");

// @address 0x255ed0 ?game_results_set_incremental@@YAXPBUs_game_results_incremental@@@Z
void game_results_set_incremental(struct s_game_results_incremental const * incremental_state)
{
    if (!g_current_game_results.finalized) {
        g_current_game_results.started = incremental_state->started;
        g_current_game_results.start_time = incremental_state->start_time;
        g_current_game_results.finished = incremental_state->finished;
        g_current_game_results.finish_time = incremental_state->finish_time;
        memcpy(g_current_game_results.players, &incremental_state->players, sizeof(g_current_game_results.players));
        memcpy(&g_current_game_results.statistics, &incremental_state->statistics, sizeof(g_current_game_results.statistics));
        g_current_game_results.teams = incremental_state->teams;
        memcpy(g_current_game_results.entries, &incremental_state->machines, sizeof(g_current_game_results.entries));
        if (incremental_state->finalized) {
            g_current_game_results.finalized = true;
            game_results_award_achievements_from_finalized_results(&g_current_game_results);
        }
    }
}

extern "C" void game_results_award_achievements_from_finalized_results(c_game_results *game_results)
{
    long sorted_indices[16];
    long count = 0;
    memset(sorted_indices, -1, sizeof(sorted_indices));
    long *output = sorted_indices;
    long player_index = 0;
    const s_game_results_player_data *player = g_current_game_results.players;
    unsigned long remaining = 16;
    do
    {
        if (player->exists)
        {
            *output = player_index;
            ++count;
            ++output;
        }
        ++player_index;
        ++player;
    } while (--remaining);
    if (g_current_game_results.teams_enabled && count > 0)
    {
        g_pgcr_sort_game_results = &g_current_game_results;
        qsort(sorted_indices, count, sizeof(long), post_game_carnage_mvp_sort_proc);
        g_pgcr_sort_game_results = 0;
        game_results_respond_to_single_achievement_update(sorted_indices[0], _achievement_mvp);
    }
}


// @address 0x255fa8 game_results_statistics_decode
extern "C" bool game_results_statistics_decode(c_bitstream *bitstream, s_integer_statistic *statistic_updates, long statistics_count,
    const s_integer_statistic_definition *statistic_definitions, long statistic_definitions_count)
{
    bool success = true;
    for (long index = 0; index < statistics_count; ++index)
    {
        statistic_updates[index].flag = bitstream->read_bool("statistic-valid");
        if (statistic_updates[index].flag)
        {
            long value = statistic_definitions[index].minimum_value + bitstream->read_integer("statistic-value", statistic_definitions[index].encoding_bits);
            success = success && value <= statistic_definitions[index].maximum_value;
            statistic_updates[index].value = value;
        }
    }
    return success;
}

static __forceinline void game_results_read_bytes(c_bitstream *packet, unsigned char *buffer, long size_in_bits)
{
    unsigned __int64 value = bitstream_read_accumulator_from_memory(packet, size_in_bits) << (64 - size_in_bits);
    unsigned long bytes = size_in_bits / 8;
    do {
        *buffer++ = (unsigned char)(value >> 56);
        value <<= 8;
        --bytes;
    } while (bytes != 0);
}

static __forceinline long game_results_read_signed_integer(c_bitstream *packet, const char *debug_string, long size_in_bits)
{
    unsigned long value = packet->read_integer(debug_string, size_in_bits);
    if (size_in_bits < 32 && (value & (1UL << (size_in_bits - 1))) != 0)
        value |= ~((1UL << size_in_bits) - 1);
    return (long)value;
}

static __forceinline bool &game_results_packet_damage_active(s_integer_statistic *values)
{
    return *(bool *)((char *)values - offsetof(s_game_results_damage_statistics, statistics));
}

// @address 0x256598 game_results_incremental_update_decode
extern "C" bool game_results_incremental_update_decode(c_bitstream *bitstream, s_game_results_incremental_update *incremental_update)
{
    bool success = true;
    memset(incremental_update, 0, sizeof(*incremental_update));
    incremental_update->started = bitstream->read_bool("started");
    if (incremental_update->started)
        game_results_read_bytes(bitstream, (unsigned char *)&incremental_update->start_time, 32);
    incremental_update->finished = bitstream->read_bool("finished");
    if (incremental_update->finished)
        game_results_read_bytes(bitstream, (unsigned char *)&incremental_update->finish_time, 32);
    incremental_update->finalized = bitstream->read_bool("finalized");
    for (long player_index = 0; player_index < 16; ++player_index)
    {
        s_game_results_player_data_update *player = &incremental_update->players[player_index];
        player->valid = bitstream->read_bool("player-valid");
        if (player->valid)
        {
            player->data_valid = bitstream->read_bool("player-data-valid");
            if (player->data_valid)
            {
                game_results_decode_player_data(bitstream, &player->data);
            }
            else
            {
                player->data.exists = bitstream->read_bool("player-exists");
                player->data.standing = (signed char)(bitstream->read_integer("player-standing", 5) - 1);
            }
        }
    }
    for (long team_index = 0; team_index < 16; ++team_index)
    {
        s_game_results_team_data_update *team = &incremental_update->teams[team_index];
        team->valid = bitstream->read_bool("team-valid");
        if (team->valid)
        {
            team->data_valid = bitstream->read_bool("team-data-valid");
            if (team->data_valid)
            {
                game_results_read_bytes(bitstream, team->data, 32);
            }
            else
            {
                team->exists = bitstream->read_bool("team-exists");
                team->standing = (signed char)(bitstream->read_integer("team-standing", 5) - 1);
                team->score = (short)game_results_read_signed_integer(bitstream, "team-score", 16);
            }
        }
    }
    for (long player_index = 0; player_index < 16; ++player_index)
    {
        s_game_results_player_statistics_update *player = &incremental_update->player_statistics[player_index];
        player->valid = bitstream->read_bool("player-valid");
        if (player->valid)
        {
            player->statistics_valid = bitstream->read_bool("player-statistics-valid");
            if (player->statistics_valid)
                success = success && game_results_statistics_decode(bitstream, player->statistics, 51, g_game_results_statistic_definitions, 51);
            player->medals_valid = bitstream->read_bool("player-medals-valid");
            if (player->medals_valid)
                success = success && game_results_statistics_decode(bitstream, player->medals, 58, g_game_results_medal_statistic_definitions, 58);
            player->achievements_valid = bitstream->read_bool("player-achievements-valid");
            if (player->achievements_valid)
                success = success && game_results_statistics_decode(bitstream, player->achievements, 49, g_game_results_achievement_statistic_definitions, 49);
            for (long damage_index = 0; damage_index < 61; ++damage_index)
            {
                s_game_results_damage_statistics *damage = &player->damage[damage_index];
                s_integer_statistic *values = damage->statistics;
                bool &active = game_results_packet_damage_active(values);
                active = bitstream->read_bool("player-damage");
                if (active)
                    success = success && game_results_statistics_decode(bitstream, values, 5, g_game_results_damage_statistic_definitions, 5);
            }
        }
    }
    for (long player_index = 0; player_index < 16; ++player_index)
    {
        for (long opponent_index = 0; opponent_index < 16; ++opponent_index)
        {
            s_game_results_player_vs_player_statistics_update *statistics = &incremental_update->player_vs_player[player_index][opponent_index];
            statistics->valid = bitstream->read_bool("player-vs-player-valid");
            if (statistics->valid)
                success = success &&
                    game_results_statistics_decode(
                        bitstream, statistics->statistics, 2, g_game_results_player_vs_player_statistic_definitions, 2);
        }
    }
    for (long team_index = 0; team_index < 16; ++team_index)
    {
        s_game_results_team_statistics_update *statistics = &incremental_update->team_statistics[team_index];
        statistics->valid = bitstream->read_bool("team-valid");
        if (statistics->valid)
            success = success && game_results_statistics_decode(bitstream, statistics->statistics, 51, g_game_results_statistic_definitions, 51);
    }
    for (long machine_index = 0; machine_index < 16; ++machine_index)
    {
        s_game_results_machine_data_update *machine = &incremental_update->machines[machine_index];
        machine->valid = bitstream->read_bool("machine-valid");
        if (machine->valid)
        {
            game_results_read_bytes(bitstream, machine->identifier, 48);
            machine->exists = bitstream->read_bool("machine-exists");
            machine->connected_to_host = bitstream->read_bool("machine-connected");
            machine->initial_host = bitstream->read_bool("machine-initial-host");
            machine->host = bitstream->read_bool("machine-host");
            machine->voluntary_quit = bitstream->read_bool("machine-voluntary-quit");
            bitstream->read_raw_data("machine-bandwidth-estimate", machine->bandwidth_events, 80);
        }
    }
    return success && !bitstream->error_occurred();
}

// match: 0x5b64c8: SDK header adoption is blocked by this unit's current types/API arguments: 'XNADDR' : redefinition; different basic types.
// match: 0x61fc20: SDK header adoption is blocked by this unit's current types/API arguments: 'XNADDR' : redefinition; different basic types.

static __forceinline unsigned short *game_results_ustrncpy(unsigned short *dest, const wchar_t *source, long count)
{
    for (long index = 0; index <= count; index++)
    {
        if (!(dest[index] = *source))
            break;
        ++source;
    }
    return dest;
}


static __forceinline bool game_results_options_simulation_is_client()
{
    bool result = false;
    if (tls_game_globals()->options.game_simulation == _game_simulation_distributed_client)
        result = true;
    return result;
}

static __forceinline bool game_results_options_recording_blocked()
{
    bool valid = tls_game_globals() > static_cast<game_globals_storage *>(0)
        && (tls_game_globals()->initializing || tls_game_globals()->map_active);
    return valid && tls_game_globals()->options.game_playback != _game_playback_none;
}

// @address 0x254eb8 ?game_results_initialize_for_new_map@@YAXXZ
void game_results_initialize_for_new_map()
{
    if (game_engine_running())
    {
        const game_options *game_options = &tls_game_globals()->options;
        c_game_results *game_results = &g_current_game_results;
        memset(game_results, 0, sizeof(*game_results));
        g_game_results_globals.next_game_event_index = 0;
        g_game_results_globals.game_event_timer = (long)_time64(0);
        game_results->hopper_identifier = (unsigned short)NONE;
        game_results->unique_id = game_options->game_instance;
        if (game_options->matchmade_game)
        {
            game_results->hopper_identifier = game_options->matchmaking_options.hopper_identifier;
            game_results_ustrncpy(game_results->hopper_name, game_options->matchmaking_options.hopper_name, 32);
            game_results->hopper_ranked = game_options->matchmaking_options.hopper_ranked;
            game_results->hopper_team_based = game_options->matchmaking_options.team_game;
            game_results->xlast_index = game_options->matchmaking_options.xlast_index;
            game_results->trueskill_draw_probability = game_options->matchmaking_options.draw_probability;
            game_results->trueskill_beta_performance_variation = game_options->matchmaking_options.beta;
            game_results->trueskill_tau_dynamics_factor = game_options->matchmaking_options.tau;
            game_results->experience_base_increment = game_options->matchmaking_options.experience_base_increment;
            game_results->experience_penalty_decrement = game_options->matchmaking_options.experience_penalty_decrement;
        }
        game_results->unique_id = game_options->game_instance;
        memcpy(&game_results->game_variant, &game_options->multiplayer_variant, sizeof(game_options->multiplayer_variant));
        game_results_ustrncpy(game_results->map_name, game_options->map_variant.m_metadata.display_name, 32);
        game_results->map_id = game_options->map_id;
        memcpy(game_results->scenario_path, game_options->scenario_path, sizeof(game_options->scenario_path));
        for (unsigned long player_index = 0; player_index < 16; ++player_index)
        {
            const game_player_options *options_player = &game_options->players[player_index];
            s_game_results_player_data *player = &game_results->players[player_index];
            bool exists = options_player->valid;
            player->exists = exists;
            if (exists)
            {
                // match: 0x254eb8: aligned identifier copy requires four halfword loads.
                memcpy(player->identifier, (const unsigned short *)&options_player->player_identifier, sizeof(player->identifier));
                memcpy(&player->configuration, &options_player->configuration_data, sizeof(player->configuration));
                player->machine_index = (signed char)game_results->get_machine_index((const s_machine_identifier *)options_player->machine_identifier.identifier);
                if (player->machine_index == NONE)
                    player->machine_index = (signed char)game_results->add_machine((const s_machine_identifier *)options_player->machine_identifier.identifier);
            }
        }
        game_results->teams_enabled = game_results->game_variant.has_teams();
        if (game_results->teams_enabled)
        {
            for (unsigned long player_index = 0; player_index < 16; ++player_index)
            {
                const s_game_results_player_data *player = &game_results->players[player_index];
                if (player->exists)
                {
                    long team_index = ((const s_game_results_player_data *)player)->configuration.host.team_index;
                    if (team_index >= 0 && (unsigned long)team_index < k_maximum_teams && !game_results->teams.team[team_index].exists)
                    {
                        game_results->teams.team[team_index].exists = true;
                        game_results->teams.team[team_index].standing = '\xff';
                        game_results->teams.team[team_index].score = 0;
                    }
                }
            }
        }
        for (unsigned long entry_index = 0; entry_index < 16; ++entry_index)
        {
            s_entry *entry = &game_results->entries[entry_index];
            if (entry->valid)
            {
                entry->host = 0;
                entry->initial_host = 0;
            }
        }
        game_results->initialized = true;
        if (!game_results_options_simulation_is_client())
        {
            if (!game_results_options_recording_blocked())
            {
                g_game_results_globals.recording = true;
                g_game_results_globals.recording_paused = false;
                game_results_notify_player_indices_changed();
                game_results_notify_active_teams_changed();
            }
        }
        unsigned __int64 xuid;
        unsigned __int64 machine_id = 0;
        memset(&xuid, 0, sizeof(xuid));
        for (long user_index = 0; user_index < 4; ++user_index)
        {
            if (XUserGetXUID(user_index, &xuid) == 0)
                break;
        }
        XNADDR xnaddr;
        unsigned long flags = XNetGetTitleXnAddr(&xnaddr);
        if ((flags & 0x80) != 0)
            XNetXnAddrToMachineId(&xnaddr, &machine_id);
        game_results_update_network_statistics();
    }
}


class c_simulation_watcher;

static __forceinline bool game_results_get_view_statistics(c_simulation_view *view, long *bandwidth_event_counters)
{
    const c_simulation_view *view_data = view;
    bool result = false;
    long channel_index = view_data->m_observer_channel_index;
    if (channel_index != NONE)
    {
        const c_network_observer::s_channel_observer *channel = &view_data->m_observer->m_channel_observers[channel_index];
        memcpy(bandwidth_event_counters, channel->bandwidth_event_counters, sizeof(channel->bandwidth_event_counters));
        result = true;
    }
    return result;
}

static __forceinline const long &game_results_clamp_high(const long &value) { return value < 32767 ? value : k_maximum_team_score; }
template<typename t_type> static __forceinline const t_type &game_results_max(const t_type &a, const t_type &b) { return a > b ? a : b; }




static __forceinline void game_results_apply_statistic_update(
    const s_integer_statistic *update, long count, s_integer_statistic *statistics, long statistic_count)
{
    for (long index = 0; index < count; ++index)
    {
        if (update[index].flag)
            statistics[index].value = update[index].value;
    }
}

static __forceinline e_achievement operator++(e_achievement &achievement, int)
{
    e_achievement result = achievement;
    achievement = (e_achievement)(achievement + 1);
    return result;
}

static __forceinline void game_results_apply_achievement_update(long player_index, const s_integer_statistic *update)
{
    // TU2 still sends the 49 original achievements in a results update (statistics_49; 0x82257768 compares with
    // 0x31). Running to k_launch_and_dlc_achievement_count (79 since TU2) read 30 entries past it, into the damage statistics,
    // and granted map-pack and Vidmaster achievements to players who joined a match but never earned them.
    for (e_achievement achievement = _achievement_complete_mission_jungle; achievement < 49; achievement++)
    {
        if (update[achievement].flag && update[achievement].value)
            game_results_respond_to_single_achievement_update(player_index, achievement);
    }
}

// @address 0x257368 ?game_results_apply_incremental_update@@YAXPAUs_game_results_incremental@@PBUs_game_results_incremental_update@@@Z
void game_results_apply_incremental_update(s_game_results_incremental *current_state, const s_game_results_incremental_update *incremental_update)
{
    current_state->started = incremental_update->started;
    if (current_state->started)
        current_state->start_time = incremental_update->start_time;
    current_state->finished = incremental_update->finished;
    if (current_state->finished)
        current_state->finish_time = incremental_update->finish_time;
    current_state->finalized = incremental_update->finalized;
    for (long index = 0; index < 16; ++index)
    {
        const s_game_results_player_data_update *player_update = &incremental_update->players[index];
        s_game_results_player_data *player = &current_state->players.player[index];
        if (player_update->valid)
        {
            player->exists = player_update->data.exists;
            player->standing = player_update->data.standing;
            if (player_update->data_valid)
                *player = player_update->data;
        }
    }
    for (long index = 0; index < 16; ++index)
    {
        const s_game_results_team_data_update *team_update = &incremental_update->teams[index];
        s_game_results_team_data *team = &current_state->teams.team[index];
        if (team_update->valid)
        {
            team->exists = team_update->exists;
            team->standing = team_update->standing;
            team->score = team_update->score;
            if (team_update->data_valid)
                *team = *(const s_game_results_team_data *)team_update->data;
        }
    }
    for (long index = 0; index < 16; ++index)
    {
        const s_game_results_player_statistics_update *player_update = &incremental_update->player_statistics[index];
        if (player_update->valid)
        {
            if (player_update->statistics_valid)
                game_results_apply_statistic_update(player_update->statistics, 51, current_state->statistics.player[index].statistics, 51);
            if (player_update->medals_valid)
                game_results_apply_statistic_update(player_update->medals, 58, current_state->statistics.player[index].medals, 58);
            if (player_update->achievements_valid)
            {
                game_results_apply_statistic_update(player_update->achievements, 49, current_state->statistics.player[index].achievements, 49);
                game_results_apply_achievement_update(index, player_update->achievements);
            }
            for (long damage_index = 0; damage_index < 61; ++damage_index)
            {
                if (player_update->damage[damage_index].valid)
                    game_results_apply_statistic_update(player_update->damage[damage_index].statistics, 5,
                        current_state->statistics.player[index].damage_statistics[damage_index].statistics, 5);
            }
        }
    }
    long player_vs_player_index = 0;
    for (long index = 0; index < 16; ++index)
    {
        for (long opponent = 0; opponent < 16; ++opponent)
        {
            const s_game_results_player_vs_player_statistics_update *player_update = &incremental_update->player_vs_player[index][opponent];
            if (player_update->valid)
                for (long statistic_index = 0; statistic_index < 2; ++statistic_index)
                    game_results_apply_statistic_update(player_update->statistics, 2, current_state->statistics.player_vs_player[index][opponent], 2);
            player_vs_player_index++;
        }
    }
    for (long index = 0; index < 16; ++index)
    {
        const s_game_results_team_statistics_update *team_update = &incremental_update->team_statistics[index];
        if (team_update->valid)
            game_results_apply_statistic_update(team_update->statistics, 51, current_state->statistics.team[index].statistics, 51);
    }
    for (long index = 0; index < 16; ++index)
    {
        const s_game_results_machine_data_update *machine_update = &incremental_update->machines[index];
        s_entry *machine = &current_state->machines.machine[index];
        if (machine_update->valid)
            *machine = *(const s_entry *)machine_update->identifier;
    }
}


static __forceinline void game_results_calculate_statistics_update(const s_integer_statistic *statistics,
    const s_integer_statistic *previous_statistics, long statistic_count, bool *update_valid,
    s_integer_statistic *update_statistics, long update_statistic_count)
{
    for (long statistic_index = 0; statistic_index < statistic_count; ++statistic_index)
    {
        if (statistics[statistic_index].value != previous_statistics[statistic_index].value)
        {
            update_statistics[statistic_index].flag = true;
            update_statistics[statistic_index].value = statistics[statistic_index].value;
            *update_valid = true;
        }
    }
}

// @address 0x256b68 ?game_results_calculate_incremental_update@@YA_NPBUs_game_results_incremental@@PAUs_game_results_incremental_update@@@Z
bool game_results_calculate_incremental_update(const s_game_results_incremental *previous_state, s_game_results_incremental_update *incremental_update)
{
    s_game_results_player_data test_player;
    const c_game_results *game_results = &g_current_game_results;
    bool update_needed = false;

    incremental_update->started = game_results->started;
    if (incremental_update->started)
        incremental_update->start_time = game_results->start_time;
    incremental_update->finished = game_results->finished;
    if (incremental_update->finished)
        incremental_update->finish_time = game_results->finish_time;
    incremental_update->finalized = game_results->finalized;
    if (incremental_update->started != previous_state->started ||
        (unsigned long)incremental_update->start_time != (unsigned long)previous_state->start_time ||
        incremental_update->finished != previous_state->finished ||
        (unsigned long)incremental_update->finish_time != (unsigned long)previous_state->finish_time ||
        incremental_update->finalized != previous_state->finalized)
    {
        update_needed = true;
    }

    for (long player_index = 0; player_index < 16; ++player_index)
    {
        s_game_results_player_data_update *player_update = &incremental_update->players[player_index];
        const s_game_results_player_data *player = &game_results->players[player_index];
        const s_game_results_player_data *previous_player = &previous_state->players.player[player_index];
        if (memcmp(player, previous_player, sizeof(s_game_results_player_data)) != 0)
        {
            player_update->valid = true;
            player_update->data.exists = player->exists;
            player_update->data.standing = player->standing;
            test_player = *previous_player;
            test_player.exists = player->exists;
            test_player.standing = player->standing;
            if (memcmp(&test_player, player, sizeof(s_game_results_player_data)) != 0)
            {
                player_update->data = *player;
                player_update->data_valid = true;
            }
            update_needed = true;
        }
    }

    for (long team_index = 0; team_index < 16; ++team_index)
    {
        s_game_results_team_data_update *team_update = &incremental_update->teams[team_index];
        const s_game_results_team_data *team = &game_results->teams.team[team_index];
        const s_game_results_team_data *previous_team = &previous_state->teams.team[team_index];
        if (memcmp(team, previous_team, sizeof(s_game_results_team_data)) != 0)
        {
            team_update->valid = true;
            team_update->exists = team->exists;
            team_update->standing = team->standing;
            team_update->score = team->score;
            s_game_results_team_data test_team = *previous_team;
            test_team.exists = team->exists;
            test_team.standing = team->standing;
            test_team.score = team->score;
            if (memcmp(&test_team, team, sizeof(s_game_results_team_data)) != 0)
            {
                *(s_game_results_team_data *)team_update->data = *team;
                team_update->data_valid = true;
            }
            update_needed = true;
        }
    }

    for (long absolute_player_index = 0; absolute_player_index < 16; ++absolute_player_index)
    {
        bool player_update_needed = false;
        game_results_calculate_statistics_update(
            game_results->statistics.player[absolute_player_index].game_statistics,
            previous_state->statistics.player[absolute_player_index].game_statistics,
            51,
            &incremental_update->player_statistics[absolute_player_index].statistics_valid,
            incremental_update->player_statistics[absolute_player_index].statistics,
            51);
        player_update_needed |= incremental_update->player_statistics[absolute_player_index].statistics_valid;
        game_results_calculate_statistics_update(
            game_results->statistics.player[absolute_player_index].medals,
            previous_state->statistics.player[absolute_player_index].medals,
            58,
            &incremental_update->player_statistics[absolute_player_index].medals_valid,
            incremental_update->player_statistics[absolute_player_index].medals,
            58);
        player_update_needed |= incremental_update->player_statistics[absolute_player_index].medals_valid;
        game_results_calculate_statistics_update(
            game_results->statistics.player[absolute_player_index].achievements,
            previous_state->statistics.player[absolute_player_index].achievements,
            49,
            &incremental_update->player_statistics[absolute_player_index].achievements_valid,
            incremental_update->player_statistics[absolute_player_index].achievements,
            49);
        player_update_needed |= incremental_update->player_statistics[absolute_player_index].achievements_valid;
        for (long damage_index = 0; damage_index < 61; ++damage_index)
        {
            game_results_calculate_statistics_update(
                game_results->statistics.player[absolute_player_index].damage_statistics[damage_index].statistics,
                previous_state->statistics.player[absolute_player_index].damage_statistics[damage_index].statistics,
                5,
                &incremental_update->player_statistics[absolute_player_index].damage[damage_index].valid,
                incremental_update->player_statistics[absolute_player_index].damage[damage_index].statistics,
                5);
            player_update_needed |= incremental_update->player_statistics[absolute_player_index].damage[damage_index].valid;
        }
        incremental_update->player_statistics[absolute_player_index].valid = player_update_needed;
        update_needed |= player_update_needed;
    }

    for (long player_index = 0; player_index < 16; ++player_index)
    {
        for (long opponent_index = 0; opponent_index < 16; ++opponent_index)
        {
            game_results_calculate_statistics_update(
                game_results->statistics.player_vs_player[player_index][opponent_index],
                previous_state->statistics.player_vs_player[player_index][opponent_index],
                2,
                &incremental_update->player_vs_player[player_index][opponent_index].valid,
                incremental_update->player_vs_player[player_index][opponent_index].statistics,
                2);
            update_needed |= incremental_update->player_vs_player[player_index][opponent_index].valid;
        }
    }

    for (long team_index = 0; team_index < 16; ++team_index)
    {
        game_results_calculate_statistics_update(
            game_results->statistics.team[team_index].statistics,
            previous_state->statistics.team[team_index].statistics,
            51,
            &incremental_update->team_statistics[team_index].valid,
            incremental_update->team_statistics[team_index].statistics,
            51);
        update_needed |= incremental_update->team_statistics[team_index].valid;
    }

    for (long machine_index = 0; machine_index < 16; ++machine_index)
    {
        s_game_results_machine_data_update *machine_update = &incremental_update->machines[machine_index];
        const s_entry *machine = &game_results->entries[machine_index];
        const s_entry *previous_machine = &previous_state->machines.machine[machine_index];
        if (memcmp(machine, previous_machine, sizeof(s_entry)) != 0)
        {
            *(s_entry *)machine_update->identifier = *machine;
            machine_update->valid = true;
            update_needed = true;
        }
    }

    return update_needed;
}
// TU2 map pack achievements. The network configuration's map table tags each downloadable map with its
// map pack's kind: 1 Heroic, 2 Legendary, 3 Mythic (0 for none and for Cold Storage).
static __forceinline long game_results_map_pack_type_get(long map_id)
{
    for (long map_index = 0; map_index < NUMBEROF(g_network_configuration.map_list); map_index++)
    {
        if (g_network_configuration.map_list[map_index].map_id == map_id)
            return g_network_configuration.map_list[map_index].dlc_pack;
    }
    return _dlc_pack_none;
}

// TU2 (12070), guessed name (levels.obj in the image; only the TU2 achievement checks call it).
// @address 0x1f5a58 levels_map_is_mythic_dlc
bool levels_map_is_mythic_dlc(long map_id)
{
    return game_results_map_pack_type_get(map_id) == _dlc_pack_mythic;
}

static __forceinline player_datum *game_results_player_try_and_get(long player_absolute_index)
{
    return (player_datum *)datum_try_and_get_absolute(player_data, player_absolute_index);
}

static __forceinline long game_results_medal_count(const s_game_results_player_statistics *statistics, long medal)
{
    return statistics->medals[medal].value;
}

static __forceinline long game_results_damage_kills(const s_game_results_player_statistics *statistics, long damage_type)
{
    return statistics->damage_statistics[damage_type].statistics[_game_results_damage_statistic_kills].value;
}

// TU2 (12070), guessed name: the Legendary map pack achievements, earned in matchmaking on a Legendary map
// (a Mythic map counts too once a Legendary map is installed).
// @address 0x258a90 game_results_update_legendary_achievements
static void game_results_update_legendary_achievements(long absolute_player_index)
{
    c_game_results *results = &g_current_game_results;
    if (results->hopper_identifier == 0xffff)
        return;
    if (game_results_map_pack_type_get(results->map_id) != _dlc_pack_legendary &&
        (!levels_map_is_mythic_dlc(results->map_id) || !levels_legendary_dlc_maps_available()))
        return;

    const s_game_results_player_statistics *statistics = &results->statistics.player[absolute_player_index];
    e_controller_index controller_index = (e_controller_index)game_results_player_try_and_get(absolute_player_index)->machine_controller_index;
    if (game_results_medal_count(statistics, _game_results_medal_multiple_kill_2) >= 2)
        game_grant_achievement_to_local_player(controller_index, _achievement_dlc_double_double, true);
    if (game_results_medal_count(statistics, _game_results_medal_oddball_carrier_kill_player) >= 3)
        game_grant_achievement_to_local_player(controller_index, _achievement_dlc_alas_poor_yorick, true);
    if (game_results_medal_count(statistics, _game_results_medal_bashbehind_kill) >= 3)
        game_grant_achievement_to_local_player(controller_index, _achievement_dlc_came_from_behind, true);
    if (game_results_medal_count(statistics, _game_results_medal_ctf_flag_carrier_kill_player) >= 1)
        game_grant_achievement_to_local_player(controller_index, _achievement_dlc_defend_this, true);
    if (game_results_medal_count(statistics, _game_results_medal_ctf_flag_player_kill_carrier) >= 2)
        game_grant_achievement_to_local_player(controller_index, _achievement_dlc_flag_dropped, true);
    if (game_results_damage_kills(statistics, _damage_reporting_type_warthog_gunner_gauss) + game_results_damage_kills(statistics, _damage_reporting_type_warthog_gunner) >= 5)
        game_grant_achievement_to_local_player(controller_index, _achievement_dlc_road_rage, true);
    if (game_results_medal_count(statistics, _game_results_medal_collision_kill_5) >= 1)
        game_grant_achievement_to_local_player(controller_index, _achievement_dlc_look_both_ways, true);
}

// TU2 (12070), guessed name: whether the player carries one of the Mythic maps' hidden skulls (a ball-type
// weapon placed with the "only visible in editor" flag).
// @address 0x258c68 game_results_player_holding_achievement_oddball
static bool game_results_player_holding_achievement_oddball(long player_absolute_index)
{
    player_datum *player = game_results_player_try_and_get(player_absolute_index);
    if (player->unit_index == -1)
        return false;
    unit_datum *unit = (unit_datum *)object_get(player->unit_index);
    for (long weapon_slot = 0; weapon_slot < 4; weapon_slot++)
    {
        long weapon_index = unit->unit.weapon_object_indices[weapon_slot];
        if (weapon_index == -1)
            continue;
        object_datum *weapon = (object_datum *)object_get(weapon_index);
        if (TAG_GET('weap', weapon_definition, weapon->definition_index)->multiplayer_weapon_type == _weapon_multiplayer_type_oddball_ball &&
            (*(const unsigned short *)((const char *)weapon + weapon->multiplayer_data_offset) & FLAG(_only_visible_in_editor_bit)))
            return true;
    }
    return false;
}

// TU2 (12070), guessed name: the Mythic map pack achievements. In matchmaking: the map ones and the
// general ones; in Forge: carrying each map's skull, and Vidmaster Brainpan for all six skulls.
// @address 0x258d58 game_results_update_mythic_achievements
static void game_results_update_mythic_achievements(long absolute_player_index)
{
    c_game_results *results = &g_current_game_results;
    if (!levels_map_is_mythic_dlc(results->map_id))
        return;

    e_controller_index controller_index = (e_controller_index)game_results_player_try_and_get(absolute_player_index)->machine_controller_index;
    if (results->hopper_identifier != 0xffff)
    {
        const s_game_results_player_statistics *statistics = &results->statistics.player[absolute_player_index];
        switch (results->map_id)
        {
        case _map_id_descent: // Assembly
            if (game_results_damage_kills(statistics, _damage_reporting_type_gravity_hammer) >= 5)
                game_grant_achievement_to_local_player(controller_index, _achievement_dlc_hammer_time, true);
            break;
        case _map_id_fortress: // Citadel
            if (game_results_medal_count(statistics, _game_results_medal_shotgun_kill_5) >= 1)
                game_grant_achievement_to_local_player(controller_index, _achievement_dlc_pull, true);
            break;
        case _map_id_midship: // Heretic
            if (game_results_medal_count(statistics, _game_results_medal_sword_kill_5) >= 1)
                game_grant_achievement_to_local_player(controller_index, _achievement_dlc_blades_of_fury, true);
            break;
        case _map_id_docks: // Longshore
            if (game_results_damage_kills(statistics, _damage_reporting_type_ghost) >= 3)
                game_grant_achievement_to_local_player(controller_index, _achievement_dlc_ghost_patrol, true);
            break;
        case _map_id_spacecamp: // Orbital
            if (game_results_medal_count(statistics, _game_results_medal_deadplayer_kill) >= 2)
                game_grant_achievement_to_local_player(controller_index, _achievement_dlc_post_mortem, true);
            break;
        }
        if (game_results_medal_count(statistics, _game_results_medal_shotgun_kill_sword) >= 1)
            game_grant_achievement_to_local_player(controller_index, _achievement_dlc_get_the_horns, true);
        if (game_results_medal_count(statistics, _game_results_medal_player_kill_spreeplayer) >= 1)
            game_grant_achievement_to_local_player(controller_index, _achievement_dlc_awww_too_bad, true);
        if (game_results_medal_count(statistics, _game_results_medal_multiple_kill_5) >= 1)
            game_grant_achievement_to_local_player(controller_index, _achievement_dlc_killtacular, true);
        if (game_results_medal_count(statistics, _game_results_medal_extermination) >= 1)
            game_grant_achievement_to_local_player(controller_index, _achievement_dlc_have_fun_respawning, true);
        if (game_results_medal_count(statistics, _game_results_medal_perfection) >= 1)
            game_grant_achievement_to_local_player(controller_index, _achievement_dlc_save_this_film, true);
        if (statistics->game_statistics[_game_results_statistic_infection_infections].value >= 2)
            game_grant_achievement_to_local_player(controller_index, _achievement_dlc_delicious_brains, true);
        if (statistics->game_statistics[_game_results_statistic_infection_zombie_kills].value >= 2)
            game_grant_achievement_to_local_player(controller_index, _achievement_dlc_zombie_repeller, true);
        return;
    }

    if (!game_engine_is_sandbox())
        return;
    e_achievement skull_achievement = k_invalid_achievement;
    switch (results->map_id)
    {
    case _map_id_descent: skull_achievement = _achievement_dlc_assembly_skull; break;
    case _map_id_fortress: skull_achievement = _achievement_dlc_citadel_skull; break;
    case _map_id_midship: skull_achievement = _achievement_dlc_heretic_skull; break;
    case _map_id_docks: skull_achievement = _achievement_dlc_longshore_skull; break;
    case _map_id_spacecamp: skull_achievement = _achievement_dlc_orbital_skull; break;
    case _map_id_sandbox: skull_achievement = _achievement_dlc_sandbox_skull; break; // Sandbox
    }
    if (skull_achievement != k_invalid_achievement && game_results_player_holding_achievement_oddball(absolute_player_index))
        game_grant_achievement_to_local_player(controller_index, skull_achievement, true);
    if (gamer_has_achievement(controller_index, _achievement_dlc_assembly_skull) &&
        gamer_has_achievement(controller_index, _achievement_dlc_citadel_skull) &&
        gamer_has_achievement(controller_index, _achievement_dlc_heretic_skull) &&
        gamer_has_achievement(controller_index, _achievement_dlc_longshore_skull) &&
        gamer_has_achievement(controller_index, _achievement_dlc_orbital_skull) &&
        gamer_has_achievement(controller_index, _achievement_dlc_sandbox_skull))
        game_grant_achievement_to_local_player(controller_index, _achievement_dlc_vidmaster_challenge_beta, true);
}

// TU2 (12070), guessed name: runs the map pack achievement checks for every local player in the results.
// @address 0x259188 game_results_update_dlc_achievements
static void game_results_update_dlc_achievements()
{
    for (long player_absolute_index = 0; player_absolute_index < 16; player_absolute_index++)
    {
        if (!g_current_game_results.players[player_absolute_index].exists)
            continue;
        player_datum *player = game_results_player_try_and_get(player_absolute_index);
        if (player &&
            tls_player_mapping_globals()->player_input_controller_mapping[player_absolute_index] != -1 &&
            player->machine_controller_index != -1)
        {
            game_results_update_legendary_achievements(player_absolute_index);
            game_results_update_mythic_achievements(player_absolute_index);
        }
    }
}

// @address 0xe3d58 ?game_results_update@@YAXXZ
void game_results_update()
{
    if (game_results_get_game_recording() && !g_current_game_results.finalized)
    {
        c_game_results *results = &g_current_game_results;
        for (long player_index = 0; player_index < 16; ++player_index)
        {
            s_game_results_player_data *result_player_data = &results->players[player_index];
            player_datum *player = (player_datum *)datum_try_and_get_absolute(player_data, player_index);
            if (player)
            {
                if (results->hopper_identifier == 0xffff)
                    memcpy(&result_player_data->configuration, &player->configuration, sizeof(result_player_data->configuration));
                result_player_data->machine_index = NONE;
                results->statistics.player[player_index].values[0] = (results->statistics.player[player_index].values[0] & 1) | 2;
            }
            else if (result_player_data->exists && !g_game_results_player_left)
                g_game_results_player_left = true;
        }
        if (game_engine_globals->flags & FLAG(_game_engine_scoring_update_leaders_dirty_bit))
        {
            s_game_engine_score_list scores;
            game_engine_scoring_build_score_list(&scores, 1, false);
            long team_count = scores.team_count;
            for (long team_index = 0; team_index < team_count; ++team_index)
            {
                e_game_team team = (e_game_team)scores.team_indices[team_index];
                s_game_results_team_data *result_team_data = &results->teams.team[team];
                long standing = scores.team_compound_ranks[team_index] / 2;
                result_team_data->standing = (signed char)standing;
                long rounds = game_engine_get_team_score(team);
                result_team_data->score = (short)game_results_clamp_high(game_results_max(rounds, 0L));
            }
            long player_count = scores.player_count;
            for (long player_index = 0; player_index < player_count; ++player_index)
            {
                s_game_results_player_data *result_player_data = &results->players[datum_index_to_absolute_index(scores.player_indices[player_index])];
                long standing = scores.player_compound_ranks[player_index] / 2;
                result_player_data->standing = (signed char)standing;
            }
        }
        results->fixup_player_machine_references();
        s_simulation_globals *simulation_globals = &g_simulation_globals;
        long view_statistics[5];
        const s_machine_identifier *local_machine_identifier = &g_transport_security_globals.local_unique_identifier;
        for (long machine_index = 0; machine_index < 16; ++machine_index)
        {
            s_entry *entry = &results->entries[machine_index];
            if (entry->valid)
            {
                if (memcmp(local_machine_identifier->identifier, entry->identifier.identifier, sizeof(entry->identifier.identifier)) == 0)
                {
                    entry->host = true;
                    entry->joined = true;
                }
                else
                {
                    entry->host = false;
                    entry->joined = simulation_globals->watcher->get_machine_connectivity(&entry->identifier);
                    bool have_statistics = false;
                    const unsigned long &initialized = simulation_globals->initialized;
                    if (initialized)
                    {
                        c_simulation_world *world = simulation_globals->world;
                        const int &state = world->m_world_type;
                        if (state)
                        {
                            c_simulation_view *view = world->get_client_view_by_machine_identifier(&entry->identifier);
                            if (view && game_results_get_view_statistics(view, view_statistics))
                                have_statistics = true;
                        }
                    }
                    if (have_statistics)
                    {
                        entry->statistics[0] = (short)PIN(view_statistics[0], 0L, 32767L);
                        entry->statistics[1] = (short)PIN(view_statistics[1], 0L, 32767L);
                        entry->statistics[2] = (short)PIN(view_statistics[2], 0L, 32767L);
                        entry->statistics[3] = (short)PIN(view_statistics[3], 0L, 32767L);
                        entry->statistics[4] = (short)PIN(view_statistics[4], 0L, 32767L);
                    }
                }
            }
        }
        if (!results->started)
        {
            long host_machine_index = results->get_host_machine_index();
            results->started = true;
            results->start_time = (long)_time64(0);
            if (host_machine_index != NONE)
                results->entries[host_machine_index].initial_host = true;
            game_results_update_network_statistics();
        }
    }
    // TU2: local players earn the map pack achievements from the running game's results.
    if (game_in_progress_inline() && tls_game_globals()->options.game_mode == _game_mode_multiplayer &&
        (g_game_results_globals.updating || g_game_results_globals.recording))
        game_results_update_dlc_achievements();
}
