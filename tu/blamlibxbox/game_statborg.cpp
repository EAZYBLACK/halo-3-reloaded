// blamlibxbox/game_statborg.obj: from the records 0x29ad18 0x29b340 0x29ae90 0x29b0e0 0x29b5e8 0x29b748 0x29b7e8 0x29bfd8 0x29c318
// @compiler xdk6130
// @flags /TP /O2 /Oc
// @address 0x2ac7a8 ?apply_statborg_update@c_game_statborg@@QAA_NKJPBX@Z
// @address 0x2aca78 ?adjust_player_stat@c_game_statborg@@QAAXJW4e_statborg_entry@@FJ_N@Z
// @address 0x2acc78 ?record_kill@c_game_statborg@@QAAXJJW4e_game_team@@EM_N@Z
// @address 0x2ad478 ?record_player_kill@c_game_statborg@@AAAXJJJE@Z
#include "game/game_time_inline.h"
#include "game/game_statborg_globals.h"
#include "memory/tls_globals.h"
#include "game/player_mapping_types.h"
#include "game/game_grief.h"
#include "units/unit_seat.h"
#include "memory/data_types.h"
#include "game/game_time_types.h"
#include "game/game_types.h"
#include "game/player_types.h"
#include "game/game_globals_storage.h"
#include "game/game_engine_score_types.h"
#include "game/game_results_team_statistics_types.h"
#include "game/game_results_team_data_types.h"
#include "cseries/cseries.h"
#include "game/players.h"
#include "objects/objects.h"
#include "simulation/game_interface/simulation_game_action.h"
#include "game/game_engine_team.h"
#include "game/game_engine_util.h"
#include "game/game_results.h"
#include "game/game_engine_notifications.h"
#include "memory/data.h"
#include "memory/datum_storage_access.h"
#include "memory/data_absolute_index.h"
#include "memory/datum_index.h"
#include "memory/data_handle_access.h"
#include "game/game_allegiance.h"
#include "units/unit_types.h"
#include "game/game_results_damage_statistics_types.h"
#include "game/game_results_player_vs_player_statistic_types.h"
#include "game/game_results_statistic_shared_types.h"
#include "game/statborg_entry_types.h"
#include "game/game_results_types.h"
#include "game/game_engine_default.h"
#include "game/game_results_statistics_types.h"
#include "game/game_engine_scoring_globals.h"
#include "game/game_engine_list.h"
#include "game/game_results_player_data.h"
#include "game/game_results_storage_types.h"
#include <string.h>
#include "game/game_simulation_inline.h"
#include "game/game_engine_current_entry.h"
#include "objects/damage_reporting_types.h"
#include "game/game_state_accessors.h"
#include "game/game_engine_sandbox.h"
#include "game/game_achievements.h"
#include "game/game_achievements_types.h"
#include "simulation/game_interface/simulation_game_statborg.h"
#include "simulation/game_interface/simulation_game_engine_player_types.h"

class c_allocation_base;

