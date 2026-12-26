#if !defined(_XBOX) || defined(__clang__)
#include "main/port_diagnostics.h"
#endif
// blamlibxbox/game_achievements.obj: from the records 0x2a6618 0x2a6760
// @flags /TP /O2 /Oc
#include "memory/tls_globals.h"
#include "shell/shell.h"
// @address 0x2bbf50 ?game_grant_achievement_to_local_player@@YAXW4e_controller_index@@W4e_achievement@@_N@Z
// @address 0x2bc098 ?game_conditions_allow_achievement@@YA_NJW4e_achievement@@@Z
// @address 0x907a0 ?game_is_playback@@YA_NXZ
// @address 0x3bb320 ?gamer_grant_achievement@@YAXW4e_controller_index@@W4e_achievement@@@Z
// @address 0x1c6f80 ?in_use@c_controller_interface@@QBA_NXZ
// @address 0x9a698 ?is_guest@c_controller_interface@@QBA_NXZ
#include <string.h>
#include <stdlib.h>
#define TEST_BIT16(flags, bit) (_rotl((flags), 32 - (bit)) & 1)
#include "game/game.h"
#include "interface/user_interface_matchmaking.h"
#include "game/game_globals.h"
#include "networking/transport/transport_security_globals.h"
#include "networking/network_globals.h"
#include "interface/hopper_information_types.h"
#include "game/game_achievements.h"
#include "game/game_achievements_types.h"
#include "interface/controller_types.h"
#include "interface/controller_inline.h"
#include "game/game_globals_storage.h"
#include "game/game_engine_base_variant.h"

static __forceinline long game_achievements_local_player_index_get(e_controller_index controller_index)
{
    const game_options *options = &tls_game_globals()->options;
    long result = -1;
    for (long player_index = 0; player_index < 16u; player_index++) {
        const game_player_options *player = &options->players[player_index];
        if (player->valid && player->controller_index == controller_index
            && !memcmp(&g_transport_security_globals.local_identifier, &player->machine_identifier, sizeof(g_transport_security_globals.local_identifier))) {
            result = player_index;
            break;
        }
    }
    return result;
}

void game_grant_achievement_to_local_player(e_controller_index controller_index, e_achievement achievement, bool skip_validation_checks)
{
    if (!game_is_playback()) {
        c_controller_interface *controller = controller_get(controller_index);
        if (((c_controller_interface *)controller)->in_use() && !TEST_BIT16(controller->m_state_flags, _temporary_bit)
            && !((c_controller_interface *)controller)->is_guest()) {
            bool allowed = skip_validation_checks;
            if (!allowed) {
                long player_index = game_achievements_local_player_index_get(controller_index);
                if (player_index >= 0 && player_index < 16 && game_conditions_allow_achievement(player_index, achievement))
                    allowed = true;
            }
#if !defined(_XBOX) || defined(__clang__)
            PD_EVENT(PD_PROGRESS, 2, achievement, allowed, skip_validation_checks);
#endif
            if (allowed)
                gamer_grant_achievement(controller_index, achievement);
        }
    }
}

bool game_conditions_allow_achievement(long game_options_absolute_player_index, e_achievement achievement)
{
    bool result = false;
    if (!game_is_playback()) {
        const game_options *options = &tls_game_globals()->options;
        if (game_options_absolute_player_index >= 0 && (unsigned long)game_options_absolute_player_index < 16) {
            bool campaign = options->game_mode == _game_mode_campaign;
            bool multiplayer = options->game_mode == _game_mode_multiplayer;
            s_hopper_information hopper = {};
            bool matchmaking = multiplayer && options->matchmade_game;
            unsigned short hopper_identifier;
            if (matchmaking)
                hopper_identifier = options->matchmaking_options.hopper_identifier;
            else
                hopper_identifier = -1;
            bool ranked;
            do {
                if (matchmaking) {
                    bool hopper_valid = user_interface_matchmaking_get_hopper_information(hopper_identifier, &hopper);
                    ranked = hopper.is_ranked;
                    if (hopper_valid)
                        break;
                }
                ranked = false;
            } while (false);
            unsigned char teams;
            if (multiplayer)
                teams = options->multiplayer_variant.flags & FLAG(c_game_engine_miscellaneous_options::_teams_enabled_bit);
            else
                teams = 0;
            long difficulty = options->campaign_difficulty;
            if (difficulty < 0 || difficulty >= k_campaign_difficulty_levels_count)
                difficulty = -1;
            switch (achievement) {
            case _achievement_complete_mission_jungle:
            case _achievement_complete_mission_base:
            case _achievement_complete_mission_outskirts:
            case _achievement_complete_mission_voi:
            case _achievement_complete_mission_floodvoi:
            case _achievement_complete_mission_wasteland:
            case _achievement_complete_mission_citadel:
            case _achievement_complete_mission_highcharity:
            case _achievement_complete_mission_halo:
            case _achievement_complete_campaign_normal:
            case _achievement_complete_campaign_heroic:
            case _achievement_complete_campaign_legendary:
            case _achievement_complete_access_all_terminals:
            case _achievement_campaign_metagame_guerilla:
            case _achievement_campaign_metagame_demon:
            case _achievement_campaign_metagame_cavalier:
            case _achievement_campaign_metagame_askar:
            case _achievement_campaign_metagame_exterminator:
            case _achievement_campaign_metagame_ranger:
            case _achievement_campaign_metagame_vanguard:
            case _achievement_campaign_metagame_orpheus:
            case _achievement_campaign_metagame_reclaimer:
            case _achievement_dlc_vidmaster_challenge_alpha: // TU2: the Vidmaster Annual (campaign) achievement
                if (campaign)
                    result = true;
                break;
            case _achievement_iron_skull:
            case _achievement_black_eye_skull:
            case _achievement_tough_luck_skull:
            case _achievement_catch_skull:
            case _achievement_fog_skull:
            case _achievement_famine_skull:
            case _achievement_thunderstorm_skull:
            case _achievement_tilt_skull:
            case _achievement_mythic_skull:
                if (campaign && difficulty >= _campaign_difficulty_level_normal)
                    result = true;
                break;
            case _achievement_extra_crispy:
            case _achievement_triple_kill:
            case _achievement_overkill:
            case _achievement_kill_frenzy:
            case _achievement_triple_sword_kill:
            case _achievement_mongoose_splatter:
            case _achievement_melee_kill_x5:
            case _achievement_sticky_x5:
                if (ranked && !teams)
                    result = true;
                break;
            case _achievement_mvp:
                if (ranked && teams)
                    result = true;
                break;
            case _achievement_reboard_vehicle:
                if (matchmaking && !teams)
                    result = true;
                break;
            case _achievement_needler_kill_x5:
            case _achievement_headshot_kill_x10:
                if ((ranked && !teams) || campaign)
                    result = true;
                break;
            case _achievement_laser_or_missile_kill_banshee:
                if (ranked || campaign)
                    result = true;
                break;
            case _achievement_tripmine_vehicle_kill:
                if (ranked || campaign)
                    result = true;
                break;
            case _achievement_full_vehicle_kill:
                if (ranked || campaign)
                    result = true;
                break;
            default:
                result = true;
                break;
            }
        }
    }
    return result;
}
