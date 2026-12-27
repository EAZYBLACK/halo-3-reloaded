#ifndef INTERFACE_CHUD_CHUD_NAVPOINT_MANAGER_H
#define INTERFACE_CHUD_CHUD_NAVPOINT_MANAGER_H
#include "interface/chud/chud_navpoints.h"
#include "interface/chud/chud_navpoint_types.h"
#include "interface/chud/chud_point_tracker_types.h"
#include <string.h>
#include <math.h>

class c_chud_cinematic_fade {
public:
    void set_fade(float, float);
    __forceinline void update()
    {
        if (m_fade_current < m_fade_desired)
        {
            m_fade_current += (float)fabs(m_fade_velocity);
            if (m_fade_current > m_fade_desired)
            {
                m_fade_current = m_fade_desired;
                m_fade_velocity = 0.0f;
            }
        }
        else if (m_fade_current > m_fade_desired)
        {
            m_fade_current -= (float)fabs(m_fade_velocity);
            if (m_fade_current < m_fade_desired)
            {
                m_fade_current = m_fade_desired;
                m_fade_velocity = 0.0f;
            }
        }
    }
public:
    __forceinline float get_fade() { return m_fade_current; }
private:
    float m_fade_current;
    float m_fade_desired;
    float m_fade_velocity;
};

class c_chud_navpoint_manager
{
public:
    struct s_managed_navpoint
    {
        long navpoint_identifier;
        long arrow_type;
        long icon_type;
        long color_type;
        unsigned long flags;
        float alpha;
        wchar_t text[4];
        real_point3d position_worldspace;
        bool valid;
        long last_valid_tick;
        float scale;
        c_chud_point_tracker point_tracker;
        long flash_type;
        long flash_timer;
        float fade_alpha;
    };
    void submit_navpoint(s_chud_navpoint *navpoint);
    s_managed_navpoint m_managed_navpoints[20];
    long named_player_index;
    wchar_t named_player_name[17];
    float name_theta;
    float named_player_name_width;
    long named_player_managed_navpoint_index;
    float distanced_theta;
    wchar_t m_distanced_text[10];
    float m_distanced_text_width;
    float distanced_managed_navpoint_index;
    long cached_arbiter_unit_index;
    short m_scripted_navpoints[8];
    float m_scripted_navpoint_vertical_offsets[8];
    long scripted_navpoint_count;
    bool show_arbiter_ai_navpoint;
    void update(long user_index);
    __forceinline void reset()
    {
        for (long i = 0; i < 20; i++)
            m_managed_navpoints[i].valid = false;
        named_player_index = -1;
        named_player_managed_navpoint_index = -1;
        cached_arbiter_unit_index = -1;
        scripted_navpoint_count = 0;
        show_arbiter_ai_navpoint = true;
        memset(m_scripted_navpoints, -1, sizeof(m_scripted_navpoints));
        memset(m_scripted_navpoint_vertical_offsets, 0, sizeof(m_scripted_navpoint_vertical_offsets));
    }
    __forceinline void add_scripted_navpoint(short type, short navpoint_id, float value)
    {
        if (type != -1 && navpoint_id != -1 && scripted_navpoint_count < 8) {
            m_scripted_navpoints[scripted_navpoint_count] = navpoint_id;
            m_scripted_navpoint_vertical_offsets[scripted_navpoint_count] = value;
            scripted_navpoint_count++;
        }
    }
private:
    void submit_scripted_navpoints(long user_index);
    long determine_distanced_navpoint(long user_index);
    friend void chud_navpoint_manager_draw(c_chud_navpoint_manager *, long);
    static unsigned long get_managed_navpoint_arrow_color(s_managed_navpoint *managed_navpoint);
    static unsigned long get_managed_navpoint_text_color(s_managed_navpoint *managed_navpoint);
};

typedef char chud_navpoint_manager_size[(sizeof(c_chud_navpoint_manager) == 0x950) ? 1 : -1];

#endif // INTERFACE_CHUD_CHUD_NAVPOINT_MANAGER_H
