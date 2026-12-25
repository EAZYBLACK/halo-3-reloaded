// blamlibxbox/multiplayer_game_hopper.obj: from the records 0x92b10 0x934a8 0x3c49a0 0x57aa80 0x57ac90 0x57ae00 0x57af18 0x57afa8 0x57b380 0x57b530 0x57b688 0x57b878 0x57b8e0 0x57b9b0 0x57ba88 0x57bb58 0x57bd80 0x57bea0 0x57c118 0x57c2d0 0x57c3d8 0x57c588 0x57c940 0x57cf28 0x57cf88 0x57de48 0x57df38 0x57e0f0 0x57e478 0x57e548 0x57e618
#include "networking/online/online_url_version.h"
#include "networking/online/online_cached_user.h"
#include "networking/online/online_cached_user_globals.h"
#include "networking/logic/network_banhammer.h"
#include "networking/logic/network_banhammer_controller_types.h"
#include "memory/static_arrays.h"
#include "networking/logic/storage/hopper_load_status_types.h"
#include "math/random_math.h"
#include "game/game_types.h"
#include "shell/shell.h"
#include "game/map_variant.h"
#include "cseries/crt_xdk.h"
#if !defined(_XBOX) || defined(__clang__)
#include "cseries/byte_swapping.h"
#endif
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include "game/multiplayer_game_hopper.h"
#include "game/multiplayer_game_hopper_globals.h"
#include "game/multiplayer_game_hopper_playability.h"
#include "networking/online/online_xenon.h"
#include "interface/user_interface.h"
#include "networking/logic/logic_matchmaking_composition.h"
#include "networking/logic/network_life_cycle.h"
#include "scenario/scenario_map_variant.h"
#include "simulation/simulation.h"
#include "networking/session/network_session_membership.h"
#include "networking/session/network_session_parameters.h"
#include "game/game_variant.h"
#include "memory/bitstream.h"
#include "interface/utf8_types.h"
#include "networking/logic/network_leaderboard.h"
#include "networking/logic/network_leaderboard_globals_types.h"
#include "networking/logic/storage/network_http_buffer_downloader.h"
#include "networking/network_configuration.h"
#include "networking/session/network_session_parameter_matchmaking_types.h"
#include "cseries/language.h"
#include "networking/session/network_session_membership_types.h"
#include "networking/network_configuration_types.h"
#include "networking/tools/network_blf.h"
#include "networking/logic/storage/network_http_buffer_url.h"
#include "networking/logic/network_session_interface.h"
#include "game/multiplayer_game_hopper_download_storage.h"
#include "main/levels_globals.h"
#include "cseries/cseries.h"
#include "game/hopper_configuration.h"
#include "networking/tools/blf_authentication_types.h"
#include "game/multiplayer_hopper_services.h"
#include <new>
#include "xbox/system_time.h"
#include "networking/session/session_game_start_error_types.h"
#include "networking/logic/network_session_interface_globals.h"
#include "interface/controller_inline.h"

struct s_hopper_request_descriptor {
  c_static_string<256> name;
  long first;
  long second;
  long timeout;
  long fourth;
};

struct s_hopper_pick_filters { bool first; bool second; bool third; };

enum {
  multiplayer_game_hopper_download_complete = 2
};

struct multiplayer_hopper_check {
    unsigned long player_mask;
        unsigned long guest;
        unsigned long have_stats;
        unsigned long allowed_in_matchmaking;
        unsigned long have_downloaded_files;
        long game_start_error;

    unsigned long match_region;
        unsigned long match_language;
        unsigned long match_country_code;
        unsigned long match_gamerzone;

    unsigned long match_games_played_minimum;
    unsigned long match_games_played_maximum;
    unsigned long match_experience_minimum;
    unsigned long match_experience_maximum;
    unsigned long match_access_bits;
    unsigned long match_live_access;
    unsigned long match_required_multiplayer_maps;
};

struct s_hopper_url_local : s_hopper_request_descriptor
{
    __forceinline s_hopper_url_local()
    {
        name.m_string[0] = 0;
        first = 0;
        second = 0;
        timeout = 600;
        fourth = 0;
    }
};

struct s_hopper_http_url : s_network_http_buffer_url
{
    __forceinline s_hopper_http_url()
    {
        m_service_type = 0;
        cachable_type = 0;
        m_untracked_cache_lifetime_seconds = 600;
        m_request_type = 0;
        url_string[0] = 0;
    }
};

struct s_multiplayer_game_hopper_manifest_file
{
    long expiry;
    void *data;
    bool failed;
};

// @flags /TP /O2 /Oc
// @address 0x231e28 ?read_bits_internal@c_bitstream@@AAAXPAEJ@Z
// @address 0x232190 ?read_bit_internal@c_bitstream@@AAA_NXZ
// @address 0x2322b0 ?read_value_internal@c_bitstream@@AAAKJ@Z
// @address 0x3d9638 ?reset@c_http_buffer_downloader@@QAAXXZ
// @address 0xa3170 ?get_data@c_http_buffer_downloader@@QAAJPAPBDPAJ@Z
// @address 0x2b82f0 ?multiplayer_game_hoppers_get_hopper_configuration@@YAPBVc_hopper_configuration@@G@Z
// @address 0x2b9078 ?multiplayer_game_hopper_compute_skill_update_weight@@YAJJJ@Z
// @address 0x2b92a0 ?multiplayer_game_hopper_compute_quality_adjusted_skill_update_weight@@YAJJJ@Z
// @address 0x2ba430 ?multiplayer_game_hopper_get_description@@YAPBUutf8@@G@Z
// @address 0x2b8c50 ?multiplayer_game_hopper_compute_skill_match_delta@@YAJJ@Z
enum e_network_game_start_mode;


typedef char hopper_table_size[(sizeof(s_hopper_universal_configuration) == 0x260) ? 1 : -1];
typedef char hopper_table_hash_offset[(offsetof(s_hopper_universal_configuration, game_set_hash) == 0x20) ? 1 : -1];
typedef char hopper_table_sigma_offset[(offsetof(s_hopper_universal_configuration, runtime_sigma_multiplier) == 0x1e0) ? 1 : -1];

static __forceinline bool multiplayer_game_hopper_history_controller_valid(long controller_index)
{
    return (g_network_banhammer_globals.controller_data[controller_index].flags & 1) != 0;
}
static __forceinline long multiplayer_game_hopper_history_controller_flags(long controller_index)
{
  long flags = 0;
  if (multiplayer_game_hopper_history_controller_valid(controller_index))
    flags = g_network_banhammer_globals.controller_data[controller_index].ban_flags |
        g_network_banhammer_globals.machine_ban_flags;
  return flags;
}
static __forceinline s_network_banhammer_repeated_play_list *multiplayer_game_hopper_history_controller_get_history(long controller_index)
{
  s_network_banhammer_repeated_play_list *history = 0;
  if (multiplayer_game_hopper_history_controller_valid(controller_index))
    history = &g_network_banhammer_globals.controller_data[controller_index].repeated_play_list;
  return history;
}


static __forceinline long hopper_team_capacity(const s_unranked_teams_hopper_configuration *team_configuration)
{
  return team_configuration->maximum_team_size * team_configuration->team_count;
}


static __forceinline s_hopper_update_globals &hopper_update_globals()
{
    return *(s_hopper_update_globals *)&multiplayer_game_hopper_globals;
}


// @address 0x3c3e70 ?network_blf_buffer_reader_find_chunk@@YAPAXPBDKJFW4e_blf_file_authentication_type@@PAK@Z

// @address 0xa3330 ?set_hash@c_http_buffer_downloader@@QAAXPBUs_network_http_request_hash@@@Z
void c_http_buffer_downloader::set_hash(const s_network_http_request_hash *hash)
{
  if ((!hash && m_use_specified_hash == true) || (hash && (!m_use_specified_hash || memcmp(hash, &m_hash, sizeof(m_hash)) != 0))) {
    reset();
    if (!hash) {
      m_use_specified_hash = false;
    } else {
      m_use_specified_hash = true;
      memcpy(&m_hash, hash, sizeof(m_hash));
    }
  }
}


// @address 0x3daed0 multiplayer_game_hopper_initialize_game_set_request
extern "C" void multiplayer_game_hopper_initialize_game_set_request(s_hopper_request_descriptor *hopper_request_descriptor, unsigned short p1)
{
  online_url_set_base_path(hopper_request_descriptor);
  hopper_request_descriptor->name.append_print("%05u/game_set_%03u.bin", p1, 6);
  hopper_request_descriptor->second = 1;
  hopper_request_descriptor->fourth = 0;
}

// @address 0x2b81d8 multiplayer_game_hopper_catalog_load_status
extern "C" long multiplayer_game_hopper_catalog_load_status(void)
{
  long result = 0;
  if (hopper_update_globals().configuration_failed)
    result = 3;
  else if (hopper_update_globals().configuration_valid)
    result = 2;
  else if (network_http_buffer_downloader_get_public_status(hopper_update_globals().configuration_downloader.m_internal_status) == 1)
    result = 1;
  return result;
}

const c_hopper_configuration *multiplayer_game_hoppers_get_hopper_configuration(unsigned short hopper_identifier)
{
  const c_hopper_configuration *configuration = 0;
  if (multiplayer_game_hoppers_get_current_hopper_configuration() &&
      multiplayer_game_hoppers_get_current_hopper_configuration()->get_hopper_identifier() == hopper_identifier)
    configuration = multiplayer_game_hoppers_get_current_hopper_configuration();
  else if (hopper_update_globals().configuration.hopper_configuration_count != 0) {
    long count = hopper_update_globals().configuration.hopper_configuration_count;
    for (long index = 0; index < count; ++index) {
      if (hopper_update_globals().configuration.hopper_configurations[index].get_hopper_identifier() == hopper_identifier) {
        configuration = &hopper_update_globals().configuration.hopper_configurations[index];
        break;
      } else { continue; }
    }
  }
  return configuration;
}


static __forceinline c_http_buffer_downloader *multiplayer_game_hopper_request_downloader()
{
  return &hopper_update_globals().game_set_downloader;
}

// @address 0x2b8068 multiplayer_game_hopper_set_active_hopper_and_request_game_set
extern "C" bool multiplayer_game_hopper_set_active_hopper_and_request_game_set(unsigned short hopper_identifier, bool choose_fallback, const void *membership)
{
  s_hopper_request_descriptor descriptor;
  descriptor.name.m_string[0] = 0;
  descriptor.first = 0;
  descriptor.second = 0;
  descriptor.timeout = 600;
  descriptor.fourth = 0;
  const c_hopper_configuration *configuration = multiplayer_game_hoppers_get_hopper_configuration(hopper_identifier);
  if (!configuration && choose_fallback) {
    long index;
    for (index = 0; index < hopper_update_globals().configuration.hopper_configuration_count; ++index) {
      configuration = &hopper_update_globals().configuration.hopper_configurations[index];
      if (multiplayer_game_hopper_is_hopper_visible(configuration->get_hopper_identifier(), membership))
        break;
    }
    if (index == hopper_update_globals().configuration.hopper_configuration_count)
      configuration = &hopper_update_globals().configuration.hopper_configurations[0];
    else if (!hopper_update_globals().configuration.hopper_configuration_count)
      configuration = 0;
  }
  if (configuration) {
    multiplayer_game_hopper_initialize_game_set_request(&descriptor, configuration->get_hopper_identifier());
    http_buffer_downloader_set_url(multiplayer_game_hopper_request_downloader(), (const s_network_http_buffer_url *)&descriptor);
    multiplayer_game_hopper_request_downloader()->set_hash(&configuration->m_configuration.game_set_hash);
  } else {
    descriptor.name.m_string[0] = 0;
    http_buffer_downloader_set_url(multiplayer_game_hopper_request_downloader(), (const s_network_http_buffer_url *)&descriptor);
    if (hopper_update_globals().game_set_downloader.m_use_specified_hash == 1) {
      multiplayer_game_hopper_request_downloader()->reset();
      hopper_update_globals().game_set_downloader.m_use_specified_hash = 0;
    }
  }
  multiplayer_game_hopper_request_downloader()->get_data();
  multiplayer_game_hopper_globals.m_current_configuration = configuration;
  return false;
}


static __forceinline bool multiplayer_game_hopper_level_exists(long map_id, s_level_datum *level)
{
  return levels_try_and_get_by_map_id(g_level_globals.multiplayer_levels, map_id, level);
}
static __forceinline bool multiplayer_game_hopper_game_entry_excluded(const s_game_set_entry *entry,
    const s_game_hopper_picked_game_collection *collection, long picked_count, long map_mask, bool allow_duplicate_map,
    bool allow_duplicate_variant, bool allow_duplicate_both)
{
  bool excluded = false;
  bool map_picked = false;
  bool variant_picked = false;
  for (long index = 0; index < picked_count; ++index) {
    if (entry->map_id == collection->games[index].map_id)
      map_picked = true;
    if (strcmp(entry->game_variant_file_name, collection->games[index].game_variant_name) == 0)
      variant_picked = true;
  }
  bool in_mask = false;
  long map_index = -1;
  long index = 0;
  const s_map_information *map = g_network_configuration.map_list;
  for (; index < 32; ++index, ++map) {
    if (map->map_id == entry->map_id) {
      map_index = index;
      break;
    }
  }
#if !defined(_XBOX) || defined(__clang__)
  // A map that is not in the table has no bit at all. (The console's shift by -1 gives 0; a PC's gives the top bit.)
  if (map_index != -1 && ((1u << map_index) & map_mask))
#else
  if ((1u << map_index) & map_mask)
#endif
    in_mask = true;
  if (!in_mask)
    excluded = true;
  if (map_picked && !allow_duplicate_map)
    excluded = true;
  if (variant_picked && !allow_duplicate_variant)
    excluded = true;
  if (map_picked && variant_picked && !allow_duplicate_both)
    excluded = true;
  return excluded;
}

