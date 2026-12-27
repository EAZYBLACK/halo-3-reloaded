// ailibxbox/ai_actions.obj: from the records 0xc7428 0x1963b0 0x54ebd8 0x54efa0 0x54f518 0x54f7d0 0x54f8b0 0x54f958 0x54fa38 0x54fd10 0x5501d8 0x5502d8 0x5504f0 0x5505c0
// @compiler xdk6130
// @flags /TP /O2 /Oc
#include "game/weapon_set_types.h"
#include "tag_files/string_ids.h"
#include "ai/ai_information_data.h"
#include "tag_files/tag_types.h"
#include "units/weapon_addition_method_types.h"
#include "ai/ai_direction_mode_types.h"
#include "objects/object_reference_types.h"
#include "math/real_math_types.h"
#include "math/matrix_math_types.h"
#include "ai/sector_ref.h"
#include "game/game_types.h"
#include "objects/object_placement.h"
#include "units/motor_enums.h"
#include "units/action_request.h"
#include "ai/ai_point3d.h"
#include "ai/ai_direction.h"
#include "ai/prop_ref_datum.h"
#include "ai/prop_state.h"
#include "math/real_math.h"
#include <math.h>
#include "ai/actor_datum.h"
#include "ai/actors.h"
#include "motor/action_system.h"
#include "motor/motor_animation.h"
#include "objects/objects.h"
#include "units/units.h"
#include "ai/actor_combat.h"
#include "ai/ai.h"
#include "ai/ai_hint_definitions.h"
#include "ai/props.h"
#include "items/weapons.h"
#include "objects/widgets/muffins.h"
#include "units/unit_dialogue.h"
#include "ai/activities.h"
#include "ai/character_definitions.h"
#include "ai/character_properties_types.h"
#include "objects/object_datum.h"
#include "game/game_allegiance.h"
#include "memory/tls_globals.h"
#include "units/unit_types.h"
#include "objects/object_types.h"
#include "ai/weapon_datum_types.h"
#include "cache/cache_files.h"
#include "cseries/cseries.h"
#include "game/game_time_inlines.h"
#include <string.h>
#include "ai/ai_reference_frame.h"
#include "ai/sector_analysis.h"
#include "ai/behavior_posture.h"
#include "ai/ai_dialogue.h"
#include "units/biped_types.h"
#include "units/biped_definitions.h"
#include "animations/animation_manager.h"
#include "animations/animation_definitions_internal.h"
#include "ai/character_behavior_properties.h"
#include "game/game_time_inline.h"
#include "ai/dialogue_event.h"
#include "objects/object_header_access.h"
#include "memory/data.h"
#include "units/motor_program_state.h"
#include "objects/object_header.h"
#include "motor/mover_inline.h"
#include "tag_files/tag_groups.h"
#include "ai/actor_perception.h"
#include "units/bipeds.h"
#include "items/weapon_part_index_types.h"
#include "ai/dialogue_event_types.h"

// NB: actor_evade (0x54fa38) needs the DATUM_INDEX_TO_ABSOLUTE_INDEX macro form
// from memory/data_types.h; datum_get/object_header_get break its bytes.
typedef char ai_actions_manager_flags_offset[(offsetof(c_animation_manager, m_flags) == 0x80) ? 1 : -1];
typedef char ai_actions_manager_state_offset[(offsetof(c_animation_manager, m_goal_settings.state) == 0x90) ? 1 : -1];
typedef char ai_actions_manager_interpolator_offset[(offsetof(c_animation_manager, m_animation_node_interpolator) == 0x68) ? 1 : -1];
typedef char ai_actions_biped_reanimation_offset[(offsetof(biped_datum, biped.character_definition_index) == 0x6ac) ? 1 : -1];
typedef char ai_actions_reanimation_character_offset[(offsetof(biped_definition, reanimation_character.index) == 0x458) ? 1 : -1];
typedef char ai_actions_unit_resurrection_byte_offset[(offsetof(unit_datum, unit.weapon_drop_delay_ticks) == 0x240) ? 1 : -1];


static __forceinline bool ai_direction_actor_path_executing(long actor_index)
{
    bool executing = false;
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    if (actor->path.valid && actor->path_status == _path_status_executing)
        executing = true;
    return executing;
}


static __forceinline void ai_direction_object_get_position(long object_index, bool aiming, real_point3d *position)
{
    unit_datum *object = (unit_datum *)object_get(object_index);
    if (((1 << object->object.type) & _object_mask_unit) != 0 && !aiming)
    {
        if (object->unit.player_index != NONE)
            unit_get_camera_position(object_index, position);
        else
            unit_get_head_position(object_index, position);
    }
    else
    {
        ai_get_center_of_mass(object_index, position);
    }
}

