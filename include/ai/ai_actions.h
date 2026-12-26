#ifndef AI_AI_ACTIONS_H
#define AI_AI_ACTIONS_H

#include <stddef.h>

#include "math/real_math_types.h"
#include "ai/sector_ref.h"
#include "ai/ai_point3d.h"
#include "ai/ai_direction.h"

extern const real_point3d *global_origin3d;      // math/real_math.h

enum e_ai_action_result { _ai_action_in_progress, _ai_action_finished, _ai_action_failed };

// values of c_ai_action::m_ai_action
enum e_ai_action
{
    _ai_action_none = 0,
    _ai_action_posture,
    _ai_action_corner,
    _ai_action_perch,
    _ai_action_land,
    _ai_action_animation,
    _ai_action_stow,
    _ai_action_draw,
    _ai_action_berserk,
    _ai_action_face,
    k_ai_action_count
};

// 0x30-byte pending unit action (actor_datum + 0x688, c_destination_orders + 0x38). Methods as in the March 2007
// debug build (asserts name ai\ai_actions.cpp); execute and get_entry_point are out of line in ai_actions.cpp.
// type selects the action: 1 posture, 2 corner, 3 perch, 4 land, 5 animation, 9 ticks countdown.
class c_ai_action
{
public:
    __forceinline void clear()
    {
        m_ai_action = _ai_action_none;
        m_point_valid = false;
        m_pad0 = false;
        m_ticks = 0;
        m_posture_name = -1;
        m_animation_name = 0;
        m_point.set(global_origin3d, -1, -1);
        m_alignment.clear();
    }
    __forceinline bool valid() { return m_ai_action != _ai_action_none; }
    __forceinline bool setup_corner(const c_ai_point3d *anchor_point, const c_ai_direction *anchor_alignment, short corner_type, bool corner_open)
    {
        m_ai_action = _ai_action_corner;
        m_point_valid = anchor_point != 0;
        if (anchor_point)
            m_point = *anchor_point;
        if (anchor_alignment)
            m_alignment = *anchor_alignment;
        else
            m_alignment.clear();
        m_corner.m_corner_type = corner_type;
        m_corner.m_open = corner_open;
        return true;
    }
    __forceinline bool setup_posture(const c_ai_point3d *anchor_point, const c_ai_direction *anchor_alignment, long posture_name)
    {
        m_ai_action = _ai_action_posture;
        m_point_valid = anchor_point != 0;
        if (anchor_point)
            m_point = *anchor_point;
        if (anchor_alignment)
            m_alignment = *anchor_alignment;
        else
            m_alignment.clear();
        this->m_posture_name = posture_name;
        return true;
    }
    __forceinline bool setup_perch(const c_ai_point3d *anchor_point, const real_vector3d *anchor_normal)
    {
        bool result = false;
        if (anchor_point && anchor_normal)
        {
            m_ai_action = _ai_action_perch;
            m_point_valid = true;
            m_point = *anchor_point;
            m_alignment.to_vector(anchor_normal);
            result = true;
        }
        return result;
    }
    __forceinline bool setup_land(const c_ai_point3d *anchor_point)
    {
        bool result = false;
        if (anchor_point)
        {
            m_ai_action = _ai_action_land;
            m_point_valid = true;
            m_point = *anchor_point;
            m_alignment.clear();
            result = true;
        }
        return result;
    }
    __forceinline bool setup_animation(const c_ai_direction *alignment, long animation_name)
    {
        m_ai_action = _ai_action_animation;
        m_point_valid = false;
        if (alignment)
            m_alignment = *alignment;
        else
            m_alignment.clear();
        this->m_animation_name = animation_name;
        return true;
    }
    bool get_entry_point(long actor_index, const c_ai_point3d *point_in, const c_sector_ref *sector_in,
        c_ai_point3d *point_out, real_vector3d *alignment_out, c_sector_ref *sector_out);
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

void actor_stow_weapon(long actor_index, bool desired_stow_state, bool force);
bool actor_exit_posture(long actor_index);
bool ai_resurrect_get_marker(long object_index, object_marker *marker, bool *front_ref);
long actor_resurrect(long biped_index, short team_index, short resurrection_type, short squad_index);
bool process_pending_ground_actions(long actor_index);
bool actor_evade(long actor_index);
bool ai_handle_resurrection(long biped_index);

struct object_placement_data;

extern "C" void ai_object_match_change_colors(long object_index, object_placement_data *placement_data);

#endif // AI_AI_ACTIONS_H