// @address 0x2b8380 multiplayer_game_hoppers_pick_one_entry
extern "C" s_game_set_entry *multiplayer_game_hoppers_pick_one_entry(s_game_hopper_picked_game_collection *collection,
    long picked_count, long player_count, s_game_set *game_set, long map_mask, bool picked, bool allow_duplicate_map,
    bool allow_duplicate_variant, bool allow_duplicate_both)
{
  s_game_set_entry *result = 0;
  long count = game_set->game_entry_count;
  long total_weight = 0;
  for (long index = 0; index < count; ++index) {
    s_game_set_entry *entry = &game_set->entries[index];
    s_level_datum level;
    bool excluded = multiplayer_game_hopper_game_entry_excluded(
        entry, collection, picked_count, map_mask, allow_duplicate_map, allow_duplicate_variant, allow_duplicate_both);
    if ((!picked || !entry->skip_after_veto) && player_count >= entry->minimum_player_count && !excluded &&
        multiplayer_game_hopper_level_exists(entry->map_id, &level))
      total_weight += entry->game_entry_weight;
  }
  if (total_weight > 0) {
    long roll = random_range(0, (short)total_weight);
    for (long index = 0; index < count; ++index) {
      s_game_set_entry *entry = &game_set->entries[index];
      s_level_datum level;
      bool excluded = multiplayer_game_hopper_game_entry_excluded(
          entry, collection, picked_count, map_mask, allow_duplicate_map, allow_duplicate_variant, allow_duplicate_both);
      if ((!picked || !entry->skip_after_veto) && player_count >= entry->minimum_player_count && !excluded &&
          multiplayer_game_hopper_level_exists(entry->map_id, &level)) {
        if (roll < entry->game_entry_weight)
          { result = entry; break; }
        roll -= entry->game_entry_weight;
      }
    }
  }
  return result;
}
static __forceinline long multiplayer_game_hopper_compute_displayed_skill_level(float skill_mean, float skill_sigma, long displayed_skill, long experience)
{
  const c_hopper_configuration *configuration = multiplayer_game_hoppers_get_current_hopper_configuration();
  long skill_level = -1;
  if (configuration) {
    const s_hopper_universal_configuration *values = configuration->get_hopper_configuration();
    skill_level = multiplayer_game_hopper_compute_skill_level(skill_mean, skill_sigma, experience);
    if (skill_level == displayed_skill - 1) {
      float skill = (skill_mean - configuration->get_trueskill_sigma_multiplier() * skill_sigma) * 8.3333f;
      float midpoint;
      if (displayed_skill == 50)
        midpoint = (float)((values->minimum_mu_per_level[48] - values->minimum_mu_per_level[47]) * 0.5 + values->minimum_mu_per_level[48]);
      else
        midpoint = (float)((values->minimum_mu_per_level[displayed_skill - 1] - values->minimum_mu_per_level[skill_level - 1]) * 0.5 +
            values->minimum_mu_per_level[skill_level - 1]);
      if (skill >= midpoint)
        skill_level = displayed_skill;
    }
    if (skill_level < 1)
      skill_level = 1;
    else if (skill_level > 50)
      skill_level = 50;
  }
  return skill_level;
}

// @address 0x2b8758 ?multiplayer_game_hoppers_pick_random_game_collection@@YA_NJJPAUs_game_hopper_picked_game_collection@@@Z
bool multiplayer_game_hoppers_pick_random_game_collection(long player_count, long mode, struct s_game_hopper_picked_game_collection * collection)
{
  bool result = true;
  bool picked = false;
  memset(collection, 0, sizeof(*collection));
  s_game_set *game_set = &hopper_update_globals().game_set.decoded;
  if (game_set->game_entry_count <= 0) {
    result = false;
  } else {
    for (long i = 0; i < game_set->game_entry_count; ++i) {
      s_level_datum datum;
      levels_try_and_get_by_map_id(g_level_globals.multiplayer_levels, game_set->entries[i].map_id, &datum);
    }
    long pick_index = 0;
    s_hopper_pick_filters filters[4];
    filters[0].first = false;
    filters[0].second = false;
    filters[0].third = false;
    filters[1].first = false;
    filters[1].second = true;
    filters[1].third = false;
    filters[2].first = true;
    filters[2].second = false;
    filters[2].third = false;
    filters[3].first = true;
    filters[3].second = true;
    filters[3].third = true;
    for (; pick_index < 4; ++pick_index) {
      s_game_set_entry *entry = 0;
      for (unsigned int attempt = 0; attempt < 4; ++attempt) {
        entry = multiplayer_game_hoppers_pick_one_entry(collection, pick_index, player_count, game_set, mode, picked,
                             filters[attempt].first, filters[attempt].second, filters[attempt].third);
        if (entry)
          break;
      }
      if (!entry) {
        result = false;
        break;
      }
      csstrnzcpy(collection->games[pick_index].game_variant_name, entry->game_variant_file_name, 32);
      collection->games[pick_index].game_variant_hash = entry->game_variant_hash;
      csstrnzcpy(collection->games[pick_index].map_variant_name, entry->map_variant_file_name, 32);
      collection->games[pick_index].map_variant_hash = entry->map_variant_hash;
      collection->games[pick_index].map_id = entry->map_id;
      picked = true;
    }
  }
  return result;
}

#if !defined(_XBOX) || defined(__clang__)
// One bit per map table entry: the maps this machine has that the current playlist has a game on, counting only games
// that can fill all four choices (not marked "optional"). The picker above can pick for a group whose machines all
// share one of these.
extern "C" unsigned long port_multiplayer_game_hopper_playable_content_mask(void)
{
  unsigned long mask = 0;
  const s_game_set *game_set = &hopper_update_globals().game_set.decoded;
  for (long index = 0; index < game_set->game_entry_count; ++index) {
    const s_game_set_entry *entry = &game_set->entries[index];
    s_level_datum level;
    if (entry->skip_after_veto || !multiplayer_game_hopper_level_exists(entry->map_id, &level))
      continue;
    for (long map_index = 0; map_index < 32; ++map_index) {
      if (g_network_configuration.map_list[map_index].map_id == entry->map_id) {
        mask |= 1ul << map_index;
        break;
      }
    }
  }
  return mask;
}
#endif
// @address 0x2b8908 ?multiplayer_game_hopper_build_calculated_stats@@YAXPBUs_queried_player_global_statistics@@PBUs_queried_player_hopper_statistics@@PAUs_calculated_player_statistics@@@Z
void multiplayer_game_hopper_build_calculated_stats(const s_queried_player_global_statistics *global_statistics,
    const s_queried_player_hopper_statistics *hopper_statistics, s_calculated_player_statistics *calculated_statistics)
{
  if (global_statistics->valid) {
    multiplayer_game_hopper_compute_experience_rank(global_statistics->experience_base, global_statistics->experience_penalty, global_statistics->highest_skill_attained,
                &calculated_statistics->experience, &calculated_statistics->rank, &calculated_statistics->grade);
    calculated_statistics->global_valid = true;
  }
  if (hopper_statistics->valid && multiplayer_game_hoppers_get_current_hopper_configuration() &&
      multiplayer_game_hoppers_get_current_hopper_configuration()->get_hopper_identifier() == hopper_statistics->hopper_identifier) {
    calculated_statistics->skill = multiplayer_game_hopper_compute_skill_level(
        hopper_statistics->mu, hopper_statistics->sigma, hopper_statistics->games_won);
    calculated_statistics->skill_to_display = multiplayer_game_hopper_compute_displayed_skill_level(
        hopper_statistics->mu, hopper_statistics->sigma, hopper_statistics->old_displayed_skill, hopper_statistics->games_won);
    calculated_statistics->skill_update_weight = multiplayer_game_hopper_compute_skill_update_weight(
        hopper_statistics->games_played, calculated_statistics->skill);
    calculated_statistics->hopper_valid = true;
  }
}
// @address 0x2b8a60 ?multiplayer_game_hopper_compute_skill_level@@YAJMMJ@Z
long multiplayer_game_hopper_compute_skill_level(float skill_mean, float skill_deviation, long experience)
{
  long skill_level = -1;
  const c_hopper_configuration *configuration = multiplayer_game_hoppers_get_current_hopper_configuration();
  if (configuration) {
    const s_hopper_universal_configuration *universal_configuration = configuration->get_hopper_configuration();
    float skill = (skill_mean - configuration->get_trueskill_sigma_multiplier() * skill_deviation) * 8.3333f;
    long index;
    for (index = 48; index >= 0 && universal_configuration->minimum_mu_per_level[index] > skill; --index) {
    }
    long trueskill_level = index + 2;
    long experience_index = 49;
    const long *thresholds = g_network_configuration.bonus_skill_level_wins_required;
    while (experience_index >= 0 && !(thresholds[experience_index] > 0 && experience >= thresholds[experience_index]))
      --experience_index;
    long experience_level = experience_index + 1;
    long level = trueskill_level > experience_level ? trueskill_level : experience_level;
    if (level > 1 && level < 50)
      skill_level = level;
    else if (level <= 1)
      skill_level = 1;
    else
      skill_level = 50;
  }
  return skill_level;
}

#if !defined(_XBOX) || defined(__clang__)
extern "C" bool user_interface_matchmaking_get_cached_hopper_population(unsigned short hopper_id, long *out_population);
#endif

long multiplayer_game_hopper_compute_skill_match_delta(long index)
{
  long skill_match_delta = 0;
  if (multiplayer_game_hoppers_get_current_hopper_configuration()) {
    const c_hopper_configuration *configuration = multiplayer_game_hoppers_get_current_hopper_configuration();
    if (configuration->is_ranked()) {
      skill_match_delta = configuration->get_maximum_skill_level_match_delta(index);
#if !defined(_XBOX) || defined(__clang__)
      // In low-population playlists (<= 100 reported players, matching c_matchmaking_seeker::search_begin),
      // lift the retail +-10 ranked cap to 1-50 so high-skill players can widen cleanly even against servers
      // serving unmodified retail hopper files.
      long hopper_pop = -1;
      bool have_pop = user_interface_matchmaking_get_cached_hopper_population(
          configuration->get_hopper_identifier(), &hopper_pop);
      if ((!have_pop || hopper_pop <= 100) && skill_match_delta < 50)
        skill_match_delta = 50;
#endif
    } else
      skill_match_delta = 50;
  }
  return skill_match_delta;
}

// TU2 (12070), guessed name (written by the profile-ranks stage 3 helper). Hands back a player's global experience,
// rank and grade (the host's calculated statistics, 0 when not valid) and the rank in the player's current playlist:
// the playlist's experience pair (TU2 carries it in displayed_statistics.hopper_experience_base/hopper_experience_penalty, see
// network_leaderboard_build_user_stats) ranked against the second rank tables, capped by the global highest skill.
// Called by c_spartan_program_handler::update_player_state, c_gui_spartan_milestone::update_player_strip and the player select
// and start menu statistics displays.
// @address 0x2b8cb8 multiplayer_game_hopper_compute_player_experience_rank_and_grade
extern "C" void multiplayer_game_hopper_compute_player_experience_rank_and_grade(const s_player_configuration *player,
    long *global_experience, long *global_rank, long *global_grade,
    long *hopper_experience, long *hopper_rank, long *hopper_grade)
{
  const s_calculated_player_statistics *calculated = &player->host.calculated_statistics;
  long experience = 0;
  long rank = 0;
  long grade = 0;
  if (calculated->global_valid) {
    experience = calculated->experience;
    rank = calculated->rank;
    grade = calculated->grade;
  }
  *global_experience = experience;
  *global_rank = rank;
  *global_grade = grade;
  const s_player_configuration_from_client *client = &player->client;
  long difference = 0;
  long playlist_rank = 0;
  long playlist_grade = 0;
  if (client->hopper_statistics.valid && client->displayed_statistics.valid && client->global_statistics.valid) {
    long score = client->displayed_statistics.hopper_experience_base;
    difference = score - client->displayed_statistics.hopper_experience_penalty;
    long highest_skill = client->global_statistics.highest_skill_attained;
    if (score == 0) {
      // playlist_rank and playlist_grade stay 0
    } else if (difference <= 0) {
      playlist_rank = 1;
    } else {
      long skill_rank = 0;
      for (long index = 14; index-- > 0; ) {
        if (g_network_configuration.hopper_skill_for_rank[index] <= highest_skill) {
          skill_rank = index;
          break;
        }
      }
      long step;
      for (step = (skill_rank << 2) | 3; step > 0; --step) {
        long threshold = g_network_configuration.hopper_experience_for_rank[step];
        if (threshold != 0 && threshold <= difference)
          break;
      }
      playlist_rank = step >> 2;
      playlist_grade = step & 3;
    }
  }
  *hopper_experience = difference;
  *hopper_rank = playlist_rank;
  *hopper_grade = playlist_grade;
}