// @address 0x1a6320 ?get@c_ai_direction@@QAA_NJW4e_ai_direction_mode@@PBTreal_point3d@@PATreal_vector3d@@PA_NPAT3@@Z
bool c_ai_direction::get(long actor_index, e_ai_direction_mode mode, const real_point3d *estimated_actor_position, real_vector3d *direction, bool *point_valid_ref, real_point3d *point_target_ref)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    bool aiming = (mode == _ai_direction_mode_aim);
    bool success = false;
    bool has_point = false;
    real_point3d target_point;

    switch (m_type)
    {
    case NONE:
        success = false;
        break;

    case _ai_direction_movement:
        if (TEST_BIT(actor->flags, _actor_control_moving_bit))
        {
            *direction = actor->moving_towards_vector;
            if (ai_direction_actor_path_executing(actor_index) &&
                actor->root_vehicle_index == NONE &&
                actor->state_mode == _actor_mode_combat)
            {
                actor_path *path = &actor->path;
                if (path->step_index < path->step_count - 1)
                {
                    const float &magnitude = magnitude3d(&actor->moving_towards_vector);
                    if (magnitude < 1.0f)
                    {
                        ai_vector_from_points3d(&path->steps[path->step_index].point,
                            &path->steps[path->step_index + 1].point, direction);
                    }
                }
            }
            success = true;
        }
        break;

    case _ai_direction_target:
        if (actor->target_prop_index != NONE)
        {
            prop_ref_datum *prop_ref = datum_get<prop_ref_datum>(prop_ref_data, actor->target_prop_index);
            prop_state *state = prop_state_get(prop_ref);
            has_point = true;
            success = true;
            if (prop_ref->status >= _prop_status_acknowledged && prop_ref->status <= _prop_status_becoming_orphaned)
            {
                if (aiming)
                {
                    long object_index = prop_get_target_object_index(prop_ref->prop_index);
                    if ((_rotl(actor->target_flags, 32 - _ai_target_region_chosen_this_tick_bit) & 1) == 0)
                    {
                        actor_target_choose_target_marker(actor_index, object_index);
                        actor->target_flags |= FLAG(_ai_target_region_chosen_this_tick_bit);
                    }
                    object_marker marker;
                    if (actor->target_marker != 0 &&
                        internal_object_get_markers_by_string_id(object_index, actor->target_marker, &marker, 1, false) != 0)
                    {
                        target_point = marker.matrix.position;
                    }
                    else
                    {
                        target_point = state->center_of_mass;
                    }
                }
                else
                {
                    unit_datum *object = (unit_datum *)object_get(prop_ref->object_index);
                    if (((1 << object->object.type) & _object_mask_unit) != 0 && object->unit.player_index != NONE)
                        unit_get_camera_position(prop_ref->object_index, &target_point);
                    else
                        target_point = state->head_position;
                }
            }
            else if (state->last_update_time != NONE)
            {
                ai_point_get_position(&state->pathfinding_point, &target_point);
                if (!aiming)
                    actor_estimate_position(prop_ref->object_index, _unit_estimate_head_standing, &target_point, NULL, NULL, NULL, &target_point);
            }
            else
            {
                success = false;
            }
        }
        break;

    case _ai_direction_prop:
        if (m_object_index != NONE)
        {
            prop_ref_datum *prop_ref = datum_get<prop_ref_datum>(prop_ref_data, m_object_index);
            prop_state *state = prop_state_get(prop_ref);
            has_point = true;
            if (prop_ref->status >= _prop_status_acknowledged && prop_ref->status <= _prop_status_becoming_orphaned)
            {
                ai_direction_object_get_position(prop_ref->object_index, aiming, &target_point);
            }
            else if (prop_ref->status >= _prop_status_acknowledged && state->last_update_time != NONE)
            {
                ai_point_get_position(&state->pathfinding_point, &target_point);
                if (!aiming)
                    actor_estimate_position(prop_ref->object_index, _unit_estimate_head_standing, &target_point, NULL, NULL, NULL, &target_point);
            }
            else
            {
                success = false;
                break;
            }
            success = true;
        }
        break;

    case _ai_direction_point:
        target_point = this->m_point;
        has_point = true;
        success = true;
        break;

    case _ai_direction_ai_point:
        ai_point_get_position(&m_ai_point, &target_point);
        has_point = true;
        success = true;
        break;

    case _ai_direction_vector:
        *direction = m_vector;
        success = true;
        break;

    case _ai_direction_danger:
        if (actor->danger_zone.danger_type > _actor_danger_zone_none)
        {
            target_point = actor->danger_zone.position;
            has_point = true;
            success = true;
        }
        break;

    case _ai_direction_object:
        if (m_object_index != actor->unit_index && m_object_index != NONE)
        {
            ai_direction_object_get_position(m_object_index, aiming, &target_point);
            has_point = true;
            success = true;
        }
        break;
    }

    if (success)
    {
        if (mode == _ai_direction_mode_aim && has_point)
        {
            long weapon_index = actor_get_weapon(actor_index);
            real_point3d origin;
            if (estimated_actor_position)
                origin = *estimated_actor_position;
            else
                actor_get_gun_position(actor_index, !TEST_BIT(actor->flags, _actor_control_fire_burst_secondary_bit), &origin);

            if (weapon_index != NONE)
                success = actor_weapon_aim(actor_index, weapon_index, _weapon_barrel_primary, &origin, &target_point, false, direction, NULL, NULL, NULL, NULL);
            else
                success = false;

            if (!success)
            {
                direction->i = target_point.x - origin.x;
                direction->j = target_point.y - origin.y;
                direction->k = target_point.z - origin.z;
                success = normalize3d(direction) > 0.0f;
            }
        }
        else
        {
            if (has_point)
            {
                const real_point3d *origin;
                switch (mode)
                {
                case _ai_direction_mode_default:
                case _ai_direction_mode_alignment:
                    origin = &actor->position.body_position;
                    break;
                case _ai_direction_mode_look:
                default:
                    origin = &actor->position.head_position;
                    break;
                }
                direction->i = target_point.x - origin->x;
                direction->j = target_point.y - origin->y;
                direction->k = target_point.z - origin->z;
            }
            if (mode == _ai_direction_mode_alignment && actor->unit_index != NONE)
            {
                if (mover_has_variable_camera_up(actor->unit_index))
                {
                    unit_datum *unit = (unit_datum *)object_get(actor->unit_index);
                    real_vector3d side;
                    cross_product3d(&unit->object.up, direction, &side);
                    cross_product3d(&side, &unit->object.up, direction);
                }
                else
                {
                    direction->k = 0.0f;
                }
            }
            success = normalize3d(direction) > 0.0f;
        }
    }

    if (success && has_point)
    {
        if (point_valid_ref && point_target_ref)
        {
            *point_valid_ref = true;
            *point_target_ref = target_point;
        }
    }
    return success;
}

