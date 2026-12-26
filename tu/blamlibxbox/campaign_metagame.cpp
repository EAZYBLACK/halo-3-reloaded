// blamlibxbox/campaign_metagame.obj: from the records 0x118e90 0x1194c0 0x217650 0x217698 0x2176b0 0x217740 0x217770 0x217890 0x2179d8 0x217ad0 0x217bd0 0x217e10 0x217e98 0x217ee8 0x218020 0x2180e8 0x2187f0 0x218940 0x218a58 0x218b28 0x218bb0 0x218ce8 0x218da8 0x218f58 0x219140 0x219228 0x219288 0x2192b0 0x219360 0x219420 0x2195d8 0x2c8540 0x2c85d0 0x2c8640 0x2c86b0 0x4d8e00 0x4d8f08 0x4d8fb0 0x4d90b8 0x4d9118 0x4d9188 0x4d9270 0x4d92c8 0x4d9350 0x4d93d8 0x707f80 0x70bae0
// @flags /TP /O2
#include "game/campaign_metagame_globals.h"
#include "memory/tls_data_arrays.h"
#include "game/game_achievements_types.h"
#include "memory/data_types.h"
#include "interface/c_player_profile.h"
#include "interface/controller_types.h"
#include "interface/controller_inline.h"
#include "shell/shell.h"
#include "game/game_types.h"
#include "memory/static_arrays.h"
#include "units/unit_seat_flags.h"
// @address 0x129388 ?allocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_campaing_metagame_allocator@@YAXPAX@Z@@UAAPAXIPBD@Z
// @address 0x229e50 ?reserve_memory@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_campaing_metagame_allocator@@YAXPAX@Z@@QAAPAXPBD0IJ@Z
// @address 0x228130 campaign_metagame_award_points
// @address 0x2285c0 campaign_metagame_award_secondary_skull
// @address 0x228250 campaign_metagame_award_primary_skull
// @address 0x75e770 ?hs_function_table@@3PAPBUhs_function_definition@@A
// @address 0x907a0 ?game_is_playback@@YA_NXZ
// @address 0x1c6f80 ?in_use@c_controller_interface@@QBA_NXZ
// @address 0x495710 ?dirty_or@c_player_profile_interface@@AAAX_N@Z
// @address 0x197538 ?print@?$c_static_wchar_string@$0BAA@@@QAAPB_WPB_WZZ
// @address 0x228000 ?__tls_set_g_campaing_metagame_allocator@@YAXPAX@Z
// @address 0x25ef00 ?hs_arguments_evaluate@@YAPAJJFPBF_N@Z
// @address 0xbb680 ?hs_return@@YAXJJ@Z
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include "game/game_time_types.h"
#include "game/game_time_access.h"
#include "interface/user_interface_messages.h"
#include "game/game.h"
#include "interface/gui_screens/scoreboard/gui_screen_scoreboard.h"
#include "interface/user_interface_memory.h"
#include "objects/damage_reporting_types.h"
#include "objects/objects.h"
#include "text/unicode.h"
#include "units/units.h"
#include "game/player_control.h"
#include "hs/hs_runtime.h"
#include "cache/restricted_memory_regions.h"
#include "game/game_time.h"
#include "interface/chud/chud_messaging.h"
#include "tag_files/tag_types.h"
#include "ai/ai_information_data.h"
#include "main/levels.h"
#include "game/campaign_metagame.h"
#include "saved_games/saved_film.h"
#include "interface/gui_screens/carnage_report/gui_screen_carnage_report.h"
#include "memory/data.h"
#include "memory/datum_index.h"
#include "game/game_globals_storage.h"
#include "game/players.h"
#include "objects/object_header.h"
#include "tag_files/tag_groups.h"
#include "game/game_allegiance.h"
#include "game/player_types.h"
#include "memory/data_types.h"
#include "memory/data_types.h"
#include "game/player_types.h"
#include "memory/data_types.h"
#include "memory/data_types.h"
#include "cache/cache_files.h"
#include "game/game_results.h"
#include "game/game_skulls.h"
#include "tag_files/string_ids.h"
#include "hs/hs_function.h"
#include "game/campaign_metagame_level_types.h"
#include "game/game_achievements.h"
#include "ai/ai_dialogue.h"

// Registers a field in restricted region 3 and publishes its thread-local address.
#include "cache/restricted_memory_layout.h"
#include "cache/restricted_memory_registration.h"
#include "multithreading/thread_tls.h"

// One scored kill, kept until the player's kill window closes.

#include "game/campaign_metagame_definitions.h"

#include "scenario/scenario_tag.h"

#include "game/game_globals.h"

#include "objects/object_datum.h"
#include "units/unit_types.h"
#include "game/game_skull_types.h"
#include "game/game_state_procs_types.h"
#include "game/game_simulation_types.h"
#include "ai/dialogue_event_types.h"

extern "C" {
// @address 0x8097a0 g_campaign_metagame_runtime_globals_secondary
s_campaign_metagame_runtime_globals_secondary g_campaign_metagame_runtime_globals_secondary;
}
#include "memory/tls_globals.h"
#include "game/player_mapping_types.h"
struct e_game_results_damage_type_description;
#include "scenario/scenario.h"

// 0x218020


#include "hs/hs_function_definition.h"
#include "hs/hs_value_types.h"

// Formats a multiplier ("2x", "0.75x", "1.5x"); 1.0 and 0.0 take the object's own text.
#include "interface/gui_widget.h"

#include <new>
#include "ai/actor_datum.h"
#include "units/unit_definitions.h"
#include "ai/character_definitions.h"
#include "creatures/creature_definitions.h"
#include "objects/crate_definitions.h"
#include "creatures/creature_datum.h"
#include "game/player_iterator.h"
#include "ai/actor_globals.h"
#include "ai/dialogue_event.h"
#include "game/game_globals_inline.h"
#include "game/game_time_inline.h"
#include "game/player_in_game_iterator.h"
#include "units/vehicles.h"
#include "networking/network_configuration.h"
#include "networking/network_configuration_types.h"


template<long k_region_index, void (*k_adopt_function)(void *), void (*k_post_copy_function)(void *), void (*k_set_allocator_function)(void *)>
void *t_restricted_allocation_manager<k_region_index, k_adopt_function, k_post_copy_function, k_set_allocator_function>::allocate(
    unsigned int size, const char *name)
{
  return reserve_memory(name, "", size, 0);
}

template void *t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    __tls_set_g_campaing_metagame_allocator>::allocate(
    unsigned int size, const char *name);

// @address 0x228010 ?campaign_metagame_initialize@@YAXXZ

static __forceinline s_campaign_metagame_globals *campaign_metagame_globals_get(void)
{
  s_campaign_metagame_globals *block = 0;
  s_game_globals *globals = global_game_globals;
  if (globals && globals->campaign_metagame_block.s_tag_block::count == 1)
    block = (s_campaign_metagame_globals *)globals->campaign_metagame_block.address;
  return block;
}

void campaign_metagame_initialize(void)
{
  g_campaign_metagame_runtime_globals = (s_campaign_metagame_runtime_globals *)g_campaing_metagame_allocator.reserve_memory("campaign meta-game globals", 0, 0x2438, 0);
}

// Clears the thread's metagame globals pointer.
// @address 0x228058 ?campaign_metagame_dispose@@YAXXZ
void campaign_metagame_dispose(void)
{
  g_campaign_metagame_runtime_globals = 0;
}

// Clears the flags' bit 1 and byte 4 of the secondary globals.

// Clears the metagame globals, sets bit 1 and bit 5 from the campaign options, and marks the secondary globals.
// @address 0x228070 campaign_metagame_initialize_for_new_map
void campaign_metagame_initialize_for_new_map(void)
{
  s_campaign_metagame_runtime_globals *globals = g_campaign_metagame_runtime_globals;
  memset(globals, 0, sizeof(*globals));
  globals->flags |= FLAG(s_campaign_metagame_runtime_globals::_initialized_bit);
  if (!saved_film_manager_should_record_film(&tls_game_globals()->options))
    g_campaign_metagame_runtime_globals->flags |= FLAG(s_campaign_metagame_runtime_globals::_suppressed_due_to_no_gameplay_bit);
  else
    g_campaign_metagame_runtime_globals->flags &= ~FLAG(s_campaign_metagame_runtime_globals::_suppressed_due_to_no_gameplay_bit);
  memset(&g_campaign_metagame_runtime_globals_secondary, 0, sizeof(g_campaign_metagame_runtime_globals_secondary));
  g_campaign_metagame_runtime_globals_secondary.initialized = 1;
}

// @address 0x228100 campaign_metagame_dispose_from_old_map
void campaign_metagame_dispose_from_old_map(void)
{
  g_campaign_metagame_runtime_globals->flags &= ~FLAG(s_campaign_metagame_runtime_globals::_initialized_bit);
  g_campaign_metagame_runtime_globals_secondary.initialized = 0;
}