// @address 0x2b8e00 multiplayer_game_hopper_compute_experience_rank
extern "C" void multiplayer_game_hopper_compute_experience_rank(
    long score, long baseline, long level_points, long *difference_out, long *rank_out, long *grade_out)
{
  long difference = score - baseline;
  *difference_out = difference;
  if (score == 0) {
    *rank_out = 0;
    *grade_out = 0;
    return;
  }
  if (difference <= 0) {
    *rank_out = 1;
    *grade_out = 0;
    return;
  }
  long rank = 0;
  for (long index = 14; index-- > 0; ) {
    if (g_network_configuration.skill_for_rank[index] <= level_points) {
      rank = index;
      break;
    }
  }
  long step;
  for (step = (rank << 2) | 3; step > 0; --step) {
    long threshold = g_network_configuration.experience_for_rank[step];
    if (threshold != 0 && threshold <= difference)
      break;
  }
  *rank_out = step >> 2;
  *grade_out = step & 3;
}


// @address 0x2b8ed0 multiplayer_game_hopper_compute_experience_to_rank_up
extern "C" long multiplayer_game_hopper_compute_experience_to_rank_up(long experience, long experience_penalty, long highest_skill)
{
  long next_threshold = -1;
  long experience_difference;
  long rank;
  long grade;
  multiplayer_game_hopper_compute_experience_rank(experience, 0, highest_skill, &experience_difference, &rank, &grade);
  for (long rank_index = rank; rank_index < 14; ++rank_index) {
    if (g_network_configuration.skill_for_rank[rank_index] > highest_skill)
      continue;
    for (long step = rank_index << 2; step < (rank_index + 1) << 2; ++step) {
      long threshold = g_network_configuration.experience_for_rank[step];
      if (threshold != 0 && threshold > experience_difference) {
        if (next_threshold == -1 || threshold < next_threshold)
          next_threshold = threshold;
      }
    }
  }
  return next_threshold;
}
long multiplayer_game_hopper_compute_skill_update_weight(long skill_delta, long skill)
{
  const c_hopper_configuration *configuration = multiplayer_game_hoppers_get_current_hopper_configuration();
  long trueskill_hillclimb_w0 = configuration->get_trueskill_hillclimb_w0();
  long trueskill_hillclimb_w50 = configuration->get_trueskill_hillclimb_w50();
  long trueskill_hillclimb_w100 = configuration->get_trueskill_hillclimb_w100();
  long trueskill_hillclimb_w150 = configuration->get_trueskill_hillclimb_w150();
  long hillclimb_weight;
  if (skill_delta < 50)
    hillclimb_weight = trueskill_hillclimb_w0 + (skill_delta * trueskill_hillclimb_w50 - skill_delta * trueskill_hillclimb_w0) / 50;
  else if (skill_delta < 100)
    hillclimb_weight = trueskill_hillclimb_w50 + ((skill_delta - 50) * trueskill_hillclimb_w100 - (skill_delta - 50) * trueskill_hillclimb_w50) / 50;
  else if (skill_delta < 150)
    hillclimb_weight = trueskill_hillclimb_w100 + ((skill_delta - 100) * trueskill_hillclimb_w150 - (skill_delta - 100) * trueskill_hillclimb_w100) / 50;
  else
    hillclimb_weight = trueskill_hillclimb_w150;
  if (hillclimb_weight <= 0) hillclimb_weight = 1;
  else if (hillclimb_weight > 100) hillclimb_weight = 100;
  long skill_update_weight_s0 = configuration->get_skill_update_weight_s0();
  long skill_update_weight_s10 = configuration->get_skill_update_weight_s10();
  long skill_update_weight_s20 = configuration->get_skill_update_weight_s20();
  long skill_update_weight_s30 = configuration->get_skill_update_weight_s30();
  long skill_update_weight_s40 = configuration->get_skill_update_weight_s40();
  long skill_update_weight_s50 = configuration->get_skill_update_weight_s50();
  long skill_weight;
  if (skill < 10)
    skill_weight = skill_update_weight_s0 + (skill * skill_update_weight_s10 - skill * skill_update_weight_s0) / 10;
  else if (skill < 20)
    skill_weight = skill_update_weight_s10 + ((skill - 10) * skill_update_weight_s20 - (skill - 10) * skill_update_weight_s10) / 10;
  else if (skill < 30)
    skill_weight = skill_update_weight_s20 + ((skill - 20) * skill_update_weight_s30 - (skill - 20) * skill_update_weight_s20) / 10;
  else if (skill < 40)
    skill_weight = skill_update_weight_s30 + ((skill - 30) * skill_update_weight_s40 - (skill - 30) * skill_update_weight_s30) / 10;
  else if (skill < 50)
    skill_weight = skill_update_weight_s40 + ((skill - 40) * skill_update_weight_s50 - (skill - 40) * skill_update_weight_s40) / 10;
  else
    skill_weight = skill_update_weight_s50;
  if (skill_weight <= 0) skill_weight = 1;
  else if (skill_weight > 100) skill_weight = 100;
  long weight = hillclimb_weight * skill_weight / 100;
  if (weight <= 0) weight = 1;
  else if (weight > 100) weight = 100;
  return weight;
}

long multiplayer_game_hopper_compute_quality_adjusted_skill_update_weight(long skill_update_weight, long game_quality)
{
  const c_hopper_configuration *configuration = multiplayer_game_hoppers_get_current_hopper_configuration();
  long game_quality_update_weight_q0 = configuration->get_game_quality_update_weight_q0();
  long game_quality_update_weight_q25 = configuration->get_game_quality_update_weight_q25();
  long game_quality_update_weight_q50 = configuration->get_game_quality_update_weight_q50();
  long game_quality_update_weight_q75 = configuration->get_game_quality_update_weight_q75();
  long game_quality_update_weight_q100 = configuration->get_game_quality_update_weight_q100();
  long quality_weight;
  if (game_quality < 25)
    quality_weight = game_quality_update_weight_q0 + (game_quality * game_quality_update_weight_q25 - game_quality * game_quality_update_weight_q0) / 25;
  else if (game_quality < 50)
    quality_weight = game_quality_update_weight_q25 +
        ((game_quality - 25) * game_quality_update_weight_q50 - (game_quality - 25) * game_quality_update_weight_q25) / 25;
  else if (game_quality < 75)
    quality_weight = game_quality_update_weight_q50 +
        ((game_quality - 50) * game_quality_update_weight_q75 - (game_quality - 50) * game_quality_update_weight_q50) / 25;
  else if (game_quality < 100)
    quality_weight = game_quality_update_weight_q75 +
        ((game_quality - 75) * game_quality_update_weight_q100 - (game_quality - 75) * game_quality_update_weight_q75) / 25;
  else
    quality_weight = game_quality_update_weight_q100;
  if (quality_weight <= 0) quality_weight = 1;
  else if (quality_weight > 100) quality_weight = 100;
  long weight = skill_update_weight * quality_weight / 100;
  if (weight <= 0) weight = 1;
  else if (weight > 100) weight = 100;
  return weight;
}

// @address 0xc4ef0 exp

// @address 0x2b93c0 ?multiplayer_game_hopper_compute_match_quality@@YAJPBVc_network_session_membership@@@Z
long multiplayer_game_hopper_compute_match_quality(const c_network_session_membership *membership)
{
  const c_hopper_configuration *configuration = multiplayer_game_hoppers_get_current_hopper_configuration();
  float beta = configuration->get_trueskill_beta_performance_variation();
  float beta_squared = beta * beta;
  beta_squared *= 0.014400116f;
  long minimum_quality = 100;
  long team_count = 0;
  long last_team = 0;
  long teams[16];
  float team_player_counts[16];
  float team_skill_means[16];
  float team_skill_variances[16];
  memset(team_player_counts, 0, sizeof(team_player_counts));
  memset(team_skill_means, 0, sizeof(team_skill_means));
  memset(team_skill_variances, 0, sizeof(team_skill_variances));
  for (long player_index = (membership)->get_first_player(); player_index != -1;
      player_index = (membership)->get_next_player(player_index))
  {
    const s_network_session_player *player = membership->get_player(player_index);
    long team_index;
    for (team_index = 0; team_index < team_count; ++team_index) {
      if (player->player_data.host.team_index == teams[team_index])
        break;
    }
    if (team_index == team_count) {
      teams[team_count] = player->player_data.host.team_index;
      ++team_count;
    }
    team_player_counts[team_index] += 1.0f;
    team_skill_means[team_index] += player->player_data.client.hopper_statistics.mu;
    team_skill_variances[team_index] += player->player_data.client.hopper_statistics.sigma * player->player_data.client.hopper_statistics.sigma;
  }
  last_team = team_count - 1;
  if (last_team > 0) {
    for (long a = 0; a < last_team; ++a) {
      for (long b = a + 1; b < team_count; ++b) {
        float total_players = team_player_counts[a] + team_player_counts[b];
        float c = total_players * beta_squared;
        float mean_delta = team_skill_means[a] - team_skill_means[b];
        float denominator = team_skill_variances[a] + team_skill_variances[b] + c;
        float quality = exp(mean_delta * mean_delta * -0.5 / denominator) * (float)sqrt(c / denominator);
        long quality_percent = (long)(quality * 100.0f);
        if (quality_percent < minimum_quality)
          minimum_quality = quality_percent;
      }
    }
    if (minimum_quality <= 0)
      return 1;
    if (minimum_quality > 100)
      return 100;
  }
  return minimum_quality;
}

// @address 0x2b9638 multiplayer_game_hopper_client_compute_repeated_play_adjustment_weight
extern "C" void multiplayer_game_hopper_client_compute_repeated_play_adjustment_weight(long controller_index,
    unsigned short hopper_identifier, long recent_limit, long forbid_count, long penalty_start, long penalty_end,
    const unsigned __int64 *player_identifiers, long player_count, long *weight_out, bool *allowed_out)
{
  long weight = 100;
  bool allowed = true;
  long maximum_matches = 0;
  const s_network_banhammer_controller_data *controller = &g_network_banhammer_globals.controller_data[controller_index];
  unsigned long flags = 0;
  if (controller->flags & 1)
    flags = controller->ban_flags | g_network_banhammer_globals.machine_ban_flags;
  const s_network_banhammer_repeated_play_list *history = multiplayer_game_hopper_history_controller_get_history(controller_index);
  long entry_count = history->entry_count;
  const s_files_user_recent_players_entry *entries = history->list;
  for (long player_index = 0; player_index < player_count; ++player_index) {
    unsigned __int64 player_identifier = player_identifiers[player_index];
    long matches = 0;
    long examined = 0;
    for (long entry_index = entry_count; entry_index-- > 0; ) {
      const s_files_user_recent_players_entry *entry = &entries[entry_index];
      if (entry->hopper_identifier == hopper_identifier) {
        if (memcmp(&entry->xuid, &player_identifier, sizeof(player_identifier)) == 0)
          ++matches;
        ++examined;
        if (examined >= recent_limit)
          break;
      }
    }
    if (matches > maximum_matches)
      maximum_matches = matches;
  }
  // TU2 dropped TU0's first rule here (ban flag 0x100 zeroed the weight); only flag 0x200 still forbids.
  if (penalty_end != 0 && maximum_matches > 0 && maximum_matches >= penalty_end)
    weight = 0;
  else if (penalty_start != 0 && maximum_matches >= penalty_start)
    weight = (penalty_start - maximum_matches) * 100 / (penalty_end - penalty_start) + 100;
  if ((flags & 512) || (forbid_count != 0 && maximum_matches > 0 && maximum_matches >= forbid_count))
    allowed = false;
  *weight_out = weight;
  *allowed_out = allowed;
}

// @address 0x2b97d8 multiplayer_game_hopper_client_modify_repeated_play_list
extern "C" void multiplayer_game_hopper_client_modify_repeated_play_list(
    long controller_index, unsigned short hopper_identifier, const unsigned __int64 *player_identifiers, long player_count)
{
  s_network_banhammer_repeated_play_list *history = multiplayer_game_hopper_history_controller_get_history(controller_index);
  long entry_count = history->entry_count;
  s_files_user_recent_players_entry *entries = history->list;
  long overflow = entry_count + player_count - 384;
  if (overflow > 0) {
    memmove(entries, &entries[overflow], (384 - overflow) * sizeof(s_files_user_recent_players_entry));
    entry_count -= overflow;
  }
  for (long player_index = 0; player_index < player_count; ++player_index) {
    entries[entry_count].hopper_identifier = hopper_identifier;
    memcpy(entries[entry_count].xuid, &player_identifiers[player_index], sizeof(player_identifiers[player_index]));
    ++entry_count;
  }
  history->entry_count = entry_count;
}

