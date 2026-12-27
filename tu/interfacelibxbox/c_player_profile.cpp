#include "objects/object_change_color_types.h"
#include "game/extended_player_colors.h"
#include "interface/user_interface_controller_globals.h"
// interfacelibxbox/c_player_profile.obj: from the records 0x8a590 0x8a6f0 0x47c7a8 0x47c8a0 0x47c928 0x47c9b0 0x47ca38 0x47caa0 0x47cb08 0x47cb70 0x47cbd8 0x47cc40 0x47cca8 0x47cd10 0x47cd78 0x47cde0 0x47ce60 0x47ced0 0x47cf80 0x47d080 0x47d0e8 0x47d1a0 0x47d208 0x47d270 0x47d2f8 0x47d360 0x47d3c0 0x47d4e0 0x47d548 0x47d5b0 0x47d618 0x47d698 0x47d7a0 0x47d8a0 0x47d988 0x47da50 0x47db28 0x47dc18 0x47dd08 0x47dd70 0x47ddd8 0x47de40 0x47dea8 0x47df40 0x47dfe8 0x47e070 0x47e4f8 0x47e5a8 0x47e968
// @compiler xdk6130
// @flags /TP /O2 /Oc
#include "math/real_math_types.h"
#include "interface/voice_mute_setting_types.h"
#include "game/player_color_types.h"
#include "game/game_achievements_types.h"
#include "multithreading/thread_tls.h"
#include "game/game_types.h"
#include "shell/shell.h"
#include "game/player_types.h"
#include "cseries/async_xoverlapped.h"
#include "input/input_abstraction.h"
#include "input/input_abstraction_types.h"
#include "networking/online/online_xenon.h"
#include "main/levels.h"
#include "interface/c_player_profile.h"
#include "networking/online/online_guide_xenon.h"
#include "interface/c_player_profile_storage.h"
#include "interface/user_interface_error_manager.h"
#include "interface/controller_types.h"
#include "interface/voice_output_setting_types.h"
#include "interface/look_sensitivity_types.h"
#include "interface/customization_types.h"
#include "multithreading/threads.h"
#include "main/game_preferences_defaults.h"
#include "cseries/language_types.h"
#include "cseries/language.h"
// @address 0x76b578 g_current_language
// @address 0x119cb88 g_controller_globals
// @address 0x27778 k_achievement_name_ids
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include "networking/session/network_session_class.h"
#include "cseries/async_xoverlapped_types.h"
#include "main/global_preferences_scope_lock.h"
#include "interface/user_interface_controller.h"

// @address 0x9a4c8 ?is_signed_in_to_machine@c_controller_interface@@QBA_NXZ
// @address 0x1bb048 ?ustrnupr@@YAPA_WPA_WJ@Z
// @address 0x1c6f80 ?in_use@c_controller_interface@@QBA_NXZ
// @address 0x36ac20 ?get_multiplayer_customized_model_character@@YAPAUs_multiplayer_customized_model_character@@W4e_player_model_choice@@@Z
// @address 0x3bb280 ?gamer_has_achievement@@YA_NW4e_controller_index@@W4e_achievement@@@Z
// @address 0x493810 ?set_controller_look_inverted@c_player_profile_interface@@QAAX_N0@Z
// @address 0x493898 ?set_controller_crouch_lock_enabled@c_player_profile_interface@@QAAX_N0@Z
// @address 0x493920 ?set_controller_auto_center_look@c_player_profile_interface@@QAAX_N0@Z
// @address 0x4939a8 ?set_button_preset@c_player_profile_interface@@QAAXW4e_button_presets@@_N@Z
// @address 0x493a10 ?set_joystick_preset@c_player_profile_interface@@QAAXW4e_joystick_presets@@_N@Z
// @address 0x493a78 ?set_look_sensitivity@c_player_profile_interface@@QAAXW4e_look_sensitivity@@_N@Z
// @address 0x493ae0 ?set_camera_attached_horizontal@c_player_profile_interface@@QAAXH_N@Z
// @address 0x493b48 ?set_camera_panning@c_player_profile_interface@@QAAXH_N@Z
// @address 0x493bb0 ?set_camera_look_sensitivity@c_player_profile_interface@@QAAXH_N@Z
// @address 0x493c18 ?set_camera_flying_movement@c_player_profile_interface@@QAAXH_N@Z
// @address 0x493c80 ?set_camera_flying_thrust@c_player_profile_interface@@QAAXH_N@Z
// @address 0x493ce8 ?set_campaign_difficulty@c_player_profile_interface@@QAAXW4e_campaign_difficulty_level@@_N@Z
// @address 0x493d50 ?set_last_campaign_map_played_absolute_index@c_player_profile_interface@@QAAXF_N@Z
// @address 0x493dd0 ?get_map_completed_at_difficulty_level@c_player_profile_interface@@QBA_NJJW4e_campaign_difficulty_level@@@Z
// @address 0x493e40 ?set_map_completed_at_difficulty_level@c_player_profile_interface@@QAAXJJW4e_campaign_difficulty_level@@_N1@Z
// @address 0x493ef0 ?player_campaign_progress_set_insertion_point@c_player_profile_interface@@QAAXFF_N0@Z
// @address 0x493ff0 ?player_campaign_progress_test_insertion_point@c_player_profile_interface@@QBA_NFF@Z
// @address 0x494058 ?player_campaign_progress_set_map@c_player_profile_interface@@QAAXF_N0@Z
// @address 0x494110 ?set_campaign_terminal_read_level1_bitvector@c_player_profile_interface@@QAAXF_N@Z
// @address 0x494178 ?set_campaign_terminal_read_level2_bitvector@c_player_profile_interface@@QAAXF_N@Z
// @address 0x4941e0 ?set_female_voice_enabled@c_player_profile_interface@@QAAX_N0@Z
// @address 0x494268 ?set_spartan_program_best_milestone@c_player_profile_interface@@QAAXW4e_experience_milestone@@_N@Z
// @address 0x4942d0 ?set_spartan_program_best_rank@c_player_profile_interface@@QAAXJFJ_N@Z
// @address 0x494358 ?get_player_appearance@c_player_profile_interface@@QAAXPAUs_player_appearance@@@Z
// @address 0x494478 ?set_primary_change_color@c_player_profile_interface@@QAAXW4e_player_color_index@@_N@Z
// @address 0x4944e0 ?set_secondary_change_color@c_player_profile_interface@@QAAXW4e_player_color_index@@_N@Z
// @address 0x494548 ?set_tertiary_change_color@c_player_profile_interface@@QAAXW4e_player_color_index@@_N@Z
// @address 0x4945b0 ?set_player_model_choice@c_player_profile_interface@@QAAXW4e_player_model_choice@@_N@Z
// @address 0x494630 ?set_emblem_info@c_player_profile_interface@@QAAXPBUs_emblem_info@@_N@Z
// @address 0x494738 ?get_model_customization_selection@c_player_profile_interface@@QBADW4e_player_model_choice@@J@Z
// @address 0x494858 ?set_model_customization_selection@c_player_profile_interface@@QAAXW4e_player_model_choice@@JD_N@Z
// @address 0x494940 ?generate_random_service_tag@c_player_profile_interface@@CAXQA_W@Z
// @address 0x494a08 ?is_service_tag_validly_formatted@c_player_profile_interface@@SA_NPB_W@Z
// @address 0x494ae0 ?set_desired_service_tag@c_player_profile_interface@@QAAXPB_W_N@Z
// @address 0x494bd0 ?set_service_tag_validated@c_player_profile_interface@@QAAXPB_W_N@Z
// @address 0x494cc0 ?set_service_tag_failed_verification@c_player_profile_interface@@QAAX_N0@Z
// @address 0x494d28 ?set_voice_mute_setting@c_player_profile_interface@@QAAXW4e_voice_mute_setting@@_N@Z
// @address 0x494d90 ?set_voice_output_setting@c_player_profile_interface@@QAAXW4e_voice_output_setting@@_N@Z
// @address 0x494df8 ?set_voice_matchmaking_setting@c_player_profile_interface@@QAAXH_N@Z
// @address 0x494e60 player_profile_set_global_value
// @address 0x494ef8 ?set_training_data@c_player_profile_interface@@QAAXPBUs_player_training_profile_data@@_N@Z
// @address 0x494fa0 ?get_total_achievement_points@c_player_profile_interface@@QBAJXZ
// @address 0x495028 ?get_unlockable_unlocked@c_player_profile_interface@@QBA_NJ@Z
// @address 0x495710 ?dirty_or@c_player_profile_interface@@AAAX_N@Z
// @address 0x4957c0 ?initialize_to_default_settings@c_player_profile_interface@@AAAXXZ
// @address 0x9a590 ?update@c_player_profile_interface@@QAAXW4e_controller_index@@@Z
// @address 0x9a6f0 ?update_service_tag@c_player_profile_interface@@AAAXXZ
// @address 0x3c9520 ?network_squad_session_get_session_class@@YA?AW4e_network_session_class@@XZ
// @address 0x1af320 ??0c_global_preferences_scope_lock@@QAA@XZ
// @address 0x1af378 ??1c_global_preferences_scope_lock@@QAA@XZ
// @address 0x495ba8 ?propagate_settings@c_player_profile_interface@@QAAXXZ
// @address 0x21ec28 ?input_abstraction_get_default_preferences@@YAXPAUs_gamepad_input_preferences@@@Z
// @address 0x486ba8 ?user_interface_controller_update_network_properties@@YAXW4e_controller_index@@@Z
#include "cseries/cseries.h"
#include "text/unicode.h"
#include "cseries/cseries_unicode.h"
#include <wchar.h>
// @address 0x5a5750 wcsncmp
#include "objects/model_customization.h"
#include "networking/logic/network_session_interface.h"
#include "networking/online/online_achievements.h"
#include "interface/c_player_profile_externs.h"
#include "tag_files/string_ids.h"
struct s_code { union { wchar_t text[4]; __int64 bits; }; };