static __forceinline long campaign_metagame_seconds_to_ticks_round(float seconds)
{
    return (long)((float)tls_game_time_globals()->tick_rate * seconds + 0.5f);
}

void campaign_metagame_award_points(long object_index, short point_count)
{
    if (object_index == -1)
        return;

    s_object_header *header = object_header_get(object_index);
    if (((1 << header->object_type) & _object_mask_unit) == 0)
        return;

    long player_index = ((unit_datum *)header->datum)->unit.player_index;
    if (player_index == -1)
        return;

    s_metagame_state *slot = template_metagame_state_get(g_campaign_metagame_runtime_globals, player_index, 1);
    if (!slot)
        return;

    s_metagame_state *m = slot;
    s_campaign_metagame_globals *block = campaign_metagame_globals_get();
    int timer = campaign_metagame_seconds_to_ticks_round(block->multi_kill_window_period);
    float scale = campaign_metagame_scenario_subtotal_multiplier_get();
    float f_delta = (float)point_count;
    int delta = (int)(scale * f_delta);
    m->transient_scripted_points_amount = delta;
    m->transient_scripted_points_timer = timer;
    m->scripted_points += delta;
}

// @address 0x2bbf50 ?game_grant_achievement_to_local_player@@YAXW4e_controller_index@@W4e_achievement@@_N@Z

// TU2 (12070), guessed name: Vidmaster Annual, finishing Halo on Legendary in four-player co-op with the
// Iron skull on and all four players riding vehicles of type 3 (needs the network configuration's switch).
// @address 0x228398 campaign_metagame_check_for_vidmaster_alpha_achievement
static void campaign_metagame_check_for_vidmaster_alpha_achievement(long controller_index, long difficulty)
{
    if (difficulty != _campaign_difficulty_level_impossible || players_get_active_and_in_game_count(false) != 4)
        return;
    if (!g_network_configuration.allow_vidmaster_alpha_achievement)
        return;
    if (!(tls_game_globals()->options.campaign_active_primary_skulls & FLAG(_campaign_skull_primary_iron)))
        return;
    long riding_player_count = 0;
    c_player_in_game_iterator iterator;
    iterator.begin();
    while (iterator.next())
    {
        player_datum *player = (player_datum *)iterator.get_datum();
        if (player->unit_index == -1)
            continue;
        long parent_index = object_get_ultimate_parent(player->unit_index);
        if (object_header_get(parent_index)->object_type == _object_type_vehicle && vehicle_get_type(parent_index) == _vehicle_type_alien_scout)
            riding_player_count++;
    }
    if (riding_player_count == 4)
        game_grant_achievement_to_local_player((e_controller_index)controller_index, _achievement_dlc_vidmaster_challenge_alpha, false);
}

// @address 0x2284b0 campaign_metagame_award_level_completion_achivement
extern "C" void campaign_metagame_award_level_completion_achivement(long controller_index, long key, long campaign_difficulty)
{
    if (campaign_difficulty <= _campaign_difficulty_level_easy)
        return;
    struct s_achievement_pair {
        long key;
        long achievement;
    };
    s_achievement_pair pairs[9] = {
        { _map_id_jungle, _achievement_complete_mission_jungle }, { _map_id_base, _achievement_complete_mission_base }, { _map_id_outskirts, _achievement_complete_mission_outskirts }, { _map_id_voi, _achievement_complete_mission_voi }, { _map_id_floodvoi, _achievement_complete_mission_floodvoi },
        { _map_id_waste, _achievement_complete_mission_wasteland }, { _map_id_citadel, _achievement_complete_mission_citadel }, { _map_id_highcharity, _achievement_complete_mission_highcharity }, { _map_id_halo, _achievement_complete_mission_halo },
    };
    for (unsigned long i = 0; i < 9; i++) {
        if (pairs[i].key == key) {
            long achievement = pairs[i].achievement;
            if (achievement == -1)
                return;
            game_grant_achievement_to_local_player((e_controller_index)controller_index, (e_achievement)achievement, false);
            if (key == _map_id_halo) // TU2: Halo, the last level
                campaign_metagame_check_for_vidmaster_alpha_achievement(controller_index, campaign_difficulty);
            return;
        }
    }
}

void campaign_metagame_award_secondary_skull(long object_index, short secondary_skull_index)
{
    if (game_is_playback() || object_index == -1)
        return;

    s_object_header *header = object_header_get(object_index);
    if (((1 << header->object_type) & _object_mask_unit) == 0)
        return;

    unit_datum *datum = (unit_datum *)header->datum;
    if (datum->unit.player_index == -1)
        return;
    long player_index = datum->unit.player_index;

    long absolute_player_index = player_index & 0xffff;
    long controller_index = tls_player_mapping_globals()->player_input_controller_mapping[absolute_player_index];
    if (controller_index == -1)
        return;

    c_player_profile_interface *profile = controller_get((e_controller_index)controller_index)->get_player_profile_interface();
    int old_flags = profile->m_campaign.awarded_secondary_skull_bitvector;
    short p1_short = (short)secondary_skull_index;
    if (p1_short >= 0 && p1_short < 5) {
        int new_flags = (1 << p1_short) | old_flags;
        if (new_flags != old_flags) {
            profile->dirty_or(old_flags - new_flags);
            profile->m_campaign.awarded_secondary_skull_bitvector = new_flags;
        }
    }
}

void campaign_metagame_award_primary_skull(long object_index, short primary_skull_index)
{
    if (game_is_playback() || object_index == -1)
        return;

    s_object_header *header = object_header_get(object_index);
    if (((1 << header->object_type) & _object_mask_unit) == 0)
        return;

    unit_datum *datum = (unit_datum *)header->datum;
    if (datum->unit.player_index == -1)
        return;
    long player_index = datum->unit.player_index;

    long absolute_player_index = player_index & 0xffff;
    long controller_index = tls_player_mapping_globals()->player_input_controller_mapping[absolute_player_index];
    if (controller_index == -1)
        return;

    c_player_profile_interface *profile = controller_get((e_controller_index)controller_index)->get_player_profile_interface();
    int old_flags = profile->m_campaign.awarded_primary_skull_bitvector;
    short p1_short = (short)primary_skull_index;
    if (p1_short >= 0 && p1_short < 9) {
        int new_flags = (1 << p1_short) | old_flags;
        if (new_flags != old_flags) {
            profile->dirty_or(old_flags - new_flags);
            profile->m_campaign.awarded_primary_skull_bitvector = new_flags;
        }
        long achievements[9] = { _achievement_iron_skull, _achievement_black_eye_skull, _achievement_tough_luck_skull, _achievement_catch_skull, _achievement_fog_skull, _achievement_famine_skull, _achievement_thunderstorm_skull, _achievement_tilt_skull, _achievement_mythic_skull };
        game_grant_achievement_to_local_player((e_controller_index)controller_index, (e_achievement)achievements[p1_short], false);
    }
}

// The highest valid level (0..3) among the active players' options, 4 when none.
// @address 0x228900 campaign_metagame_get_highest_level
c_level campaign_metagame_get_highest_level(void)
{
  c_level result(4);
  game_options *options = &tls_game_globals()->options;
  for (long i = 0; i < 16; i++) {
    game_player_options *player = &options->players[i];
    if (player->valid) {
      unsigned char level = player->configuration_data.client.campaign_difficulty_completed;
      bool valid = false;
      switch (player->configuration_data.client.campaign_difficulty_completed) {
      case _campaign_progress_complete_easy: case _campaign_progress_complete_normal: case _campaign_progress_complete_hard: case _campaign_progress_complete_impossible:
        valid = true;
        break;
      }
      if (valid && (result.value == 4 || (signed char)level > result.value))
        result.value = level;
    }
  }
  return result;
}

// @address 0x228988 campaign_metagame_enabled
bool campaign_metagame_enabled(void)
{
  return tls_game_globals()->options.campaign_metagame_enabled &&
      !(g_campaign_metagame_runtime_globals->flags & FLAG(s_campaign_metagame_runtime_globals::_disabled_due_to_saved_game_bit)) &&
      !(g_campaign_metagame_runtime_globals->flags & FLAG(s_campaign_metagame_runtime_globals::_suppressed_due_to_no_gameplay_bit));
}