const utf8 *multiplayer_game_hopper_get_description(unsigned short hopper_identifier)
{
  const utf8 *description = 0;
  if (hopper_update_globals().description.hopper_description_count != 0) {
    for (long index = 0; index < hopper_update_globals().description.hopper_description_count; ++index) {
      const s_game_hopper_description_table_entry *entry = &hopper_update_globals().description.hopper_descriptions[index];
      if (entry->hopper_identifier == hopper_identifier) {
        description = entry->hopper_description;
        break;
      } else { continue; }
    }
  }
  return description;
}

#if !defined(_XBOX) || defined(__clang__)
static __forceinline unsigned __int64 multiplayer_game_hopper_swap_time(unsigned __int64 value)
{
  return ((unsigned __int64)byte_swap_long((unsigned long)value) << 32) | byte_swap_long((unsigned long)(value >> 32));
}
#endif

// @address 0x2ba490 ?multiplayer_game_hopper_decode@@YA_NPAVc_bitstream@@PAUs_hopper_configuration_table@@@Z
bool multiplayer_game_hopper_decode(c_bitstream *stream, s_hopper_configuration_table *table)
{
  bool valid = true;
  table->hopper_category_count = stream->read_integer("hopper-category-count", 3);
  valid = valid && table->hopper_category_count >= 0 && (unsigned int)table->hopper_category_count <= 4;
  for (long category_index = 0; valid && category_index < table->hopper_category_count; ++category_index) {
    s_game_hopper_custom_category *category = &table->hopper_category[category_index];
    category->category_identifier = (unsigned short)stream->read_integer("category-identifier", 16);
    category->category_image = (unsigned short)stream->read_integer("category-image", 6);
    stream->read_string("category-name", (char *)category->name, 32);
  }
  table->hopper_configuration_count = stream->read_integer("hopper-configuration-count", 6);
  valid = valid && table->hopper_configuration_count >= 0 && (unsigned int)table->hopper_configuration_count <= 32;
  for (long index = 0; valid && index < table->hopper_configuration_count; ++index) {
    s_hopper_universal_configuration *entry = &table->hopper_configurations[index].m_configuration;
    stream->read_string("hopper-name", (char *)entry->name, 32);
    stream->read_raw_data("game-set-hash", &entry->game_set_hash, 160);
    entry->hopper_identifier = (unsigned short)stream->read_integer("hopper-identifier", 16);
    entry->hopper_category = stream->read_integer("hopper-category", 16);
    entry->hopper_type = stream->read_integer("hopper-type", 2);
    entry->image_index = stream->read_integer("image-index", 6);
    entry->xlast_index = stream->read_integer("xlast-index", 5);
    entry->rich_presence_context_id = (unsigned char)stream->read_integer("rich-presence-context-id", 16);
    stream->read_raw_data("start-time", &entry->hopper_start_time, 64);
    stream->read_raw_data("end-time", &entry->hopper_end_time, 64);
#if !defined(_XBOX) || defined(__clang__)
    // Served hopper files store FILETIMEs in Xbox byte order.
    entry->hopper_start_time = __builtin_bswap64(entry->hopper_start_time);
    entry->hopper_end_time = __builtin_bswap64(entry->hopper_end_time);
#endif
    entry->hopper_regions = stream->read_integer("hopper-regions", 32);
    valid = valid && entry->hopper_type >= 0 && entry->hopper_type < 4;
    entry->minimum_base_xp = stream->read_integer("minimum-base-xp", 17);
    entry->maximum_base_xp = stream->read_integer("maximum-base-xp", 17);
    entry->minimum_games_played = stream->read_integer("minimum-games-played", 17);
    entry->maximum_games_played = stream->read_integer("maximum-games-played", 17);
    entry->minimum_party_size = stream->read_integer("minimum-party-size", 4) + 1;
    entry->maximum_party_size = stream->read_integer("maximum-party-size", 4) + 1;
    entry->hopper_access_bit = stream->read_integer("hopper-access-bit", 4) - 1;
    entry->account_type_access = stream->read_integer("account-type-access", 2);
    valid = valid && (entry->hopper_access_bit == -1 || (entry->hopper_access_bit >= 0 && entry->hopper_access_bit < 8));
    valid = valid && entry->account_type_access >= 0 && entry->account_type_access < 3;
    entry->require_all_party_members_meet_games_played_requirements = stream->read_bool("require_all_party_members_meet_games_played_requirements");
    entry->require_all_party_members_meet_base_xp_requirements = stream->read_bool("require_all_party_members_meet_base_xp_requirements");
    entry->require_all_party_members_meet_access_requirements = stream->read_bool(
        "require_all_party_members_meet_access_requirements");
    entry->require_all_party_members_meet_live_account_access_requirements = stream->read_bool("require_all_party_members_meet_live_account_access_requirements");
    entry->hide_hopper_from_games_played_restricted_players = stream->read_bool("hide_hopper_from_games_played_restricted_players");
    entry->hide_hopper_from_xp_restricted_players = stream->read_bool("hide_hopper_from_xp_restricted_players");
    entry->hide_hopper_from_access_restricted_players = stream->read_bool("hide_hopper_from_access_restricted_players");
    entry->hide_hopper_from_live_account_access_restricted_players = stream->read_bool("hide_hopper_from_live_account_access_restricted_players");
    entry->hide_hopper_due_to_time_restriction = stream->read_bool("hide_hopper_due_to_time_restriction");
    entry->pre_match_voice_configuration = stream->read_integer("pre-match-voice-configuration", 2);
    entry->in_match_voice_configuration = stream->read_integer("in-match-voice-configuration", 2);
    entry->post_match_voice_configuration = stream->read_integer("post-match-voice-configuration", 2);
    entry->restrict_open_channel = stream->read_bool("restrict-open-channel");
    valid = valid && entry->pre_match_voice_configuration >= 0 && entry->pre_match_voice_configuration < 4;
    valid = valid && entry->in_match_voice_configuration >= 0 && entry->in_match_voice_configuration < 4;
    valid = valid && entry->post_match_voice_configuration >= 0 && entry->post_match_voice_configuration < 4;
    entry->requires_all_downloadable_maps = stream->read_bool("requires_all_downloadable_maps");
    entry->veto_enabled = stream->read_bool("veto_enabled");
    entry->guests_allowed = stream->read_bool("guests_allowed");
    entry->require_hosts_on_multiple_teams = stream->read_bool("require-hosts-on-multiple-teams");
    entry->stats_write = stream->read_integer("stats_write", 2);
    valid = valid && entry->stats_write >= 0 && entry->stats_write < 3;
    entry->language_filter = stream->read_integer("language_filter", 2);
    entry->country_code_filter = stream->read_integer("country_code_filter", 2);
    entry->gamerzone_filter = stream->read_integer("gamerzone_filter", 2);
    valid = valid && entry->language_filter >= 0 && entry->language_filter < 3;
    valid = valid && entry->country_code_filter >= 0 && entry->country_code_filter < 3;
    valid = valid && entry->gamerzone_filter >= 0 && entry->gamerzone_filter < 3;
    entry->quitter_filter_percentage = stream->read_integer("quitter_filter_percentage", 7);
    entry->quitter_filter_maximum_party_size = stream->read_integer("quitter_filter_maximum_party_size", 4);
    valid = valid && entry->quitter_filter_percentage >= 0 && entry->quitter_filter_percentage < 101;
    entry->rematch_countdown_timer = stream->read_integer("rematch_countdown_timer", 10);
    entry->rematch_group_formation = stream->read_integer("rematch_group_formation", 2);
    entry->repeated_opponents_to_consider_for_penalty = stream->read_integer("repeated_opponents_to_consider_for_penalty", 7);
    entry->repeated_opponents_experience_threshold = stream->read_integer("repeated_opponents_experience_threshold", 4);
    entry->repeated_opponents_skill_throttle_start = stream->read_integer("repeated_opponents_skill_throttle_start", 4);
    entry->repeated_opponents_skill_throttle_stop = stream->read_integer("repeated_opponents_skill_throttle_stop", 4);
    valid = valid && entry->rematch_countdown_timer >= 0 && entry->rematch_countdown_timer < 1001;
    valid = valid && entry->rematch_group_formation >= 0 && entry->rematch_group_formation < 3;
    entry->maximum_total_matchmaking_seconds = stream->read_integer("maximum_total_matchmaking_seconds", 10);
    entry->gather_start_game_early_seconds = stream->read_integer("gather_start_game_early_seconds", 10);
    entry->gather_give_up_seconds = stream->read_integer("gather_give_up_seconds", 10);
    for (unsigned long chance_index = 0; chance_index < 16; ++chance_index) {
      entry->chance_of_gathering[chance_index] = (unsigned char)stream->read_integer("chance_of_gathering", 7);
      valid = valid && entry->chance_of_gathering[chance_index] >= 0 && entry->chance_of_gathering[chance_index] < 101;
    }
    entry->experience_points_per_win = stream->read_integer("experience_points_per_win", 2);
    entry->experience_penalty_per_drop = stream->read_integer("experience_penalty_per_drop", 2);
    for (unsigned long level_index = 0; level_index < 49; ++level_index)
      entry->minimum_mu_per_level_bits[level_index] = stream->read_integer("minimum_mu_per_level", 32);
    for (unsigned long delta_index = 0; delta_index < 50; ++delta_index)
      entry->maximum_skill_level_match_delta[delta_index] = (unsigned char)stream->read_integer("maximum_skill_level_match_delta", 6);
    entry->trueskill_sigma_multiplier = stream->read_integer("trueskill_sigma_multiplier", 32);
    entry->trueskill_beta_performance_variation = stream->read_integer("trueskill_beta_performance_variation", 32);
    entry->trueskill_tau_dynamics_factor = stream->read_integer("trueskill_tau_dynamics_factor", 32);
    entry->trueskill_adjust_tau_with_update_weight = stream->read_bool("trueskill_adjust_tau_with_update_weight");
    entry->trueskill_draw_probability = stream->read_integer("trueskill_draw_probability", 7);
    entry->trueskill_hillclimb_w0 = stream->read_integer("trueskill_hillclimb_w0", 7);
    entry->trueskill_hillclimb_w50 = stream->read_integer("trueskill_hillclimb_w50", 7);
    entry->trueskill_hillclimb_w100 = stream->read_integer("trueskill_hillclimb_w100", 7);
    entry->trueskill_hillclimb_w150 = stream->read_integer("trueskill_hillclimb_w150", 7);
    entry->skill_update_weight_s0 = stream->read_integer("skill_update_weight_s0", 7);
    entry->skill_update_weight_s10 = stream->read_integer("skill_update_weight_s10", 7);
    entry->skill_update_weight_s20 = stream->read_integer("skill_update_weight_s20", 7);
    entry->skill_update_weight_s30 = stream->read_integer("skill_update_weight_s30", 7);
    entry->skill_update_weight_s40 = stream->read_integer("skill_update_weight_s40", 7);
    entry->skill_update_weight_s50 = stream->read_integer("skill_update_weight_s50", 7);
    entry->quality_update_weight_q0 = stream->read_integer("quality_update_weight_q0", 7);
    entry->quality_update_weight_q25 = stream->read_integer("quality_update_weight_q25", 7);
    entry->quality_update_weight_q50 = stream->read_integer("quality_update_weight_q50", 7);
    entry->quality_update_weight_q75 = stream->read_integer("quality_update_weight_q75", 7);
    entry->quality_update_weight_q100 = stream->read_integer("quality_update_weight_q100", 7);
    valid = valid && entry->trueskill_draw_probability >= 0 && entry->trueskill_draw_probability < 101;
    valid = valid && entry->trueskill_hillclimb_w0 >= 0 && entry->trueskill_hillclimb_w0 < 101;
    valid = valid && entry->trueskill_hillclimb_w50 >= 0 && entry->trueskill_hillclimb_w50 < 101;
    valid = valid && entry->trueskill_hillclimb_w100 >= 0 && entry->trueskill_hillclimb_w100 < 101;
    valid = valid && entry->trueskill_hillclimb_w150 >= 0 && entry->trueskill_hillclimb_w150 < 101;
    valid = valid && entry->skill_update_weight_s0 >= 0 && entry->skill_update_weight_s0 < 101;
    valid = valid && entry->skill_update_weight_s10 >= 0 && entry->skill_update_weight_s10 < 101;
    valid = valid && entry->skill_update_weight_s20 >= 0 && entry->skill_update_weight_s20 < 101;
    valid = valid && entry->skill_update_weight_s30 >= 0 && entry->skill_update_weight_s30 < 101;
    valid = valid && entry->skill_update_weight_s40 >= 0 && entry->skill_update_weight_s40 < 101;
    valid = valid && entry->skill_update_weight_s50 >= 0 && entry->skill_update_weight_s50 < 101;
    valid = valid && entry->quality_update_weight_q0 >= 0 && entry->quality_update_weight_q0 < 101;
    valid = valid && entry->quality_update_weight_q25 >= 0 && entry->quality_update_weight_q25 < 101;
    valid = valid && entry->quality_update_weight_q50 >= 0 && entry->quality_update_weight_q50 < 101;
    valid = valid && entry->quality_update_weight_q75 >= 0 && entry->quality_update_weight_q75 < 101;
    valid = valid && entry->quality_update_weight_q100 >= 0 && entry->quality_update_weight_q100 < 101;
    if (entry->is_ffa()) {
      entry->team_configuration.team_count = stream->read_integer("team_count", 4) + 1;
      entry->team_configuration.minimum_team_size = stream->read_integer("minimum_team_size", 4) + 1;
      valid = valid && entry->team_configuration.team_count >= 2 && entry->team_configuration.team_count <= 16;
      valid = valid && entry->team_configuration.minimum_team_size >= 2 && entry->team_configuration.minimum_team_size <= 16;
    } else {
      if (entry->is_ranked()) {
        s_unranked_teams_hopper_configuration *team_configuration = &entry->team_configuration;
        team_configuration->team_count = stream->read_integer("team_count", 3) + 1;
        team_configuration->minimum_team_size = stream->read_integer("minimum_team_size", 3) + 1;
        team_configuration->maximum_team_size = stream->read_integer("maximum_team_size", 3) + 1;
        team_configuration->configuration.ranked.maximum_team_imbalance = stream->read_integer("maximum_team_imbalance", 3);
        team_configuration->configuration.ranked.big_squad_size_threshold = stream->read_integer("big_squad_size_threshold", 4) + 1;
        team_configuration->configuration.ranked.maximum_big_squad_imbalance = stream->read_integer("maximum_big_squad_imbalance", 3);
        team_configuration->configuration.ranked.enable_big_squad_mixed_skill_restrictions = stream->read_bool("enable_big_squad_mixed_skill_restrictions");
        valid = valid && team_configuration->team_count >= 2 && team_configuration->team_count <= 8;
        valid = valid && team_configuration->minimum_team_size >= 1 && team_configuration->minimum_team_size <= 8;
        valid = valid && team_configuration->maximum_team_size >= 1 && team_configuration->minimum_team_size <= 8;
        valid = valid && team_configuration->configuration.ranked.big_squad_size_threshold >= 1 &&
            team_configuration->configuration.ranked.big_squad_size_threshold <= 16;
        valid = valid && team_configuration->configuration.ranked.maximum_big_squad_imbalance >= 0 &&
            team_configuration->configuration.ranked.maximum_big_squad_imbalance <= 6;
        valid = valid && team_configuration->minimum_team_size <= team_configuration->maximum_team_size;
        valid = valid && team_configuration->team_count * team_configuration->maximum_team_size <= 16;
      } else {
        s_unranked_teams_hopper_configuration *team_configuration = &entry->team_configuration;
        team_configuration->team_count = stream->read_integer("team_count", 3) + 1;
        team_configuration->minimum_team_size = stream->read_integer("minimum_team_size", 3) + 1;
        team_configuration->maximum_team_size = stream->read_integer("maximum_team_size", 3) + 1;
        team_configuration->configuration.unranked.allow_uneven_teams = stream->read_bool("allow_uneven_teams");
        team_configuration->configuration.unranked.allow_parties_to_split = stream->read_bool("allow_parties_to_split");
        valid = valid && team_configuration->team_count >= 2 && team_configuration->team_count <= 8;
        valid = valid && team_configuration->minimum_team_size >= 1 && team_configuration->minimum_team_size <= 8;
        valid = valid && team_configuration->maximum_team_size >= 1 && team_configuration->minimum_team_size <= 8;
        valid = valid && team_configuration->minimum_team_size <= team_configuration->maximum_team_size;
        valid = valid && team_configuration->maximum_team_size * entry->team_configuration.team_count <= 16;
      }
    }
  }
  return valid;
}