#include "objects/model_customization_types.h"









extern "C" {
// @address 0x1318 k_two_string_format
const wchar_t k_two_string_format[] = L"%s%s";
}

#include "main/game_preferences_types.h"
typedef char profile_brightness_offset[
    (sizeof(void *) != 4 || ((offsetof(s_global_preferences_internals_type, current)
    + offsetof(s_global_preferences, data)
    + offsetof(s_global_preferences_data, display_brightness) == 0x2c16c))) ? 1 : -1];


static __forceinline int current_player_model_choice(c_player_profile_interface *profile)
{
    unsigned int mode = profile->m_appearance.player_model_choice;
    if (k_player_model_choice_count <= mode) {
        mode = _player_model_choice_spartan;
    }
    return mode;
}

static __forceinline bool char_in_range(wchar_t c, wchar_t low, wchar_t high)
{
    return c >= low && c <= high;
}



// 0x47c8a0
void c_player_profile_interface::set_controller_look_inverted(bool invert, bool set_by_user)
{
    dirty_or(set_by_user && invert != get_controller_look_inverted());
    if (invert)
        m_flags |= FLAG(_look_inverted_bit);
    else
        m_flags &= ~FLAG(_look_inverted_bit);
}

// 0x47c928
void c_player_profile_interface::set_controller_crouch_lock_enabled(bool crouch_lock, bool set_by_user)
{
    dirty_or(set_by_user && crouch_lock != get_controller_crouch_lock_enabled());
    if (crouch_lock)
        m_flags |= FLAG(_crouch_lock_bit);
    else
        m_flags &= ~FLAG(_crouch_lock_bit);
}

// 0x47c9b0
void c_player_profile_interface::set_controller_auto_center_look(bool auto_center, bool set_by_user)
{
    dirty_or(set_by_user && auto_center != get_controller_auto_center_look());
    if (auto_center)
        m_flags |= FLAG(_auto_center_look_bit);
    else
        m_flags &= ~FLAG(_auto_center_look_bit);
}

// 0x47ca38
void c_player_profile_interface::set_button_preset(e_button_presets preset, bool set_by_user)
{
    if (preset < k_button_presets_count) {
        dirty_or(set_by_user && preset != get_button_preset());
        m_controls.button_preset = preset;
    }
}

// 0x47caa0
void c_player_profile_interface::set_joystick_preset(e_joystick_presets preset, bool set_by_user)
{
    if (preset < k_joystick_presets_count) {
        dirty_or(set_by_user && preset != get_joystick_preset());
        m_controls.joystick_preset = preset;
    }
}

void c_player_profile_interface::set_look_sensitivity(e_look_sensitivity sensitivity, bool set_by_user)
{
    if (sensitivity < k_number_of_look_sensitivity_settings) {
        dirty_or(set_by_user && sensitivity != m_controls.look_sensitivity);
        m_controls.look_sensitivity = sensitivity;
    }
}

void c_player_profile_interface::set_camera_attached_horizontal(int value, bool set_by_user)
{
    if (value < k_number_of_camera_attached_horizontal_settings) {
        dirty_or(set_by_user && value != m_camera.attached_horizontal);
        m_camera.attached_horizontal = value;
    }
}

