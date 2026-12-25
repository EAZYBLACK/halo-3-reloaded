#ifndef AI_AI_ACTIONS_H
#define AI_AI_ACTIONS_H

#include <stddef.h>

#include "math/real_math_types.h"
#include "ai/sector_ref.h"
#include "ai/ai_point3d.h"
#include "ai/ai_direction.h"

extern const real_point3d *global_origin3d;      // math/real_math.h

enum e_ai_action_result { _ai_action_in_progress, _ai_action_finished, _ai_action_failed };

// 0x30-byte pending unit action (actor_datum + 0x688, c_destination_orders + 0x38). Methods as in the March 2007
// debug build (asserts name ai\ai_actions.cpp); execute and get_entry_point are out of line in ai_actions.cpp.
// type selects the action: 1 posture, 2 corner, 3 perch, 4 land, 5 animation, 9 ticks countdown.
class c_ai_action
{
public:
    __forceinline void clear()
    {
        m_ai_action = 0;
        m_point_valid = false;
        m_pad0 = false;
        m_ticks = 0;
        m_posture_name = -1;
        m_animation_name = 0;
        m_point.set(global_origin3d, -1, -1);
        m_alignment.clear();
    }
    __forceinline bool valid() { return m_ai_action != 0; }
    __forceinline bool setup_corner(const c_ai_point3d *corner_point, const c_ai_direction *corner_direction, short corner_type, bool corner_flag)
    {
        m_ai_action = 2;
        m_point_valid = corner_point != 0;
        if (corner_point)
            m_point = *corner_point;
        if (corner_direction)
            m_alignment = *corner_direction;
        else
            m_alignment.clear();
        m_corner.m_corner_type = corner_type;
        m_corner.m_open = corner_flag;
        return true;
    }
    __forceinline bool setup_posture(const c_ai_point3d *posture_point, const c_ai_direction *posture_direction, long posture_name)
    {
        m_ai_action = 1;
        m_point_valid = posture_point != 0;
        if (posture_point)
            m_point = *posture_point;
        if (posture_direction)
            m_alignment = *posture_direction;
        else
            m_alignment.clear();
        this->m_posture_name = posture_name;
        return true;
    }
    __forceinline bool setup_perch(const c_ai_point3d *perch_point, const real_vector3d *normal)
    {
        bool result = false;
        if (perch_point && normal)
        {
            m_ai_action = 3;
            m_point_valid = true;
            m_point = *perch_point;
            m_alignment.to_vector(normal);
            result = true;
        }
        return result;
    }
    __forceinline bool setup_land(const c_ai_point3d *land_point)
    {
        bool result = false;
        if (land_point)
        {
            m_ai_action = 4;
            m_point_valid = true;
            m_point = *land_point;
            m_alignment.clear();
            result = true;
        }
        return result;
    }
    __forceinline bool setup_animation(const c_ai_direction *animation_direction, long impulse_index)
    {
        m_ai_action = 5;
        m_point_valid = false;
        if (animation_direction)
            m_alignment = *animation_direction;
        else
            m_alignment.clear();
        this->m_animation_name = impulse_index;
        return true;
    }
    bool get_entry_point(long actor_index, const c_ai_point3d *point, const c_sector_ref *sector,
        c_ai_point3d *out_point, real_vector3d *out_vector, c_sector_ref *out_sector);
    e_ai_action_result execute(long actor_index);

    long m_ai_action;
    bool m_point_valid;                             // setup_*: point given (posture, corner), always (perch, land), never (animation)
    bool m_pad0;                                      // only ever cleared
    short m_ticks;                                  // type 9 counts it down (March: two cleared bytes)
    union                                         // 0x08 per type
    {
        long m_posture_name;                        // type 1: posture_info_get_by_name
        long m_animation_name;                       // type 5: actor_impulse_submit
        struct                                    // type 2: runtime_cornering_get_entry
        {
            short m_corner_type;
            bool m_open;
        } m_corner;
    };
    c_ai_point3d m_point;
    c_ai_direction m_alignment;
};

typedef char ai_action_size[(sizeof(c_ai_action) == 0x30) ? 1 : -1];
typedef char ai_action_m_alignment_offset[((offsetof(c_ai_action, m_alignment)) == 0x1c) ? 1 : -1];


// Functions defined in tu/ailibxbox/ai_actions.cpp that other units call.

struct object_marker;

void actor_stow_weapon(long actor_index, bool stow, bool force);
bool actor_exit_posture(long actor_index);
bool ai_resurrect_get_marker(long object_index, object_marker *marker, bool *marker_up);
long actor_resurrect(long unit_index, short team, short resurrect_type, short squad_index);
bool process_pending_ground_actions(long actor_index);
bool actor_evade(long actor_index);
bool ai_handle_resurrection(long unit_index);

struct object_placement_data;

extern "C" void ai_object_match_change_colors(long object_index, object_placement_data *out);

#endif // AI_AI_ACTIONS_H