// @address 0x568a38 ?get_entry_point@c_ai_action@@QAA_NJPBVc_ai_point3d@@PBVc_sector_ref@@PAV2@PATreal_vector3d@@PAV3@@Z
bool c_ai_action::get_entry_point(long actor_index, const c_ai_point3d *point_in, const c_sector_ref *sector_in, c_ai_point3d *point_out,
    real_vector3d *alignment_out, c_sector_ref *sector_out)
{
    bool result = false;
    c_sector_ref tmp_sector;
    real_vector3d tmp_vector;
    real_point3d tmp_a;
    real_point3d tmp_b;
    c_ai_point3d tmp_out;
    switch (m_ai_action - 1)
    {
    case 1:
        if (this->m_point.m_reference_frame != point_in->m_reference_frame || !m_point_valid)
            break;
        if (m_alignment.m_type == -1)
            break;
        if (!m_alignment.get(actor_index, _ai_direction_mode_alignment, 0, &tmp_vector, 0, 0))
            break;
        if (!runtime_cornering_get_entry(actor_index, point_in, *sector_in, &this->m_point, &tmp_vector, m_corner.m_corner_type, m_corner.m_open, &tmp_out, &tmp_sector))
            break;
        result = true;
        break;
    case 0:
        if (this->m_point.m_reference_frame != point_in->m_reference_frame || !m_point_valid)
            break;
        if (m_alignment.m_type == -1)
            break;
        ai_point_get_position(&this->m_point, &tmp_a);
        if (!m_alignment.get(actor_index, _ai_direction_mode_alignment, 0, &tmp_vector, 0, 0))
            break;
        if (!ai_reference_frame_transform_vector(this->m_point.m_reference_frame, &tmp_vector, &tmp_vector))
            break;
        if (!ai_hint_find_root_entry_point(actor_index, m_posture_name, _string_id_global__enter, &tmp_a, &tmp_vector, 0, &tmp_out, 0, &tmp_sector))
            break;
        result = true;
        break;
    case 2:
        if (this->m_point.m_reference_frame != point_in->m_reference_frame || !m_point_valid)
            break;
        if (m_alignment.m_type == -1)
            break;
        ai_point_get_position(&this->m_point, &tmp_a);
        if (!m_alignment.get(actor_index, _ai_direction_mode_alignment, 0, &tmp_vector, 0, 0))
            break;
        if (!ai_hint_find_pill_entry_point(actor_index, _string_id_global__perch_wall_left, _string_id_global__enter, _string_id_global__flight, _string_id_global__idle, &tmp_a, &tmp_vector, &tmp_b, 0, &tmp_vector, 0))
            break;
        tmp_out = this->m_point;
        if (!ai_reference_frame_inverse_transform_point(this->m_point.m_reference_frame, &tmp_b, &tmp_out.m_point))
            break;
        tmp_sector.m_bsp_index = -1;
        tmp_sector.sector_index = 0xffff;
        result = true;
        break;
    case 3:
        if (!m_point_valid)
            break;
        ai_point_get_position(&this->m_point, &tmp_b);
        if (!ai_hint_find_pill_entry_point(actor_index, _string_id_global__flight, _string_id_global__land, _string_id_global__flight, _string_id_global__idle, &tmp_b, global_up3d, &tmp_a, 0, &tmp_vector, 0))
            break;
        tmp_out = this->m_point;
        if (!ai_reference_frame_inverse_transform_point(this->m_point.m_reference_frame, &tmp_a, &tmp_out.m_point))
            break;
        tmp_sector = *sector_in;
        result = true;
        break;
    default:
        // match: 0x568a38: unreachable hint omits dead branch check
        __assume(0);
    }
    if (result)
    {
        if (point_out)
            *point_out = tmp_out;
        if (sector_out)
            *sector_out = tmp_sector;
        if (alignment_out)
            *alignment_out = tmp_vector;
    }
    return result;
}

// @address 0x569630 ?actor_stow_weapon@@YAXJ_N0@Z
void actor_stow_weapon(long actor_index, bool desired_stow_state, bool force)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    if (actor->desired_stowed == desired_stow_state)
        return;

    if (!force && actor->berserk != 0)
        return;

    if (actor->unit_index != -1)
    {
        bool can_stow = true;
        if (desired_stow_state)
        {
            unit_datum *unit = (unit_datum *)object_get(actor->unit_index);
            if (unit->unit.current_weapon_index != -1)
            {
                long weapon_index = unit->unit.weapon_object_indices[unit->unit.current_weapon_index];
                if (weapon_index != -1)
                    can_stow = weapon_can_be_stowed(weapon_index, actor->unit_index);
            }
        }

        if (can_stow)
            actor->desired_stowed = desired_stow_state;
    }
}