void c_player_profile_interface::set_camera_panning(int value, bool set_by_user)
{
    if (value < k_number_of_camera_panning_settings) {
        dirty_or(set_by_user && value != m_camera.panning);
        m_camera.panning = value;
    }
}

void c_player_profile_interface::set_camera_look_sensitivity(int value, bool set_by_user)
{
    if (value < k_number_of_camera_look_sensitivity_settings) {
        dirty_or(set_by_user && value != m_camera.look_sensitivity);
        m_camera.look_sensitivity = value;
    }
}

void c_player_profile_interface::set_camera_flying_movement(int value, bool set_by_user)
{
    if (value < k_number_of_camera_flying_movement_settings) {
        dirty_or(set_by_user && value != m_camera.flying_movement);
        m_camera.flying_movement = value;
    }
}

// 0x47cd10
void c_player_profile_interface::set_camera_flying_thrust(int value, bool set_by_user)
{
    if (value < k_number_of_camera_flying_thrust_settings) {
        dirty_or(set_by_user && value != m_camera.flying_thrust);
        m_camera.flying_thrust = value;
    }
}

// 0x47cd78
void c_player_profile_interface::set_campaign_difficulty(e_campaign_difficulty_level difficulty, bool set_by_user)
{
    if (difficulty < k_campaign_difficulty_levels_count) {
        dirty_or(set_by_user && difficulty != get_campaign_difficulty());
        m_campaign.current_difficulty = difficulty;
    }
}

void c_player_profile_interface::set_last_campaign_map_played_absolute_index(short absolute_map_index, bool set_by_user)
{
    if ((absolute_map_index < 0 || absolute_map_index >= 32) && absolute_map_index != -1)
        return;
    dirty_or(set_by_user && absolute_map_index != m_campaign.last_campaign_map_played_absolute_index);
    m_campaign.last_campaign_map_played_absolute_index = absolute_map_index;
}

// 0x47ce60
bool c_player_profile_interface::get_map_completed_at_difficulty_level(long campaign_game_mode, long absolute_map_index, e_campaign_difficulty_level difficulty) const
{
    bool result = false;
    if ((absolute_map_index == -1 || absolute_map_index >= 0 && absolute_map_index < sizeof(m_campaign.map_difficulties_completed[campaign_game_mode])) && difficulty >= 0 && difficulty < k_campaign_difficulty_levels_count)
        result = absolute_map_index != -1 ? (m_campaign.map_difficulties_completed[campaign_game_mode][absolute_map_index] & (1 << difficulty)) != 0 : false;
    return result;
}

// 0x47ced0
void c_player_profile_interface::set_map_completed_at_difficulty_level(long campaign_game_mode, long absolute_map_index, e_campaign_difficulty_level difficulty, bool complete, bool set_by_user)
{
    if (absolute_map_index >= 0 && (unsigned int)absolute_map_index < 32 && difficulty >= 0 && difficulty < k_campaign_difficulty_levels_count)
    {
        dirty_or(set_by_user && complete != get_map_completed_at_difficulty_level(campaign_game_mode, absolute_map_index, difficulty));
        if (complete)
            m_campaign.map_difficulties_completed[campaign_game_mode][absolute_map_index] |= 1 << difficulty;
        else
            m_campaign.map_difficulties_completed[campaign_game_mode][absolute_map_index] &= ~(1 << difficulty);
    }
}

#define BIT_VECTOR_OR_FLAG(vector, bit) ((vector)[(bit) >> 5] |= (1 << ((bit) & 31)))
#define BIT_VECTOR_AND_FLAG(vector, bit) ((vector)[(bit) >> 5] &= ~(1 << ((bit) & 31)))
#define BIT_VECTOR_SET_FLAG(vector, bit, enable) { if (enable) BIT_VECTOR_OR_FLAG(vector, bit); else BIT_VECTOR_AND_FLAG(vector, bit); }

// 0x47cf80
void c_player_profile_interface::player_campaign_progress_set_insertion_point(short map_index, short insertion_point_index, bool reached, bool set_by_user)
{
    unsigned long old_campaign_map_completion[4];
    memcpy(old_campaign_map_completion, m_campaign.insertion_point_flags, sizeof(m_campaign.insertion_point_flags));
    if (map_index >= 0 && map_index < 32 && insertion_point_index >= 0 && insertion_point_index < 4)
        BIT_VECTOR_SET_FLAG(m_campaign.insertion_point_flags, map_index * 4 + insertion_point_index, reached);
    dirty_or(set_by_user && memcmp(old_campaign_map_completion, m_campaign.insertion_point_flags, sizeof(m_campaign.insertion_point_flags)) != 0);
}

// 0x47d080
bool c_player_profile_interface::player_campaign_progress_test_insertion_point(short map_index, short insertion_point_index) const
{
    bool reached = false;
    if (map_index >= 0 && map_index < 32 && insertion_point_index >= 0 && insertion_point_index < 4) {
        long bit = map_index * 4 + insertion_point_index;
        reached = (m_campaign.insertion_point_flags[bit >> 5] & (1 << (bit & 31))) != 0;
    }
    return reached;
}

// 0x47d0e8
void c_player_profile_interface::player_campaign_progress_set_map(short map_index, bool enabled, bool set_by_user)
{
    unsigned long old_campaign_map_unlocked[1];
    memcpy(old_campaign_map_unlocked, m_campaign.map_flags, sizeof(m_campaign.map_flags));
    if (map_index >= 0 && map_index < 32) {
        if (enabled)
            m_campaign.map_flags[map_index >> 5] |= 1 << (map_index & 31);
        else
            m_campaign.map_flags[map_index >> 5] &= ~(1 << (map_index & 31));
    }
    dirty_or(set_by_user && memcmp(old_campaign_map_unlocked, m_campaign.map_flags, sizeof(m_campaign.map_flags)) != 0);
}

// 0x47d1a0
void c_player_profile_interface::set_campaign_terminal_read_level1_bitvector(short level1_bitvector, bool set_by_user)
{
    dirty_or(set_by_user && level1_bitvector != m_campaign.terminals_read_level1_bitvector);
    m_campaign.terminals_read_level1_bitvector = level1_bitvector;
}

// 0x47d208
void c_player_profile_interface::set_campaign_terminal_read_level2_bitvector(short level2_bitvector, bool set_by_user)
{
    dirty_or(set_by_user && level2_bitvector != m_campaign.terminals_read_level2_bitvector);
    m_campaign.terminals_read_level2_bitvector = level2_bitvector;
}

// 0x47d270
void c_player_profile_interface::set_female_voice_enabled(bool female, bool set_by_user)
{
    dirty_or(set_by_user && female != get_female_voice_enabled());
    if (female)
        m_flags |= FLAG(_voice_female_bit);
    else
        m_flags &= ~FLAG(_voice_female_bit);
}

