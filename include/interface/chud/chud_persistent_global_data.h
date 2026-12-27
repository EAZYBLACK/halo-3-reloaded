#ifndef INTERFACE_CHUD_CHUD_PERSISTENT_GLOBAL_DATA_H
#define INTERFACE_CHUD_CHUD_PERSISTENT_GLOBAL_DATA_H

#include <stddef.h>
#include "game/player_waypoint_data.h"
#include "interface/chud/chud_manager.h"
#include "math/real_math_types.h"

class c_chud_directional_damage;

// Radar jammer fields: a player inside one sees false blips on the motion tracker and false damage directions.
class c_chud_equipment_effect_manager
{
public:
    struct s_noisemaker_zone
    {
        bool valid;
        bool updated_this_tick;
        long end_time;
        long start_time;
        long datum_index;
        real_point3d position;
        float blip_radius;
        float flash_radius;
        long blip_count;
    };

    enum { k_max_noisemaker_zone_count = 8 };

    __forceinline void initialize();
    __forceinline void reset_for_new_tick(long new_tick_index);
    __forceinline void add_noisemaker_zone(long datum_index, const real_point3d *position, float blip_radius, float flash_radius, long blip_count);
    long get_zone_index(long datum_index);
    long sensor_get_noisemaker_zone(const real_point3d *sensor_origin, bool use_flash_radius);
    void noisemaker_zone_calculate_blip(long zone_index, long blip_index, real_point3d *blip_position);
    void noisemaker_zone_make_fake_directional_damage(long user_index, long zone_index, c_chud_directional_damage *directional_damage);

    s_noisemaker_zone m_noisemaker_zones[k_max_noisemaker_zone_count];
    long m_last_update_tick_index;
};

__forceinline void c_chud_equipment_effect_manager::reset_for_new_tick(long new_tick_index)
{
    m_last_update_tick_index = new_tick_index;
    for (long zone_index = 0; zone_index < k_max_noisemaker_zone_count; zone_index++)
        m_noisemaker_zones[zone_index].updated_this_tick = false;
}

typedef char chud_noisemaker_zone_size[(sizeof(c_chud_equipment_effect_manager::s_noisemaker_zone) == 0x28) ? 1 : -1];

// Which parts of the HUD scripts have switched on.
class c_chud_scripting
{
public:
    __forceinline void initialize_for_new_map();
    bool scripting_class_is_active(short scripting_class, long user_index);

    bool m_show_all;
    bool m_show_weapon_stats;    // scripting class 1
    bool m_show_crosshair;       // 2
    bool m_show_shield;          // 3
    bool m_show_grenades;        // 4
    bool m_show_messages;        // 5
    bool m_show_motion_sensor;   // 6
    bool m_show_spike_grenades;  // 7
    bool m_show_fire_grenades;   // 8
};

typedef char chud_scripting_size[(sizeof(c_chud_scripting) == 9) ? 1 : -1];

class c_chud_persistent_global_data
{
public:
    enum { k_max_campaign_players = 4 };

    void update();

    c_chud_equipment_effect_manager m_equipment_effect_manager;
    c_chud_scripting m_chud_scripting_globals;
    s_player_navpoint_data m_campaign_player_navpoint_data[k_max_campaign_players];
};

typedef char chud_persistent_scripting_offset[(offsetof(c_chud_persistent_global_data, m_chud_scripting_globals) == 0x144) ? 1 : -1];
typedef char chud_persistent_navpoint_offset[(offsetof(c_chud_persistent_global_data, m_campaign_player_navpoint_data) == 0x150) ? 1 : -1];
typedef char chud_persistent_global_data_size[(sizeof(c_chud_persistent_global_data) == 0x1b0) ? 1 : -1];

#endif // INTERFACE_CHUD_CHUD_PERSISTENT_GLOBAL_DATA_H