struct s_apply_stat_values {short values[11];};
struct s_apply_stat_update {s_apply_stat_values stats; bool flag;};
struct s_apply_statborg_update {s_apply_stat_update player_data[16],team_data[8]; bool finalized;};
struct s_game_results_mapping { e_statborg_entry statborg_value; e_game_results_statistic game_results_value; long relevant_game_engine; };
// @rdata 0x820332a8..0x82033354
extern "C" {
// @address 0x332a8 k_game_results_mapping
const s_game_results_mapping k_game_results_mapping[14] = {
    { _statborg_entry_round_score, _game_results_statistic_in_round_score, _game_engine_type_none },
    { _statborg_entry_total_score, _game_results_statistic_in_game_total_score, _game_engine_type_none },
    { _statborg_entry_kills, _game_results_statistic_kills, _game_engine_type_none },
    { _statborg_entry_deaths, _game_results_statistic_deaths, _game_engine_type_none },
    { _statborg_entry_suicides, _game_results_statistic_suicides, _game_engine_type_none },
    { _statborg_entry_betrayals, _game_results_statistic_betrayals, _game_engine_type_none },
    { _statborg_entry_assists, _game_results_statistic_assists, _game_engine_type_none },
    { _statborg_entry_rounds_won, _game_results_statistic_rounds_won, _game_engine_type_none },
    { _statborg_entry_infection_round_time_as_human, _game_results_statistic_infection_time_as_human, _game_engine_type_infection },
    { _statborg_entry_infection_round_infections, _game_results_statistic_infection_infections, _game_engine_type_infection },
    { _statborg_entry_infection_round_zombie_kills, _game_results_statistic_infection_zombie_kills, _game_engine_type_infection },
    { _statborg_entry_territories_owned, _game_results_statistic_territories_owned, _game_engine_type_territories },
    { _statborg_entry_territories_captured, _game_results_statistic_territories_captured, _game_engine_type_territories },
    { _statborg_entry_territories_ousts, _game_results_statistic_territories_ousts, _game_engine_type_territories },
};
}
// @rdata-end
void c_game_statborg::stats_reset_for_round_switch() {
 for(unsigned long player_index=0;player_index<16;player_index++) {
  players[player_index].kills_in_a_row=0;
  players[player_index].last_kill_time=0;
  players[player_index].multiple_kills=0;
  players[player_index].team_kills_in_a_row=0;
  players[player_index].sniper_kills_in_a_row=0;
  players[player_index].shotgun_kills_in_a_row=0;
  players[player_index].sword_kills_in_a_row=0;
  players[player_index].vehicle_kills_in_a_row=0;
  players[player_index].last_damage_reporting_type=0;
  players[player_index].last_team=-1;
  if(players[player_index].stats[_statborg_entry_round_score] != 0 && !players[player_index].total_score_is_final_score) {
   players[player_index].stats[_statborg_entry_total_score] += players[player_index].stats[_statborg_entry_round_score];
   game_results_statistic_set(player_index,_game_team_none,_game_results_statistic_in_game_total_score,players[player_index].stats[_statborg_entry_total_score]);
   if((tls_game_globals()->game_finished != 0)) players[player_index].total_score_is_final_score=1;
   else players[player_index].stats[_statborg_entry_round_score]=0;
   simulation_action_game_statborg_update(1 << player_index);
  }
 }
 for(unsigned long team_index=0;team_index<k_multiplayer_team_count;team_index++) {
  if(teams[team_index].stats[_statborg_entry_round_score] != 0 && !teams[team_index].total_score_is_final_score) {
   teams[team_index].stats[_statborg_entry_total_score] += teams[team_index].stats[_statborg_entry_round_score];
   game_results_statistic_set(-1,(e_game_team)team_index,_game_results_statistic_in_game_total_score,teams[team_index].stats[_statborg_entry_total_score]);
   if((tls_game_globals()->game_finished != 0)) teams[team_index].total_score_is_final_score=1;
   else teams[team_index].stats[_statborg_entry_round_score]=0;
   simulation_action_game_statborg_update(1 << (team_index+16));
  }
 }
 for(long index=0;index<2;index++) g_game_engine_score_cache[index].last_ranking_calculation_tick=-1;
}
void c_game_statborg::stats_promote_to_authority() {
 const c_game_results *results=&g_current_game_results;
 if(results->started) {
  long engine_type=_game_engine_type_none;
  if(current_game_engine_entry()) engine_type=current_game_engine()->get_type();
  for(long player_index=0;player_index<16;player_index++) {
   const s_game_results_player_data *player=&results->players[player_index];
   if(player->exists && !(m_stats_valid_mask & (1 << player_index))) {
    const s_game_results_player_statistics *statistics=&results->statistics.player[player_index];
    unsigned long mapping_index=0;
    for(const s_game_results_mapping *mapping=k_game_results_mapping;mapping_index<14;mapping_index++,mapping++) {
     if(mapping->relevant_game_engine==_game_engine_type_none || mapping->relevant_game_engine==engine_type) {
      short value=statistics->statistics[mapping->game_results_value].value;
      set_player_stat(player_index,mapping->statborg_value,value);
     }
    }
   }
  }
  for(unsigned long team_index=0;team_index<k_multiplayer_team_count;team_index++) {
   const s_game_results_team_data *team=&results->teams.team[team_index];
   if(team->exists && !(m_stats_valid_mask & (1 << (team_index+16)))) {
    const s_game_results_team_statistics *statistics=&results->statistics.team[team_index];
    unsigned long mapping_index=0;
    for(const s_game_results_mapping *mapping=k_game_results_mapping;mapping_index<14;mapping_index++,mapping++) {
     if(mapping->relevant_game_engine==_game_engine_type_none || mapping->relevant_game_engine==engine_type) {
      short value=statistics->statistics[mapping->game_results_value].value;
      set_team_stat(team_index,mapping->statborg_value,value);
     }
    }
   }
  }
 }
 simulation_action_game_statborg_update(0x1ffffff);
}
static __forceinline bool game_statborg_game_has_teams()
{
 return current_game_engine_entry() != 0 && (tls_game_engine_globals()->flags & FLAG(_game_engine_variant_has_teams_bit)) != 0;
}
void c_game_statborg::build_statborg_update(unsigned long *update_mask, long state_data_size, void *state_data)
{
 unsigned long changed = 0;
 for (unsigned long player = 0; player < 16; player++) {
  unsigned long bit = 1 << player;
  if (*update_mask & bit) {
   bool different = memcmp(m_player_stats[player], ((s_statborg_update *)state_data)->player_data[player].values,
                        sizeof(((s_statborg_update *)state_data)->player_data[player].values)) != 0
    || (unsigned char)players[player].total_score_is_final_score != ((s_statborg_update *)state_data)->player_data[player].flag;
   if (different) {
    memcpy(((s_statborg_update *)state_data)->player_data[player].values, m_player_stats[player], sizeof(((s_statborg_update *)state_data)->player_data[player].values));
    ((s_statborg_update *)state_data)->player_data[player].flag = (unsigned char)players[player].total_score_is_final_score;
   }
   if (different) changed |= bit; else changed &= ~bit;
  }
 }
 if (game_statborg_game_has_teams()) {
  for (long team = 0; team < 8; team++) {
   if (*update_mask & (1 << (team + 16))) {
    bool different = memcmp(m_team_stats[team], ((s_statborg_update *)state_data)->team_data[team].values, sizeof(((s_statborg_update *)state_data)->team_data[team].values)) != 0
     || (unsigned char)teams[team].total_score_is_final_score != ((s_statborg_update *)state_data)->team_data[team].flag;
    if (different) {
     memcpy(((s_statborg_update *)state_data)->team_data[team].values, m_team_stats[team], sizeof(((s_statborg_update *)state_data)->team_data[team].values));
     ((s_statborg_update *)state_data)->team_data[team].flag = (unsigned char)teams[team].total_score_is_final_score;
    }
    if (different) changed |= 1 << (team + 16); else changed &= ~(1 << (team + 16));
   }
  }
 }
 if (*update_mask & (1 << _simulation_game_statborg_update_finalized_bit)) {
  bool different = ((s_statborg_update *)state_data)->finalized != flag;
  if (different) ((s_statborg_update *)state_data)->finalized = flag;
  if (different) changed |= 1 << _simulation_game_statborg_update_finalized_bit; else changed &= ~(1 << _simulation_game_statborg_update_finalized_bit);
 }
 *update_mask = changed;
}
void c_game_statborg::adjust_player_stat(long player_index, e_statborg_entry statistic,
    short adjustment, long game_results_statistic, bool propagate_to_teams)
{
    long absolute_player_index = (unsigned short)player_index;
    short &player_stat = m_player_stats[absolute_player_index][statistic];
    player_stat = (short)MIN(MAX(player_stat + adjustment, -30000), 30000);
    simulation_action_game_statborg_update(1 << absolute_player_index);
    if (game_results_statistic != -1)
        game_results_statistic_set(absolute_player_index, _game_team_none, (e_game_results_statistic)game_results_statistic, player_stat);
    if (propagate_to_teams && current_game_engine_entry() && game_engine_has_teams()) {
        player_datum *player = (player_datum *)datum_try_and_get_absolute(tls_player_data(), absolute_player_index);
        if (player && player->configuration.host.team_index >= 0 && player->configuration.host.team_index < k_multiplayer_team_count)
            adjust_team_stat((e_game_team)player->configuration.host.team_index, statistic, adjustment, game_results_statistic);
    }
}