// @address 0x229430 campaign_metagame_style_from_damage_reporting_info
int campaign_metagame_style_from_damage_reporting_info(unsigned char flags)
{
  int result = -1;
  unsigned int index = flags >> 2;
  int type = 0;
  if (index <= _damage_reporting_type_elephant_turret) type = ((int *)g_game_results_damage_type_descriptions)[index];
  switch (flags & 3) {
  case 1:
    result = _campaign_metagame_style_type_headshot;
    break;
  case 2:
    if (index == _damage_reporting_type_needler) result = _campaign_metagame_style_type_needler_superdetonation_kill;
    else if (type == 4) result = _campaign_metagame_style_type_grenade_stick;
    else if (type == 3) result = _campaign_metagame_style_type_stealth_kill;
    break;
  case 3:
    switch (index) {
    case _damage_reporting_type_banshee:
    case _damage_reporting_type_ghost:
    case _damage_reporting_type_mongoose:
    case _damage_reporting_type_scorpion:
    case _damage_reporting_type_spectre_driver:
    case _damage_reporting_type_warthog_driver:
    case _damage_reporting_type_wraith:
    case _damage_reporting_type_tank:
    case _damage_reporting_type_chopper:
    case _damage_reporting_type_hornet:
    case _damage_reporting_type_mantis:
    case _damage_reporting_type_mauler:
      result = _campaign_metagame_style_type_road_kill;
      break;
    }
    break;
  case 0:
    if (type == 3) result = _campaign_metagame_style_type_melee_kill;
    break;
  }
  return result;
}

// The scenario's curve value at the given game time (the first entry later than it), 1 when there is none.
// @address 0x229548 campaign_metagame_scenario_completion_multiplier_get
float campaign_metagame_scenario_completion_multiplier_get(long tick_count, float *optional_threshold_minutes)
{
  float result = 1.0f;
  float minutes = tls_game_time_globals()->tick_length * (float)tick_count * 0.016666668f;
  if (optional_threshold_minutes)
    *optional_threshold_minutes = -1.0f;
  scenario *scenario = global_scenario;
  if (scenario->campaign_metagame_scenario_block.count && !tls_game_globals()->options.campaign_insertion_point) {
    s_campaign_metagame_scenario *curve = (s_campaign_metagame_scenario *)scenario->campaign_metagame_scenario_block.address;
    if (curve && curve->completion_bonus_block.s_tag_block::count) {
      for (long i = 0; i < curve->completion_bonus_block.s_tag_block::count; i++) {
        s_campaign_metagame_scenario_completion_bonus *entries = (s_campaign_metagame_scenario_completion_bonus *)curve->completion_bonus_block.address;
        s_campaign_metagame_scenario_completion_bonus *entry = &entries[i];
        if (entry->time > minutes) {
          result = entry->point_count_multiplier;
          if (optional_threshold_minutes)
            *optional_threshold_minutes = entry->time;
          break;
        }
      }
    }
  }
  return result;
}

// @address 0x2289d8 campaign_metagame_notify_reverting
extern "C" void campaign_metagame_notify_reverting(void)
{
    s_game_globals *metagame_definitions;
    s_campaign_metagame_globals *kill_config;
    int player_unit_index;
    int scored_player_index;
    s_metagame_state_secondary *kill_player_slot;
    float revert_score_scale;
    player_datum *current_datum;
    c_data_iterator<player_datum> metagame_iterator;
    if (tls_game_globals()->options.game_mode != _game_mode_campaign) return;
    if ((g_campaign_metagame_runtime_globals->flags & FLAG(s_campaign_metagame_runtime_globals::_time_paused_bit)) != 0) return;
    metagame_definitions = global_game_globals;
    if (!metagame_definitions) return;
    if (metagame_definitions->campaign_metagame_block.s_tag_block::count != 1) return;
    kill_config = (s_campaign_metagame_globals *)metagame_definitions->campaign_metagame_block.address;
    if (!kill_config) return;
    metagame_iterator.m_iterator.absolute_index = -1;
    metagame_iterator.m_iterator.index = -1;
    metagame_iterator.m_iterator.data = tls_player_data();
    current_datum = (player_datum *)::data_iterator_next(&metagame_iterator.m_iterator);
    metagame_iterator.m_datum = current_datum;
    while (current_datum) {
        player_unit_index = current_datum->unit_index;
        if (player_unit_index != -1) {
            s_object_header *header = object_header_get(player_unit_index);
            unit_datum *unit = (unit_datum *)header->datum;
            if ((unsigned char)((unit->object.damage_flags >> _object_dead_bit) & 1) == 0) {
                scored_player_index = metagame_iterator.m_iterator.index;
                kill_player_slot = template_metagame_state_get(
                    &g_campaign_metagame_runtime_globals_secondary, scored_player_index, 1);
                campaign_metagame_add_negative_points(scored_player_index,
                    campaign_metagame_scenario_subtotal_multiplier_get() * (float)(double)(int)kill_config->player_death_point_count);
                kill_player_slot->deaths++;
            }
        }
        current_datum = (player_datum *)::data_iterator_next(&metagame_iterator.m_iterator);
        metagame_iterator.m_datum = current_datum;
    }
}

// @address 0x228b10 campaign_metagame_notify_reverting_finished
extern "C" void campaign_metagame_notify_reverting_finished(void)
{
    if (tls_game_globals()->options.game_mode == _game_mode_campaign && (g_campaign_metagame_runtime_globals->flags & FLAG(s_campaign_metagame_runtime_globals::_time_paused_bit)) == 0) {
        s_game_globals *game_globals = global_game_globals;
        if (game_globals && game_globals->campaign_metagame_block.s_tag_block::count == 1 && game_globals->campaign_metagame_block.address != 0) {
            c_data_iterator<player_datum> iterator;
            iterator.m_iterator.absolute_index = -1;
            iterator.m_iterator.index = -1;
            iterator.m_iterator.data = tls_player_data();
            iterator.m_datum = (player_datum *)::data_iterator_next(&iterator.m_iterator);
            while (iterator.m_datum) {
                campaign_metagame_add_negative_points(iterator.m_iterator.index, 0.0f);
                iterator.m_datum = (player_datum *)::data_iterator_next(&iterator.m_iterator);
            }
        }
    }
}

static __forceinline short game_difficulty_level_get_inline(void)
{
  long count;
  if (tls_game_globals()->options.game_mode == _game_mode_campaign)
    count = tls_game_globals()->options.campaign_difficulty;
  else
    count = 1;
  return count;
}

// @address 0x229618 campaign_metagame_scenario_difficulty_multiplier_get
float campaign_metagame_scenario_difficulty_multiplier_get(void)
{
  s_campaign_metagame_globals *block = campaign_metagame_globals_get();
  long count = game_difficulty_level_get_inline();
  float result = 1.0f;
  if (block && count >= 0 && count < block->difficulty_block.s_tag_block::count)
    result = block->difficulty_block.begin()[count];
  return result;
}


static __forceinline unsigned char campaign_metagame_skull_is_active_primary(int skull)
{
  int skulls = tls_game_globals()->options.game_mode == _game_mode_campaign ? tls_game_globals()->options.campaign_active_primary_skulls : 0;
  bool result = false;
  if (!skull_out_of_range(skull, 9))
    result = (((1 << skull) & skulls) != 0);
  return result;
}

static __forceinline unsigned char campaign_metagame_skull_is_active_secondary(int skull)
{
  int skulls = tls_game_globals()->options.game_mode == _game_mode_campaign ? tls_game_globals()->options.campaign_active_secondary_skulls : 0;
  bool result = false;
  if (!skull_out_of_range(skull, 5))
    result = (((1 << skull) & skulls) != 0);
  return result;
}

// The sum of the active skulls' score multipliers.
// @address 0x2296a0 campaign_metagame_scenario_skull_multiplier_get
float campaign_metagame_scenario_skull_multiplier_get(void)
{
  s_campaign_metagame_globals *block = campaign_metagame_globals_get();
  float total = 0.0f;
  for (long skull = 0; skull < 9; skull++) {
    if (campaign_metagame_skull_is_active_primary(skull) && skull < block->primary_skull_data.s_tag_block::count)
      total += block->primary_skull_data.begin()[skull];
  }
  for (long skull = 0; skull < 5; skull++) {
    if (campaign_metagame_skull_is_active_secondary(skull) && skull < block->secondary_skull_data.s_tag_block::count)
      total += block->secondary_skull_data.begin()[skull];
  }
  return total;
}

// The player-count scale for the game mode: the larger of the 1.0 floor and the skull bonus, times the count scale.
// @address 0x2297d8 campaign_metagame_scenario_subtotal_multiplier_get
float campaign_metagame_scenario_subtotal_multiplier_get(void)
{
  short count = game_difficulty_level_get_inline();
  float scale = campaign_metagame_scenario_difficulty_multiplier_get();
  float bonus = campaign_metagame_scenario_skull_multiplier_get();
  float result = 0.0f;
  switch (count) {
  case 0:
  case 1:
    result = (bonus < 1.0f ? 1.0f : bonus) * scale;
    break;
  case 2:
  case 3:
    result = bonus + scale;
    break;
  }
  return result;
}

