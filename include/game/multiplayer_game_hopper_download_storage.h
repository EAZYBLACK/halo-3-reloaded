#ifndef GAME_MULTIPLAYER_GAME_HOPPER_DOWNLOAD_STORAGE_H
#define GAME_MULTIPLAYER_GAME_HOPPER_DOWNLOAD_STORAGE_H

#include <stddef.h>
#include "interface/utf8_types.h"
#include "game/game_variant.h"
#include "game/map_variant.h"
#include "networking/logic/storage/network_http_buffer_downloader.h"

struct s_game_hopper_custom_category
{
  unsigned short category_identifier;
  unsigned short category_image;
  utf8 name[32];
};

struct s_unranked_teams_hopper_configuration
{
  long team_count;
  long minimum_team_size;
  long maximum_team_size;
  union
  {
    struct
    {
      long maximum_team_imbalance;
      long big_squad_size_threshold;
      long maximum_big_squad_imbalance;
      bool enable_big_squad_mixed_skill_restrictions;
    } ranked;
    struct
    {
      bool allow_uneven_teams;
      bool allow_parties_to_split;
      char spare_after_allow_parties_to_split[18];
    } unranked;
  } configuration;
};

// values of s_hopper_universal_configuration::rematch_group_formation
enum e_rematch_group_formation
{
    _rematch_group_disabled = 0,
    _rematch_group_teammates_only,
    _rematch_group_all_teams,
    k_rematch_group_count
};

// values of s_hopper_universal_configuration::language_filter, s_hopper_universal_configuration::country_code_filter, s_hopper_universal_configuration::gamerzone_filter
enum e_hopper_configuration_setting
{
    _hopper_configuration_disabled = 0,
    _hopper_configuration_optional,
    _hopper_configuration_required,
    k_hopper_configuration_count
};

// values of s_hopper_universal_configuration::stats_write
enum e_hopper_stats_write
{
    _hopper_stats_write_none = 0,
    _hopper_stats_write_all,
    _hopper_stats_write_game_only,
    k_hopper_stats_write_count
};

// values of s_hopper_universal_configuration::pre_match_voice_configuration, s_hopper_universal_configuration::in_match_voice_configuration, s_hopper_universal_configuration::post_match_voice_configuration
enum e_hopper_voice_configuration
{
    _hopper_voice_configuration_default = 0,
    _hopper_voice_configuration_all,
    _hopper_voice_configuration_team_only,
    _hopper_voice_configuration_none,
    k_hopper_voice_configuration_count
};

// values of s_hopper_universal_configuration::account_type_access
enum e_live_account_access
{
    _live_account_access_paid_only = 0,
    _live_account_access_unpaid_only,
    _live_account_access_both,
    k_live_account_access_count
};

// values of s_hopper_universal_configuration::hopper_type
enum e_hopper_type
{
    _hopper_type_unranked_ffa = 0,
    _hopper_type_ranked_ffa,
    _hopper_type_unranked_teams,
    _hopper_type_ranked_teams,
    k_hopper_type_count
};

