#ifndef INTERFACE_CHUD_CHUD_UPDATE_USER_DATA_TYPES_H
#define INTERFACE_CHUD_CHUD_UPDATE_USER_DATA_TYPES_H

#include "interface/chud/chud.h"
#include "interface/chud/chud_definitions.h"
#include "interface/chud/chud_user_data_types.h"
#include "game/player_configuration.h"
#include "game/game_engine_interface_state_types.h"
#include "math/real_math_types.h"
#include <stddef.h>

struct s_aim_assist_targeting_result;

struct s_saved_film_hud_interface_state
{
    float duration_in_seconds;
    float marker_position_in_seconds;
    long number_of_chapters_available;
    float buffered_theta;
    float current_position_theta;
    float recording_start_theta;
    bool recording;
    float chapter_mark_theta[10];
};

struct s_chud_definition_weapon_state
{
    unsigned short weapon_flags;
    unsigned short armed_state;
    unsigned short crosshair_state;
    unsigned short misc_state;
    unsigned short flash_flags;
    float heat;
    float age;
    float battery;
    float barrel_spin;
    float overheating;
    float charge;
    float primary_clip_remaining;
    float primary_clip_max;
    float primary_total_remaining;
    float primary_total_max;
    unsigned char reloading;
    unsigned char fired;
    unsigned char lock_available;
    unsigned char locking;
    unsigned char locked;
    float locking_theta;
    real_point3d lock_point;
};
typedef char chud_weapon_state_size[(sizeof(s_chud_definition_weapon_state) == 0x4c) ? 1 : -1];
typedef char chud_weapon_state_heat_offset[(offsetof(s_chud_definition_weapon_state, heat) == 0xc) ? 1 : -1];
typedef char chud_weapon_state_battery_offset[(offsetof(s_chud_definition_weapon_state, battery) == 0x14) ? 1 : -1];
typedef char chud_weapon_state_locked_offset[(offsetof(s_chud_definition_weapon_state, locked) == 0x38) ? 1 : -1];
typedef char chud_weapon_state_target_offset[(offsetof(s_chud_definition_weapon_state, lock_point) == 0x40) ? 1 : -1];
struct s_chud_definition_info { long weapon_index; long chud_definition_index; s_chud_definition_weapon_state weapon_state; };

struct s_campaign_metagame_interface_state
{
    long active_player_count;
    long active_player_subtotals[4];
    bool active_player_talking[4];
    union
    {
        s_emblem_info emblems[4];
        s_chud_color_labels emblem_info[4];
    };
    short change_color[4];
    float game_timer;
    float score_multiplier;
    float time_multiplier;
    long transient_score;
    bool multikill_available;
    long negative_transient_score;
    bool negative_transient_score_available;
};
typedef char chud_metagame_state_size[(sizeof(s_campaign_metagame_interface_state) == 0x5c) ? 1 : -1];
typedef char chud_metagame_state_active_player_talking_offset[(offsetof(s_campaign_metagame_interface_state, active_player_talking) == 0x14) ? 1 : -1];
typedef char chud_metagame_state_emblem_info_offset[(offsetof(s_campaign_metagame_interface_state, emblem_info) == 0x18) ? 1 : -1];
typedef char chud_metagame_state_change_color_offset[(offsetof(s_campaign_metagame_interface_state, change_color) == 0x38) ? 1 : -1];
typedef char chud_metagame_state_game_timer_offset[(offsetof(s_campaign_metagame_interface_state, game_timer) == 0x40) ? 1 : -1];
typedef char chud_metagame_state_multikill_available_offset[(offsetof(s_campaign_metagame_interface_state, multikill_available) == 0x50) ? 1 : -1];
typedef char chud_metagame_state_negative_transient_score_available_offset[(offsetof(s_campaign_metagame_interface_state, negative_transient_score_available) == 0x58) ? 1 : -1];
class c_chud_update_user_data;
struct s_chud_widget_conditions;
class c_chud_update_user_data {
public:
 c_chud_update_user_data(long user_index, long previous_unit_index, bool force_initialization);

 long user_index;
 long player_index;
 long unit_index;
 long m_unit_definition_index;
 bool initializing;

 s_chud_definition_info m_incoming_definition_infos[12];
 unsigned short active_flags[12];
 long flash_flags;
 unsigned short hidden_state_flags;
 unsigned short : 16;
 bool unit_valid; float primary_autoaim; float secondary_autoaim; float body_vitality; float shield_vitality;
 long current_grenade_index;
 long grenade_counts[4];
 bool is_single_wielding;
 bool is_dual_wielding;

 long zoom_level;
 bool grenades_disabled;

 long frag_grenade_count;
 long plasma_grenade_count;
 unsigned long damage_flags;
 bool binoculars_enabled;
 unsigned char motion_sensor_enabled;

 float motion_sensor_range; bool shield_enabled;
 long autoaim_flags; bool tracked_target; bool locked_target;  long equipment_index; long targeted_object_index;
 bool suppress_weapon_swap_animations;
 bool fresh_unit;