bool actor_exit_posture(long actor_index)
{
    action_request request;
    bool result = false;
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    if (actor->unit_index != -1)
    {
        memset(&request, 0, sizeof(request));
        request.type = _action_posture_exit;
        request.posture_exit.patrol_exit = actor->state_mode < _actor_mode_combat ? 1 : 0;
        request.posture_exit.immediate = actor->active == 0 ? 1 : 0;
        result = action_submit(actor->unit_index, &request);
    }
    return result;
}

// @address 0x5697b8 actor_is_evading
extern "C" unsigned char actor_is_evading(unsigned short actor_index)
{
    bool result = false;
    long object_index = datum_get<actor_datum>(actor_data, actor_index)->unit_index;
    if (object_index != -1 && action_executing(object_index, _action_ai_impulse))
    {
        object_datum *object = (object_datum *)object_get(object_index);
        c_animation_manager *definition = (c_animation_manager *)object_header_block_get(object, &object->animation);
        unsigned char supports_action = (definition->m_flags >> _animation_manager_valid_goals_underway) & 1;
        if (supports_action)
        {
            long type = definition->m_goal_settings.state;
            if (type == _string_id_global__evade_left || type == _string_id_global__evade_right || type == _string_id_global__evade_front || type == _string_id_global__evade_back)
                result = true;
        }
    }
    return result;
}

extern "C" {
// @address 0x23a38 k_behavior_posture_info
}

// @address 0x569b70 ai_posture_allow_automatic_exit
extern "C" bool ai_posture_allow_automatic_exit(unsigned short actor_index)
{
    bool result = true;
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    long ticks = (long)((float)TLS_GAME_TIME_GLOBALS->tick_rate * 1.5f + 0.5f);
    if (TLS_GAME_TIME_GLOBALS->time - actor->spawn_time < ticks)
        result = false;
    else
    {
        long posture = actor_get_posture(actor_index);
        if (posture > _ai_posture_none)
            result = k_behavior_posture_info[posture].debilitated == 0;
    }
    return result;
}

bool ai_resurrect_get_marker(long object_index, object_marker *marker, bool *front_ref)
{
    bool result = false;
    bool up = false;
    object_marker local_marker;

    if (!marker)
    {
        marker = &local_marker;
    }

    if (internal_object_get_markers_by_string_id(object_index, _string_id_global__infection_front, marker, 1, false) > 0)
    {
        result = true;
        if (dot_product3d(&marker->matrix.forward, global_up3d) > 0.0f)
        {
            up = true;
        }
    }

    if ((!result || !up) && internal_object_get_markers_by_string_id(object_index, _string_id_global__infection_back, marker, 1, false) > 0)
    {
        result = true;
        if (dot_product3d(&marker->matrix.forward, global_up3d) > 0.0f)
        {
            up = false;
        }
    }

    if (front_ref)
    {
        *front_ref = up;
    }

    return result;
}

// @address 0x56a358 ai_object_match_change_colors
extern "C" void ai_object_match_change_colors(long object_index, object_placement_data *placement_data)
{
    object_datum *object = (object_datum *)object_get(object_index);
    real_rgb_color *colors = (real_rgb_color *)object_header_block_get(object, &object->change_colors);
    if (colors)
    {
        short count = (short)((int)(object->change_colors.size / sizeof(real_rgb_color)) / 2);
        for (short i = 0; i < count; i++)
        {
            placement_data->change_color_overrides[i] = colors[i];
            placement_data->change_color_override_mask |= 1 << i;
        }
    }
}



static __forceinline void ai_actions_actor_scream(long actor_index, short scream_type)
{
    long unit_index = datum_get<actor_datum>(actor_data, actor_index)->unit_index;
    if (unit_index != -1)
        ::unit_scream(unit_index, scream_type, -1, _dialogue_priority_scream, 0, 0);
}

static __forceinline unsigned long ai_actions_teams_are_friendly(e_game_team team_a, e_game_team team_b)
{
    if (team_a == team_b)
        return true;
    return game_team_is_ally(team_a, team_b);
}
// @address 0x56a140 ?actor_resurrect@@YAJJFFF@Z
long actor_resurrect(long biped_index, short team_index, short resurrection_type, short squad_index)
{
    long actor_index = -1;
    biped_datum *unit = (biped_datum *)object_get(biped_index);
    long character_index;
    if (unit->biped.character_definition_index != -1 && ai_actions_teams_are_friendly((e_game_team)unit->unit.team_index, (e_game_team)team_index))
        character_index = unit->biped.character_definition_index;
    else
        character_index =
            ((biped_definition *)tag_get(0, unit->object.definition_index))
                ->reanimation_character.index;
    if (character_index != -1) {
        actor_index = ::actor_create(biped_index, character_index, squad_index, false);
        if (actor_index != -1) {
            if (squad_index == -1) {
                actor_set_active(actor_index, true);
                actor_set_team(actor_index, team_index);
            }
            action_request request;
            memset(&request, 0, sizeof(request));
            request.type = _action_resurrect;
            request.resurrect.thrash_ticks = (short)game_seconds_integer_to_ticks(3);
            request.resurrect.type = resurrection_type;
            if (action_submit(biped_index, &request)) {
                unit = (biped_datum *)object_get(biped_index);
                if (*(long *)((char *)unit + unit->unit.speech_storage.offset) == -1)
                    actor_select_character_voice(character_index, biped_index);
                actor_customize_unit(character_index, biped_index, -1, -1, -1, -1);
                ai_actions_actor_scream(actor_index, _vocalization_scream_reanimate);
                c_dialogue_event event(_dialogue_reanimate, biped_index, -1, -1, -1, 0);
                ai_dialogue_event(&event);
            } else {
                actor_delete(actor_index, false);
                actor_index = -1;
            }
        }
    }
    return actor_index;
}

