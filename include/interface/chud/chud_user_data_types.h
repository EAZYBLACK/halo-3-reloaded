#ifndef INTERFACE_CHUD_CHUD_USER_DATA_TYPES_H
#define INTERFACE_CHUD_CHUD_USER_DATA_TYPES_H

#include "interface/chud/chud.h"
#include "interface/chud/chud_manager.h"
#include "interface/chud/chud_navpoint_manager.h"
#include "interface/chud/chud_draw_types.h"
#include "interface/chud/chud_impulse_manager.h"
#include "interface/chud/chud_messaging_manager.h"
#include "interface/chud/chud_directional_damage.h"
#include "interface/chud/chud_motion_sensor.h"
#include "objects/emblem_info.h"
#include <stddef.h>

struct s_chud_color_labels { unsigned short labels[4]; };

struct s_chud_shared_persistent_user_data
{
    bool player_training_available;

    wchar_t player_training_text[256];

    long campaign_objective_timer;
    wchar_t campaign_objective_text[256];
    float backpack_and_equipment_vertical_offset;
    float backpack_horizontal_offset;
    wchar_t scoreboard_time_left[20];
    wchar_t scoreboard_arming_meter_name[32];
    wchar_t scoreboard_talking_player_name[32];
    wchar_t scoreboard_variant_name[32];
    long scoreboard_scores_max_width;
    long scoreboard_friendly_color;
    long scoreboard_enemy_color;
    long arming_meter_color;
    float scoreboard_player_leading_fraction;
    bool scoreboard_player_leading_fraction_initialized;

    float first_person_theta;
    bool firebomb_before_spike;
    bool lockable_target_available;

    real_point3d lockable_target_point;
    c_chud_point_tracker lockable_target_tracker;
    c_chud_cortana_effect cortana_effect;
    long widget_list_heads[2];                  /* [0] every anchor but 7, [1] anchor 7 */
    long player_count;
    real_argb_color player_colors[4];
    union
    {
        s_emblem_info emblems[4];
        s_chud_color_labels player_emblem_info[4];
    };
    float invincible_theta;
    union
    {
        struct
        {
            float scores[12];
            float external_input_718;
            float external_input_71c;
            float external_input_720;
            float external_input_724;
        };
        real_vector4d saved_film_data[4];
    };
    long thread_safe_current_resolution;
};
typedef char chud_persistent_display_state_size[(sizeof(s_chud_shared_persistent_user_data) == 0x72c) ? 1 : -1];


struct s_persistent_chud_definition_data { long chud_definition_index; long active_widget_count; long weapon_index; };

class c_chud_persistent_user_data
{
    friend void ::chud_persistent_user_data_initialize(c_chud_persistent_user_data *data, long user_index);
public:
    void reset();
    __forceinline void initialize_sounds(long user_index);
    void update_widget_external_inputs(long user_index, s_chud_runtime_widget_datum *widget, c_chud_update_user_data *update_user_data);
    void update(long user_index, float dt);
    void update_from_update_data(long user_index, c_chud_update_user_data *update_data);
private:
    __forceinline long get_active_chud_definition_index(long chud_definition_index, long weapon_index);
    __forceinline long add_active_chud_definition_index(long chud_definition_index, long weapon_index, bool *full_delete_happened);
    __forceinline void active_chud_definition_notify_widget_created(long active_definition_num);
    __forceinline void active_chud_definition_notify_widget_deleted(long active_definition_num);
    __forceinline void update_sounds(long user_index, c_chud_update_user_data *update_data);

public:
    s_persistent_chud_definition_data m_persistent_definitions[8];
    long m_updates_since_spawn;
    long m_user_index;
    long m_active_unit_index;
    bool m_flags[3];

    unsigned __int64 m_alpha_watermark;
    c_chud_directional_damage m_directional_damage;
    c_chud_cinematic_fade m_cinematic_fade;
    c_chud_motion_sensor m_motion_sensor;
    s_chud_shared_persistent_user_data m_shared_data;
    c_chud_navpoint_manager m_navpoint_manager;
    c_chud_impulse_manager m_impulse_manager;
    c_chud_messaging_manager m_messaging_manager;
    float m_last_shield_vitality;
    long m_fade_time;
    long m_last_shield_hit_time;
    float m_target_distance;
    float m_target_elevation;
    long m_last_sound_handles[8];
    unsigned short m_sound_flags;
};

typedef char chud_persistent_data_size[(sizeof(c_chud_persistent_user_data) == 0x2880) ? 1 : -1];
typedef char chud_display_state_flash_ticks_offset[
    (offsetof(s_chud_shared_persistent_user_data, campaign_objective_timer) == 0x204) ? 1 : -1];
typedef char chud_display_state_point_tracker_position_offset[
    (offsetof(s_chud_shared_persistent_user_data, lockable_target_point) == 0x518) ? 1 : -1];
typedef char chud_display_state_cortana_effect_offset[
    (offsetof(s_chud_shared_persistent_user_data, cortana_effect) == 0x550) ? 1 : -1];
typedef char chud_display_state_widget_lists_offset[
    (offsetof(s_chud_shared_persistent_user_data, widget_list_heads) == 0x678) ? 1 : -1];
typedef char chud_display_state_emblems_offset[
    (offsetof(s_chud_shared_persistent_user_data, emblems) == 0x6c4) ? 1 : -1];
typedef char chud_persistent_flags_offset[
    (offsetof(c_chud_persistent_user_data, m_flags) == 0x6c) ? 1 : -1];
typedef char chud_persistent_updates_since_spawn_offset[
    (offsetof(c_chud_persistent_user_data, m_updates_since_spawn) == 0x60) ? 1 : -1];
typedef char chud_persistent_player_hash_offset[
    (offsetof(c_chud_persistent_user_data, m_alpha_watermark) == 0x70) ? 1 : -1];
typedef char chud_persistent_directional_damage_offset[
    (offsetof(c_chud_persistent_user_data, m_directional_damage) == 0x78) ? 1 : -1];
typedef char chud_persistent_motion_sensor_offset[
    (offsetof(c_chud_persistent_user_data, m_motion_sensor) == 0x244) ? 1 : -1];
typedef char chud_persistent_display_state_offset[
    (offsetof(c_chud_persistent_user_data, m_shared_data) == 0xf08) ? 1 : -1];
typedef char chud_persistent_navpoint_offset[
    (offsetof(c_chud_persistent_user_data, m_navpoint_manager) == 0x1634) ? 1 : -1];
typedef char chud_persistent_impulse_offset[
    (offsetof(c_chud_persistent_user_data, m_impulse_manager) == 0x1f84) ? 1 : -1];
typedef char chud_persistent_messaging_offset[
    (offsetof(c_chud_persistent_user_data, m_messaging_manager) == 0x1fb0) ? 1 : -1];
typedef char chud_persistent_shield_vitality_offset[
    (offsetof(c_chud_persistent_user_data, m_last_shield_vitality) == 0x2848) ? 1 : -1];

static __forceinline c_chud_persistent_user_data *chud_persistent_user_data()
{
    return c_chud_manager::x_persistent_user_data;
}

#endif