// 0x47d2f8
void c_player_profile_interface::set_spartan_program_best_milestone(e_experience_milestone setting, bool set_by_user)
{
    if (setting < k_experience_milestone_count) {
        dirty_or(set_by_user && setting != get_spartan_program_best_milestone());
        m_multiplayer.spartan_program_best_milestone = setting;
    }
}

// TU2 (12070): replaces TU0's set_unknown_setting_c4 at the same address.
void c_player_profile_interface::set_spartan_program_best_rank(long hopper_index, short hopper_id, long best_rank, bool set_by_user)
{
    s_hopper_best_rank *entry = &m_multiplayer.spartan_program_best_rank[hopper_index];
    dirty_or(set_by_user && ((unsigned short)entry->hopper_id != (unsigned short)hopper_id || entry->best_rank_index != best_rank));
    entry->hopper_id = hopper_id;
    entry->best_rank_index = best_rank;
}

// 0x47d3c0
void c_player_profile_interface::get_player_appearance(s_player_appearance *player_appearance)
{
    player_appearance->flags = 0;
    player_appearance->flags = (unsigned char)((m_flags >> _voice_female_bit) & 1);
    player_appearance->change_color_index[_object_change_color_primary] = (signed char)m_appearance.primary_change_color;
    player_appearance->change_color_index[_object_change_color_secondary] = (signed char)m_appearance.secondary_change_color;
    player_appearance->change_color_index[_object_change_color_tertiary] = (signed char)m_appearance.tertiary_change_color;
    unsigned int model = m_appearance.player_model_choice;
    if (model >= k_player_model_choice_count)
        model = _player_model_choice_spartan;
    player_appearance->player_model_choice = (signed char)model;
    player_appearance->emblem_info = get_emblem_info();
    int choice = _player_model_choice_spartan;
    do {
        int index = 0;
        do {
            player_appearance->model_permutations[choice][index] = get_model_customization_selection((e_player_model_choice)choice, index);
            index++;
        } while (index < 4);
        choice++;
    } while (choice < k_player_model_choice_count);
    if (network_squad_session_get_session_class() == _network_session_class_xbox_live)
        ustrnzcpy_inline(player_appearance->service_tag, m_appearance.service_tag, 4);
    else
        ustrnzcpy_inline(player_appearance->service_tag, m_appearance.desired_service_tag, 4);
}

// 0x47d4e0
void c_player_profile_interface::set_primary_change_color(e_player_color_index color, bool set_by_user)
{
    if (color < k_profile_color_limit) {
        dirty_or(set_by_user && color != get_primary_change_color());
        m_appearance.primary_change_color = color;
    }
}

// 0x47d548
void c_player_profile_interface::set_secondary_change_color(e_player_color_index color, bool set_by_user)
{
    if (color < k_profile_color_limit) {
        dirty_or(set_by_user && color != get_secondary_change_color());
        m_appearance.secondary_change_color = color;
    }
}

// 0x47d5b0
void c_player_profile_interface::set_tertiary_change_color(e_player_color_index color, bool set_by_user)
{
    if (color < k_profile_color_limit) {
        dirty_or(set_by_user && color != get_tertiary_change_color());
        m_appearance.tertiary_change_color = color;
    }
}

void c_player_profile_interface::set_player_model_choice(e_player_model_choice player_model_choice, bool set_by_user)
{
    if (player_model_choice != _player_model_choice_spartan && player_model_choice != _player_model_choice_elite) {
        return;
    }
    dirty_or(set_by_user && player_model_choice != current_player_model_choice(this));
    m_appearance.player_model_choice = player_model_choice;
}

void c_player_profile_interface::set_emblem_info(const s_emblem_info *emblem_info, bool set_by_user)
{
    if (emblem_info->foreground_emblem_index >= 0 && emblem_info->foreground_emblem_index < 80 &&
        emblem_info->background_emblem_index >= 0 && emblem_info->background_emblem_index < 48 &&
        emblem_info->primary_color_index >= 0 && emblem_info->primary_color_index < k_profile_color_limit &&
        emblem_info->secondary_color_index >= 0 && emblem_info->secondary_color_index < k_profile_color_limit &&
        emblem_info->background_color_index >= 0 && emblem_info->background_color_index < k_profile_color_limit)
    {
        dirty_or(set_by_user && memcmp(emblem_info, &m_appearance.emblem_info, sizeof(s_emblem_info)) != 0);
        m_appearance.emblem_info = *emblem_info;
    }
}


// 0x47d7a0
char c_player_profile_interface::get_model_customization_selection(e_player_model_choice player_model_choice, long area_index) const
{
    char result = 0;
    s_multiplayer_customized_model_character *model_character = get_multiplayer_customized_model_character(player_model_choice);
    if (model_character && player_model_choice >= 0 && (unsigned long)player_model_choice < k_player_model_choice_count && area_index >= 0 && area_index < model_character->customized_areas.count()) {
        s_multiplayer_customized_model_region *selection = &((s_multiplayer_customized_model_region *)model_character->customized_areas.address)[area_index];
        if (m_appearance.model_area_selections[player_model_choice][area_index] >= 0 &&
            m_appearance.model_area_selections[player_model_choice][area_index] < selection->permutations.count()) {
            s_multiplayer_customized_model_selection *entry = &(
                (s_multiplayer_customized_model_selection *)selection->permutations.address)[m_appearance.model_area_selections[player_model_choice][area_index]];
            bool allowed = true;
            if (entry->flags & FLAG(_model_customization_flag_initially_locked)) {
                if (!get_unlockable_unlocked(entry->unlocked_by_achievement, player_model_choice, area_index, m_appearance.model_area_selections[player_model_choice][area_index]))
                    allowed = false;
            }
            if (entry->flags & FLAG(_model_customization_flag_initially_hidden)) {
                if (!get_unlockable_unlocked(entry->unlocked_by_achievement, player_model_choice, area_index, m_appearance.model_area_selections[player_model_choice][area_index]))
                    allowed = false;
            }
            if (allowed)
                result = m_appearance.model_area_selections[player_model_choice][area_index];
        }
    }
    return result;
}