// @address 0x569378 actor_berserk
extern "C" void actor_berserk(long actor_index, bool berserk, bool immediate)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    if (berserk == (unsigned char)actor->desired_berserk)
        return;
    character_charge_properties *charge = character_definition_charge_multi_properties_get(actor_index);
    actor->desired_berserk = berserk;
    bool found = false;
    actor->berserk_ticks = -1;
    if (immediate)
        actor->berserk = berserk;
    if (charge)
    {
        if (berserk)
            actor->berserk_ticks = (short)(int)((float)TLS_GAME_TIME_GLOBALS->tick_rate * charge->berserk_cooldown_time + 0.5f);
        if (actor->unit_index != -1)
        {
            long object_index = -1;
            if (berserk)
            {
                if (charge->berserk_weapon.index != -1)
                {
                    unit_datum *unit = (unit_datum *)object_get(actor->unit_index);
                    for (short i = 0; i < 4; i++)
                    {
                        long weapon_index = unit->unit.weapon_object_indices[i];
                        if (weapon_index != -1
                            && ((weapon_datum *)object_get(weapon_index))->definition_index == charge->berserk_weapon.index)
                        {
                            found = true;
                            unit->unit.desired_weapon_indices[_unit_weapon_set_primary] = (char)i;
                            break;
                        }
                    }
                    if (!found)
                    {
                        object_placement_data placement;
                        object_placement_data_new(&placement, charge->berserk_weapon.index, actor->unit_index, 0);
                        object_index = object_new(&placement);
                        if (object_index != -1 && !unit_add_weapon_to_inventory(actor->unit_index, object_index, _unit_add_weapon_silently))
                        {
                            object_delete(object_index);
                            object_index = -1;
                        }
                    }
                }
            }
            else
            {
                object_index = unit_get_current_backpack_weapon(actor->unit_index);
            }
            if (object_index != -1)
            {
                unit_datum *unit = (unit_datum *)object_get(actor->unit_index);
                for (short i = 0; i < 4; i++)
                {
                    if (unit->unit.weapon_object_indices[i] == object_index)
                    {
                        unit->unit.desired_weapon_indices[_unit_weapon_set_primary] = (char)i;
                        found = true;
                        actor->desired_stowed = false;
                        break;
                    }
                }
            }
        }
    }
    if (!found)
        actor->desired_stowed = berserk && (actor->stowed != 0 || actor_has_ranged_weapon(actor_index));
    if (!actor->swarm)
    {
        unit_datum *unit = (unit_datum *)object_get(actor->unit_index);
        if (berserk)
            unit->unit.unit_flags |= FLAG(_unit_ignore_hard_pings_bit);
        else
            unit->unit.unit_flags &= ~FLAG(_unit_ignore_hard_pings_bit);
    }
}