// @address 0x2bb350 multiplayer_game_hopper_description_decode
extern "C" bool multiplayer_game_hopper_description_decode(c_bitstream *stream, s_game_hopper_description_table *table)
{
  table->hopper_description_count = stream->read_integer("count", 6);
  bool valid = table->hopper_description_count >= 0 && table->hopper_description_count < 64u;
  for (long index = 0; valid && index < table->hopper_description_count; ++index) {
    s_game_hopper_description_table_entry *entry = &table->hopper_descriptions[index];
    entry->hopper_identifier = (unsigned short)stream->read_integer("hopper-identifier", 16);
    entry->type = stream->read_integer("type", 1);
    stream->read_string("description", (char *)entry->hopper_description, 256);
  }
  return valid;
}

// @address 0x2bb440 multiplayer_game_set_decode
extern "C" unsigned char multiplayer_game_set_decode(c_bitstream *stream, s_game_set *game_set)
{
    long entry_count = stream->read_integer("game-count", 6);
    game_set->game_entry_count = entry_count;
    bool valid = entry_count >= 0 && (unsigned long)entry_count < 128;
    long entry_index = 0;
    if (!valid)
        return valid;
    while (valid) {
        if (entry_index >= game_set->game_entry_count)
            break;
        s_game_set_entry *entry = &game_set->entries[entry_index];
        entry->game_entry_weight = stream->read_integer("weight", 32);
        entry->minimum_player_count = stream->read_integer("minimum-player-count", 4);
        entry->skip_after_veto = stream->read_bool("skip-after-veto");
        entry->optional = stream->read_bool("optional-content");
        entry->map_id = stream->read_integer("map-id", 32);
        stream->read_string("game-variant-name", entry->game_variant_file_name, sizeof(entry->game_variant_file_name));
        stream->read_raw_data("data", &entry->game_variant_hash, 160);
        stream->read_string("map-variant-name", entry->map_variant_file_name, sizeof(entry->map_variant_file_name));
        stream->read_raw_data("data", &entry->map_variant_hash, 160);
        valid = valid && entry->minimum_player_count >= 0 && entry->minimum_player_count < 16;
        ++entry_index;
    }
    return valid;
}


// 0x57e478: returns the state of the downloaded file and, once it is complete, the parsed 'mhcf' block from it
// (parsed again only when the download changed)
#define block (&((s_http_download<21813> *)storage)->parsed)
// @address 0x2bb980 multiplayer_game_hopper_get_configuration_data
extern "C" int multiplayer_game_hopper_get_configuration_data(char *storage, void **out_data, unsigned int *out_size)
{
  int status;
  void *data;
  unsigned int size;

  size = 0;
  data = 0;
  // TU2: reads the downloader state without updating it; multiplayer_game_hopper_update updates the downloader first
  {
    const c_http_buffer_downloader *downloader = (const c_http_buffer_downloader *)storage;
    if (downloader->m_internal_status == c_http_buffer_downloader::_internal_status_succeeded ||
        downloader->m_internal_status == c_http_buffer_downloader::_internal_status_cache_submitting) {
      data = downloader->m_download_buffer;
      size = downloader->m_download_buffer_count;
    }
    status = network_http_buffer_downloader_get_public_status(downloader->m_internal_status);
  }
  if (status == multiplayer_game_hopper_download_complete && data != 0) {
    if (block->download_id != ((c_http_buffer_downloader *)storage)->m_attempt_index) {
      block->data = network_blf_buffer_reader_find_chunk((const char *)data, size, 0x6d686366, 11, _blf_file_authentication_none, (unsigned long *)&block->size);
    }
  }
  else {
    block->data = 0;
    block->size = 0;
  }
  if (out_data != 0) {
    *out_data = block->data;
  }
  if (out_size != 0) {
    *out_size = block->data != 0 ? block->size : 0;
  }
  return status;
}
#undef block

// 0x57e548: returns the state of the downloaded file and, once it is complete, the parsed 'mhdf' block from it
// (parsed again only when the download changed)
#define block (&((s_http_download<19105> *)storage)->parsed)
// @address 0x2bba60 multiplayer_game_hopper_get_description_data
extern "C" int multiplayer_game_hopper_get_description_data(char *storage, void **out_data, unsigned int *out_size)
{
  int status;
  void *data;
  unsigned int size;

  size = 0;
  data = 0;
  // TU2: reads the downloader state without updating it; multiplayer_game_hopper_update updates the downloader first
  {
    const c_http_buffer_downloader *downloader = (const c_http_buffer_downloader *)storage;
    if (downloader->m_internal_status == c_http_buffer_downloader::_internal_status_succeeded ||
        downloader->m_internal_status == c_http_buffer_downloader::_internal_status_cache_submitting) {
      data = downloader->m_download_buffer;
      size = downloader->m_download_buffer_count;
    }
    status = network_http_buffer_downloader_get_public_status(downloader->m_internal_status);
  }
  if (status == multiplayer_game_hopper_download_complete && data != 0) {
    if (block->download_id != ((c_http_buffer_downloader *)storage)->m_attempt_index) {
      block->data = network_blf_buffer_reader_find_chunk((const char *)data, size, 0x6d686466, 3, _blf_file_authentication_none, (unsigned long *)&block->size);
    }
  }
  else {
    block->data = 0;
    block->size = 0;
  }
  if (out_data != 0) {
    *out_data = block->data;
  }
  if (out_size != 0) {
    *out_size = block->data != 0 ? block->size : 0;
  }
  return status;
}
#undef block

// 0x57e618: returns the state of the downloaded file and, once it is complete, the parsed 'gset' block from it
// (parsed again only when the download changed)
#define block (&((s_http_download<17569> *)storage)->parsed)
// @address 0x2bbb40 multiplayer_game_hopper_get_game_set_data
extern "C" int multiplayer_game_hopper_get_game_set_data(char *storage, void **out_data, unsigned int *out_size)
{
  int status;
  void *data;
  unsigned int size;

  size = 0;
  data = 0;
  // TU2: reads the downloader state without updating it; multiplayer_game_hopper_update updates the downloader first
  {
    const c_http_buffer_downloader *downloader = (const c_http_buffer_downloader *)storage;
    if (downloader->m_internal_status == c_http_buffer_downloader::_internal_status_succeeded ||
        downloader->m_internal_status == c_http_buffer_downloader::_internal_status_cache_submitting) {
      data = downloader->m_download_buffer;
      size = downloader->m_download_buffer_count;
    }
    status = network_http_buffer_downloader_get_public_status(downloader->m_internal_status);
  }
  if (status == multiplayer_game_hopper_download_complete && data != 0) {
    if (block->download_id != ((c_http_buffer_downloader *)storage)->m_attempt_index) {
      block->data = network_blf_buffer_reader_find_chunk((const char *)data, size, 0x67736574, 6, _blf_file_authentication_none, (unsigned long *)&block->size);
    }
  }
  else {
    block->data = 0;
    block->size = 0;
  }
  if (out_data != 0) {
    *out_data = block->data;
  }
  if (out_size != 0) {
    *out_size = block->data != 0 ? block->size : 0;
  }
  return status;
}
#undef block

// ---------------------------------------------------------------------------
// 0x57aa80: constructs the global multiplayer-game-hopper download storage at
// 0x8315fc60 (five stored-buffer file downloaders, a zeroed hopper scratch
// block and the embedded map variant)
typedef char hopper_storage_description_valid_offset[
    (sizeof(void *) != 4 || ((offsetof(s_multiplayer_game_hopper_global_storage, m_description_valid)
    == offsetof(s_hopper_update_globals, description_valid)))) ? 1 : -1];
typedef char hopper_storage_game_set_valid_offset[
    (sizeof(void *) != 4 || ((offsetof(s_multiplayer_game_hopper_global_storage, m_game_set_valid)
    == offsetof(s_hopper_update_globals, game_set_valid)))) ? 1 : -1];
typedef char hopper_storage_game_variant_valid_offset[
    (sizeof(void *) != 4 || ((offsetof(s_multiplayer_game_hopper_global_storage, m_game_variant_valid)
    == offsetof(s_hopper_update_globals, game_variant_valid)))) ? 1 : -1];
typedef char hopper_storage_map_variant_valid_offset[
    (sizeof(void *) != 4 || ((offsetof(s_multiplayer_game_hopper_global_storage, m_map_variant_valid)
    == offsetof(s_hopper_update_globals, map_variant_valid)))) ? 1 : -1];
typedef char multiplayer_game_hopper_globals_size_check[(sizeof(void *) != 4 || ((sizeof(s_multiplayer_game_hopper_global_storage) == 0x3a788))) ? 1 : -1];

// @address 0x2b7e58 ??0s_multiplayer_game_hopper_global_storage@@QAA@XZ
s_multiplayer_game_hopper_global_storage::s_multiplayer_game_hopper_global_storage() :
  s_multiplayer_game_hopper_global_storage_base(this)
{
}

s_multiplayer_game_hopper_global_storage multiplayer_game_hopper_globals;
// @address 0x2b8fa8 multiplayer_game_hopper_compute_skill_to_rank_up
extern "C" long multiplayer_game_hopper_compute_skill_to_rank_up(long experience, long experience_penalty, long highest_skill)
{
  const s_network_configuration *configuration = &g_network_configuration;
  long next_threshold = -1;
  long experience_difference;
  long rank;
  long grade;
  multiplayer_game_hopper_compute_experience_rank(experience, 0, highest_skill, &experience_difference, &rank, &grade);
  for (long rank_index = rank + 1; rank_index < 14; ++rank_index) {
    long threshold = configuration->skill_for_rank[rank_index];
    if (threshold > highest_skill) {
      for (long step = rank_index << 2; step < (rank_index + 1) << 2; ++step) {
        long required_experience = configuration->experience_for_rank[step];
        if (required_experience != 0 && required_experience <= experience_difference) {
          next_threshold = configuration->skill_for_rank[rank_index];
          break;
        }
      }
    }
    if (next_threshold != -1)
      break;
  }
  return next_threshold;
}