// @address 0x229a48 campaign_metagame_award_score_achievements
// 0x218f58
extern "C" void campaign_metagame_award_score_achievements(void)
{
    game_globals_storage *g = tls_game_globals();
    bool enabled = g->options.campaign_metagame_enabled != 0 &&
        !(g_campaign_metagame_runtime_globals->flags & FLAG(s_campaign_metagame_runtime_globals::_disabled_due_to_saved_game_bit)) &&
        !(g_campaign_metagame_runtime_globals->flags & FLAG(s_campaign_metagame_runtime_globals::_suppressed_due_to_no_gameplay_bit));
    if (enabled && !game_is_playback()) {
        int amount = 0;
        long value = -1;
        scenario *current_scenario = global_scenario;
        if (current_scenario->campaign_metagame_scenario_block.count != 0 && current_scenario->campaign_metagame_scenario_block.address != 0)
            amount = (int)((s_campaign_metagame_scenario *)current_scenario->campaign_metagame_scenario_block.address)->achievement_threshold;
        if (g->options.map_id != -1) {
            long table[11];
            table[0] = -1;
            table[10] = -1;
            table[1] = _achievement_campaign_metagame_guerilla; table[2] = _achievement_campaign_metagame_demon; table[3] = _achievement_campaign_metagame_cavalier; table[4] = _achievement_campaign_metagame_askar; table[5] = _achievement_campaign_metagame_exterminator;
            table[6] = _achievement_campaign_metagame_ranger; table[7] = _achievement_campaign_metagame_vanguard; table[8] = _achievement_campaign_metagame_orpheus; table[9] = _achievement_campaign_metagame_reclaimer;
            int index = levels_get_campaign_level_index(g->options.campaign_id, g->options.map_id);
            if (index >= 0 && (unsigned)index < 11)
                value = table[index];
        }
        if (amount > 0 && value != -1) {
            int i = 0;
            do {
                if (controller_get((e_controller_index)i)->in_use() && i != -1) {
                    long handle = tls_player_mapping_globals()->input_controller_player_mapping[i];
                    if (handle != -1) {
                        s_metagame_state *object = template_metagame_state_get(g_campaign_metagame_runtime_globals, handle, 1);
                        if (object != 0 && object->player_final_score >= amount)
                            game_grant_achievement_to_local_player((e_controller_index)i, (e_achievement)value, false);
                    }
                }
                int next = -1;
                if ((unsigned)i <= 2)
                    next = i + 1;
                i = next;
            } while (i != -1);
        }
    }
}

// @address 0x229d18 metagame_postgame_end
// 0x219228
extern "C" void metagame_postgame_end(void)
{
    bool call = true;
    g_campaign_metagame_runtime_globals->flags &= ~FLAG(s_campaign_metagame_runtime_globals::_postgame_in_progress_bit);
    signed char simulation = tls_game_globals()->options.game_simulation;
    if (simulation == _game_simulation_synchronous_client || simulation == _game_simulation_distributed_client)
        call = false;
    if (call)
        game_time_set_paused(0, _game_time_pause_postgame);
}

// @address 0x229d78 campaign_metagame_initialize_for_saved_game
void campaign_metagame_initialize_for_saved_game(unsigned int game_state_proc_flags)
{
  if ((int)(game_state_proc_flags & FLAG(_disable_campaign_metagame_bit)) == 0)
    return;
  g_campaign_metagame_runtime_globals->flags |= FLAG(s_campaign_metagame_runtime_globals::_disabled_due_to_saved_game_bit);
}

// @address 0x229da0 campaign_metagame_add_negative_points
extern "C" void campaign_metagame_add_negative_points(long player_index, float negative_points)
{
    s_metagame_state *owner_slot = template_metagame_state_get(g_campaign_metagame_runtime_globals, player_index, 0);
    s_metagame_state_secondary *player_slot = template_metagame_state_get(
        &g_campaign_metagame_runtime_globals_secondary, player_index, 1);
    int limit = owner_slot->scripted_points + owner_slot->subtotal;
    int total = (int)(negative_points + 0.5f) + player_slot->secondary_subtotal;
    player_slot->secondary_subtotal = total;
    if (total > limit)
        player_slot->secondary_subtotal = limit;
    else
        player_slot->secondary_subtotal = total;
}

template<long k_region_index, void (*k_adopt_function)(void *), void (*k_post_copy_function)(void *), void (*k_set_allocator_function)(void *)>
void *t_restricted_allocation_manager<k_region_index, k_adopt_function, k_post_copy_function, k_set_allocator_function>::reserve_memory(
    const char *name, const char *type, unsigned int size, long alignment_bits)
{
  int field_index = restricted_memory_register_member(&g_restricted_regions[k_game_state_shared_region], name, type, size, 0,
                                __tls_set_g_campaing_metagame_allocator, 0, 0);
  unsigned int offset = g_restricted_regions[k_game_state_shared_region].get_member_offset(field_index);
  void *address = restricted_region_get_base_address(k_game_state_shared_region) + offset;
  int owner_thread = get_current_thread_index();
  m_thread_id = owner_thread;
  m_member_index = field_index;
  g_campaign_metagame_runtime_globals = (s_campaign_metagame_runtime_globals *)address;
  return restricted_region_get_base_address(k_game_state_shared_region) + g_restricted_regions[k_game_state_shared_region].get_member_offset(field_index);
}

template void *t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    __tls_set_g_campaing_metagame_allocator>::reserve_memory(
    const char *name, const char *type, unsigned int size, long alignment_bits);

// Finds the owner's slot whose key equals the player's; when asked and none matches, claims the first slot no active
// player's key is using and copies the player's key into it (0 when none is free).
// @address 0x229f10 ?template_metagame_state_get@@YAPAUs_metagame_state@@PAUs_campaign_metagame_runtime_globals@@JE@Z
s_metagame_state *template_metagame_state_get(s_campaign_metagame_runtime_globals *globals, long index, unsigned char allocate)
{
    s_data_array *players = (s_data_array *)tls_player_data();
    player_datum *player = &((player_datum *)players->data)[datum_index_to_absolute_index(index)];
    long found = -1;
    long i;
    for (i = 0; i < 4; i++) {
        if (memcmp(&player->player_identifier, globals->stats[i].player_identifier, sizeof(globals->stats[i].player_identifier)) == 0)
            found = i;
    }
    if (allocate) {
        if (found == -1) {
            c_data_iterator<player_datum> iterator;
            unsigned long used = 0;
            iterator.m_iterator.data = players;
            iterator.m_iterator.absolute_index = -1;
            iterator.m_iterator.index = -1;
            iterator.m_datum = (player_datum *)::data_iterator_next(&iterator.m_iterator);
            while (iterator.m_datum) {
                unsigned long flags = iterator.m_datum->flags & FLAG(_player_left_game_bit);
                for (i = 0; i < 4; i++) {
                    if (flags == 0 && memcmp(&iterator.m_datum->player_identifier, globals->stats[i].player_identifier, sizeof(globals->stats[i].player_identifier)) == 0)
                        used |= 1 << i;
                }
                iterator.m_datum = (player_datum *)::data_iterator_next(&iterator.m_iterator);
            }
            for (i = 0; ; i++) {
                if (i >= 4)
                    return 0;
                if (((1 << i) & used) == 0) {
                    found = i;
                    memcpy(globals->stats[i].player_identifier, &player->player_identifier, sizeof(globals->stats[i].player_identifier));
                    break;
                }
            }
        }
    }
    if (found == -1)
        return 0;
    return &globals->stats[found];
}

// Finds the player's slot in the global slot table by key; when none matches, claims the first slot no active player's
// key is using and copies the player's key into it.
// @address 0x22a0c8 ?template_metagame_state_get@@YAPAUs_metagame_state_secondary@@PAUs_campaign_metagame_runtime_globals_secondary@@JH@Z
s_metagame_state_secondary *template_metagame_state_get(s_campaign_metagame_runtime_globals_secondary *, long player_index, int)
{
    s_data_array *players = (s_data_array *)tls_player_data();
    player_datum *player = &((player_datum *)players->data)[datum_index_to_absolute_index(player_index)];
    long found = -1;
    for (long i = 0; i < 4; i++) {
        if (memcmp(&player->player_identifier, g_campaign_metagame_runtime_globals_secondary.stats[i].player_identifier, sizeof(g_campaign_metagame_runtime_globals_secondary.stats[i].player_identifier)) == 0)
            found = i;
    }
    if (found == -1) {
        unsigned long used = 0;
        c_data_iterator<player_datum> iterator;
        iterator.m_iterator.data = players;
        iterator.m_iterator.absolute_index = -1;
        iterator.m_iterator.index = -1;
        iterator.m_datum = (player_datum *)::data_iterator_next(&iterator.m_iterator);
        while (iterator.m_datum) {
            for (long i = 0; i < 4; i++) {
                if ((iterator.m_datum->flags & FLAG(_player_left_game_bit)) == 0 && memcmp(&iterator.m_datum->player_identifier,
                    g_campaign_metagame_runtime_globals_secondary.stats[i].player_identifier, sizeof(g_campaign_metagame_runtime_globals_secondary.stats[i].player_identifier)) == 0)
                    used |= 1 << i;
            }
            iterator.m_datum = (player_datum *)::data_iterator_next(&iterator.m_iterator);
        }
        for (long i = 0; i < 4; i++) {
            if ((used & (1 << i)) == 0) {
                found = i;
                memcpy(g_campaign_metagame_runtime_globals_secondary.stats[found].player_identifier, &player->player_identifier,
                    sizeof(g_campaign_metagame_runtime_globals_secondary.stats[found].player_identifier));
                break;
            }
        }
    }
    return (found != -1) ? &g_campaign_metagame_runtime_globals_secondary.stats[found] : 0;
}