void c_player_profile_interface::set_model_customization_selection(e_player_model_choice player_model_choice, long area_index, char selection_index, bool set_by_user)
{
    s_multiplayer_customized_model_character *model_character = get_multiplayer_customized_model_character(player_model_choice);
    if (model_character && player_model_choice >= 0 && (unsigned long)player_model_choice < k_player_model_choice_count && area_index >= 0 && area_index < model_character->customized_areas.count()) {
        s_multiplayer_customized_model_region *selection = &((s_multiplayer_customized_model_region *)model_character->customized_areas.address)[area_index];
        if (selection_index >= 0 && selection_index < selection->permutations.count()) {
            dirty_or(set_by_user && m_appearance.model_area_selections[player_model_choice][area_index] != selection_index);
            m_appearance.model_area_selections[player_model_choice][area_index] = selection_index;
        } else {
            m_appearance.model_area_selections[player_model_choice][area_index] = 0;
        }
    }
}

void c_player_profile_interface::generate_random_service_tag(wchar_t *const service_tag_buffer)
{
    service_tag_buffer[0] = 'A' + rand() % 26;
    service_tag_buffer[1] = '0' + rand() % 10;
    int r = rand();
    service_tag_buffer[3] = 0;
    service_tag_buffer[2] = '0' + r % 10;
}

bool c_player_profile_interface::is_service_tag_validly_formatted(const wchar_t *value)
{
    wchar_t buffer[4];
    int i = 0;
    wchar_t *destination = buffer;
    for (; i <= 3; i++) {
        *destination = *value;
        if (!*value)
            break;
        value++;
        destination++;
    }
    buffer[3] = 0;
    unsigned int length;
    for (length = 0; length < 4 && buffer[length]; length++)
        ;
    bool valid = (length == 3) & 1;
    valid = valid & char_in_range(buffer[0], 'A', 'Z');
    valid = valid & char_in_range(buffer[1], '0', '9');
    return valid & char_in_range(buffer[2], '0', '9');
}



static __forceinline void copy_code(wchar_t *destination, const wchar_t *source, int count)
{
    for (int i = 0; i <= count - 1; ++i) {
        if ((destination[i] = *source) == 0)
            break;
        ++source;
    }
    destination[count - 1] = 0;
}


void c_player_profile_interface::set_desired_service_tag(const wchar_t *value, bool set_by_user)
{
    if (is_service_tag_validly_formatted(value)) {
        s_code code;
        memset(&code, 0, sizeof(code));
        ustrnzcpy_inline(code.text, value, 4);
        ustrnupr(code.text, 4);
        dirty_or(set_by_user && memcmp(&code, &m_appearance.desired_service_tag, sizeof(s_code)) != 0);
        memcpy(&m_appearance.desired_service_tag, &code, sizeof(code));
        m_appearance.service_tag_was_randomly_generated = 0;
        m_appearance.service_tag_failed_verification = 0;
    }
}

void c_player_profile_interface::set_service_tag_validated(const wchar_t *value, bool set_by_user)
{
    if (is_service_tag_validly_formatted(value)) {
        s_code code;
        memset(&code, 0, sizeof(code));
        copy_code(code.text, value, 4);
        ustrnupr(code.text, 4);
        dirty_or(set_by_user && memcmp(&code, m_appearance.service_tag, sizeof(code)) != 0);
        memcpy(m_appearance.service_tag, &code, sizeof(code));
        m_appearance.service_tag_failed_verification = 0;
        m_appearance.service_tag_was_randomly_generated = 0;
    }
}


// 0x47dd08
void c_player_profile_interface::set_service_tag_failed_verification(bool failed, bool set_by_user)
{
    dirty_or(set_by_user && failed != get_service_tag_failed_verification());
    m_appearance.service_tag_failed_verification = failed;
}

// 0x47dd70
void c_player_profile_interface::set_voice_mute_setting(e_voice_mute_setting setting, bool set_by_user)
{
    if (setting < k_voice_mute_setting_count) {
        dirty_or(set_by_user && setting != voice.mute_setting);
        voice.mute_setting = setting;
    }
}

// 0x47ddd8
void c_player_profile_interface::set_voice_output_setting(e_voice_output_setting setting, bool set_by_user)
{
    if (setting < k_voice_output_setting_count) {
        dirty_or(set_by_user && setting != voice.output_setting);
        voice.output_setting = setting;
    }
}

// 0x47de40
void c_player_profile_interface::set_voice_matchmaking_setting(int setting, bool set_by_user)
{
    if (setting < k_voice_matchmaking_setting_count) {
        dirty_or(set_by_user && setting != voice.matchmaking_setting);
        voice.matchmaking_setting = setting;
    }
}

// 0x47dea8: stores value (below 5) into the thread globals under their lock and marks them dirty
extern "C" void player_profile_set_global_value(long value)
{
    if (value < k_number_of_display_brightness_settings) {
        if (!global_preferences_should_use_defaults()) {
            c_global_preferences_scope_lock lock;
            s_global_preferences_internals_type *globals = thread_global_preferences;
            globals->current.data.display_brightness = value;
            globals->dirty = true;
        }
    }
}

// 0x47df40
void c_player_profile_interface::set_training_data(const s_player_training_profile_data *training_data, bool set_by_user)
{
    dirty_or(set_by_user && memcmp(training_data, &m_training_data, sizeof(m_training_data)) != 0);
    memcpy(&m_training_data, training_data, sizeof(m_training_data));
}

extern "C" {
// @address 0x829748 g_achievement_progress
unsigned long g_achievement_progress[79];
}


static __forceinline unsigned long c_player_profile_get_achievement_value(long achievement)
{
    if ((unsigned long)achievement <= k_launch_and_dlc_achievement_count - 1)
        return g_achievement_progress[achievement];
    return 0;
}

// 0x47dfe8
long c_player_profile_interface::get_total_achievement_points() const
{
    long total = 0;
    for (long achievement = 0; achievement < k_launch_and_dlc_achievement_count; achievement++) {
        if (gamer_has_achievement((e_controller_index)m_controller_index, (e_achievement)achievement))
            total += c_player_profile_get_achievement_value(achievement);
    }
    return total;
}

// the debug override that unlocks every hidden unlockable; off in this build
static __forceinline bool c_player_profile_unlock_all_hidden_unlockables()
{
    return false;
}

static __forceinline bool c_player_profile_ui_controller_test_flag(long controller_index, long bit)
{
    return ((g_user_interface_controller_globals.controllers[controller_index].bungienet_user_flags >> bit) & 1) != 0;
}

static __forceinline long c_player_profile_achievement_from_name(long name)
{
    for (long achievement = 0; achievement < k_launch_and_dlc_achievement_count; achievement++) {
        if (k_achievement_name_ids[achievement] == name)
            return achievement;
    }
    return -1;
}

static __forceinline bool c_player_profile_gamer_has_achievement_by_name(e_controller_index controller_index, long name)
{
    e_controller_index controller = controller_index;
    long achievement = c_player_profile_achievement_from_name(name);
    if (achievement >= 0 && achievement < k_launch_and_dlc_achievement_count)
        return gamer_has_achievement(controller, (e_achievement)achievement);
    return false;
}