static __forceinline bool multiplayer_game_hopper_status_is_guest(unsigned __int64 xuid)
{
    unsigned int account_flags = (unsigned int)(xuid >> 48);
    bool result = (account_flags & 15) == 9 && (account_flags & 192) != 0;
    return result;
}

static __forceinline void multiplayer_game_hopper_status_apply_filter(long filter, unsigned long player_mask, unsigned long *status)
{
    if (filter == 2)
        *status |= player_mask;
    else
        *status |= player_mask;
}

static __forceinline long multiplayer_game_hopper_status_content_index(long map_id, bool search = true)
{
    long result = -1;
    if (search)
    {
        for (long content_index = 0; (unsigned long)content_index < 32; content_index++)
        {
            if (g_network_configuration.map_list[content_index].map_id == map_id)
            {
                result = content_index;
                break;
            }
        }
    }
    return result;
}


// @address 0x2bb5f8
void multiplayer_game_hopper_get_players_status(const c_hopper_configuration *hopper,
    // match: 0x2bb5f8: pointer __restrict qualifier prevents alias reload
    const c_network_session_membership *session_membership, multiplayer_hopper_check *__restrict check)
{
#if !defined(_XBOX) || defined(__clang__)
    // On the console a player needed every map a playlist marks as required, and nearly every playlist marks its
    // downloadable maps that way. Here those maps are an optional extra, and a group only ever gets a game on a map
    // all of its machines have, so that rule would shut players without them out of playlists they can play on the
    // disc maps. A player is turned away only when the playlist has no game at all on a map they have (the picker
    // needs at least one game that is not marked "optional" to fill its four choices).
    unsigned long playable_content_mask = 0;
    if (multiplayer_game_hopper_game_set_load_status() == 2)
    {
        const s_game_set *game_set = &hopper_update_globals().game_set.decoded;
        for (long game_index = 0; game_index < game_set->game_entry_count; game_index++)
        {
            if (!game_set->entries[game_index].skip_after_veto)
            {
                long content_index = multiplayer_game_hopper_status_content_index(game_set->entries[game_index].map_id);
                if (content_index != -1)
                    playable_content_mask |= 1 << content_index;
            }
        }
    }
#else
    unsigned long required_content_mask = 0;
    if (multiplayer_game_hopper_game_set_load_status() == 2)
    {
        const s_game_set *game_set = &hopper_update_globals().game_set.decoded;
        for (long game_index = 0; game_index < game_set->game_entry_count; game_index++)
        {
            if (!game_set->entries[game_index].optional)
            {
                long content_index = multiplayer_game_hopper_status_content_index(game_set->entries[game_index].map_id);
                if (content_index != -1)
                    required_content_mask |= 1 << content_index;
            }
        }
    }
#endif
    memset(check, 0, sizeof(*check));
    long player_index = session_membership->get_first_player();
    if (player_index != -1)
    {
        const s_hopper_universal_configuration *configuration = (const s_hopper_universal_configuration *)hopper;
        long hopper_identifier = hopper->get_hopper_identifier();
        long hopper_regions = configuration->hopper_regions;
        long language_filter = configuration->language_filter;
        long country_code_filter = configuration->country_code_filter;
        long gamerzone_filter = configuration->gamerzone_filter;
        long minimum_skill = configuration->minimum_base_xp;
        long maximum_skill = configuration->maximum_base_xp;
        long minimum_experience = configuration->minimum_games_played;
        long maximum_experience = configuration->maximum_games_played;
        long hopper_access_bit = configuration->hopper_access_bit;
        long account_type_access = configuration->account_type_access;
        do
        {
            const s_network_session_player *player = session_membership->get_player(player_index);
            const s_network_session_peer *peer = session_membership->get_peer(player->peer_index);
            long player_mask = 1 << player_index;
            check->player_mask |= player_mask;
            if (multiplayer_game_hopper_status_is_guest(session_membership->get_player_xuid(player_index)))
                check->guest |= player_mask;
            if (!(player->player_data.client.ban_flags & 2))
                check->allowed_in_matchmaking |= player_mask;
            if (player->player_data.client.global_statistics.valid && player->player_data.client.hopper_statistics.valid &&
                player->player_data.host.global_stats_valid && player->player_data.host.hopper_stats_valid)
                check->have_stats |= player_mask;
            long peer_hopper_identifier = peer->properties.ready_hopper_identifier;
            if (peer_hopper_identifier == hopper_identifier)
                check->have_downloaded_files |= player_mask;
            if (peer_hopper_identifier == 0xffff)
                check->game_start_error = _session_game_start_error_player_missing_files;
            if (peer->properties.game_start_error != 0 && (check->game_start_error == 0 || peer->properties.game_start_error < check->game_start_error))
                check->game_start_error = peer->properties.game_start_error;
#if !defined(_XBOX) || defined(__clang__)
            if (playable_content_mask == 0 || (peer->properties.available_multiplayer_map_mask & playable_content_mask) != 0)
                check->match_required_multiplayer_maps |= player_mask;
#else
            if ((peer->properties.available_multiplayer_map_mask & required_content_mask) == required_content_mask)
                check->match_required_multiplayer_maps |= player_mask;
#endif
            if (hopper_regions == -1)
                check->match_region |= player_mask;
            else
            {
                // match: 0x2bb5f8: without it the regions compare reads r29 not r11 and two ors swap operands
                unsigned long regions = _rotl(hopper_regions, 0);
                unsigned long player_region = player->player_data.client.gamer_region;
                for (; regions; regions >>= 8)
                {
                    if ((unsigned char)regions == (unsigned char)player_region)
                    {
                        check->match_region |= player_mask;
                        break;
                    }
                }
            }
            multiplayer_game_hopper_status_apply_filter(language_filter, player_mask, &check->match_language);
            multiplayer_game_hopper_status_apply_filter(country_code_filter, player_mask, &check->match_country_code);
            multiplayer_game_hopper_status_apply_filter(gamerzone_filter, player_mask, &check->match_gamerzone);
            long skill = player->player_data.client.global_statistics.experience_base;
            if (skill >= minimum_skill)
            {
                unsigned long *skill_status = &check->match_experience_minimum;
                *skill_status |= player_mask;
            }
            if (maximum_skill == 0 || skill <= maximum_skill)
                check->match_experience_maximum |= player_mask;
            long experience = player->player_data.client.displayed_statistics.matchmade_ranked_games_played
                + player->player_data.client.displayed_statistics.matchmade_unranked_games_played;
            if (experience >= minimum_experience)
                check->match_games_played_minimum |= player_mask;
            if (maximum_experience == 0 || experience <= maximum_experience)
            {
                unsigned long *experience_status = &check->match_games_played_maximum;
                *experience_status |= player_mask;
            }
            if (hopper_access_bit == -1 || (player->player_data.client.hopper_access_flags & (1UL << hopper_access_bit)))
            {
                unsigned long *access_status = &check->match_access_bits;
                *access_status |= player_mask;
            }
            unsigned long *live_status = &check->match_live_access;
            if (account_type_access == 2)
                *live_status |= player_mask;
            else
            {
                unsigned char account_type = player->player_data.client.is_free_live_gold_account;
                if (account_type_access == 0)
                {
                    if (!account_type)
                        *live_status |= player_mask;
                }
                else if (account_type_access == 1)
                {
                    if (account_type)
                        *live_status |= player_mask;
                }
            }
            player_index = session_membership->get_next_player(player_index);
        } while (player_index != -1);
    }
}


// @address 0x2b98e0 multiplayer_game_hopper_is_hopper_visible
bool multiplayer_game_hopper_is_hopper_visible(unsigned short identifier, const void *membership)
{
    bool visible = false;
    const c_hopper_configuration *configuration = multiplayer_game_hoppers_get_hopper_configuration(identifier);
    if (configuration)
    {
        multiplayer_hopper_check check;
        multiplayer_game_hopper_get_players_status((const c_hopper_configuration *)configuration, (const c_network_session_membership *)membership, &check);
        visible = true;
        if ((check.match_region ^ check.player_mask) != 0)
            visible = false;
        if (configuration->m_configuration.hide_hopper_from_games_played_restricted_players)
        {
            if (configuration->m_configuration.require_all_party_members_meet_games_played_requirements)
            {
                if (((check.match_games_played_minimum & check.match_games_played_maximum) ^ check.player_mask) != 0)
                    visible = false;
            }
            else
            {
                if ((check.match_games_played_minimum & check.match_games_played_maximum) == 0)
                    visible = false;
            }
        }
        if (configuration->m_configuration.hide_hopper_from_xp_restricted_players)
        {
            if (configuration->m_configuration.require_all_party_members_meet_base_xp_requirements)
            {
                if (((check.match_experience_minimum & check.match_experience_maximum) ^ check.player_mask) != 0)
                    visible = false;
            }
            else
            {
                if ((check.match_experience_minimum & check.match_experience_maximum) == 0)
                    visible = false;
            }
        }
        if (configuration->m_configuration.hide_hopper_from_access_restricted_players)
        {
            if (configuration->m_configuration.require_all_party_members_meet_access_requirements)
            {
                if ((check.match_access_bits ^ check.player_mask) != 0)
                    visible = false;
            }
            else
            {
                if (check.match_access_bits == 0)
                    visible = false;
            }
        }
        if (configuration->m_configuration.hide_hopper_from_live_account_access_restricted_players)
        {
            if (configuration->m_configuration.require_all_party_members_meet_live_account_access_requirements)
            {
                if ((check.match_live_access ^ check.player_mask) != 0)
                    visible = false;
            }
            else
            {
                if (check.match_live_access == 0)
                    visible = false;
            }
        }
        if (configuration->m_configuration.hide_hopper_due_to_time_restriction)
        {
            unsigned __int64 time;
            GetSystemTimeAsFileTime(&time);
            if (configuration->m_configuration.hopper_start_time
                && configuration->m_configuration.hopper_start_time > time)
                visible = false;
            if (configuration->m_configuration.hopper_end_time
                && configuration->m_configuration.hopper_end_time < time)
                visible = false;
        }
    }
    return visible;
}