static __forceinline long ai_actions_seconds_to_ticks_round(float seconds)
{
    return (long)((float)TLS_GAME_TIME_GLOBALS->tick_rate * seconds + 0.5f);
}
// @address 0x568e00 ?execute@c_ai_action@@QAA?AW4e_ai_action_result@@J@Z
e_ai_action_result c_ai_action::execute(long actor_index)
{
    actor_datum *actor = &((actor_datum *)actor_data->data)[(unsigned short)actor_index];
    e_ai_action_result result = _ai_action_failed;
    action_request request1, request2, request3, request4;
    if (m_ai_action != _ai_action_none)
    {
        switch (m_ai_action)
        {
        case _ai_action_posture:
            if (actor->unit_index != -1)
            {
                s_posture_info *posture = posture_info_get_by_name(m_posture_name);
                if (posture)
                {
                    memset(&request1, 0, sizeof(request1));
                    request1.type = _action_posture;
                    request1.posture.mode_name = m_posture_name;
                    request1.posture.immediate = false;
                    request1.posture.use_posture_physics = posture->use_posture_physics;
                    if (m_point_valid && m_alignment.m_type != -1)
                    {
                        ai_point_get_position(&m_point, &request1.posture.point);
                        m_alignment.get(actor_index, _ai_direction_mode_alignment, 0, &request1.posture.alignment, 0, 0);
                        ai_reference_frame_transform_vector(m_point.reference_frame(), &request1.posture.alignment, &request1.posture.alignment);
                        request1.posture.point_and_alignment_valid = true;
                    }
                    else
                        request1.posture.point_and_alignment_valid = false;
                    if (action_submit(actor->unit_index, &request1))
                        result = _ai_action_finished;
                }
            }
            break;
        case _ai_action_corner:
            if (actor->unit_index != -1)
            {
                memset(&request2, 0, sizeof(request2));
                request2.type = m_corner.m_open ? _action_wall_lean_open : _action_wall_lean;
                request2.wall_lean.corner_type = m_corner.m_corner_type;
                if (m_point_valid && m_alignment.m_type != -1)
                {
                    ai_point_get_position(&m_point, &request2.wall_lean.point);
                    m_alignment.get(actor_index, _ai_direction_mode_alignment, 0, &request2.wall_lean.alignment, 0, 0);
                    ai_reference_frame_transform_vector(
                        m_point.reference_frame(), &request2.wall_lean.alignment, &request2.wall_lean.alignment);
                }
                else
                {
                    request2.wall_lean.point = actor->position.body_position;
                    memcpy(&request2.wall_lean.alignment, &actor->facing_vector, sizeof(actor->facing_vector));
                }
                if (action_submit(actor->unit_index, &request2))
                    result = _ai_action_finished;
            }
            break;
        case _ai_action_perch:
            if (m_point_valid && m_alignment.m_type != -1)
            {
                memset(&request3, 0, sizeof(request3));
                request3.type = _action_perch;
                request3.perch.perch_type = _perch_action_perch_left;
                if (m_alignment.get(actor_index, _ai_direction_mode_alignment, 0, &request3.perch.alignment, 0, 0))
                {
                    ai_point_get_position(&m_point, &request3.perch.point);
                    if (action_submit(actor->unit_index, &request3))
                        result = _ai_action_finished;
                }
            }
            break;
        case _ai_action_land:
        {
            memset(&request4, 0, sizeof(request4));
            request4.type = _action_land;
            ai_point_get_position(&m_point, &request4.land.point);
            memcpy(&request4.land.alignment, &actor->facing_vector, sizeof(actor->facing_vector));
            if (action_submit(actor->unit_index, &request4))
                result = _ai_action_finished;
            break;
        }
        case _ai_action_animation:
        {
            bool ready = true;
            actor->flags |= FLAG(_actor_control_free_facing_vector_bit);
            actor->flags &= ~FLAG(_actor_control_moving_bit);
            actor->suppress_shooting_ticks = (short)ai_actions_seconds_to_ticks_round(2.0f);
            result = _ai_action_in_progress;
            if (m_alignment.m_type != -1)
            {
                real_vector3d forward;
                if (m_alignment.get(actor_index, _ai_direction_mode_alignment, 0, &forward, 0, 0))
                    { const float &threshold = 0.98f;
                    ready = dot_product3d(&actor->facing_vector, &forward) > threshold; }
                else
                    result = _ai_action_failed;
            }
            if (result == _ai_action_in_progress)
            {
                if (ready)
                    result = (e_ai_action_result)((actor_impulse_submit(actor_index, m_animation_name, 0, 0) == 0) + 1);
                else
                {
                    actor->flags |= FLAG(_actor_control_moving_forced_by_aiming_bit);
                    actor->aim_type = _aim_type_facing_fixed;
                    actor->aim_direction = m_alignment;
                    actor->move_face_exactly = true;
                }
            }
            break;
        }
        case _ai_action_face:
            if (m_alignment.m_type != -1)
            {
            if (--m_ticks <= 0)
                result = _ai_action_finished;
            else
            {
                actor->flags |= FLAG(_actor_control_free_facing_vector_bit);
                actor->flags &= ~FLAG(_actor_control_moving_bit);
                actor->suppress_shooting_ticks = (short)ai_actions_seconds_to_ticks_round(2.0f);
                actor->flags |= FLAG(_actor_control_moving_forced_by_aiming_bit);
                actor->aim_type = _aim_type_facing_fixed;
                actor->aim_direction = m_alignment;
                actor->move_face_exactly = true;
                result = _ai_action_in_progress;
            }
            }
            else
                result = _ai_action_failed;
            break;
        default:
            UNREACHABLE();
        }
    }
    return result;
}


static __forceinline void ai_actions_action_clear(c_ai_action *action)
{
    action->m_ai_action = _ai_action_none;
    action->m_point_valid = false;
    action->m_pad0 = false;
    action->m_ticks = 0;
    action->m_animation_name = 0;
    action->m_point.set(global_origin3d);
    action->m_alignment.clear();
}