struct s_hopper_universal_configuration
{
  utf8 name[32];
  s_network_http_request_hash game_set_hash;
  unsigned short hopper_identifier;
  long hopper_category;
  long hopper_type;
  long image_index;
  long xlast_index;
  unsigned char rich_presence_context_id;
  unsigned __int64 hopper_start_time;
  unsigned __int64 hopper_end_time;
  long hopper_regions;
  long minimum_base_xp;
  long maximum_base_xp;
  long minimum_games_played;
  long maximum_games_played;
  long minimum_party_size;
  long maximum_party_size;
  long hopper_access_bit;
  long account_type_access;
  bool require_all_party_members_meet_games_played_requirements;
  bool require_all_party_members_meet_base_xp_requirements;
  bool require_all_party_members_meet_access_requirements;
  bool require_all_party_members_meet_live_account_access_requirements;
  bool hide_hopper_from_games_played_restricted_players;
  bool hide_hopper_from_xp_restricted_players;
  bool hide_hopper_from_access_restricted_players;
  bool hide_hopper_from_live_account_access_restricted_players;
  bool hide_hopper_due_to_time_restriction;
  bool requires_all_downloadable_maps;
  bool veto_enabled;
  bool guests_allowed;
  bool require_hosts_on_multiple_teams;
  long stats_write;
  long language_filter;
  long country_code_filter;
  long gamerzone_filter;
  long quitter_filter_percentage;
  long quitter_filter_maximum_party_size;
  long rematch_countdown_timer;
  long rematch_group_formation;
  long repeated_opponents_to_consider_for_penalty;
  long repeated_opponents_experience_threshold;
  long repeated_opponents_skill_throttle_start;
  long repeated_opponents_skill_throttle_stop;
  long maximum_total_matchmaking_seconds;
  long gather_start_game_early_seconds;
  long gather_give_up_seconds;
  unsigned char chance_of_gathering[16];
  long experience_points_per_win;
  long experience_penalty_per_drop;
  union { long minimum_mu_per_level_bits[49]; float minimum_mu_per_level[49]; };
  unsigned char maximum_skill_level_match_delta[50];
  union { long trueskill_sigma_multiplier; float runtime_sigma_multiplier; };
  union { long trueskill_beta_performance_variation; float runtime_beta_performance_variation; };
  union { long trueskill_tau_dynamics_factor; float runtime_tau_dynamics_factor; };
  bool trueskill_adjust_tau_with_update_weight;
  long trueskill_draw_probability;
  long trueskill_hillclimb_w0;
  long trueskill_hillclimb_w50;
  long trueskill_hillclimb_w100;
  long trueskill_hillclimb_w150;
  long skill_update_weight_s0;
  long skill_update_weight_s10;
  long skill_update_weight_s20;
  long skill_update_weight_s30;
  long skill_update_weight_s40;
  long skill_update_weight_s50;
  long quality_update_weight_q0;
  long quality_update_weight_q25;
  long quality_update_weight_q50;
  long quality_update_weight_q75;
  long quality_update_weight_q100;
  long pre_match_voice_configuration;
  long in_match_voice_configuration;
  long post_match_voice_configuration;
  bool restrict_open_channel;
  s_unranked_teams_hopper_configuration team_configuration;
  __forceinline bool is_ffa() const { return hopper_type == _hopper_type_unranked_ffa || hopper_type == _hopper_type_ranked_ffa; }
  __forceinline bool is_ranked() const { return hopper_type == _hopper_type_ranked_ffa || hopper_type == _hopper_type_ranked_teams; }
};