// 0x47e070
bool c_player_profile_interface::get_unlockable_unlocked(long unlockable_name, long model_choice, long area_index, char model_area_selection) const
{
    bool unlocked;
    switch (unlockable_name) {
    case _string_id_gui__community:
        unlocked = c_player_profile_ui_controller_test_flag(m_controller_index, _bungienet_user_community0_bit) || c_player_profile_unlock_all_hidden_unlockables();
        break;
    case _string_id_gui__community2:
        unlocked = c_player_profile_ui_controller_test_flag(m_controller_index, _bungienet_user_community1_bit) || c_player_profile_unlock_all_hidden_unlockables();
        break;
    case _string_id_gui__community3:
        unlocked = c_player_profile_ui_controller_test_flag(m_controller_index, _bungienet_user_community2_bit) || c_player_profile_unlock_all_hidden_unlockables();
        break;
    case _string_id_gui__bungie:
        unlocked = c_player_profile_ui_controller_test_flag(m_controller_index, _bungienet_user_staff_bit) || c_player_profile_unlock_all_hidden_unlockables();
        break;
    case _string_id_gui__achievements_250:
        unlocked = get_total_achievement_points() >= 250 || c_player_profile_unlock_all_hidden_unlockables();
        break;
    case _string_id_gui__achievements_500:
        unlocked = get_total_achievement_points() >= 500 || c_player_profile_unlock_all_hidden_unlockables();
        break;
    case _string_id_gui__achievements_750:
        unlocked = get_total_achievement_points() >= 750 || c_player_profile_unlock_all_hidden_unlockables();
        break;
    case _string_id_gui__achievements_1000:
        unlocked = get_total_achievement_points() >= 1000 || c_player_profile_unlock_all_hidden_unlockables();
        break;
    case _string_id_gui__skulls_first_tier:
        unlocked = get_skulls_found_count() >= 5 || c_player_profile_unlock_all_hidden_unlockables();
        break;
    case _string_id_gui__skulls_second_tier:
        unlocked = get_skulls_found_count() >= 9 || c_player_profile_unlock_all_hidden_unlockables();
        break;
    case _string_id_gui__skulls_third_tier:
        unlocked = get_skulls_found_count() >= 13 || c_player_profile_unlock_all_hidden_unlockables();
        break;
    case _string_id_gui__completed_030_heroic_or_legendary: {
        short level = levels_get_campaign_level_index(_campaign_id_default, 3030);
        unlocked = get_map_completed_at_difficulty_level_inline(0, level, _campaign_difficulty_level_hard)
            || get_map_completed_at_difficulty_level_inline(0, level, _campaign_difficulty_level_impossible)
            || get_map_completed_at_difficulty_level_inline(1, level, _campaign_difficulty_level_hard)
            || get_map_completed_at_difficulty_level_inline(1, level, _campaign_difficulty_level_impossible)
            || c_player_profile_unlock_all_hidden_unlockables();
        break;
    }
    case _string_id_gui__completed_030_legendary: {
        short level = levels_get_campaign_level_index(_campaign_id_default, 3030);
        unlocked = get_map_completed_at_difficulty_level_inline(0, level, _campaign_difficulty_level_impossible)
            || get_map_completed_at_difficulty_level_inline(1, level, _campaign_difficulty_level_impossible)
            || c_player_profile_unlock_all_hidden_unlockables();
        break;
    }
    case _string_id_gui__completed_070_heroic_or_legendary: {
        short level = levels_get_campaign_level_index(_campaign_id_default, 3070);
        unlocked = get_map_completed_at_difficulty_level_inline(0, level, _campaign_difficulty_level_hard)
            || get_map_completed_at_difficulty_level_inline(0, level, _campaign_difficulty_level_impossible)
            || get_map_completed_at_difficulty_level_inline(1, level, _campaign_difficulty_level_hard)
            || get_map_completed_at_difficulty_level_inline(1, level, _campaign_difficulty_level_impossible)
            || c_player_profile_unlock_all_hidden_unlockables();
        break;
    }
    case _string_id_gui__completed_070_legendary: {
        short level = levels_get_campaign_level_index(_campaign_id_default, 3070);
        unlocked = get_map_completed_at_difficulty_level_inline(0, level, _campaign_difficulty_level_impossible)
            || get_map_completed_at_difficulty_level_inline(1, level, _campaign_difficulty_level_impossible)
            || c_player_profile_unlock_all_hidden_unlockables();
        break;
    }
    default:
        unlocked = (unlockable_name != -1 && unlockable_name != _string_id_empty_string
                && c_player_profile_gamer_has_achievement_by_name((e_controller_index)m_controller_index, unlockable_name))
            || c_player_profile_unlock_all_hidden_unlockables();
        // TU2 (12070): permutation 4 of the elite's regions 1 and 2 is always unlocked.
        if (!unlocked && model_choice == _player_model_choice_elite && (area_index == _customization_area_leftshoulder || area_index == _customization_area_rightshoulder) && model_area_selection == 4)
            unlocked = true;
        break;
    }
    return unlocked;
}

void c_player_profile_interface::dirty_or(bool force)
{
    int update = (((m_flags >> _settings_need_written_bit) & 1) | force) & 0xff;
    if (update) {
        if (m_controller_index >= 0 && m_controller_index < k_number_of_controllers) {
            c_controller_interface *controller = &g_controller_globals.controller[m_controller_index];
            if (controller->is_signed_in_to_machine())
                m_flags |= FLAG(_settings_need_written_bit);
            if (controller->in_use())
                m_flags |= FLAG(_settings_need_propagated_bit);
        }
    }
}


// @address 0x493728 ??0c_player_profile_interface@@QAA@XZ
c_player_profile_interface::c_player_profile_interface() :
    m_flags(0),
    m_settings_read_retry_count(0),
    m_next_settings_read_retry_time_milliseconds(0),
    m_controller_index(-1),
    m_controls(),
    m_campaign(),
    m_multiplayer(),
    m_appearance(),
    voice(),
    m_gamer_region(_gamer_region_usa),
    m_gamer_zone(_gamer_zone_rr),
    m_training_data(),
    m_string_verify_task("..\\interface\\c_player_profile.cpp", 55)
{
    initialize_to_default_settings();
}