// @address 0xd7248 ?process_pending_ground_actions@@YA_NJ@Z
bool process_pending_ground_actions(long actor_index)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    bool result = false;

    if (actor->unit_index != NONE)
    {
        const long &weapon_index = actor_get_weapon(actor_index);
        if (weapon_index != NONE)
            actor->stowed = false;
    }

    if (actor->unit_index != NONE)
    {
        long motor_program = mover_get_motor_program(actor->unit_index);
        if (motor_program == _motor_program_biped_ground)
        {
            bool berserk = actor->desired_berserk;
            if (actor->berserk != berserk)
            {
                if (berserk)
                {
                    action_request request;
                    csmemset(&request, 0, sizeof(request));
                    request.type = _action_berserk;
                    request.berserk.stow_weapon = unit_get_current_backpack_weapon(actor->unit_index) == NONE && actor_has_ranged_weapon(actor_index);
                    if (action_submit(actor->unit_index, &request))
                    {
                        ai_actions_actor_scream(actor_index, _vocalization_roar_berserk);
                        c_dialogue_event event(_dialogue_berserk, actor->unit_index, NONE, NONE, NONE, NULL);
                        ai_dialogue_event(&event);
                    }
                    result = true;
                }
                actor->berserk = actor->desired_berserk;
            }
        }
    }

    if (!motor_animation_busy(actor->unit_index))
    {
        if (!result && actor->stowed != actor->desired_stowed)
        {
            if (actor->desired_stowed)
            {
                action_submit(actor->unit_index, _action_stow);
                actor->stowed = true;
            }
            else
            {
                bool facing = true;
                c_ai_direction direction;
                csmemset(&direction, 0, sizeof(direction));
                if (actor->target_prop_index != NONE && actor->commands_active_list == NONE && actor->root_vehicle_index == NONE)
                {
                    direction.clear();
                    direction.to_target();
                    real_vector3d vector;
                    if (direction.get(actor_index, _ai_direction_mode_alignment, NULL, &vector, NULL, NULL))
                        facing = dot_product3d(&actor->facing_vector, &vector) > 0.9f;
                }
                if (facing)
                {
                    action_request request;
                    csmemset(&request, 0, sizeof(request));
                    request.berserk.stow_weapon = !actor_should_lower_weapon(actor_index);
                    request.type = _action_draw;
                    if (action_submit(actor->unit_index, &request))
                        actor->stowed = false;
                }
                else if (direction.m_type != NONE)
                {
                    actor->flags |= FLAG(_actor_control_moving_forced_by_aiming_bit);
                    actor->aim_type = _aim_type_facing_fixed;
                    actor->aim_direction = direction;
                    actor->move_face_exactly = true;
                }
            }
            result = true;
        }

        if (!result && mover_get_motor_program(actor->unit_index) == _motor_program_biped_ground)
        {

            if (actor->actions.m_ai_action != _ai_action_none && actor->actions.execute(actor_index) != _ai_action_in_progress)
                ai_actions_action_clear(&actor->actions);
        }
    }
    return result;
}

static __forceinline real_vector3d *ai_actions_project_vector_onto_plane3d(const real_vector3d *vector, const real_plane3d *plane, real_vector3d *result)
{
    real_vector3d side;
    cross_product3d(&plane->normal, vector, &side);
    cross_product3d(&side, &plane->normal, result);
    return result;
}



// match: 0x569898: shared mover helpers change register allocation (35 words)
static __forceinline unit_datum *ai_direction_object_get(long object_index)
{
    return (unit_datum *)((object_header_datum *)object_header_data->data)[DATUM_INDEX_TO_ABSOLUTE_INDEX(object_index)].datum;
}

static __forceinline long ai_actions_mover_get_motor_program_state(long unit_index)
{
    unit_datum *unit = ai_direction_object_get(unit_index);
    long *motor_program = (long *)((char *)unit + unit->unit.motor_state.offset);
    return *motor_program;
}

// Local twin of mover_has_variable_camera_up (motor/mover_inline.h): the shared
// spelling changes actor_evade's register allocation (35 words differ).
static __forceinline bool ai_actions_mover_has_variable_camera_up(long unit_index)
{
    bool variable_up = false;
    long motor_program = ai_actions_mover_get_motor_program_state(unit_index);
    if (motor_program == _motor_program_biped_climb || motor_program == _motor_program_biped_leap)
        variable_up = true;
    return variable_up;
}

// @address 0x569898 ?actor_evade@@YA_NJ@Z
bool actor_evade(long actor_index)
{
    actor_datum *actor = &((actor_datum *)actor_data->data)[DATUM_INDEX_TO_ABSOLUTE_INDEX(actor_index)];
    bool result = false;

    if (actor->root_vehicle_index == NONE && !actor_move_animation_busy(actor_index) &&
        actor->target_prop_index != NONE && !actor->in_midair && actor->unit_index != NONE)
    {
        unit_datum *unit = (unit_datum *)((object_header_datum *)object_header_data->data)[DATUM_INDEX_TO_ABSOLUTE_INDEX(actor->unit_index)].datum;
        prop_ref_datum *prop_ref = &((prop_ref_datum *)prop_ref_data->data)[DATUM_INDEX_TO_ABSOLUTE_INDEX(actor->target_prop_index)];
        prop_state *state = prop_state_get(prop_ref);

        real_vector3d avoidance_vector;
        vector_from_points3d(&actor->position.body_position, &state->body_position, &avoidance_vector);

        real_vector3d alignment_vector;
        if (ai_actions_mover_get_motor_program_state(actor->unit_index) != _motor_program_biped_flying)
        {
            real_plane3d plane;
            plane3d_from_point_and_normal(&plane, &actor->position.body_position, &unit->object.up);
            ai_actions_project_vector_onto_plane3d(&avoidance_vector, &plane, &alignment_vector);
        }
        else
        {
            alignment_vector = avoidance_vector;
        }
        normalize3d(&alignment_vector);
        normalize3d(&avoidance_vector);

        float facing_dot;
        if (ai_actions_mover_has_variable_camera_up(actor->unit_index))
            facing_dot = 1.0f;
        else
            facing_dot = dot_product3d(&alignment_vector, &actor->facing_vector);

        if (facing_dot > 0.4f)
        {
            short evade_direction = ai_actions_mover_has_variable_camera_up(actor->unit_index) ? _actor_evade_random_all : _actor_evade_random_side;
            bool blocked;
            if (actor_move_find_evasion_direction(actor_index, &avoidance_vector, &alignment_vector, &evade_direction, 0.0f, &blocked))
            {
                long impulse;
                switch (evade_direction)
                {
                case _actor_evade_left:
                    impulse = _string_id_global__evade_left;
                    break;
                case _actor_evade_right:
                    impulse = _string_id_global__evade_right;
                    break;
                case _actor_evade_forward:
                    impulse = _string_id_global__evade_front;
                    break;
                case _actor_evade_back:
                    impulse = _string_id_global__evade_back;
                    break;
                default:
                    UNREACHABLE();
                }
                result = actor_impulse_submit(actor_index, impulse, 0, &alignment_vector);
            }
        }
    }
    return result;
}