// @address 0x2b9e48 ?multiplayer_game_is_playable@@YA?AW4e_session_game_start_error@@G_N0PBVc_network_session_membership@@PAG@Z
e_session_game_start_error multiplayer_game_is_playable(unsigned short hopper_identifier, bool is_matchmaking, bool check_hopper,
    const c_network_session_membership *membership, unsigned short *out_player_error_mask)
{
    long error = 0;
    unsigned short player_error_mask = 0;
    const c_hopper_configuration *configuration = multiplayer_game_hoppers_get_hopper_configuration(hopper_identifier);
    if (check_hopper && !is_matchmaking)
    {
        if (!online_is_connected_to_live())
        {
            bool found_gold = false;
            for (long i = 0; i < 4; i++)
            {
                if (g_online_cached_users[i].silver_or_gold)
                {
                    found_gold = true;
                    break;
                }
            }
            if (found_gold)
                error = _session_game_start_error_must_connect_to_live_for_match;
        }
        if (error == 0)
        {
            bool all_signed_in = true;
            for (long i = 0; i < 4; i++)
            {
                if (g_online_cached_users[i].signed_in != 0 && g_online_cached_users[i].online_enabled == 0)
                {
                    all_signed_in = false;
                    break;
                }
            }
            if (!all_signed_in)
            {
                for (long player_index = (membership)->get_first_player(); player_index != -1;
                    player_index = (membership)->get_next_player(player_index))
                {
                    if (!membership->get_player(player_index)->player_data.client.is_online_enabled)
                        player_error_mask |= (unsigned short)(1 << player_index);
                }
                error = _session_game_start_error_must_have_online_enabled_profiles_for_match;
            }
            else
            {
                error = _session_game_start_match_error_must_be_in_live_lobby_for_match;
            }
        }
    }
    if (error == 0 && check_hopper)
        error = multiplayer_game_hopper_check_required_files(check_hopper, (0xffff - hopper_identifier) != 0);
    if (error == 0 && check_hopper && (hopper_identifier == 0xffff || configuration == NULL))
        error = _session_game_start_error_invalid_hopper;
    if (error == 0 && is_matchmaking)
    {
        for (long player_index = (membership)->get_first_player(); player_index != -1;
            player_index = (membership)->get_next_player(player_index))
        {
            if (!membership->get_player(player_index)->player_data.client.is_online_enabled)
            {
                error = _session_game_start_error_account_not_online_enabled;
                player_error_mask |= (unsigned short)(1 << player_index);
            }
        }
    }
    if (error == 0 && ((long)::network_squad_session_get_start_mode()) == 1 && get_alpha_custom_games_disabled())
        error = _session_game_start_error_custom_games_are_disabled_for_alpha;
    if (error == 0)
    {
        for (long peer_index = (membership)->get_first_peer(); peer_index != -1;
            peer_index = (membership)->get_next_peer(peer_index))
        {
            const s_network_session_peer *peer = &membership->m_shared_network_membership.peers[peer_index];
            if (peer->player_count > g_network_configuration.maximum_multiplayer_split_screen)
            {
                for (long user_index = 0; user_index < 4; user_index++)
                {
                    long user_player_index = peer->user_player_indices[user_index];
                    if (user_player_index != -1)
                        player_error_mask |= (unsigned short)(1 << user_player_index);
                }
            }
            if (player_error_mask != 0)
                error = _session_game_start_error_maximum_multiplayer_split_screen_exceeded;
        }
    }
    unsigned __int64 current_time;
    GetSystemTimeAsFileTime(&current_time);
    if (error == 0 && hopper_identifier != 0xffff)
    {
        unsigned __int64 start_time = configuration->m_configuration.hopper_start_time;
        if (start_time != 0 && start_time > current_time)
            error = _session_game_start_error_not_yet_start_time;
    }
    if (error == 0 && hopper_identifier != 0xffff)
    {
        unsigned __int64 end_time = configuration->m_configuration.hopper_end_time;
        if (end_time != 0 && end_time < current_time)
            error = _session_game_start_error_end_time_has_passed;
    }
    if (error == 0 && hopper_identifier != 0xffff)
    {
        long player_count = membership->get_player_count();
        if (player_count < ((const s_hopper_universal_configuration *)configuration)->minimum_party_size)
            error = _session_game_start_error_squad_too_small;
        else if (player_count > ((const s_hopper_universal_configuration *)configuration)->maximum_party_size)
            error = _session_game_start_error_squad_too_large;
    }
    {
        while (error == 0 && configuration != NULL)
        {
            multiplayer_hopper_check check;
            multiplayer_game_hopper_get_players_status(configuration, membership, &check);
            if ((check.have_downloaded_files ^ check.player_mask) != 0)
            {
                error = check.game_start_error;
                player_error_mask = (unsigned short)(check.player_mask & ~check.have_downloaded_files);
                break;
            }
            if ((long)check.game_start_error != 0)
            {
                error = check.game_start_error;
                break;
            }
            if ((check.match_required_multiplayer_maps ^ check.player_mask) != 0)
            {
                error = _session_game_start_error_player_missing_required_maps;
                player_error_mask = (unsigned short)(check.player_mask & ~check.match_required_multiplayer_maps);
                break;
            }
            if ((check.allowed_in_matchmaking ^ check.player_mask) != 0)
            {
                error = _session_game_start_error_player_banned_from_matchmaking;
                player_error_mask = (unsigned short)(check.player_mask & ~check.allowed_in_matchmaking);
                break;
            }
            if ((check.have_stats ^ check.player_mask) != 0)
            {
                error = _session_game_start_error_player_stats_pending;
                player_error_mask = (unsigned short)(check.player_mask & ~check.have_stats);
                break;
            }
            if (((const s_hopper_universal_configuration *)configuration)->require_all_party_members_meet_games_played_requirements)
            {
                if ((check.match_games_played_minimum ^ check.player_mask) != 0)
                {
                    error = _session_game_start_error_games_played_too_low;
                    player_error_mask = (unsigned short)(check.player_mask & ~check.match_games_played_minimum);
                    break;
                }
                if ((check.match_games_played_maximum ^ check.player_mask) != 0)
                {
                    error = _session_game_start_error_games_played_too_high;
                    player_error_mask = (unsigned short)(check.player_mask & ~check.match_games_played_maximum);
                    break;
                }
            }
            else
            {
                if (check.match_games_played_minimum == 0)
                {
                    error = _session_game_start_error_games_played_too_low;
                    player_error_mask = (unsigned short)check.player_mask;
                    break;
                }
                if (check.match_games_played_maximum == 0)
                {
                    error = _session_game_start_error_games_played_too_high;
                    player_error_mask = (unsigned short)check.player_mask;
                    break;
                }
            }
            if (((const s_hopper_universal_configuration *)configuration)->require_all_party_members_meet_base_xp_requirements)
            {
                if ((check.match_experience_minimum ^ check.player_mask) != 0)
                {
                    error = _session_game_start_error_experience_too_low;
                    player_error_mask = (unsigned short)(check.player_mask & ~check.match_experience_minimum);
                    break;
                }
                if ((check.match_experience_maximum ^ check.player_mask) != 0)
                {
                    error = _session_game_start_error_experience_too_high;
                    player_error_mask = (unsigned short)(check.player_mask & ~check.match_experience_maximum);
                    break;
                }
            }
            else
            {
                if (check.match_experience_minimum == 0)
                {
                    error = _session_game_start_error_experience_too_low;
                    player_error_mask = (unsigned short)check.player_mask;
                    break;
                }
                if (check.match_experience_maximum == 0)
                {
                    error = _session_game_start_error_experience_too_high;
                    player_error_mask = (unsigned short)check.player_mask;
                    break;
                }
            }
            if (((const s_hopper_universal_configuration *)configuration)->hopper_access_bit != -1)
            {
                if (((const s_hopper_universal_configuration *)configuration)->require_all_party_members_meet_access_requirements)
                {
                    if ((check.match_access_bits ^ check.player_mask) != 0)
                    {
                        error = _session_game_start_error_access_bit_not_set;
                        player_error_mask = (unsigned short)(check.player_mask & ~check.match_access_bits);
                        break;
                    }
                }
                else if (check.match_access_bits == 0)
                {
                    error = _session_game_start_error_access_bit_not_set;
                    player_error_mask = (unsigned short)check.player_mask;
                    break;
                }
            }
            if (((const s_hopper_universal_configuration *)configuration)->require_all_party_members_meet_live_account_access_requirements)
            {
                if ((check.match_live_access ^ check.player_mask) != 0)
                {
                    error = _session_game_start_error_unpaid_in_paid_hopper +
                        (((const s_hopper_universal_configuration *)configuration)->account_type_access != 0);
                    player_error_mask = (unsigned short)(check.player_mask & ~check.match_live_access);
                    break;
                }
            }
            else if (check.match_live_access == 0)
            {
                error = _session_game_start_error_unpaid_in_paid_hopper +
                    (((const s_hopper_universal_configuration *)configuration)->account_type_access != 0);
                player_error_mask = check.player_mask;
                break;
            }
            if ((check.match_region ^ check.player_mask) != 0)
            {
                error = _session_game_start_error_player_not_in_required_region;
                player_error_mask = (unsigned short)(check.player_mask & ~check.match_region);
                break;
            }
            if (!((const s_hopper_universal_configuration *)configuration)->guests_allowed && check.guest != 0)
            {
                error = _session_game_start_error_guest_player_when_not_allowed;
                player_error_mask = (unsigned short)check.guest;
                break;
            }
            configuration = NULL;
        }
    }
    if (out_player_error_mask != NULL)
        *out_player_error_mask = player_error_mask;
    return (e_session_game_start_error)error;
}


extern "C" {
// @address 0x11fd834 g_hopper_last_manifest_version
long g_hopper_last_manifest_version;
}
// @rdata 0x820459c8..0x820459e4
static const char k_hopper_configuration_url_format[] = "matchmaking_hopper_%03u.bin";
// @rdata-end


typedef char hopper_chk_configuration_downloader[(sizeof(void *) != 4 || (offsetof(s_hopper_update_globals, configuration_downloader) == 0x0010)) ? 1 : -1];
typedef char hopper_chk_configuration_downloader_m_retry_count[
    (sizeof(void *) != 4 || (((unsigned long)&((s_hopper_update_globals *)0)->configuration_downloader.m_attempt_index == 0x069c) )) ? 1 : -1];
typedef char hopper_chk_description_downloader[(sizeof(void *) != 4 || (offsetof(s_hopper_update_globals, description_downloader) == 0x5bec)) ? 1 : -1];
typedef char hopper_chk_description_downloader_m_retry_count[
    (sizeof(void *) != 4 || (((unsigned long)&((s_hopper_update_globals *)0)->description_downloader.m_attempt_index == 0x6278) )) ? 1 : -1];
typedef char hopper_chk_game_set_downloader[(sizeof(void *) != 4 || (offsetof(s_hopper_update_globals, game_set_downloader) == 0xad34)) ? 1 : -1];
typedef char hopper_chk_game_set_downloader_m_retry_count[
    (sizeof(void *) != 4 || (((unsigned long)&((s_hopper_update_globals *)0)->game_set_downloader.m_attempt_index == 0xb3c0) )) ? 1 : -1];
typedef char hopper_chk_game_set_parsed_download_id[
    (sizeof(void *) != 4 || (offsetof(s_hopper_update_globals, game_set_parsed_download_id) == 0xf868)) ? 1 : -1];
typedef char hopper_chk_game_variant_downloader[(sizeof(void *) != 4 || (offsetof(s_hopper_update_globals, game_variant_downloader) == 0xf878)) ? 1 : -1];
typedef char hopper_chk_game_variant_downloader_m_internal_status[
    (sizeof(void *) != 4 || (((unsigned long)&((s_hopper_update_globals *)0)->game_variant_downloader.m_internal_status == 0xfee0) )) ? 1 : -1];
typedef char hopper_chk_map_variant_downloader[(sizeof(void *) != 4 || (offsetof(s_hopper_update_globals, map_variant_downloader) == 0x10a1c)) ? 1 : -1];
typedef char hopper_chk_map_variant_downloader_m_internal_status[
    (sizeof(void *) != 4 || (((unsigned long)&((s_hopper_update_globals *)0)->map_variant_downloader.m_internal_status == 0x11084) )) ? 1 : -1];
typedef char hopper_chk_game_variant[(sizeof(void *) != 4 || (offsetof(s_hopper_update_globals, game_variant) == 0x1f9e8)) ? 1 : -1];
typedef char hopper_chk_map_variant[(sizeof(void *) != 4 || (offsetof(s_hopper_update_globals, map_variant) == 0x1fc50)) ? 1 : -1];
typedef char hopper_chk_configuration[(sizeof(void *) != 4 || (offsetof(s_hopper_update_globals, configuration) == 0x2dce0)) ? 1 : -1];
typedef char hopper_chk_description[(sizeof(void *) != 4 || (offsetof(s_hopper_update_globals, description) == 0x32978)) ? 1 : -1];
typedef char hopper_chk_game_set[(sizeof(void *) != 4 || (offsetof(s_hopper_update_globals, game_set) == 0x36b7c)) ? 1 : -1];


static __forceinline const s_network_http_request_hash *hopper_configuration_get_game_set_hash(const c_hopper_configuration *configuration)
{
    return &configuration->m_configuration.game_set_hash;
}


static __forceinline bool multiplayer_game_hopper_unpack_hopper_description(const void *buffer, long buffer_size, s_game_hopper_description_table *description)
{
    bool success = buffer != 0;
    if (success)
    {
        c_bitstream stream;
        bitstream_initialize(&stream, (const unsigned char *)buffer, buffer_size);
        stream.reset(3);
        success = multiplayer_game_hopper_description_decode(&stream, description);
    }
    return success;
}

static __forceinline unsigned char multiplayer_game_hopper_unpack_game_set(const void *buffer, long buffer_size, s_hopper_game_set_table *game_set)
{
    unsigned char success = buffer != 0;
    if (success)
    {
        c_bitstream stream;
        bitstream_initialize(&stream, (const unsigned char *)buffer, buffer_size);
        stream.reset(3);
        success = multiplayer_game_set_decode(&stream, &game_set->decoded);
    }
    return success;
}

static __forceinline bool multiplayer_game_hopper_unpack_game_variant(const void *buffer, long buffer_size, c_game_variant *game_variant)
{
    bool success = buffer != 0;
    if (success)
    {
        c_bitstream stream;
        bitstream_initialize(&stream, (const unsigned char *)buffer, buffer_size);
        stream.reset(3);
#if !defined(_XBOX) || defined(__clang__)
        success = game_variant_decode(game_variant, &stream);
#else
        game_variant_decode(game_variant, &stream);
#endif
        stream.finish_reading();
    }
    return success;
}

static __forceinline bool multiplayer_game_hopper_unpack_map_variant(const void *buffer, long buffer_size, c_map_variant *map_variant)
{
    bool success = buffer != 0;
    if (success)
    {
        c_bitstream stream;
        bitstream_initialize(&stream, (const unsigned char *)buffer, buffer_size);
        stream.reset(3);
        map_variant->create_default(_map_id_none);
        map_variant_decode(map_variant, &stream);
    }
    return success;
}