// 0x47e5a8
void c_player_profile_interface::initialize_to_default_settings()
{
    m_flags = 0;
    m_settings_read_retry_count = 0;
    m_next_settings_read_retry_time_milliseconds = 0;
    m_controls.button_preset = _button_preset_standard;
    m_controls.joystick_preset = _joystick_preset_standard;
    m_controls.look_sensitivity = 0;
    memset(&m_camera, 0, sizeof(m_camera));
    memset(&m_campaign, 0, sizeof(m_campaign));
    memset(&m_multiplayer, 0, sizeof(m_multiplayer));
    memset(&m_appearance, 0, sizeof(m_appearance));
    memset(&voice, 0, sizeof(voice));
    memset(&film_auto_save_campaign, 0, sizeof(film_auto_save_campaign) + sizeof(film_auto_save_multiplayer) + sizeof(film_auto_save_editor));
    m_gamer_region = _gamer_region_usa;
    m_gamer_zone = _gamer_zone_rr;
    memset(&m_training_data, 0, sizeof(m_training_data));

    srand((unsigned int)time(NULL));
    set_controller_look_inverted(false, false);
    set_controller_flight_stick_aircraft_controls(false, false);
    set_controller_auto_center_look(false, false);
    set_button_preset_inline(_button_preset_standard, false);
    set_joystick_preset_inline(_joystick_preset_standard, false);
    set_look_sensitivity_inline((e_look_sensitivity)2, false);
    set_camera_attached_horizontal_inline(_camera_attached_horizontal_normal, false);
    set_camera_panning_inline(_camera_panning_hold_to_pan, false);
    set_camera_look_sensitivity_inline(_camera_look_sensitivity_normal, false);
    set_camera_flying_movement_inline(_camera_flying_movement_normal, false);
    set_camera_flying_thrust_inline(_camera_flying_thrust_normal, false);
    set_campaign_difficulty_inline((e_campaign_difficulty_level)_campaign_difficulty_level_normal, false);
    set_last_campaign_played_absolute_index(-1, false);
    set_last_campaign_map_played_absolute_index(-1, false);
    memset(m_campaign.map_difficulties_completed, 0, sizeof(m_campaign.map_difficulties_completed));
    set_last_network_game_hopper_played(-1, false);
    set_last_variant_played(0, -1, false);
    set_last_custom_multiplayer_map_played(-1, false);
    set_primary_change_color_inline(_player_color_13, false);
    set_secondary_change_color_inline(_player_color_13, false);
    set_tertiary_change_color_inline(_player_color_13, false);
    set_player_model_choice_inline(_player_model_choice_spartan, false);

    s_emblem_info emblem;
    memset(&emblem, 0, sizeof(emblem));
    emblem.foreground_emblem_index = rand() % 80;
    emblem.background_emblem_index = rand() % 48;
    emblem.primary_color_index = 27;
    emblem.secondary_color_index = 10;
    emblem.background_color_index = 2;
    emblem.emblem_info_flags = 0;
    set_emblem_info(&emblem, false);

    memset((long *)m_appearance.model_area_selections, 0, sizeof(m_appearance.model_area_selections));
    m_appearance.service_tag[0] = '0';
    m_appearance.service_tag[1] = '0';
    m_appearance.service_tag[2] = '0';
    m_appearance.service_tag[3] = 0;
    generate_random_service_tag(m_appearance.desired_service_tag);
    m_appearance.service_tag_was_randomly_generated = true;
    m_appearance.service_tag_failed_verification = false;
    set_voice_mute_setting_inline(_voice_mute_setting_off, false);
    set_voice_output_setting_inline(_voice_output_setting_proximity_speakers_team_headset, false);
    set_voice_matchmaking_setting_inline(_voice_matchmaking_setting_everyone, false);
    set_voice_mask(_voice_mask_none, false);
    set_film_auto_save_campaign(true, false);
    set_film_auto_save_multiplayer(true, false);
    set_film_auto_save_editor(true, false);
    set_spartan_program_best_milestone_inline(_experience_milestone_none, false);
    for (long index = 0; index < 32; index++)
        set_spartan_program_best_rank(index, -1, -1, false);
    set_last_shown_popup_message_index_halo3(0, false);
    set_last_shown_popup_message_index_halo3_blue(0, false);
}

// 0x8a6f0
void c_player_profile_interface::update_service_tag()
{
    c_controller_interface *profile_controller = &g_controller_globals.controller[m_controller_index];
    c_controller_interface *controller = (c_controller_interface *)profile_controller;
    bool in_use;
    in_use = controller->is_signed_in_to_machine() || profile_controller->is_unsigned_in_user();
    if (in_use && ::online_is_connected_to_live() && wcsncmp(m_appearance.desired_service_tag, m_appearance.service_tag, 4) != 0 &&
        !m_appearance.service_tag_failed_verification) {
        if (!m_string_verify_task.busy()) {
            // TU2 (12070): only the desired service tag itself is verified (TU0 also verified it joined with the
            // gamertag both ways round).
            wchar_t string[256];
            const wchar_t *strings_to_verify[1];
            ustrnzcpy_inline(string, m_appearance.desired_service_tag, 256);
            strings_to_verify[0] = string;
            bool strings_match = false;
            if (m_string_verify_task.get_strings_to_verify_count() == 1)
                strings_match = wcsncmp(m_string_verify_task.get_string_to_verify(0), string, 256) == 0;
            if (strings_match) {
                if ((m_string_verify_task.string_verify_succeeded(0) & 1) != 0) {
                    set_service_tag_validated(m_appearance.desired_service_tag, true);
                } else if (m_appearance.service_tag_was_randomly_generated) {
                    generate_random_service_tag(m_appearance.desired_service_tag);
                    m_string_verify_task.reset();
                    long language = g_current_language;
                    if (language == -1) {
                        language = ::get_e_language_from_xbox_language(XTLGetLanguage());
                        g_current_language = (e_language)language;
                    }
                    string_verify_task_initialize(&m_string_verify_task, language, strings_to_verify, 1);
                    overlapped_task_start_internal(&m_string_verify_task, "..\\interface\\c_player_profile.cpp", 209);
                } else {
                    set_service_tag_failed_verification(true, true);
                    g_gui_error_manager.post_error(_string_id_gui_alert__service_tag_verification_failed, (e_controller_index)m_controller_index, false);
                }
            } else {
                m_string_verify_task.reset();
                long language = g_current_language;
                if (language == -1) {
                    language = ::get_e_language_from_xbox_language(XTLGetLanguage());
                    g_current_language = (e_language)language;
                }
                string_verify_task_initialize(&m_string_verify_task, language, strings_to_verify, 1);
                overlapped_task_start_internal(&m_string_verify_task, "..\\interface\\c_player_profile.cpp", 225);
            }
        }
    }
}