struct character_vitality_properties;

// @rdata 0x82021784
static const float k_ai_actions_resurrection_max_distance = 3.402823466e+38f;
// @rdata 0x820222ec
static const float k_ai_actions_resurrection_search_radius = 1.0f;

static __forceinline long ai_actions_resurrection_weapon_get(long unit_index, short inventory_index)
{
    unit_datum *unit = (unit_datum *)object_get(unit_index);
    long weapon_index = -1;
    if (inventory_index != -1)
        weapon_index = unit->unit.weapon_object_indices[inventory_index];
    return weapon_index;
}

static __forceinline float ai_actions_resurrection_distance3d(const real_point3d *a, const real_point3d *b)
{
    float x = b->x - a->x;
    float y = b->y - a->y;
    float z = b->z - a->z;
    return sqrtf(y * y + (z * z + x * x));
}

// @address 0x56a428
bool ai_handle_resurrection(long biped_index)
{
    unit_datum *unit = (unit_datum *)object_get(biped_index);
    bool result = false;
    if (unit->unit.actor_index != -1)
    {
        long actor_index = unit->unit.actor_index;
        actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
        if (actor->character_definition_index != -1)
        {
            character_definition *character =
                (character_definition *)tag_get(0, actor->character_definition_index);
            if (character->unit_reference.index != -1 && character->unit_reference.index != unit->object.definition_index)
            {
                object_placement_data placement;
                long new_unit_index = -1;
                long old_unit_index = biped_index;
                object_placement_data_new(&placement, character->unit_reference.index, -1, 0);
                object_get_origin(old_unit_index, &placement.position);
                object_get_orientation(old_unit_index, &placement.forward, &placement.up);
                placement.variant_name = 0;
                ai_object_match_change_colors(old_unit_index, &placement);
                new_unit_index = object_new(&placement);
                if (new_unit_index != -1)
                {
                    actor_select_character_voice(actor->character_definition_index, new_unit_index);
                    actor_customize_unit(actor->character_definition_index, new_unit_index, -1, -1, -1, -1);
                    actor_attach_unit(actor_index, new_unit_index);
                    actor_impulse_submit(actor_index, _string_id_global__resurrect_front, 0, 0);
                    unit_datum *new_unit = (unit_datum *)object_get(new_unit_index);
                    c_animation_manager *animation = (c_animation_manager *)object_header_block_get(new_unit, &new_unit->object.animation);
                    animation->m_animation_node_interpolator.m_seconds_elapsed = 0.0f;
                    animation->m_animation_node_interpolator.m_flags = 0;
                    animation->m_animation_node_interpolator.m_seconds_total = 0.0f;
                    object_wake(new_unit_index);
                    object_compute_node_matrices(new_unit_index);
                    if (object_has_muffins(old_unit_index))
                        muffins_transfer_to_new_object(old_unit_index, new_unit_index);
                    object_delete(old_unit_index);
                    result = true;
                }
            }
        }
        unit_datum *inventory_unit = (unit_datum *)object_get(biped_index);
        if (ai_actions_resurrection_weapon_get(biped_index, inventory_unit->unit.current_weapon_index) == -1)
        {
            float nearest_distance = k_ai_actions_resurrection_max_distance;
            long nearest_weapon_index = -1;
            long weapon_indices[8];
            short weapon_count = objects_in_sphere(
                0, _object_mask_weapon, &actor->position.body_location, &actor->position.head_position, k_ai_actions_resurrection_search_radius, weapon_indices, 8);
            for (short i = 0; i < weapon_count; i++)
            {
                long weapon_index = weapon_indices[i];
                unit_datum *weapon = (unit_datum *)object_get(weapon_index);
                float distance = ai_actions_resurrection_distance3d(&actor->position.body_position, &weapon->object.relative_position);
                if (distance < nearest_distance)
                {
                    nearest_distance = distance;
                    nearest_weapon_index = weapon_index;
                }
            }
            if (nearest_weapon_index == -1 && actor->character_definition_index != -1)
            {
                character_vitality_properties *vitality =
                    character_definition_vitality_properties_get(actor->character_definition_index);
                if (vitality && vitality->resurrect_weapon_reference.index != -1)
                {
                    object_placement_data placement;
                    object_placement_data_new(&placement, vitality->resurrect_weapon_reference.index, biped_index, 0);
                    nearest_weapon_index = object_new(&placement);
                }
            }
            if (nearest_weapon_index != -1)
                unit_add_weapon_to_inventory(biped_index, nearest_weapon_index, _unit_add_weapon_silently);
        }
        unit->unit.weapon_drop_delay_ticks = false;
    }
    return result;
}