// 0x2c8540: enables or disables campaign metagame scoring from the script argument.
// @address 0x2ddf18 campaign_metagame_time_pause_evaluate
extern "C" void campaign_metagame_time_pause_evaluate(short function_index, long thread_index, bool initialize)
{
    const hs_function_definition *definition = hs_function_table[function_index];
    hs_value *arguments = (hs_value *)hs_arguments_evaluate(thread_index, definition->formal_parameter_count,
        definition->formal_parameters, initialize);
    if (arguments) {
        if (arguments[0].boolean_value)
            g_campaign_metagame_runtime_globals->flags |= FLAG(s_campaign_metagame_runtime_globals::_time_paused_bit);
        else
            g_campaign_metagame_runtime_globals->flags &= ~FLAG(s_campaign_metagame_runtime_globals::_time_paused_bit);
        hs_return(thread_index, 0);
    }
}

// 0x2c85d0: adds the first argument's score delta to its object.
// @address 0x2ddfa8 ?campaign_metagame_award_points_evaluate@@YAXFJ_N@Z
void campaign_metagame_award_points_evaluate(short function_index, long thread_index, bool initialize)
{
    const hs_function_definition *definition = hs_function_table[function_index];
    hs_value *arguments = (hs_value *)hs_arguments_evaluate(thread_index, definition->formal_parameter_count,
        definition->formal_parameters, initialize);
    if (arguments) {
        campaign_metagame_award_points(arguments[0].long_value, arguments[1].short_value);
        hs_return(thread_index, 0);
    }
}

// 0x2c8640: adds the first argument's score delta to its object.
// @address 0x2de018 campaign_metagame_award_primary_skull_evaluate
extern "C" void campaign_metagame_award_primary_skull_evaluate(short function_index, long thread_index, bool initialize)
{
    const hs_function_definition *definition = hs_function_table[function_index];
    hs_value *arguments = (hs_value *)hs_arguments_evaluate(thread_index, definition->formal_parameter_count,
        definition->formal_parameters, initialize);
    if (arguments) {
        campaign_metagame_award_primary_skull(arguments[0].long_value, arguments[1].short_value);
        hs_return(thread_index, 0);
    }
}

// 0x2c86b0: adds the first argument's score delta to its object, non-cooperative.
// @address 0x2de088 ?campaign_metagame_award_secondary_skull_evaluate@@YAXFJ_N@Z
void campaign_metagame_award_secondary_skull_evaluate(short function_index, long thread_index, bool initialize)
{
    const hs_function_definition *definition = hs_function_table[function_index];
    hs_value *arguments = (hs_value *)hs_arguments_evaluate(thread_index, definition->formal_parameter_count,
        definition->formal_parameters, initialize);
    if (arguments) {
        campaign_metagame_award_secondary_skull(arguments[0].long_value, arguments[1].short_value);
        hs_return(thread_index, 0);
    }
}


// The elapsed campaign time as minutes:seconds.
// @address 0x4f1200 parse_xml_time_completed
extern "C" bool parse_xml_time_completed(long unused, wchar_t *buffer, unsigned long buffer_length)
{
    bool result = false;
    if (tls_game_globals()->options.game_mode == _game_mode_campaign) {
        s_campaign_metagame_runtime_globals_secondary *globals = 0;
        if (g_campaign_metagame_runtime_globals_secondary.initialized)
            globals = &g_campaign_metagame_runtime_globals_secondary;
        c_static_wchar_string<256> string;
        long ticks = globals->total_elapsed_tick_count;
        if (ticks <= 0)
            ticks = 0;
        long seconds = (long)(tls_game_time_globals()->tick_length * (float)ticks);
        string.print(L"%2i:%02i", seconds / 60, seconds % 60);
        string.copy_to(buffer, buffer_length);
        result = true;
    }
    return result;
}

// The number of primary skulls the campaign options turn on.
// @address 0x4f1308 parse_xml_skulls
extern "C" bool parse_xml_skulls(long unused, wchar_t *buffer, unsigned long buffer_length)
{
    bool result = false;
    if (tls_game_globals()->options.game_mode == _game_mode_campaign) {
        long skulls = tls_game_globals()->options.campaign_active_primary_skulls;
        c_static_wchar_string<256> string;
        short count = 0;
        for (short skull = 0; skull < 9; skull++) {
            if ((1 << skull) & skulls)
                count++;
        }
        string.print(L"%i", count);
        string.copy_to(buffer, buffer_length);
        result = true;
    }
    return result;
}

// @address 0x49bfd0 ?print@?$c_static_wchar_string@$0EAA@@@QAAPB_WPB_WZZ

// @address 0x4f13b0 parse_multiplier_helper
extern "C" void parse_multiplier_helper(
    c_gui_widget *screen, float multiplier, wchar_t *buffer, unsigned long buffer_length)
{
    c_static_wchar_string<1024> string;
    if (fabs(multiplier - 1.0f) >= 0.0001f && fabs(multiplier) >= 0.0001f)
    {
        if (multiplier >= 100.0f)
            string.print(L"%ix", (long)multiplier);
        else if (multiplier < 1.0f)
            string.print(L"%.2gx", multiplier);
        else
            string.print(L"%.3gx", multiplier);
    }
    else
    {
        screen->get_string_by_string_id(_string_id_gui__pgcr_no_multiplier, &string);
    }
    string.copy_to(buffer, buffer_length);
}

// 0x4d90b8: the player-count score multiplier, formatted.
// @address 0x4f14b8 parse_xml_difficulty_multiplier
extern "C" bool parse_xml_difficulty_multiplier(c_gui_widget *source, wchar_t *buffer, unsigned long buffer_length)
{
    bool result = false;
    if (tls_game_globals()->options.game_mode == _game_mode_campaign) {
        float multiplier = campaign_metagame_scenario_difficulty_multiplier_get();
        parse_multiplier_helper(source, multiplier, buffer, buffer_length);
        result = true;
    }
    return result;
}

// @address 0x4f1518 parse_xml_skulls_multiplier
// 0x4d9118: the skull bonus score multiplier, formatted.
extern "C" bool parse_xml_skulls_multiplier(c_gui_widget *source, wchar_t *buffer, unsigned long buffer_length)
{
    bool result = false;
    if (tls_game_globals()->options.game_mode == _game_mode_campaign) {
        float multiplier = campaign_metagame_scenario_skull_multiplier_get();
        parse_multiplier_helper(source, multiplier, buffer, buffer_length);
        result = true;
    }
    return result;
}

// @address 0x4f1588 calculate_subtotal

static __forceinline short campaign_metagame_difficulty_level_get(void)
{
    return (tls_game_globals()->options.game_mode == _game_mode_campaign) ? tls_game_globals()->options.campaign_difficulty : _campaign_difficulty_level_normal;
}

extern "C" float calculate_subtotal(void)
{
    float result = 0.0f;
    float bonus = campaign_metagame_scenario_skull_multiplier_get();
    float scale_bonus;
    if (fabs(bonus) < 0.0001f)
        scale_bonus = 1.0f;
    else
        scale_bonus = bonus;

    switch (campaign_metagame_difficulty_level_get()) {
    case _campaign_difficulty_level_easy:
        result = campaign_metagame_scenario_difficulty_multiplier_get() * scale_bonus;
        break;
    case _campaign_difficulty_level_normal:
        result = scale_bonus;
        break;
    case _campaign_difficulty_level_hard:
    case _campaign_difficulty_level_impossible:
        result = campaign_metagame_scenario_difficulty_multiplier_get() + bonus;
        break;
    default:
        break;
    }
    return result;
}

// 0x4d9270: the campaign difficulty's score multiplier, formatted.
// @address 0x4f1670 parse_xml_subtotal
extern "C" bool parse_xml_subtotal(c_gui_widget *source, wchar_t *buffer, unsigned long buffer_length)
{
    bool result = false;
    if (tls_game_globals()->options.game_mode == _game_mode_campaign) {
        float multiplier = calculate_subtotal();
        parse_multiplier_helper(source, multiplier, buffer, buffer_length);
        result = true;
    }
    return result;
}