// 0x8a590
void c_player_profile_interface::update(e_controller_index controller_index)
{
    c_controller_interface *profile_controller = &g_controller_globals.controller[this->m_controller_index];
    c_controller_interface *controller = (c_controller_interface *)profile_controller;
    if (controller->is_signed_in_to_machine() && !controller->is_guest()) {
        unsigned int profile_flags = m_flags;
        bool bit8 = (bool)(_rotl(profile_flags, 32 - _settings_io_busy_bit) & 1);
        if (!bit8) {
            m_settings_read_retry_count = 0;
            m_next_settings_read_retry_time_milliseconds = 0;
            if ((int)(profile_flags & FLAG(_settings_need_retrieval_bit)) != 0) {
                ::read_player_profile_interface_from_xenon_profile(controller_index, this);
            }
            else {
                update_service_tag();
                if ((int)(m_flags & FLAG(_settings_need_written_bit)) != 0)
                    ::write_player_profile_interface_to_xenon_profile(controller_index, this);
            }
        }
    }
    bool in_use = controller->is_signed_in_to_machine() || profile_controller->is_unsigned_in_user();
    if (in_use && (int)(m_flags & FLAG(_settings_need_propagated_bit)) != 0)
        propagate_settings();
}


extern "C" {
// @tu0-address 0x58ae4 literal_110_0f
const float literal_110_0f = 110.0f;
// @address 0x599b4 literal_140_0f
const float literal_140_0f = 140.0f;
// @address 0x599b0 literal_220_0f
const float literal_220_0f = 220.0f;
// @address 0x599ac literal_240_0f
const float literal_240_0f = 240.0f;
// @address 0x599a8 literal_260_0f
const float literal_260_0f = 260.0f;
}

static __forceinline void c_player_profile_set_controller_preferences(e_controller_index controller_index, s_controller_look_settings *settings)
{
    for (long action_index = 0; action_index < 28; action_index++) {
    }
    for (long button_index = 0; button_index < 16; button_index++)
        input_abstraction_globals.input_state[controller_index].abstract_gamepad_buttons[button_index].unlock();
    memcpy(&input_abstraction_globals.player_controller_settings[controller_index], settings, sizeof(*settings));
}

void c_player_profile_interface::propagate_settings()
{
    e_controller_index controller = (e_controller_index)m_controller_index;
    float vertical_sensitivity[10] = {40.0f, 50.0f, 60.0f, 70.0f, 80.0f, 90.0f, 100.0f, literal_110_0f, 120.0f, 130.0f};
    float horizontal_sensitivity[10] = {80.0f, 100.0f, 120.0f, literal_140_0f, 160.0f, 180.0f, 200.0f, literal_220_0f, literal_240_0f, literal_260_0f};
    float setting2c_values[4] = {0.3f, 0.8f, 1.5f, 2.0f};
    float setting30_values[3] = {0.5f, 1.0f, 1.5f};
    s_controller_look_settings settings;
    input_abstraction_get_default_preferences(&settings.preferences);
    settings.preferences.pitch_rate = vertical_sensitivity[m_controls.look_sensitivity];
    settings.preferences.yaw_rate = horizontal_sensitivity[m_controls.look_sensitivity];
    settings.panning = (short)m_camera.panning;
    settings.preferences.joystick_controls = (short)m_controls.joystick_preset;
    settings.flying_camera_speed = setting2c_values[m_camera.flying_movement];
    settings.flying_camera_thrust = setting30_values[m_camera.flying_thrust];
    switch (m_controls.button_preset) {
    case _button_preset_south_paw:
        settings.preferences.control_to_gamepad_button_mapping[_button_throw_grenade] = _gamepad_analog_button_right_trigger;
        settings.preferences.control_to_gamepad_button_mapping[_button_fire_primary] = _gamepad_analog_button_left_trigger;
        settings.preferences.control_to_gamepad_button_mapping[_button_fire_secondary] = _gamepad_analog_button_right_trigger;
        break;
    case _button_preset_boxer:
        settings.preferences.control_to_gamepad_button_mapping[_button_melee_attack] = _gamepad_analog_button_left_trigger;
        settings.preferences.control_to_gamepad_button_mapping[_button_throw_grenade] = _gamepad_binary_button_b;
        break;
    case _button_preset_green_thumb:
        settings.preferences.control_to_gamepad_button_mapping[_button_melee_attack] = _gamepad_binary_button_right_thumb;
        settings.preferences.control_to_gamepad_button_mapping[_button_scope_zoom] = _gamepad_binary_button_b;
        break;
    case _button_preset_professional:
        settings.preferences.control_to_gamepad_button_mapping[_button_melee_attack] = _gamepad_binary_button_right_bumper;
        settings.preferences.control_to_gamepad_button_mapping[_button_action_weapon_primary] = _gamepad_binary_button_b;
        settings.preferences.control_to_gamepad_button_mapping[_button_jump] = _gamepad_binary_button_left_bumper;
        settings.preferences.control_to_gamepad_button_mapping[_button_switch_grenade] = _gamepad_binary_button_a;
        settings.preferences.control_to_gamepad_button_mapping[_button_fire_tertiary] = _gamepad_binary_button_right_bumper;
        settings.preferences.control_to_gamepad_button_mapping[_button_action_weapon_secondary] = _gamepad_binary_button_a;
        break;
    case _button_preset_walkie_talkie:
        settings.preferences.control_to_gamepad_button_mapping[_button_switch_grenade] = _gamepad_binary_button_x;
        settings.preferences.control_to_gamepad_button_mapping[_button_action_weapon_secondary] = _gamepad_binary_button_x;
        settings.preferences.control_to_gamepad_button_mapping[_button_action_weapon_primary] = _gamepad_binary_button_b;
        settings.preferences.control_to_gamepad_button_mapping[_button_melee_attack] = _gamepad_binary_button_right_bumper;
        settings.preferences.control_to_gamepad_button_mapping[_button_fire_tertiary] = _gamepad_binary_button_right_bumper;
        settings.preferences.control_to_gamepad_button_mapping[_button_push_to_talk] = _gamepad_binary_button_left_bumper;
        settings.preferences.control_to_gamepad_button_mapping[_button_integrated_flashlight] = _gamepad_binary_button_left_bumper;
        settings.preferences.control_to_gamepad_button_mapping[_button_equipment] = _gamepad_binary_button_dpad_up;
        break;
    }
    settings.preferences.invert_look = (m_flags & FLAG(_look_inverted_bit)) != 0;
    settings.preferences.invert_aircraft_control = ((m_flags >> _flight_stick_aircraft_controls_bit) & 1) != 0;
    c_player_profile_set_controller_preferences(controller, &settings);
    user_interface_controller_update_network_properties(controller);
    m_flags &= ~FLAG(_settings_need_propagated_bit);
}