void c_game_statborg::adjust_team_stat(e_game_team team_index,e_statborg_entry statistic,short adjustment,long game_results_statistic) {
 m_team_stats[team_index][statistic]=(short)MIN(MAX(m_team_stats[team_index][statistic]+adjustment,-30000),30000);
 simulation_action_game_statborg_update(1 << (team_index+16));
 if (game_results_statistic != -1)
     game_results_statistic_set(-1, team_index, (e_game_results_statistic)game_results_statistic, m_team_stats[team_index][statistic]);
}

static __forceinline long game_statborg_results_statistic_get_current(long player,long team,long statistic)
{
 long result=-1;
 if(g_game_results_globals.recording) {
  if(player!=-1) result=g_current_game_results.statistics.player[player].statistics[statistic].value;
  else if((unsigned long)team<k_maximum_teams) result=g_current_game_results.statistics.team[team].statistics[statistic].value;
 }
 return result;
}
// TU2 (12070), guessed name: Tank Dropper, a kill made from Forge's editor (as the monitor) on a Mythic map.
// Called for the killer on the host and, from statborg updates, on clients.
// @address 0x2ad978 check_player_for_tankdropper_achievement
static void check_player_for_tankdropper_achievement(long player_index)
{
 if(game_in_progress_inline() && game_engine_is_sandbox() && game_engine_is_player_in_edit_mode(player_index,0,0) &&
    levels_map_is_mythic_dlc(tls_game_globals()->options.map_id)) {
  long controller_index=tls_player_mapping_globals()->player_input_controller_mapping[(unsigned short)player_index];
  if(controller_index!=-1)
   game_grant_achievement_to_local_player((e_controller_index)controller_index,_achievement_dlc_tank_dropper,true);
 }
}
void c_game_statborg::record_player_kill(long killing_player_index, long dead_player_index, long multiple_kill_cutoff, unsigned char damage_reporting_info)
{
 long damage_type=damage_reporting_info>>2;
 long damage_modifier=damage_reporting_info&3;
 player_datum *victim=datum_get((player_datum *)tls_player_data()->data, dead_player_index);
 player_datum *killer=datum_get((player_datum *)tls_player_data()->data, killing_player_index);
 long absolute=(unsigned short)killing_player_index;
 adjust_player_stat(killing_player_index,_statborg_entry_kills,1,_game_results_statistic_kills,true);
 game_results_damage_statistic_increment(absolute,_game_results_damage_statistic_kills,damage_type,1);
 if((damage_reporting_info&3)==_damage_reporting_modifier_headshot) game_results_damage_statistic_increment(absolute,_game_results_damage_statistic_headshots,damage_type,1);
 short current_spree=(short)game_statborg_results_statistic_get_current(absolute,-1,13);
 players[absolute].kills_in_a_row++;
 if(current_spree<players[absolute].kills_in_a_row)
  game_results_statistic_set(absolute,_game_team_none,_game_results_statistic_most_kills_in_a_row,players[absolute].kills_in_a_row);
 if(game_engine_has_teams() && killer->configuration.host.team_index>=0 && killer->configuration.host.team_index<k_multiplayer_team_count) {
  short current_team_spree=(short)game_statborg_results_statistic_get_current(-1,killer->configuration.host.team_index,13);
  if(current_team_spree<players[absolute].kills_in_a_row)
   game_results_statistic_set(-1,(e_game_team)killer->configuration.host.team_index,
      _game_results_statistic_most_kills_in_a_row,players[absolute].kills_in_a_row);
 }
 if(players[absolute].last_kill_time>=multiple_kill_cutoff) {
  players[absolute].multiple_kills++;
  if(game_engine_has_teams() && victim->configuration.host.team_index>=0 && victim->configuration.host.team_index<k_multiplayer_team_count) {
   if(victim->configuration.host.team_index==players[absolute].last_team)
    players[absolute].team_kills_in_a_row++;
   else {
    players[absolute].team_kills_in_a_row=1;
    players[absolute].last_team=(short)victim->configuration.host.team_index;
   }
  } else {
   players[absolute].team_kills_in_a_row=0;
   players[absolute].last_team=-1;
  }
 } else {
  players[absolute].multiple_kills=1;
  if(game_engine_has_teams() && victim->configuration.host.team_index>=0 && victim->configuration.host.team_index<k_multiplayer_team_count) {
   players[absolute].team_kills_in_a_row=1;
   players[absolute].last_team=(short)victim->configuration.host.team_index;
  } else {
   players[absolute].team_kills_in_a_row=0;
   players[absolute].last_team=-1;
  }
 }
 if(damage_type!=players[absolute].last_damage_reporting_type) {
  players[absolute].last_damage_reporting_type=damage_type;
  players[absolute].sniper_kills_in_a_row=0;
  players[absolute].shotgun_kills_in_a_row=0;
  players[absolute].sword_kills_in_a_row=0;
  players[absolute].vehicle_kills_in_a_row=0;
 }
 switch(damage_type) {
 case _damage_reporting_type_sniper_rifle:
 case _damage_reporting_type_beam_rifle:
  if(damage_modifier==_damage_reporting_modifier_none || damage_modifier==_damage_reporting_modifier_headshot) players[absolute].sniper_kills_in_a_row++;
  break;
 case _damage_reporting_type_shotgun: players[absolute].shotgun_kills_in_a_row++; break;
 case _damage_reporting_type_energy_blade: players[absolute].sword_kills_in_a_row++; break;
 default:
  if(damage_type==_damage_reporting_type_collision_damage || damage_modifier==_damage_reporting_modifier_collision_damage) players[absolute].vehicle_kills_in_a_row++;
  break;
 }
 players[absolute].last_kill_time=game_time_get();
 for(long i=0;i<2;i++) g_game_engine_score_cache[i].last_ranking_calculation_tick=-1;
 tls_game_engine_globals()->flags|=FLAG(_game_engine_scoring_update_leaders_dirty_bit);
 check_player_for_tankdropper_achievement(killing_player_index); // TU2
}
static __forceinline void game_statborg_scoring_leaders_make_dirty()
{
 for(long i=0;i<2;i++) g_game_engine_score_cache[i].last_ranking_calculation_tick=-1;
 tls_game_engine_globals()->flags|=FLAG(_game_engine_scoring_update_leaders_dirty_bit);
}
// @address 0x2ad7c8 ?record_player_death@c_game_statborg@@AAAXJJ_N0E@Z
void c_game_statborg::record_player_death(long dead_player_index, long killing_player_index,
    bool suicide, bool betrayal, unsigned char killer_damage_reporting_info)
{
 int absolute_killer_index;
 absolute_killer_index = killing_player_index & 65535;
 int absolute_player_index;
 absolute_player_index = dead_player_index & 65535;
 unsigned int damage_type;
 damage_type = (unsigned int)killer_damage_reporting_info >> 2 & 63;
 adjust_player_stat(dead_player_index, _statborg_entry_deaths, 1, _game_results_statistic_deaths, true);
 game_results_damage_statistic_increment(absolute_player_index, _game_results_damage_statistic_deaths, damage_type, 1);
 s_game_statborg_player_stats *player_stats;
 if (suicide != 0) {
  adjust_player_stat(dead_player_index, _statborg_entry_suicides, 1, _game_results_statistic_suicides, true);
  game_results_damage_statistic_increment(absolute_player_index, _game_results_damage_statistic_suicides, damage_type, 1);
 } else if (betrayal != 0 && killing_player_index != -1) {
  if (tls_player_mapping_globals()->player_input_user_mapping[absolute_killer_index] != -1) {
   game_grief_record_betrayal(killing_player_index);
  }
  adjust_player_stat(killing_player_index, _statborg_entry_betrayals, 1, _game_results_statistic_betrayals, true);
  game_results_damage_statistic_increment(absolute_killer_index, _game_results_damage_statistic_betrayals, damage_type, 1);
  player_datum *player = &((player_datum *)tls_player_data()->data)[absolute_player_index];
  if (player->last_betrayer_player_index == -1) {
   player->last_betrayer_player_index = killing_player_index;
   ::simulation_action_game_engine_player_update((short)dead_player_index, FLAG(_simulation_game_engine_player_update_last_betrayer_bit));
  }
 }
 player_stats = &players[absolute_player_index];
 player_stats->kills_in_a_row = 0;
 player_stats->multiple_kills = 0;
 player_stats->team_kills_in_a_row = 0;
 player_stats->last_kill_time = -1;
 player_stats->sniper_kills_in_a_row = 0;
 player_stats->shotgun_kills_in_a_row = 0;
 player_stats->sword_kills_in_a_row = 0;
 player_stats->vehicle_kills_in_a_row = 0;
 player_stats->last_damage_reporting_type = 0;
 player_stats->last_team = (short)-1;
 game_statborg_scoring_leaders_make_dirty();
 return;
}
static __forceinline void *apply_game_statborg_current_game_engine()
{
    long index = tls_game_engine_globals()->game_engine_index;
    if (index < 1)
        return 0;
    if (index > 10)
        return 0;
    return (void *)game_engines[index];
}
static __forceinline bool apply_game_has_teams() {return apply_game_statborg_current_game_engine()!=0 && (tls_game_engine_globals()->flags&FLAG(_game_engine_variant_has_teams_bit))!=0;}
bool c_game_statborg::apply_statborg_update(unsigned long update_mask,long state_data_size,const void *state_data) {
 const s_apply_statborg_update *update=(const s_apply_statborg_update *)state_data;
 for(long i=0;i<16;i++) {
  if(update_mask&(1<<i)) {
   long betrayals=update->player_data[i].stats.values[5]-m_player_stats[i][5];
   if(betrayals>0) {
    long player=player_try_and_get_player_index_from_absolute_player_index(i);
    if(player!=-1 && tls_player_mapping_globals()->player_input_user_mapping[datum_index_to_absolute_index(player)]!=-1) {
     while(betrayals--) game_grief_record_betrayal(player);
    }
   }
   // TU2: a client hears of its player's kills here.
   if(update->player_data[i].stats.values[2]-m_player_stats[i][2]>0) {
    long player=player_try_and_get_player_index_from_absolute_player_index(i);
    if(player!=-1) check_player_for_tankdropper_achievement(player);
   }
   memcpy(m_player_stats[i],&update->player_data[i].stats,sizeof(s_apply_stat_values));
   players[i].total_score_is_final_score=update->player_data[i].flag;
  }
 }
 if(apply_game_has_teams()) {
  for(long team=0;team<8;team++) if(update_mask&(1<<(team+16))) {
   memcpy(m_team_stats[team],&update->team_data[team].stats,sizeof(s_apply_stat_values));
   teams[team].total_score_is_final_score=update->team_data[team].flag;
  }
 }
 if(update_mask&(1<<_simulation_game_statborg_update_finalized_bit)) flag=update->finalized;
 if(!game_is_authoritative()) m_stats_valid_mask |= update_mask;
 for(long i=0;i<2;i++) g_game_engine_score_cache[i].last_ranking_calculation_tick=-1;
 return true;
}
// Local checked-datum lookup: calling the shared helper directly perturbs
// link-time register allocation in record_kill, so this unit keeps its own.
static __forceinline void *statborg_datum_try_and_get(const s_data_array *data, long datum_index)
{
 void *result=0;
 if(datum_index!=-1) {
  int absolute_index=datum_index&0xffff;
  if(absolute_index<data->count) {
   short *datum=(short *)(data->data+data->size*absolute_index);
   int identifier=*datum;
   if(identifier!=0 && identifier==(datum_index>>16))
    result=datum;
  }
 }
 return result;
}
static __forceinline long game_statborg_player_index_from_unit_index(long unit_index)
{
 unit_datum *unit=(unit_datum *)object_try_and_get_and_verify_type(unit_index,_object_mask_unit);
 long player_index=-1;
 if(unit)
  player_index=unit->unit.player_index;
 return player_index;
}
static __forceinline long statborg_object_get_ultimate_parent(long object_index)
{
 long parent_index;
 do {
  parent_index=object_index;
  object_index=((unit_datum *)datum_get<object_header_datum>(tls_object_header_data(), object_index)->datum)->object.parent_object_index;
 } while(object_index!=-1);
 return parent_index;
}
void c_game_statborg::record_kill(long unit_index,long killer_player_index,e_game_team killer_team,
    unsigned char damage_reporting_info,float damage,bool flag)
{
 long dead_player_index=game_statborg_player_index_from_unit_index(unit_index);
 e_game_team dead_team=_game_team_none;
 e_game_team responsible_team=_game_team_none;
 long responsible_player_index=-1;
 long responsible_unit_index=-1;
 unsigned char final_damage_reporting_info=damage_reporting_info;
 bool betrayal_known=false;
 bool betrayal_cached=false;
 if(dead_player_index!=-1)
  dead_team=(e_game_team)datum_get<player_datum>(tls_player_data(), dead_player_index)->configuration.host.team_index;
 long kill_window=game_time_get()-game_seconds_to_ticks_round(4.0f);
 long assist_window=game_time_get()-game_seconds_to_ticks_round(6.0f);
 unit_datum *unit=(unit_datum *)datum_get<object_header_datum>(tls_object_header_data(), unit_index)->datum;
 short killer_recent_index=-1;
 bool consider_enemies=true;
 if(killer_player_index!=-1 && game_team_is_enemy(dead_team,killer_team))
  consider_enemies=false;
 short best_recent_index=-1;
 float best_value=-3.402823466e+38f;
 short recent_index;
 unit_attacker *recent;
 for(recent_index=0,recent=unit->unit.attackers;recent_index<4;recent_index++,recent++) {
  if(recent->damage_owner_player_index!=-1) {
   bool valid=false;
   if(recent->damage_owner_player_index==killer_player_index) {
    killer_recent_index=recent_index;
    valid=true;
   } else if(consider_enemies) {
    player_datum *player=(player_datum *)datum_try_and_get(tls_player_data(),recent->damage_owner_player_index);
    valid=player && game_team_is_enemy(dead_team,(e_game_team)player->configuration.host.team_index);
   }
   if(valid && recent->game_time_stamp>(unsigned long)assist_window && recent->damage_inflicted>best_value) {
    best_recent_index=recent_index;
    best_value=recent->damage_inflicted;
   }
  }
 }
 if(best_recent_index==-1)
  best_recent_index=killer_recent_index;
 bool betrayal=false;
 float score=0.0f;
 long assist_player_count=0;
 long assist_player_indices[5];
 if(best_recent_index!=-1) {
  unit_attacker *best=&unit->unit.attackers[best_recent_index];
  final_damage_reporting_info=unit->unit.attacker_damage_reporting_infos[best_recent_index];
  if(statborg_datum_try_and_get(tls_player_data(),best->damage_owner_player_index)) {
   responsible_player_index=best->damage_owner_player_index;
   responsible_unit_index=best->damage_owner_object_index;
   score=0.4f*best->damage_inflicted;
  }
 }
 if(responsible_player_index!=-1 && responsible_player_index==killer_player_index)
  final_damage_reporting_info=damage_reporting_info;
 if(responsible_player_index!=-1 && responsible_player_index!=killer_player_index)
  final_damage_reporting_info=0;
 if(responsible_player_index==-1 && statborg_datum_try_and_get(tls_player_data(),killer_player_index)) {
  responsible_player_index=killer_player_index;
  final_damage_reporting_info=damage_reporting_info;
  score=0.4f*(damage<1.0f?1.0f:damage);
 }
 if(responsible_player_index!=-1) {
  player_datum *responsible=datum_get<player_datum>(tls_player_data(), responsible_player_index);
  responsible_team=(e_game_team)responsible->configuration.host.team_index;
  if(game_team_is_enemy(dead_team,(e_game_team)responsible->configuration.host.team_index) && dead_player_index!=-1) {
   game_results_insert_kill_event(responsible_player_index,dead_player_index,final_damage_reporting_info);
   record_player_kill(responsible_player_index,dead_player_index,kill_window,final_damage_reporting_info);
  } else {
   betrayal=true;
  }
 }
 if(score>0.0f && dead_player_index!=-1) {
  short assist_index;
  unit_attacker *assist;
  for(assist_index=0,assist=unit->unit.attackers;assist_index<4;assist_index++,assist++) {
   if(assist->damage_owner_player_index!=-1) {
    player_datum *player=(player_datum *)statborg_datum_try_and_get(tls_player_data(),assist->damage_owner_player_index);
    if (player && assist->damage_owner_player_index != responsible_player_index &&
        (assist->damage_owner_player_index == killer_player_index || assist->damage_inflicted > score) &&
        game_team_is_enemy(dead_team, (e_game_team)player->configuration.host.team_index))
     assist_player_indices[assist_player_count++]=assist->damage_owner_player_index;
   }
  }
 }
 if(responsible_player_index!=-1 && dead_player_index!=-1) {
  player_datum *responsible=datum_get<player_datum>(tls_player_data(), responsible_player_index);
  if(game_team_is_enemy(dead_team,(e_game_team)responsible->configuration.host.team_index) && responsible->unit_index!=-1) {
   long ultimate_parent=statborg_object_get_ultimate_parent(responsible->unit_index);
   if(((1<<datum_get<object_header_datum>(tls_object_header_data(), ultimate_parent)->type)&_object_mask_unit)!=0) {
    unit_datum *parent_unit=(unit_datum *)datum_get<object_header_datum>(tls_object_header_data(), ultimate_parent)->datum;
    if(parent_unit->unit.motion_control_unit_index!=-1 && parent_unit->unit.motion_control_unit_index!=responsible->unit_index) {
     unit_datum *aiming_unit=(unit_datum *)datum_get<object_header_datum>(tls_object_header_data(), parent_unit->unit.motion_control_unit_index)->datum;
     if(aiming_unit->unit.player_index!=-1) {
      player_datum *aiming_player=datum_get<player_datum>(tls_player_data(), aiming_unit->unit.player_index);
      if(game_team_is_enemy(dead_team,(e_game_team)aiming_player->configuration.host.team_index) && (unsigned long)assist_player_count<5)
       assist_player_indices[assist_player_count++]=aiming_unit->unit.player_index;
     }
    }
   }
  }
 }
 if(dead_player_index!=-1) {
  // TU2: only determinism version 1 games still re-judge juggernaut betrayals here; TU2's juggernaut
  // engine works them out itself (c_juggernaut_engine::player_killed_player).
  if(tls_game_globals()->options.determinism_version==1 && tls_game_globals()->options.game_mode==_game_mode_multiplayer) {
   const c_game_engine *engine=current_game_engine_entry();
   if(engine && engine->get_type()==_game_engine_type_juggernaut) {
    betrayal_known=true;
    betrayal_cached=!game_team_is_enemy(responsible_team,dead_team);
   }
  }
  game_engine_player_killed(responsible_player_index, responsible_unit_index, dead_player_index, betrayal,
      final_damage_reporting_info, responsible_player_index == killer_player_index);
 }
 if(dead_player_index!=-1 && responsible_player_index!=-1) {
  long responsible_absolute_index=(unsigned short)responsible_player_index;
  long dead_absolute_index=(unsigned short)dead_player_index;
  game_results_player_vs_player_statistic_increment(responsible_absolute_index,dead_absolute_index,
      _game_results_player_vs_player_statistic_kills,1);
  game_results_player_vs_player_statistic_increment(dead_absolute_index,responsible_absolute_index,
      _game_results_player_vs_player_statistic_deaths,1);
 }
 for(long i=0;i<assist_player_count;i++) {
  bool already_credited=false;
  for(long j=0;j<i;j++) {
   if(assist_player_indices[i]==assist_player_indices[j]) {
    already_credited=true;
    break;
   }
  }
  if(!already_credited) {
   long assist_player_index=assist_player_indices[i];
   adjust_player_stat(assist_player_index,_statborg_entry_assists,1,_game_results_statistic_assists,true);
   game_statborg_scoring_leaders_make_dirty();
   const c_game_engine *engine=current_game_engine_entry();
   if(engine)
    engine->player_assisted_with_kill(assist_player_index);
  }
 }
 if(dead_player_index!=-1) {
  bool suicide=responsible_player_index==dead_player_index;
  bool is_betrayal=false;
  if(!flag) {
   if(betrayal_known)
    is_betrayal=betrayal_cached;
   else
    is_betrayal=!game_team_is_enemy(responsible_team,dead_team);
  }
  record_player_death(dead_player_index,responsible_player_index,suicide,is_betrayal,final_damage_reporting_info);
 }
}