// 0x4d92c8: the current metagame multiplier, formatted.
// @address 0x4f16c8 parse_xml_time_bonus
extern "C" bool parse_xml_time_bonus(c_gui_widget *source, wchar_t *buffer, unsigned long buffer_length)
{
    bool result = false;
    if (tls_game_globals()->options.game_mode == _game_mode_campaign) {
        s_campaign_metagame_runtime_globals *globals = 0;
        s_campaign_metagame_runtime_globals *metagame = g_campaign_metagame_runtime_globals;
        if (metagame && (metagame->flags & FLAG(s_campaign_metagame_runtime_globals::_initialized_bit)))
            globals = metagame;
        parse_multiplier_helper(source, globals->time_bonus, buffer, buffer_length);
        result = true;
    }
    return result;
}

// 0x4d9350: the campaign difficulty's score multiplier times the metagame's, formatted.
// @address 0x4f1750 parse_xml_total_multipliers
extern "C" bool parse_xml_total_multipliers(c_gui_widget *source, wchar_t *buffer, unsigned long buffer_length)
{
    bool result = false;
    if (tls_game_globals()->options.game_mode == _game_mode_campaign) {
        float multiplier = calculate_subtotal();
        s_campaign_metagame_runtime_globals *globals = 0;
        s_campaign_metagame_runtime_globals *metagame = g_campaign_metagame_runtime_globals;
        if (metagame && (metagame->flags & FLAG(s_campaign_metagame_runtime_globals::_initialized_bit)))
            globals = metagame;
        parse_multiplier_helper(source, globals->time_bonus * multiplier, buffer, buffer_length);
        result = true;
    }
    return result;
}

// The metagame's score scale, as a whole number.
// @address 0x4f17d8 parse_xml_total_score
extern "C" bool parse_xml_total_score(long unused, wchar_t *buffer, unsigned long buffer_length)
{
    bool result = false;
    if (tls_game_globals()->options.game_mode == _game_mode_campaign) {
        c_static_wchar_string<256> string;
        s_campaign_metagame_runtime_globals *globals = 0;
        s_campaign_metagame_runtime_globals *metagame = g_campaign_metagame_runtime_globals;
        if (metagame && (metagame->flags & FLAG(s_campaign_metagame_runtime_globals::_initialized_bit)))
            globals = metagame;
        string.print(L"%i", (long)globals->final_total_score);
        string.copy_to(buffer, buffer_length);
        result = true;
    }
    return result;
}

// @address 0x71e148 campaign_metagame_initialize_atexit
extern "C" void campaign_metagame_initialize_atexit(void)
{
    atexit(campaign_metagame_dispose_atexit);
}

// @address 0x721cb0 campaign_metagame_dispose_atexit
extern "C" void campaign_metagame_dispose_atexit(void)
{
}

// @address 0x229898 campaign_metagame_finalize
extern "C" void campaign_metagame_finalize(void)
{
    s_campaign_metagame_runtime_globals *globals = g_campaign_metagame_runtime_globals;
    if ((globals->flags & FLAG(s_campaign_metagame_runtime_globals::_finalized_bit)) == 0) {
        float time;
        float total = 0.0f;
        globals->time_bonus = campaign_metagame_scenario_completion_multiplier_get(g_campaign_metagame_runtime_globals_secondary.total_elapsed_tick_count, &time);
        short player;
        for (player = 0; player < 4; player = (short)(player + 1)) {
            s_metagame_state *scores =
                &globals->stats[player];
            s_metagame_state_secondary *other =
                &g_campaign_metagame_runtime_globals_secondary.stats[player];
            short player_total = 0;
            short i;
            for (i = 0; i < 8; i = (short)(i + 1)) {
                short sum = 0;
                short j;
                for (j = 0; j < 28; j = (short)(j + 1))
                    sum = (short)(scores->values[j][i] + sum);
                scores->class_totals[i] = sum;
                player_total = (short)(sum + player_total);
            }
            scores->finalized = 1;
            scores->kill_total_count = player_total;
            short extra_total = 0;
            short k;
            for (k = 0; k < 8; k = (short)(k + 1)) {
                if (k != 2)
                    extra_total = (short)(scores->style_counts[k] + extra_total);
            }
            scores->style_total_count = extra_total;
            int delta = scores->scripted_points - other->secondary_subtotal + scores->subtotal;
            float rate = globals->time_bonus;
            scores->player_final_score = (int)((float)delta * rate);
            total = (float)scores->player_final_score + total;
        }
        (g_campaign_metagame_runtime_globals)->final_total_score = total;
        (g_campaign_metagame_runtime_globals)->flags |= FLAG(s_campaign_metagame_runtime_globals::_finalized_bit);
        campaign_metagame_award_score_achievements();
    }
}

// @address 0x229c30 metagame_postgame_start
// 0x219140

extern "C" void metagame_postgame_start(void)
{
    if (g_campaign_metagame_runtime_globals == 0 || (g_campaign_metagame_runtime_globals->flags & FLAG(s_campaign_metagame_runtime_globals::_initialized_bit)) == 0)
        return;
    campaign_metagame_finalize();
    void *memory = ::user_interface_malloc_tracked(sizeof(c_load_screen_message), (char const *)(0), 0);
    if (memory == 0)
        return;
    c_load_screen_message *message = new (memory)
        c_load_screen_message(_string_id_gui__carnage_report, k_any_controller, _console_window, _string_id_gui__top_most);
    if (message == 0)
        return;
    ::user_interface_messaging_post(message);
    bool call = true;
    g_campaign_metagame_runtime_globals->flags |= FLAG(s_campaign_metagame_runtime_globals::_postgame_in_progress_bit);
    signed char simulation = tls_game_globals()->options.game_simulation;
    if (simulation == _game_simulation_synchronous_client || simulation == _game_simulation_distributed_client)
        call = false;
    if (call)
        game_time_set_paused(1, _game_time_pause_postgame);
}
static __forceinline int campaign_metagame_progress_out_of_range(long index, long count)
{
    if (index < 0) return 1;
    if (index >= count) return 1;
    return 0;
}
static __forceinline bool campaign_metagame_progress_controller_active(const c_controller_interface *controller)
{
    return ((const c_controller_interface *)controller)->is_signed_in_to_machine() || (_rotl((unsigned short)controller->m_state_flags.m_storage, 32 - _temporary_bit) & 1) != 0;
}
static __forceinline bool campaign_metagame_progress_test(const c_player_profile_interface *profile, long table, long level, long difficulty)
{
    bool result = false;
    if ((level == -1 || level >= 0 && level < sizeof(profile->m_campaign.map_difficulties_completed[table])) &&
        !campaign_metagame_progress_out_of_range(difficulty, 4))
        result = level != -1 ? (profile->m_campaign.map_difficulties_completed[table][level] & (1 << difficulty)) != 0 : false;
    return result;
}
static __forceinline void campaign_metagame_progress_or(unsigned long *bits, unsigned long bit)
{
    *bits |= bit;
}
static __forceinline void campaign_metagame_progress_or_ref(unsigned long *bits, const unsigned long &bit)
{
    *bits |= bit;
}

// @address 0x2286c0 campaign_metagame_get_highest_completed_campaign_difficulty_index
extern "C" long campaign_metagame_get_highest_completed_campaign_difficulty_index(long controller_index)
{
    long last_level = (short)levels_get_campaign_level_index(_campaign_id_default, 0xc30);
    c_controller_interface *controller =
        controller_get((e_controller_index)controller_index);
    long result = -1;
    if (campaign_metagame_progress_controller_active(controller)) {
        if (last_level >= 0) {
            unsigned long first[4] = {};
            unsigned long second[4] = {};
            unsigned long mask = (1i64 << (last_level + 1)) - 1;
            const c_player_profile_interface *profile =
                (const c_player_profile_interface *)controller_get((e_controller_index)controller_index)->get_player_profile_interface();
            for (long difficulty = 0; difficulty < k_campaign_difficulty_levels_count; difficulty++) {
                for (long level = 0; level <= last_level; level++) {
                    bool a = campaign_metagame_progress_test(profile, 0, level, difficulty);
                    bool b = campaign_metagame_progress_test(profile, 1, level, difficulty);
                    if (a) campaign_metagame_progress_or(&first[difficulty], 1UL << level);
                    else first[difficulty] &= ~(1UL << level);
                    if (b) campaign_metagame_progress_or_ref(&second[difficulty], 1UL << level);
                    else second[difficulty] &= ~(1UL << level);
                }
            }
            for (long difficulty = _campaign_difficulty_level_impossible; difficulty >= 0; difficulty--) {
                unsigned long completed = 0;
                for (long higher = difficulty; higher < k_campaign_difficulty_levels_count; higher++)
                    completed = second[higher] | first[higher] | completed;
                if ((completed & mask) == mask) {
                    result = difficulty;
                    break;
                }
            }
        }
    }
    return result;
}