 game_engine_interface_state m_game_engine_state;
 s_campaign_metagame_interface_state metagame_state;
 s_saved_film_hud_interface_state m_saved_film_state;
 union { struct { long latency; long external_types_6e0[3]; }; long m_network_quality[4]; };
protected:
 void study_autoaim(long unit_index);
 void compute_weapon_update(long weapon_index, long chud_definition_type, const s_aim_assist_targeting_result *aim_assist_targeting);
public:
 static bool widget_definition_should_be_impulse(long user_index, s_chud_widget_base *, s_chud_widget_collection *, long weapon_index, long *impulse_value);
 __forceinline s_chud_definition_weapon_state *find_weapon_state(long weapon_index) {
  s_chud_definition_weapon_state *result=0;
  if(weapon_index != -1) for(long i=0;i<=4;i++) if(m_incoming_definition_infos[i].weapon_index == weapon_index) { result=&m_incoming_definition_infos[i].weapon_state; break; }
  return result;
 }
 bool widget_definition_should_be_active(s_chud_widget_base*,s_chud_widget_collection*,long);
 bool widget_definition_should_be_flashing(s_chud_widget_base*,s_chud_widget_collection*,long);
 bool widget_definition_should_be_hidden(s_chud_widget_base*,s_chud_widget_collection*,long);
 __forceinline bool widget_definition_type_is_impulse(s_chud_widget_base *widget_definition, s_chud_widget_collection *widget_collection, long weapon_index) {
  state *widget_state = widget_definition->state_data.count() ? widget_definition->state_data.begin() : 0;
  state *collection_state = widget_collection->state_data.count() ? widget_collection->state_data.begin() : 0;
  bool impulse = false;
  if (widget_state || collection_state) {
   for (long i = 0; i < 2; ++i) {
    state *candidate = i ? widget_state : collection_state;
    if (candidate && (candidate->impulse_grenade_flags || candidate->impulse_ammo_flags)) {
     impulse = true;
     break;
    }
   }
  }
  return impulse;
 }
 long compute_desired_widget_state(long user_index, long chud_definition_index, long collection_index, long widget_index, long weapon_index, bool *hidden);
 long compute_desired_widget_state(long user_index, long collection_tag_index, long collection_index, long widget_index, long object_index, bool *hidden, const s_chud_widget_conditions &conditions);
 long compute_actual_widget_state(long, long, long, long, long, long, long);
 unsigned long get_sound_flags();
 float evaluate_external_input(long external_input_type, long weapon_index, long widget_anchor_type, float previous_value);
 __forceinline bool has_primary_and_backpack_weapons() const
 {
  bool result = false;
  if (m_incoming_definition_infos[0].chud_definition_index != -1 && m_incoming_definition_infos[2].chud_definition_index != -1)
   result = true;
  return result;
 }
 __forceinline bool has_no_secondary_weapons() const
 {
  bool result = true;
  if (m_incoming_definition_infos[3].weapon_index != -1 || m_incoming_definition_infos[4].weapon_index != -1 || m_incoming_definition_infos[6].chud_definition_index != -1)
   result = false;
  return result;
 }
 __forceinline float get_score(long count, long index) const { return count > index ? m_saved_film_state.chapter_mark_theta[index] : -1.0f; }
 __forceinline bool contains_chud_definition_index(long chud_definition_index)
 {
  bool result = false;
  for (long i = 0; i < 12; i++)
  {
   if (m_incoming_definition_infos[i].chud_definition_index == chud_definition_index)
   {
    result = true;
    break;
   }
  }
  return result;
 }
 __forceinline long get_next_definition_info_index(long index)
 {
  do
   index++;
  while (index < 12 && m_incoming_definition_infos[index].chud_definition_index == -1);
  if (index == 12)
   index = -1;
  return index;
 }
 __forceinline s_chud_definition_info *get_definition_info(long index) { return &m_incoming_definition_infos[index]; }
};
typedef char chud_update_user_data_size[(sizeof(c_chud_update_user_data) == 0x6ec) ? 1 : -1];
typedef char chud_update_user_data_initializing_offset[(offsetof(c_chud_update_user_data, initializing) == 0x10) ? 1 : -1];
typedef char chud_update_user_data_unit_valid_offset[(offsetof(c_chud_update_user_data, unit_valid) == 0x424) ? 1 : -1];
typedef char chud_update_user_data_m_game_engine_state_offset[(offsetof(c_chud_update_user_data, m_game_engine_state) == 0x484) ? 1 : -1];
typedef char c_chud_update_user_data_metagame_state_offset[(offsetof(c_chud_update_user_data, metagame_state) == 0x63c) ? 1 : -1];
typedef char c_chud_update_user_data_m_network_quality_offset[(offsetof(c_chud_update_user_data, m_network_quality) == 0x6dc) ? 1 : -1];
typedef char chud_update_user_data_film_progress_offset[(offsetof(c_chud_update_user_data, m_saved_film_state) == 0x698) ? 1 : -1];

#endif