// @address 0xa2a30 multiplayer_game_hopper_update
extern "C" void multiplayer_game_hopper_update(void)
{
    s_hopper_update_globals &globals = hopper_update_globals();

    bool changed = false;
    if (g_hopper_last_manifest_version != g_online_url_hopper_directory_key)
    {
        g_hopper_last_manifest_version = g_online_url_hopper_directory_key;
        changed = true;
    }
    if (changed)
    {
        s_hopper_url_local url;
        online_url_set_base_path(&url);
        url.name.append_print(k_hopper_configuration_url_format, 11);
        url.fourth = 0;
        url.second = 1;
        http_buffer_downloader_set_url(&globals.configuration_downloader, (const s_network_http_buffer_url *)&url);

        online_url_set_base_path(&url);
        e_language language = g_current_language;
        if (language == -1)
        {
            language = get_e_language_from_xbox_language(XTLGetLanguage());
            g_current_language = language;
        }
        url.name.append_print("%s/matchmaking_hopper_descriptions_%03u.bin", get_language_suffix((e_language)language, false), 3);
        url.fourth = 0;
        url.second = 2;
        http_buffer_downloader_set_url(&globals.description_downloader, (const s_network_http_buffer_url *)&url);

        globals.game_set_valid = false;
        globals.game_set_failed = false;
        globals.game_set_downloader.reset();
        globals.game_set_parsed_download_id = globals.game_set_downloader.m_attempt_index;
        if (globals.current_configuration != 0)
        {
            multiplayer_game_hopper_initialize_game_set_request(&url, globals.current_configuration->get_hopper_identifier());
            http_buffer_downloader_set_url(&globals.game_set_downloader, (const s_network_http_buffer_url *)&url);
            globals.game_set_downloader.set_hash(hopper_configuration_get_game_set_hash(globals.current_configuration));
        }
        else
        {
            url.name.m_string[0] = 0;
            http_buffer_downloader_set_url(&globals.game_set_downloader, (const s_network_http_buffer_url *)&url);
            globals.game_set_downloader.clear_hash();
        }
    }

    globals.configuration_downloader.get_data();
    globals.description_downloader.get_data();
    globals.game_set_downloader.get_data();
    globals.game_variant_downloader.get_data();
    globals.map_variant_downloader.get_data();

    void *buffer;
    unsigned long buffer_size;

    long configuration_download_id = globals.configuration_downloader.m_attempt_index;
    if (globals.configuration_download_id != configuration_download_id && network_life_cycle_can_download_files())
    {
        globals.configuration_downloader.get_data();
        long status = multiplayer_game_hopper_get_configuration_data((char *)&globals.configuration_downloader, &buffer, (unsigned int *)&buffer_size);
        if (status == 2)
        {
            const unsigned char *hopper_buffer = (const unsigned char *)buffer;
            bool unpacked = hopper_buffer != 0;
            unsigned short active_hopper = 0xffff;
            if (globals.current_configuration != 0)
            {
                active_hopper = globals.current_configuration->get_hopper_identifier();
            }
            if (unpacked)
            {
                c_bitstream stream;
                bitstream_initialize(&stream, hopper_buffer, buffer_size);
                stream.reset(3);
                unpacked = multiplayer_game_hopper_decode(&stream, &globals.configuration);
            }
            if (unpacked)
            {
                multiplayer_game_hopper_set_active_hopper_and_request_game_set(active_hopper, false, 0);
                globals.configuration_valid = true;
                globals.configuration_failed = false;
            }
            else
            {
                globals.configuration_valid = false;
                globals.configuration_failed = true;
            }
            globals.configuration_download_id = configuration_download_id;
        }
        else if (status != 1)
        {
            globals.configuration_failed = true;
            globals.configuration_download_id = configuration_download_id;
        }
    }

    long description_download_id = globals.description_downloader.m_attempt_index;
    if (globals.description_download_id != description_download_id && network_life_cycle_can_download_files())
    {
        globals.description_downloader.get_data();
        long status = multiplayer_game_hopper_get_description_data((char *)&globals.description_downloader, &buffer, (unsigned int *)&buffer_size);
        if (status == 2)
        {
            if (multiplayer_game_hopper_unpack_hopper_description(buffer, buffer_size, &globals.description))
            {
                globals.description_valid = true;
                globals.description_failed = false;
            }
            else
            {
                globals.description_valid = false;
                globals.description_failed = true;
            }
            globals.description_download_id = description_download_id;
        }
        else if (status != 1)
        {
            globals.description_failed = true;
            globals.description_download_id = description_download_id;
        }
    }

    long game_set_download_id = globals.game_set_downloader.m_attempt_index;
    if (globals.game_set_download_id != game_set_download_id && network_life_cycle_can_download_files())
    {
        globals.game_set_downloader.get_data();
        long status = multiplayer_game_hopper_get_game_set_data((char *)&globals.game_set_downloader, &buffer, (unsigned int *)&buffer_size);
        if (status == 2)
        {
            if (multiplayer_game_hopper_unpack_game_set(buffer, buffer_size, &globals.game_set))
            {
                globals.game_set_valid = true;
                globals.game_set_failed = false;
            }
            else
            {
                globals.game_set_valid = false;
                globals.game_set_failed = true;
            }
            globals.game_set_download_id = game_set_download_id;
        }
        else if (status != 1)
        {
            globals.game_set_valid = false;
            globals.game_set_failed = true;
            globals.game_set_download_id = game_set_download_id;
        }
    }

    globals.game_variant_downloader.get_data();
    long game_variant_status = network_http_buffer_downloader_get_game_variant(&globals.game_variant_downloader, &buffer, &buffer_size);
    if (game_variant_status == 2)
    {
        if (globals.game_variant_downloader.m_internal_status != 4)
        {
            if (multiplayer_game_hopper_unpack_game_variant(buffer, buffer_size, &globals.game_variant))
            {
                globals.game_variant_valid = true;
                globals.game_variant_failed = false;
            }
            else
            {
                globals.game_variant_valid = false;
                globals.game_variant_failed = true;
            }
            http_buffer_downloader_set_url(&globals.game_variant_downloader, &s_hopper_http_url());
            globals.game_variant_downloader.clear_hash();
        }
    }
    else if (game_variant_status != 1 && globals.game_variant_downloader.m_internal_status != 4)
    {
        globals.game_variant_failed = true;
        http_buffer_downloader_set_url(&globals.game_variant_downloader, &s_hopper_http_url());
        globals.game_variant_downloader.clear_hash();
    }

    globals.map_variant_downloader.get_data();
    long map_variant_status = network_http_buffer_downloader_get_map_variant(&globals.map_variant_downloader, &buffer, &buffer_size);
    if (map_variant_status == 2)
    {
        if (globals.map_variant_downloader.m_internal_status != 4)
        {
            if (multiplayer_game_hopper_unpack_map_variant(buffer, buffer_size, &globals.map_variant))
            {
                globals.map_variant_valid = true;
                globals.map_variant_failed = false;
            }
            else
            {
                globals.map_variant_valid = false;
                globals.map_variant_failed = true;
            }
            http_buffer_downloader_set_url(&globals.map_variant_downloader, &s_hopper_http_url());
            globals.map_variant_downloader.clear_hash();
        }
    }
    else if (map_variant_status != 1 && globals.map_variant_downloader.m_internal_status != 4)
    {
        globals.map_variant_failed = true;
        http_buffer_downloader_set_url(&globals.map_variant_downloader, &s_hopper_http_url());
        globals.map_variant_downloader.clear_hash();
    }
}


extern "C"
{

}
struct s_network_leaderboard_globals;

static __forceinline e_hopper_load_status multiplayer_game_hopper_manifest_file_load_status(const s_multiplayer_game_hopper_manifest_file *manifest)
{
    e_hopper_load_status status = _hopper_load_status_loading;
    if (manifest->data)
        status = _hopper_load_status_loaded;
    else if (manifest->failed)
        status = _hopper_load_status_failed;
    return status;
}

static __forceinline e_hopper_load_status multiplayer_game_hopper_manifest_get_load_status()
{
    e_hopper_load_status result = _hopper_load_status_none;
    const s_multiplayer_game_hopper_manifest_file *manifest = network_storage_manifest_get();
    if (manifest)
        result = multiplayer_game_hopper_manifest_file_load_status(manifest);
    return result;
}


static __forceinline e_hopper_load_status multiplayer_game_hopper_user_file_loaded_for_controller(e_controller_index controller_index)
{
    const s_network_banhammer_controller_data *controller = &g_network_banhammer_globals.controller_data[controller_index];
    long status = 0;
    if (controller->flags & 1)
    {
        bool loaded = true;
        loaded = loaded && ((controller->flags >> 4) & 1);
        if (!loaded)
        {
            if (g_network_banhammer_globals.flags & 2)
                status = 3;
            else
                status = 1;
        }
        else
        {
            status = 2;
            g_network_banhammer_globals.flags &= ~2;
        }
    }
    return (e_hopper_load_status)status;
}

// @address 0x2b9a90 multiplayer_game_hopper_check_required_files
extern "C" e_session_game_start_error multiplayer_game_hopper_check_required_files(bool check_hopper, bool hopper_valid)
{
    long error = _session_game_start_error_none;
    long failure = _session_game_start_error_none;

    e_hopper_load_status manifest_status = multiplayer_game_hopper_manifest_get_load_status();
    if (!error && manifest_status == _hopper_load_status_loading)
        error = _session_game_start_error_network_configuration_pending;
    else if (!failure && manifest_status == _hopper_load_status_failed)
        failure = _session_game_start_error_network_configuration_unavailable;

    long configuration_status = 0;
    if (g_network_configuration_state.download_failed)
        configuration_status = 1;
    else if (g_network_configuration_state.downloaded_data_valid)
        configuration_status = 2;
    if (!error && configuration_status == 0)
        error = _session_game_start_error_network_configuration_pending;
    else if (!failure && configuration_status == 1)
        failure = _session_game_start_error_network_configuration_unavailable;

    long signatures_status = 1;
    if (g_network_banhammer_globals.map_signatures.map_file_manifest_failed)
        signatures_status = 3;
    else if (g_network_banhammer_globals.map_signatures.valid)
        signatures_status = 2;
    if (!error && signatures_status == 1)
        error = _session_game_start_error_banhammer_pending;
    else if (!failure && signatures_status == 3)
        failure = _session_game_start_error_banhammer_unavailable;

    long banhammer_status = 2;
    long banhammer_count = 0;
    for (e_controller_index controller_index = _controller0; controller_index != k_no_controller;
        controller_index = next_controller(controller_index))
    {
        if (multiplayer_game_hopper_history_controller_valid(controller_index))
        {
            e_hopper_load_status load_status = network_banhammer_loaded_for_controller(controller_index, 0);
            if (load_status == _hopper_load_status_failed)
            {
                banhammer_status = 3;
                break;
            }
            if (load_status == _hopper_load_status_loading)
                banhammer_status = 1;
            banhammer_count++;
        }
    }
    if (banhammer_status == 2 && banhammer_count == 0)
        banhammer_status = 3;
    if (!error && banhammer_status == 1)
        error = _session_game_start_error_banhammer_pending;
    else if (!failure && banhammer_status == 3)
        failure = _session_game_start_error_banhammer_unavailable;

    if (check_hopper)
    {
        long hopper_status = multiplayer_game_hopper_catalog_load_status();
        if (!error && hopper_status == 1)
            error = _session_game_start_error_master_hopper_file_pending;
        else if (!failure && hopper_status == 3)
            failure = _session_game_start_error_master_hopper_file_unavailable;

        if (hopper_valid)
        {
            long composition_status = multiplayer_game_hopper_game_set_load_status();
            if (!error && composition_status == 1)
                error = _session_game_start_error_hopper_specific_file_pending;
            else if (!failure && composition_status == 3)
                failure = _session_game_start_error_hopper_specific_file_unavailable;

            long leaderboard_status = 2;
            for (long user_index = 0; user_index < 4; user_index++)
            {
                const s_leaderboard_user *user =
                    &network_leaderboard_globals.query_user_stats[user_index];
                if (user->valid)
                {
                    if (user->failure_count > 0)
                    {
                        leaderboard_status = 3;
                        break;
                    }
                    if (user->state != 3 && user->state != 4 && user->state != 5)
                        leaderboard_status = 1;
                }
            }
            if (!error && leaderboard_status == 1)
                error = _session_game_start_error_player_stats_pending;
            else if (!failure && leaderboard_status == 3)
                failure = _session_game_start_error_player_stats_unavailable;

            long user_file_status = 2;
            long user_file_count = 0;
            for (e_controller_index controller_index = _controller0; controller_index != k_no_controller;
                controller_index = next_controller(controller_index))
            {
                if (multiplayer_game_hopper_history_controller_valid(controller_index))
                {
                    e_hopper_load_status load_status = multiplayer_game_hopper_user_file_loaded_for_controller(controller_index);
                    if (load_status == _hopper_load_status_failed)
                    {
                        user_file_status = 3;
                        break;
                    }
                    if (load_status == _hopper_load_status_loading)
                        user_file_status = 1;
                    user_file_count++;
                }
            }
            if (user_file_status == 2 && user_file_count == 0)
                user_file_status = 3;
            if (!error && user_file_status == 1)
                error = _session_game_start_error_banhammer_pending;
            else if (!failure && user_file_status == 3)
                failure = _session_game_start_error_banhammer_unavailable;
        }
    }

    return (e_session_game_start_error)(failure ? failure : error);
}