// @address 0x2292e0 campaign_metagame_object_bucket_get
extern "C" s_campaign_metagame_bucket *campaign_metagame_object_bucket_get(long object_index)
{
    s_campaign_metagame_bucket *result = 0;
    s_object_header *header = object_header_get(object_index);
    long type_0 = header->object_type;
    long type = result ? type_0 : type_0;
    long type_mask = 1 << type;
    if (type_mask & _object_mask_unit) {
        unit_datum *unit = (unit_datum *)header->datum;
        unit_definition *definition = (unit_definition *)tag_get('unit', unit->object.definition_index);
        if (definition->campaign_metagame_bucket_block.count == 1)
            result = (s_campaign_metagame_bucket *)definition->campaign_metagame_bucket_block.address;
        if (unit->unit.actor_index != -1) {
            actor_datum *actor_0 = &((actor_datum *)tls_actor_data()->data)[datum_index_to_absolute_index(unit->unit.actor_index)];
            actor_datum *actor = (type_mask & _object_mask_unit) ? actor_0 : actor_0;
            long character_index = actor->character_index;
            if (character_index != -1) {
                character_definition *character = (character_definition *)tag_get('char', character_index);
                for (;;) {
                    if (character->campaign_metagame_bucket_block.count == 1) {
                        result = (s_campaign_metagame_bucket *)character->campaign_metagame_bucket_block.address;
                        break;
                    }
                    if (character->parent_reference.index == -1)
                        break;
                    character = (character_definition *)tag_get('char', character->parent_reference.index);
                }
            }
        }
    } else if (type_mask & _object_mask_creature) {
        _creature_definition *definition = (_creature_definition *)tag_get('crea',
            ((object_datum *)header->datum)->definition_index);
        if (definition->campaign_metagame_bucket_block.count == 1)
            result = (s_campaign_metagame_bucket *)definition->campaign_metagame_bucket_block.address;
    } else if (type_mask & _object_mask_crate) {
        crate_definition *definition = (crate_definition *)tag_get('bloc',
            ((object_datum *)header->datum)->definition_index);
        if (definition->campaign_metagame_bucket_block.count == 1)
            result = (s_campaign_metagame_bucket *)definition->campaign_metagame_bucket_block.address;
    }
    return result;
}

// 0x2180e8: score a campaign kill for the responsible player and record it in the kill log
static __forceinline long campaign_metagame_object_type_mask(long object_index)
{
    return 1 << ((s_object_header *)tls_object_header_data()->data)[datum_index_to_absolute_index(object_index)].object_type;
}
static __forceinline float campaign_metagame_medal_multiplier(const s_campaign_metagame_globals *config, long medal)
{
    float multiplier = 1.0f;
    multiplier *= (medal != -1) ? config->style_block.begin()[medal] : 1.0f;
    if (multiplier == 0.0f)
        multiplier = 1.0f;
    return multiplier;
}
static __forceinline void campaign_metagame_set_points(s_metagame_state *player, float points)
{
    player->negative_toast_amount = (long)points;
    player->negative_toast_timer = points > 0.0f ? tls_game_time_globals()->tick_rate * 2 : 0;
}
// @address 0x228bd8 campaign_metagame_process_kill
extern "C" void campaign_metagame_process_kill(
    long object_index, long player_index, long damage_owner_index, long, unsigned char damage_flags, long, long)
{
    const s_campaign_metagame_globals *config = (const s_campaign_metagame_globals *)campaign_metagame_globals_get();
    if (tls_game_globals()->options.game_mode != _game_mode_campaign || !config || config->style_block.s_tag_block::count != 8)
        return;
    if (g_campaign_metagame_runtime_globals->flags & FLAG(s_campaign_metagame_runtime_globals::_time_paused_bit))
        return;

    if (damage_owner_index != -1 && object_try_and_get_and_verify_type(damage_owner_index, _object_mask_unit))
    {
        unit_datum *unit = OBJECT_GET(damage_owner_index, unit_datum, _object_mask_unit);
        if (unit->unit.actor_index != -1 && (unsigned short)unit->unit.parent_seat_index != 0xffff && unit->object.parent_object_index != -1 &&
            !unit_seat_test_flag(unit->object.parent_object_index, unit->unit.parent_seat_index, _unit_seat_boarding_bit))
        {
            long parent_index = unit->object.parent_object_index;
            long vehicle_index;
            do
            {
                vehicle_index = parent_index;
                parent_index = OBJECT_GET(vehicle_index, unit_datum, _object_mask_unit)->object.parent_object_index;
            } while (parent_index != -1);
            if (campaign_metagame_object_type_mask(vehicle_index) & _object_mask_unit)
            {
                long driver_seat = unit_get_driver_seat(vehicle_index);
                if (driver_seat != -1)
                {
                    long driver_index = unit_seat_get_occupant(vehicle_index, driver_seat);
                    if (driver_index != -1 && (campaign_metagame_object_type_mask(driver_index) & _object_mask_unit))
                    {
                        unit_datum *driver = OBJECT_GET(driver_index, unit_datum, _object_mask_unit);
                        if (driver->unit.player_index != -1 && game_team_is_ally((e_game_team)driver->unit.team_index, (e_game_team)unit->unit.team_index))
                            player_index = driver->unit.player_index;
                    }
                }
            }
        }
    }

    player_datum *player = player_index != -1 ? (player_datum *)datum_try_and_get(tls_player_data(), player_index) : 0;
    if (player && player->unit_index != -1 && (campaign_metagame_object_type_mask(object_index) & _object_mask_mover))
    {
        long victim_type = ((s_object_header *)tls_object_header_data()->data)[datum_index_to_absolute_index(object_index)].object_type;
        unit_datum *killer = OBJECT_GET(player->unit_index, unit_datum, _object_mask_unit);
        long victim_team = -1;
        if ((1 << victim_type) & _object_mask_unit)
            victim_team = OBJECT_GET(object_index, unit_datum, _object_mask_unit)->unit.team_index;
        else if ((1 << victim_type) & _object_mask_creature)
            victim_team = OBJECT_GET(object_index, creature_datum, _object_mask_creature)->creature.team_index;
        bool enemy = game_team_is_enemy((e_game_team)killer->unit.team_index, (e_game_team)victim_team) &&
            !game_team_is_ally((e_game_team)killer->unit.team_index, (e_game_team)victim_team);
        long medal = campaign_metagame_style_from_damage_reporting_info(damage_flags);
        if (!enemy)
        {
            if (campaign_metagame_object_type_mask(object_index) & _object_mask_unit)
            {
                unit_datum *victim = OBJECT_GET(object_index, unit_datum, _object_mask_unit);
                long victim_player_index = victim->unit.player_index;
                long victim_actor_index = victim->unit.actor_index;
                if (victim_player_index != -1)
                {
                    s_metagame_state *owner = template_metagame_state_get(g_campaign_metagame_runtime_globals, player_index, 1);
                    s_metagame_state_secondary *killer_slot = template_metagame_state_get(
                        &g_campaign_metagame_runtime_globals_secondary, player_index, 1);
                    float multiplier = campaign_metagame_medal_multiplier(config, medal);
                    float scale = campaign_metagame_scenario_subtotal_multiplier_get() * multiplier;
                    s_metagame_state_secondary *victim_slot = template_metagame_state_get(
                        &g_campaign_metagame_runtime_globals_secondary, victim_player_index, 1);
                    victim_slot->deaths++;
                    if (victim_player_index != player_index)
                    {
                        float points = (float)config->player_betrayal_point_count * scale;
                        campaign_metagame_set_points(owner, points);
                        campaign_metagame_add_negative_points(player_index, points);
                        killer_slot->betrayals++;
                    }
                }
                else if (victim_actor_index != -1)
                {
                    s_metagame_state *owner = template_metagame_state_get(g_campaign_metagame_runtime_globals, player_index, 1);
                    owner->ai_betrayal_count++;
                    const s_campaign_metagame_bucket *definition =
                        (const s_campaign_metagame_bucket *)campaign_metagame_object_bucket_get(object_index);
                    if (definition)
                    {
                        float scale = campaign_metagame_scenario_subtotal_multiplier_get();
                        long points = (long)((float)abs(definition->point_count) + 0.5f);
                        float award = scale * (float)points;
                        campaign_metagame_set_points(owner, award);
                        campaign_metagame_add_negative_points(player_index, award);
                    }
                }
            }
        }
        if (enemy || victim_team == -1)
        {
            const s_campaign_metagame_bucket *definition = campaign_metagame_object_bucket_get(object_index);
            if (definition && (!(definition->flags & FLAG(_campaign_metagame_bucket_flag_only_counts_with_riders_bit)) || victim_team != -1))
            {
                s_campaign_metagame_runtime_globals *globals = g_campaign_metagame_runtime_globals;
                long event_index = globals->damage_stack_count;
                if (event_index < 256)
                {
                    globals->damage_stack_count = event_index + 1;
                    s_campaign_metagame_damage_event *event = &globals->damage_stack[event_index];
                    event->metagame_bucket = *definition;
                    event->damage_owner_player_index = player_index;
                    event->game_time = tls_game_time_globals()->time;
                    event->style_type = (signed char)medal;
                    event->emp_kill = (campaign_metagame_object_type_mask(object_index) & _object_mask_unit)
                        ? OBJECT_GET(object_index, unit_datum, _object_mask_unit)->unit.emp_campaign_metagame_timer != 0
                        : false;
                    c_player_output_user_iterator iterator;
                    iterator.m_player_index = player_index;
                    iterator.m_output_user_index = -1;
                    while (iterator.next())
                    {
                        long controller_index = iterator.m_output_user_index;
                        if (medal != -1 && controller_index >= 0)
                            chud_messaging_post_metagame_medal(controller_index, medal);
                        if (event->emp_kill && controller_index >= 0)
                            chud_messaging_post_metagame_medal(controller_index, _campaign_metagame_style_type_emp_kill);
                    }
                }
            }
        }
    }

    if (campaign_metagame_object_type_mask(object_index) & _object_mask_unit)
    {
        unit_datum *victim = OBJECT_GET(object_index, unit_datum, _object_mask_unit);
        long medal = campaign_metagame_style_from_damage_reporting_info(damage_flags);
        if (victim->unit.player_index != -1 && (player_index == -1 || player_index == victim->unit.player_index))
        {
            s_metagame_state *owner = template_metagame_state_get(g_campaign_metagame_runtime_globals, victim->unit.player_index, 1);
            s_metagame_state_secondary *victim_slot = template_metagame_state_get(
                &g_campaign_metagame_runtime_globals_secondary, victim->unit.player_index, 1);
            float multiplier = campaign_metagame_medal_multiplier(config, medal);
            float scale = campaign_metagame_scenario_subtotal_multiplier_get() * multiplier;
            float points = scale * (float)config->player_death_point_count;
            campaign_metagame_set_points(owner, points);
            campaign_metagame_add_negative_points(victim->unit.player_index, points);
            victim_slot->deaths++;
        }
    }
}