// March multiplayer_game_hopper.obj passes table entries straight to
// c_hopper_configuration methods, so the table holds configurations, not bare entries.
class c_hopper_configuration {
public:
  s_hopper_universal_configuration m_universal;
  long get_minimum_player_count() const
  {
    int result = 0;
    switch (m_universal.hopper_type) {
    case _hopper_type_unranked_ffa:
    case _hopper_type_ranked_ffa:
      result = m_universal.team_configuration.team_count;
      break;
    case _hopper_type_unranked_teams:
    case _hopper_type_ranked_teams:
      result = m_universal.team_configuration.minimum_team_size * m_universal.team_configuration.team_count;
      break;
    }
    if (result >= 16)
      result = 16;
    return result;
  }
  long get_maximum_player_count() const;
  __forceinline const s_hopper_universal_configuration *get_hopper_configuration() const { return &m_universal; }
  __forceinline float get_trueskill_beta_performance_variation() const
  {
      return m_universal.runtime_beta_performance_variation;
  }
  __forceinline float get_trueskill_sigma_multiplier() const { return m_universal.runtime_sigma_multiplier; }
  __forceinline unsigned short get_hopper_identifier() const { return m_universal.hopper_identifier; }
  __forceinline long get_trueskill_hillclimb_w0() const { return m_universal.trueskill_hillclimb_w0; }
  __forceinline long get_trueskill_hillclimb_w50() const { return m_universal.trueskill_hillclimb_w50; }
  __forceinline long get_trueskill_hillclimb_w100() const { return m_universal.trueskill_hillclimb_w100; }
  __forceinline long get_trueskill_hillclimb_w150() const { return m_universal.trueskill_hillclimb_w150; }
  __forceinline long get_skill_update_weight_s0() const { return m_universal.skill_update_weight_s0; }
  __forceinline long get_skill_update_weight_s10() const { return m_universal.skill_update_weight_s10; }
  __forceinline long get_skill_update_weight_s20() const { return m_universal.skill_update_weight_s20; }
  __forceinline long get_skill_update_weight_s30() const { return m_universal.skill_update_weight_s30; }
  __forceinline long get_skill_update_weight_s40() const { return m_universal.skill_update_weight_s40; }
  __forceinline long get_skill_update_weight_s50() const { return m_universal.skill_update_weight_s50; }
  __forceinline long get_game_quality_update_weight_q0() const { return m_universal.quality_update_weight_q0; }
  __forceinline long get_game_quality_update_weight_q25() const { return m_universal.quality_update_weight_q25; }
  __forceinline long get_game_quality_update_weight_q50() const { return m_universal.quality_update_weight_q50; }
  __forceinline long get_game_quality_update_weight_q75() const { return m_universal.quality_update_weight_q75; }
  __forceinline long get_game_quality_update_weight_q100() const { return m_universal.quality_update_weight_q100; }
  __forceinline long get_hopper_type() const { return m_universal.hopper_type; }
  __forceinline long get_maximum_skill_level_match_delta(long skill_level) const
  {
    return m_universal.maximum_skill_level_match_delta[skill_level - 1 < 0 ? 0 : skill_level - 1];
  }
  __forceinline long get_minimum_party_size() const { return m_universal.minimum_party_size; }
  __forceinline long get_maximum_party_size() const { return m_universal.maximum_party_size; }
  __forceinline long get_gather_start_game_early_seconds() const { return m_universal.gather_start_game_early_seconds; }
  __forceinline long get_gather_give_up_seconds() const { return m_universal.gather_give_up_seconds; }
  __forceinline long get_hopper_category() const { return m_universal.hopper_category; }
  __forceinline long get_image_index() const { return m_universal.image_index; }
  __forceinline long get_xlast_index() const { return m_universal.xlast_index; }
  __forceinline unsigned char get_rich_presence_context_id() const { return m_universal.rich_presence_context_id; }
  __forceinline long get_rematch_countdown_timer() const { return m_universal.rematch_countdown_timer; }
  __forceinline long get_rematch_group_formation() const { return m_universal.rematch_group_formation; }
  __forceinline long get_repeated_opponents_to_consider_for_penalty() const { return m_universal.repeated_opponents_to_consider_for_penalty; }
  __forceinline long get_repeated_opponents_experience_threshold() const { return m_universal.repeated_opponents_experience_threshold; }
  __forceinline long get_repeated_opponents_skill_throttle_start() const { return m_universal.repeated_opponents_skill_throttle_start; }
  __forceinline long get_repeated_opponents_skill_throttle_stop() const { return m_universal.repeated_opponents_skill_throttle_stop; }
  __forceinline long get_experience_points_per_win() const { return m_universal.experience_points_per_win; }
  __forceinline long get_experience_penalty_per_drop() const { return m_universal.experience_penalty_per_drop; }
  __forceinline long get_trueskill_draw_probability() const { return m_universal.trueskill_draw_probability; }
  __forceinline const char *get_name() const { return (const char *)m_universal.name; }
  __forceinline const utf8 *get_hopper_name() const { return m_universal.name; }
  __forceinline bool is_ranked() const { return m_universal.hopper_type == _hopper_type_ranked_ffa || m_universal.hopper_type == _hopper_type_ranked_teams; }
  __forceinline bool is_team_based() const { return m_universal.hopper_type == _hopper_type_unranked_teams || m_universal.hopper_type == _hopper_type_ranked_teams; }
  __forceinline bool is_veto_enabled() const { return m_universal.veto_enabled; }
  __forceinline bool require_hosts_on_multiple_teams() const { return m_universal.require_hosts_on_multiple_teams; }
  __forceinline float get_scaled_trueskill_beta_performance_variation() const { return m_universal.runtime_beta_performance_variation / 8.3333f; }
  __forceinline float get_scaled_trueskill_tau_dynamics_factor() const { return m_universal.runtime_tau_dynamics_factor / 8.3333f; }
  long get_maximum_team_imbalance() const;
  long get_team_count() const;
  long get_maximum_team_size() const;
  long get_big_squad_size_threshold() const;
};
typedef char hopper_configuration_wrapper_size[(sizeof(c_hopper_configuration) == 0x260) ? 1 : -1];

struct s_game_hopper_description_table_entry
{
  unsigned short hopper_identifier;
  long type;
  utf8 hopper_description[256];
};

struct s_game_hopper_description_table { long hopper_description_count; s_game_hopper_description_table_entry hopper_descriptions[64]; };

struct s_hopper_configuration_table
{
  long hopper_configuration_count;
  long hopper_category_count;
  s_game_hopper_custom_category hopper_category[4];
  c_hopper_configuration hopper_configurations[32];
};

struct s_game_set_entry {
  long game_entry_weight;
  long minimum_player_count;
  bool skip_after_veto;
  unsigned char optional;
  long map_id;
  char game_variant_file_name[32];
  s_network_http_request_hash game_variant_hash;
  char map_variant_file_name[32];
  s_network_http_request_hash map_variant_hash;
};
struct s_game_set { long game_entry_count; s_game_set_entry entries[128]; };
typedef char hopper_game_entry_size_check[(sizeof(s_game_set_entry) == 120) ? 1 : -1];
typedef char hopper_game_set_size_check[(sizeof(s_game_set) == 0x3c04) ? 1 : -1];

typedef char hopper_description_size_check[(sizeof(s_game_hopper_description_table_entry) == 0x108) ? 1 : -1];
typedef char hopper_description_table_size_check[(sizeof(s_game_hopper_description_table) == 0x4204) ? 1 : -1];
typedef char hopper_configuration_entry_size_check[(sizeof(s_hopper_universal_configuration) == 0x260) ? 1 : -1];
#endif