// 0x118e90: the owner slot as the kill scoring sees it.

#define BIT_VECTOR_TEST_FLAG(vector, index) (((vector)[(index) >> 5] & (1 << ((index) & 31))) != 0)
#define BIT_VECTOR_SET_FLAG(vector, index, value) \
    ((value) ? ((vector)[(index) >> 5] |= (1 << ((index) & 31))) : ((vector)[(index) >> 5] &= ~(1 << ((index) & 31))))

static __forceinline bool campaign_metagame_finished(void)
{
    bool result = false;
    s_campaign_metagame_runtime_globals *globals = g_campaign_metagame_runtime_globals;
    if (globals && (globals->flags & FLAG(s_campaign_metagame_runtime_globals::_initialized_bit)))
        result = ((unsigned long)globals->flags >> s_campaign_metagame_runtime_globals::_postgame_in_progress_bit) & 1;
    return result;
}

// Ages every player's timers, scores the kills whose window has closed, then drops the spent events.
// @address 0x128d58 ?campaign_metagame_update@@YAXXZ
void campaign_metagame_update()
{
    if (campaign_metagame_finished())
        return;
    s_campaign_metagame_runtime_globals *globals = g_campaign_metagame_runtime_globals;
    if (!globals || !(globals->flags & FLAG(s_campaign_metagame_runtime_globals::_initialized_bit)) || (globals->flags & FLAG(s_campaign_metagame_runtime_globals::_finalized_bit)))
        return;
    s_campaign_metagame_globals *config = (s_campaign_metagame_globals *)campaign_metagame_globals_get();
    if (game_is_campaign() && config && config->style_block.s_tag_block::count == 8) {
        long time = game_time_get();
        long cutoff = campaign_metagame_seconds_to_ticks_round(config->multi_kill_window_period);
        short remaining[256];
        unsigned long seen[8];
        memset(seen, 0, sizeof(seen));
        unsigned long removed[8];
        memset(removed, 0, sizeof(removed));
        c_data_iterator<player_datum> iterator;
        iterator.begin((s_data_array *)tls_player_data());
        if (!(globals->flags & FLAG(s_campaign_metagame_runtime_globals::_time_paused_bit)))
            g_campaign_metagame_runtime_globals_secondary.total_elapsed_tick_count++;
        while (iterator.next()) {
            s_metagame_state *slot = template_metagame_state_get(
                g_campaign_metagame_runtime_globals, iterator.get_index(), 1);
            bool expired = false;
            long count = 0;
            if (slot->multikill_display_timer > 0)
                --slot->multikill_display_timer;
            if (slot->negative_toast_timer > 0)
                --slot->negative_toast_timer;
            if (slot->transient_scripted_points_timer > 0)
                --slot->transient_scripted_points_timer;
            template_metagame_state_get(&g_campaign_metagame_runtime_globals_secondary, iterator.get_index(), 1);
            for (long i = 0; i < g_campaign_metagame_runtime_globals->damage_stack_count; ++i) {
                s_campaign_metagame_damage_event &event = g_campaign_metagame_runtime_globals->damage_stack[i];
                if (g_campaign_metagame_runtime_globals->damage_stack[i].damage_owner_player_index == iterator.get_index()) {
                    if (!BIT_VECTOR_TEST_FLAG(seen, i)) {
                        BIT_VECTOR_SET_FLAG(seen, i, true);
                        ++count;
                    }
                    if (event.game_time < time - cutoff || event.game_time > time)
                        expired = true;
                }
            }
            slot->transient_subtotal = 0;
            bool enough = count >= config->multi_kill_count;
            float base = enough ? config->style_block.begin()[5] : 0.0f;
            if (expired && enough) {
                slot->multikill_display_timer = tls_game_time_globals()->tick_rate * 2;
                slot->style_counts[5]++;
                if (tls_actor_globals()->ai_initialized_for_map) {
                    player_datum *record = &((player_datum *)tls_player_data()->data)[datum_index_to_absolute_index(iterator.get_index())];
                    c_dialogue_event event(_dialogue_player_multi_kill, record->unit_index, -1, -1, -1, 0);
                    ai_dialogue_event(&event);
                }
            }
            for (long i = 0; i < g_campaign_metagame_runtime_globals->damage_stack_count; ++i) {
                s_campaign_metagame_damage_event &event = g_campaign_metagame_runtime_globals->damage_stack[i];
                if (g_campaign_metagame_runtime_globals->damage_stack[i].damage_owner_player_index == iterator.get_index()) {
                    float multiplier = base;
                    long style = event.style_type;
                    if (style != -1) {
                        float style_multiplier = config->style_block.begin()[style];
                        multiplier += style_multiplier;
                        if (expired)
                            slot->style_counts[style]++;
                    }
                    if (event.emp_kill) {
                        float multikill_multiplier = config->style_block.begin()[7];
                        multiplier += multikill_multiplier;
                        if (expired)
                            slot->style_counts[7]++;
                    }
                    if (multiplier == 0.0f)
                        multiplier = 1.0f;
                    float points = (float)event.score * multiplier;
                    if (expired)
                        slot->kill_count[event.category][event.kind]++;
                    float scale = campaign_metagame_scenario_subtotal_multiplier_get();
                    long rounded = (long)(points + 0.5f);
                    long score = (long)(scale * (float)rounded);
                    if (expired) {
                        slot->subtotal = score + slot->subtotal;
                        float bonus_score = (float)score;
                        float reroll = campaign_metagame_scenario_subtotal_multiplier_get();
                        long base_points = (long)((float)event.score + 0.5f);
                        long residual = (long)(bonus_score - reroll * (float)base_points);
                        slot->style_subtotal = residual + slot->style_subtotal;
                        BIT_VECTOR_SET_FLAG(removed, i, true);
                    } else {
                        slot->transient_subtotal = score + slot->transient_subtotal;
                    }
                }
            }
        }
        s_campaign_metagame_runtime_globals *metagame = g_campaign_metagame_runtime_globals;
        long event_count = metagame->damage_stack_count;
        long retained = 0;
        for (long i = 0; i < event_count; ++i) {
            if (!BIT_VECTOR_TEST_FLAG(seen, i))
                BIT_VECTOR_SET_FLAG(removed, i, true);
            if (!BIT_VECTOR_TEST_FLAG(removed, i))
                remaining[retained++] = (short)i;
        }
        for (long i = 0; i < retained; ++i)
            metagame->damage_stack[i] = metagame->damage_stack[remaining[i]];
        metagame->damage_stack_count = retained;
    }
}

t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_campaing_metagame_allocator> g_campaing_metagame_allocator;

// @address 0x1201ec4 g_campaign_metagame_runtime_globals
__declspec(thread) s_campaign_metagame_runtime_globals *g_campaign_metagame_runtime_globals;
