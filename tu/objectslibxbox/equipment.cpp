// objectslibxbox/equipment.obj: from the records 0xe5580 0xe55d8 0xeb108 0xeba28 0xec0f8 0x35a1f8 0x35a300 0x35a5e8 0x3648e0 0x471998 0x471a70
// @address 0x1201f5c x_persistent_global_data
// @address 0x1201e7c players_globals
// @flags /TP /O2 /Oc
#include "render/scripted_exposure.h"
#include "game/player_control_globals.h"
#include "animations/animation_playback_flags.h"
#include "camera/camera_scripting.h"
#include "camera/terminal_camera_tuning.h"
#include "objects/object_damage_flags.h"
#include "math/real_math_types.h"
#include "objects/object_header.h"
#include "tag_files/tag_groups.h"
#include "game/game_globals_storage.h"
#include "tag_files/tag_types.h"
#include "objects/object_types.h"
#include "objects/object_reference_types.h"
#include "memory/data_types.h"
#include "cseries/cseries.h"
#include <stdlib.h>
#include <string.h>
#include <new>
#include "math/matrix_math_types.h"
#include "cseries/cseries_wrapped.h"
#include "units/unit_types.h"
#include "game/game.h"
#include "game/players.h"
#include "motor/action_system.h"
#include "objects/objects.h"
#include "objects/object_animation_manager_inline.h"
#include "simulation/game_interface/simulation_game_action.h"
#include "sound/game_sound.h"
#include "units/units.h"
#include "camera/director.h"
#include "effects/effects.h"
#include "effects/effect_creation.h"
#include "items/equipment.h"
#include "items/weapons.h"
#include "math/periodic_functions.h"
#include "objects/damage.h"
#include "ai/ai.h"
#include "render/camera_fx_settings.h"
#include "objects/object_datum.h"
#include "sound/game_sound_definitions.h"
#include "game/player_types.h"
#include "memory/tls_globals.h"
#include "physics/havok_component_access.h"
#include "items/item_types.h"
#include "camera/camera_script_globals_types.h"
#include "items/equipment_definitions.h"
#include "items/equipment_globals.h"
#include "game/players_globals_types.h"
#include "game/player_control_types.h"
#include "render/camera_fx_globals.h"
#include "interface/chud/chud_persistent_global_data.h"
#include "scenario/scenario_weapon_types.h"
#include "animations/animation_manager.h"
#include "objects/damage_response_types.h"
#include "objects/damage_data.h"
#include "devices/device_terminals.h"
#include "game/game_time_access.h"
#include <math.h>
#include "tag_files/tag_index.h"
#include "units/action_request.h"
#include "physics/havok_component_class.h"
#include "math/real_math_constants.h"
#include "math/random_math_range.h"
#include "memory/data_typed_access.h"
#include "math/real_math.h"
#include "tag_files/string_ids.h"
#include "effects/effect_deterministic_types.h"
#include "motor/state_change_flag_bits_types.h"
#include "simulation/game_interface/simulation_game_object_data_types.h"
#include "objects/damage_reporting_types.h"
// @address 0xf53d8 ?equipment_remaining_charges@@YAJJ@Z
// @address 0xfb880 ?equipment_active_fraction@@YAMJ@Z
// @address 0x488910 ?get_zone_index@c_chud_equipment_effect_manager@@QAAJJ@Z


struct s_equipment_transition_data { float transition_scale; float transition_time; };

static __forceinline bool equipment_state_playback_complete(const c_animation_manager *manager)
{
    bool complete = manager->m_state_channel.playback_complete();
    return complete;
}

// match: 0xfb880, 0xfaf60: named half preserves the constant base and register allocation.
static __forceinline long equipment_seconds_to_ticks_round(float seconds)
{
    return (long)(seconds * (float)game_time_globals->tick_rate + k_real_half);
}

// match: 0xfaf60: retain the direct game-time TLS reads; tls_game_time_globals() changes the phantom-update schedule.

long equipment_remaining_charges(long equipment_index)
{
    equipment_datum *equipment = (equipment_datum *)object_get_and_verify_type(equipment_index, NONE);
    equipment_definition *definition = (equipment_definition *)tag_get(0, equipment->item.object.definition_index);
    if (definition->charges == -1)
        return -1;
    return definition->charges - equipment->charges_used;
}

float equipment_active_fraction(long equipment_index)
{
    equipment_datum *equipment = (equipment_datum *)object_get_and_verify_type(equipment_index, NONE);
    equipment_definition *definition = (equipment_definition *)tag_get(0, equipment->item.object.definition_index);
    float fraction = 0.0f;
    if (equipment->last_use_time != -1 && definition->duration > 0.001f)
    {
        long duration_ticks = equipment_seconds_to_ticks_round(definition->duration);
        if (duration_ticks < 1)
            duration_ticks = 1;
        fraction = k_real_one - (float)((game_time_get() - equipment->last_use_time) / duration_ticks);
    }
    fraction = MIN(MAX(fraction, 0.0f), k_real_one);
    return fraction;
}

// @address 0xfbf50 ?equipment_compute_function_value@@YA_NJJJPAMPA_N1@Z
bool equipment_compute_function_value(long object_index, long function_type, long function_owner_definition_index, float *value_out, bool *active_out, bool *)
{
    bool handled = false;
    float zero = 0.0f;
    float one = 1.0f;
    float value = zero;
    equipment_datum *equipment = (equipment_datum *)object_get_and_verify_type(object_index, NONE);
    if (function_type != _string_id_global__age)
    {
        if (function_type == _string_id_global__death)
        {
            equipment_definition *definition = (equipment_definition *)tag_get(0, equipment->item.object.definition_index);
            if (definition->equipment_types[_equipment_type_proximity_mine].count != 0)
            {
                s_equipment_type_proximity_mine *mine = (s_equipment_type_proximity_mine *)definition->equipment_types[_equipment_type_proximity_mine].address;
                game_time_globals_definition *game_time = game_time_globals;
                float elapsed = (float)(double)(game_time->time - equipment->last_use_time) * game_time->tick_length;
                float remaining = mine->self_destruct_time - elapsed > zero ? mine->self_destruct_time - elapsed : zero;
                value = one - remaining / 5.0f;
                handled = true;
            }
        }
    }
    else
    {
        game_time_globals_definition *game_time = game_time_globals;
        float elapsed = (float)(double)(game_time->time - equipment->game_time_at_creation) * game_time->tick_length;
        value = elapsed / 5.0f;
        handled = true;
    }
    if (handled)
    {
        value = MIN(MAX(value, zero), one);
        *value_out = value;
        *active_out = value > zero;
    }
    return handled;
}

long c_chud_equipment_effect_manager::get_zone_index(long datum_index)
{
    long free_index = -1;
    long index;
    for (index = 0; index < k_max_noisemaker_zone_count; index++)
    {
        s_noisemaker_zone *zone = &m_noisemaker_zones[index];
        if (!zone->valid && free_index == -1)
            free_index = index;
        if (zone->datum_index == datum_index)
            break;
    }
    if (index == k_max_noisemaker_zone_count)
        return free_index;
    return index;
}


__forceinline void c_chud_equipment_effect_manager::add_noisemaker_zone(long datum_index, const real_point3d *position, float blip_radius,
    float flash_radius, long blip_count)
{
    long time = game_time_get();
    BLAM_ASSUME(time >= 0);
    long zone_index = get_zone_index(datum_index);
    if (zone_index != -1)
    {
        s_noisemaker_zone *zone = &m_noisemaker_zones[zone_index];
        if (!zone->valid)
        {
            zone->start_time = time;
            zone->valid = true;
        }
        zone->datum_index = datum_index;
        zone->updated_this_tick = true;
        zone->position = *position;
        zone->blip_radius = blip_radius;
        zone->flash_radius = flash_radius;
        zone->blip_count = blip_count;
    }
}

// @address 0x4889e8 ?noisemaker_zone_calculate_blip@c_chud_equipment_effect_manager@@QAAXJJPATreal_point3d@@@Z
void c_chud_equipment_effect_manager::noisemaker_zone_calculate_blip(long zone_index, long blip_index, real_point3d *blip_position)
{
    s_noisemaker_zone *zone = &m_noisemaker_zones[zone_index];
    unsigned long seed = ((blip_index << 12) ^ blip_index) << 4 ^ zone->datum_index ^ zone->start_time;
    float time = (float)(game_time_get() - zone->start_time) * 0.05f / (float)game_time_globals->tick_rate;
    float angle_offset = (float)((random_seed_next(&seed) >> 16) % 1000) * 0.01f;
    float angle_phase = (float)((random_seed_next(&seed) >> 16) % 1000) * 0.01f;
    float radius_phase = (float)((random_seed_next(&seed) >> 16) % 1000) * 0.01f;
    float direction = (float)((random_seed_next(&seed) >> 16) % 1000) * 0.001f > 0.5f ? 1.0f : -1.0f;
    float angle = periodic_function_evaluate(_periodic_function_wander, angle_phase + time) * direction * 0.9424779f + angle_offset;
    float radius = periodic_function_evaluate(_periodic_function_wander, radius_phase + time) * zone->blip_radius;
    blip_position->x = (float)cos(angle) * radius + zone->position.x;
    float sine = (float)sin(angle);
    blip_position->z = zone->position.z;
    blip_position->y = sine * radius + zone->position.y;
}

struct s_animation_event_data;
// @address 0x3700d0 ?equipment_new@@YA_NJPAUobject_placement_data@@PA_N@Z
bool equipment_new(long equipment_index, object_placement_data *, bool *)
{
    equipment_datum *datum = (equipment_datum *)object_get_and_verify_type(equipment_index, NONE);
    equipment_definition *definition = (equipment_definition *)tag_get(0, datum->item.object.definition_index);
    datum->game_time_at_creation = game_time_get();
    datum->last_use_time = definition->charges != 0 ? -1 : datum->game_time_at_creation;
    s_equipment_datum *equipment = (s_equipment_datum *)datum;
    const s_damage_owner &owner = *damage_owner_unknown();
    equipment->creator_damage_owner = owner;
    equipment->looping_effect_index = -1;
    float fraction = equipment_active_fraction(equipment_index);
    long state;
    if (fraction == 0.0f)
        state = _string_id_global__idle;
    else
        state = _string_id_global__emitting;
    datum = (equipment_datum *)object_get_and_verify_type(equipment_index, NONE);
    equipment = (s_equipment_datum *)datum;
    if ((unsigned short)equipment->item.object.animation.offset != 0xffff) {
        c_animation_manager *manager = (c_animation_manager *)((char *)datum + (short)equipment->item.object.animation.offset);
        manager->set_goal(_string_id_global__current, _string_id_global__current, _string_id_global__current, state, FLAG(_allow_default_state) | FLAG(_ignore_weapon), k_animation_playback_looping_flags);
    }
    return true;
}

// @address 0x3701d8 ?equipment_place@@YAXJPAUs_scenario_equipment@@@Z
void equipment_place(long equipment_index, s_scenario_equipment *scenario_equipment)
{
    equipment_datum *equipment = (equipment_datum *)object_get(equipment_index);
    object_set_invalid_for_recycling(equipment_index, true);
    bool flag_clear = (scenario_equipment->equipment_flags & 4) == 0;
    if (flag_clear)
        equipment->item.inventory_flags |= FLAG(_item_does_not_accelerate_bit);
    else
        equipment->item.inventory_flags &= ~FLAG(_item_does_not_accelerate_bit);
}

struct s_animation_event_data;

union real_rgb_color;
struct effect_vector_field;

// @rdata 0x8202a6fc
static const float equipment_default_transition_time = 4.0f;

// @address 0x3704c0 equipment_activate
extern "C" unsigned char equipment_activate(long equipment_index, long owner_unit_index, long network_predicted)
{
    bool result = false;
    bool use_effects = true;
    equipment_datum *equipment = (equipment_datum *)object_get_and_verify_type(equipment_index, NONE);
    long definition_index = equipment->item.object.definition_index;
    equipment_definition *definition = (equipment_definition *)tag_get(0, definition_index);
    if (equipment_active_fraction(equipment_index) == 0.0f)
    {
        unsigned char has_charges = (equipment_remaining_charges(equipment_index) != 0);
        if (has_charges != 0)
        {
            long which = 0;
            e_equipment_type type = equipment_definition_get_type(definition_index, 0);
            if (type != _equipment_type_none)
            {
                float one = 1.0f;
                long action_kind = _action_equipment;
                const real_vector3d *zero_vector = global_zero_vector3d;
                do
                {
                    which = which + 1;
                    switch (type)
                    {
                    case _equipment_type_super_shield:
                        if (owner_unit_index == -1)
                            break;
                        {
                            equipment_definition *shield_definition = (equipment_definition *)tag_get(0, equipment->item.object.definition_index);
                            ((unit_datum *)object_get_and_verify_type(owner_unit_index, NONE))->object.shield_vitality =
                                ((s_equipment_type_super_shield *)shield_definition->equipment_types[_equipment_type_super_shield].address)->shield_ceiling_multiplier;
                        }
                        result = true;
                        break;
                    case _equipment_type_multiplayer_powerup:
                        break;
                    case _equipment_type_spawner:
                        if (owner_unit_index == -1)
                            break;
                        {
                            equipment_definition *action_definition = (equipment_definition *)tag_get(0, equipment->item.object.definition_index);
                            if (((s_equipment_type_spawner *)action_definition->equipment_types[_equipment_type_spawner].address)->spawned_object_definition.index == -1)
                                break;
                            action_request request;
                            csmemset(&request, 0, sizeof(request));
                            request.type = (e_action)action_kind;
                            request.equipment.spawner_object_definition_index = equipment->item.object.definition_index;
                            request.equipment.network_predicted = 0;
                            request.equipment.network_death_equipment = 0;
                            request.equipment.network_throw_immediate = 0;
                            memcpy(&request.equipment.network_aiming_origin, zero_vector, sizeof(request.equipment.network_aiming_origin));
                            request.equipment.network_aiming_vector = *zero_vector;
                            result = action_submit(owner_unit_index, (const action_request *)&request);
                            use_effects = (result == 0);
                        }
                        break;
                    case _equipment_type_proximity_mine:
                    case _equipment_type_motion_tracker_noise:
                        result = true;
                        break;
                    case _equipment_type_invisibility_mode:
                    {
                        equipment_definition *transition_definition = (equipment_definition *)tag_get(0, equipment->item.object.definition_index);
                        s_equipment_transition_data *transition = (s_equipment_transition_data *)transition_definition->equipment_types[_equipment_type_invisibility_mode].address;
                        if (owner_unit_index == -1)
                            break;
                        long player_index = ((unit_datum *)object_get_and_verify_type(owner_unit_index, NONE))->unit.player_index;
                        if (player_index == -1)
                            break;
                        float transition_time = (transition->transition_time > 0.0f) ? transition->transition_time : equipment_default_transition_time;
                        float transition_scale = transition->transition_scale;
                        player_datum *player = datum_get_typed<player_datum>(tls_player_data(), player_index);
                        long target_unit_index = player->unit_index;
                        if (target_unit_index != -1 && !(transition_scale <= 0.0f))
                        {
                            player->active_camo_activation_time = game_time_get();
                            player->active_camo_duration_seconds = transition_scale;
                            unit_active_camouflage_enable(target_unit_index, transition_time, false);
                            result = true;
                        }
                        else
                            result = true;
                    }
                        break;
                    case _equipment_type_invincibility:
                    case _equipment_type_treeoflife:
                        result = true;
                        break;
                    default:
                        // match: 0x3704c0: unreachable hint omits dead branch check
                        __assume(0);
                        break;
                    }
                    if (result != 0)
                    {
                        equipment->last_use_time = game_time_get();
                        simulation_action_object_update(equipment_index, FLAG(_simulation_object_update_translational_velocity_bit));
                        if (use_effects != 0)
                        {
                            long sound_index = definition->activate_sound_index;
                            if (sound_index != -1)
                                unspatialized_impulse_sound_new(sound_index, one);
                            long effect_index = definition->activate_effect_index;
                            if (effect_index != -1 && owner_unit_index != -1)
                            {
                                long effect_storage;
                                c_tag_index *effect = new (&effect_storage) c_tag_index(effect_index);
                                effect_new_from_object(*effect, 0, 0, owner_unit_index, one, one, 0, 0, _effect_deterministic);
                            }
                            if (definition->charges != 0)
                                equipment->charges_used = equipment->charges_used + 1;
                        }
                    }
                    type = equipment_definition_get_type(equipment->item.object.definition_index, which);
                } while (type != _equipment_type_none);
            }
        }
        object_activate(equipment_index);
    }
    return result;
}

// @address 0xf5430 ?equipment_update@@YAXJJ@Z
void equipment_update(long equipment_index, long owner_unit_index)
{
    equipment_datum *equipment = (equipment_datum *)object_get_and_verify_type(equipment_index, NONE);
    if ((_rotl(equipment->item.object.damage_flags, 32 - _object_dead_bit) & 1) == 0)
    {
        long which = 0;
        long type = equipment_definition_get_type(equipment->item.object.definition_index, 0);
        if (type != -1)
        {
            float half = 0.5f;
            do
            {
                which++;
                switch (type)
                {
                case _equipment_type_super_shield: break;
                case _equipment_type_multiplayer_powerup: break;
                case _equipment_type_spawner: break;
                case _equipment_type_proximity_mine: break;
                case _equipment_type_motion_tracker_noise: break;
                case _equipment_type_showme: break;
                case _equipment_type_invisibility_mode: break;
                case _equipment_type_invincibility:
                {
                    equipment_definition *definition = (equipment_definition *)tag_get(0, equipment->item.object.definition_index);
                    s_equipment_type_invincibility *invincibility = (s_equipment_type_invincibility *)definition->equipment_types[_equipment_type_invincibility].address;
                    if (equipment->last_use_time != -1)
                    {
                        long elapsed = game_time_get() - equipment->last_use_time;
                        long duration_ticks = (long)(invincibility->shield_recharge_time * (float)game_time_globals->tick_rate + half) - 1;
                        long end_ticks = (long)(definition->duration * (float)game_time_globals->tick_rate + half);
                        if (elapsed == 0 && invincibility->activation_effect.index != -1)
                        {
                            long tag_storage;
                            c_tag_index *tag = new (&tag_storage) c_tag_index(invincibility->activation_effect.index);
                            effect_new_from_object(*tag, 0, 0, owner_unit_index, 0.0f, 0.0f, 0, 0, _effect_deterministic);
                        }
                        if (elapsed + 1 == end_ticks && invincibility->ending_effect.index != -1)
                        {
                            long tag_storage;
                            c_tag_index *tag = new (&tag_storage) c_tag_index(invincibility->ending_effect.index);
                            effect_new_from_object(*tag, 0, 0, owner_unit_index, 0.0f, 0.0f, 0, 0, _effect_deterministic);
                        }
                        if (invincibility->ongoing_effect.index != -1)
                        {
                            if (equipment->looping_effect_index == -1)
                            {
                                long tag_storage;
                                c_tag_index *tag = new (&tag_storage) c_tag_index(invincibility->ongoing_effect.index);
                                equipment->looping_effect_index = effect_new_from_object(*tag, 0, 0, owner_unit_index, 0.0f, 0.0f, 0, 0, _effect_not_deterministic);
                            }
                            else
                                effect_ping(equipment->looping_effect_index, invincibility->ongoing_effect.index, 0.0f, 0.0f, false);
                        }
                        if (elapsed >= 0 && elapsed <= duration_ticks && owner_unit_index != -1)
                        {
                            s_unit_datum *unit = (s_unit_datum *)object_get_and_verify_type(owner_unit_index, NONE);
                            if (duration_ticks > 0)
                            {
                                const float &recharge = 1.0f / (float)duration_ticks;
                                float vitality = unit->object.shield_vitality + recharge;
                                if (vitality > 1.0f)
                                    vitality = 1.0f;
                                unit->object.shield_vitality = vitality;
                            }
                            else
                                unit->object.shield_vitality = 1.0f;
                        }
                    }
                    break;
                }
                case _equipment_type_treeoflife: break;
                // match: 0xf5430: unreachable hint omits dead branch check
                default: __assume(0); break;
                }
                type = equipment_definition_get_type(equipment->item.object.definition_index, which);
            } while (type != -1);
        }
    }
}

static __forceinline void havok_component_wake_all_bodies_in_phantoms(c_havok_component *component)
{
    for (long body_index = 0; body_index < component->get_bodies_in_phantoms_count(); body_index++)
    {
        long object_index = (*component->m_bodies_in_phantom)[body_index].object_index;
        if (object_index != -1)
            object_set_at_rest(object_index, false);
    }
}

// Note: accepted C bridge differs from other callers' response and argument types.
static __forceinline void object_deplete_body(long object_index, const s_damage_owner *depleter, unsigned char damage_reporting_info)
{
    s_damage_response_data response;
    memset(&response, 0, sizeof(response));
    object_deplete_body_internal(object_index, 0, depleter, &response, true, damage_reporting_info);
}

static __forceinline s_equipment_datum *equipment_get(long equipment_index)
{
    return (s_equipment_datum *)object_get_and_verify_type(equipment_index, NONE);
}

static __forceinline c_animation_manager *object_get_animation_manager(s_equipment_datum *object)
{
    return (c_animation_manager *)((char *)object + (short)object->item.object.animation.offset);
}

static __forceinline bool equipment_begin_animation_state(long equipment_index, long state_name, long goal_flags, unsigned long playback_flags)
{
    s_equipment_datum *equipment = equipment_get(equipment_index);
    bool result = false;
    if ((unsigned short)equipment->item.object.animation.offset != 0xffff)
        result = ((c_animation_manager *)((char *)equipment + (short)equipment->item.object.animation.offset))
                     ->set_goal(_string_id_global__current, _string_id_global__current, _string_id_global__current, state_name, goal_flags, playback_flags);
    return result;
}

static __forceinline bool equipment_animation_state_is_idle(long state)
{
    bool result = false;
    if (state == _string_id_global__idle)
        result = true;
    else if (state == _string_id_global__emitting)
        result = true;
    return result;
}

static __forceinline const s_equipment_type_proximity_mine *equipment_get_proximity_mine_definition(long equipment_definition_index)
{
    return (const s_equipment_type_proximity_mine *)((equipment_definition *)tag_get(0, equipment_definition_index))->equipment_types[_equipment_type_proximity_mine].address;
}

static __forceinline const s_equipment_type_motion_tracker_noise *equipment_get_orbit_definition(long definition_index)
{
    return (const s_equipment_type_motion_tracker_noise *)((equipment_definition *)tag_get(0, definition_index))->equipment_types[_equipment_type_motion_tracker_noise].address;
}

// @address 0xfaf60 ?equipment_update@@YA_NJ@Z
bool equipment_update(long equipment_index)
{
    s_equipment_datum *equipment = equipment_get(equipment_index);
    equipment_definition *definition = (equipment_definition *)tag_get(0, equipment->item.object.definition_index);
    float active_fraction = 0.0f;
    bool animation_updated = false;
    bool proximity_armed = false;
    bool phantoms_updated = false;

    bool phantom_active = equipment->item.object.m_physics_flags.test(_object_has_havok_shape_phantoms_bit);
    if (phantom_active && equipment->item.object.havok_component_index != -1)
    {
        long duration_ticks = equipment_seconds_to_ticks_round(definition->phantom_volume_activation_time);
        c_havok_component *component = havok_component_get(equipment->item.object.havok_component_index);
        long age = game_time_get() - equipment->last_use_time;
        if (duration_ticks != 0 && equipment->last_use_time != -1 && age == duration_ticks)
            object_set_at_rest(equipment_index, false);
        if (equipment->last_use_time == -1 || age >= duration_ticks)
        {
            havok_component_update_phantoms(component, true);
            phantoms_updated = true;
        }
    }

    if (!equipment->item.object.m_damage_flags.test(_object_dead_bit))
    {
        long type_index = 0;
        float fraction = equipment_active_fraction(equipment_index);
        active_fraction = fraction;
        if (object_has_animation_manager(equipment_index))
        {
            c_animation_manager *manager = object_get_animation_manager(equipment);
            long current_state = manager->get_state_name();
            long state = fraction == 0.0f ? _string_id_global__idle : _string_id_global__emitting;
            animation_updated = manager->update_state_animation(object_animation_callback, equipment_index, 0, NULL, NULL);
            if (!animation_updated || equipment_state_playback_complete(manager) ||
                current_state != state && equipment_animation_state_is_idle(current_state))
            {
                bool started = equipment_begin_animation_state(equipment_index, state, 130, 31);
                if (!started && manager->m_state_channel.valid())
                    manager->set_state_position_to_last_frame();
                animation_updated = started;
            }
            if (animation_updated)
                object_set_requires_motion(equipment_index);
        }

        e_equipment_type type;
        while ((type = equipment_definition_get_type(equipment->item.object.definition_index, type_index++)) != _equipment_type_none)
        {
            switch (type)
            {
            case _equipment_type_super_shield:
            case _equipment_type_multiplayer_powerup:
            case _equipment_type_spawner:
            case _equipment_type_showme:
            case _equipment_type_invisibility_mode:
            case _equipment_type_invincibility:
                break;
            case _equipment_type_proximity_mine:
            {
                if (equipment->last_use_time == -1 || game_is_predicted())
                    break;
                const s_equipment_type_proximity_mine *mine = equipment_get_proximity_mine_definition(equipment->item.object.definition_index);
                float age = game_ticks_to_seconds((float)(game_time_get() - equipment->last_use_time));
                proximity_armed = mine->self_destruct_time != 0.0f;
                if (mine->self_destruct_time != 0.0f && age > mine->self_destruct_time)
                {
                    if (equipment->item.object.havok_component_index != -1)
                        havok_component_wake_all_bodies_in_phantoms(havok_component_get(equipment->item.object.havok_component_index));
                    if (definition->deactivate_sound_index != -1)
                        object_impulse_sound_new(equipment_index, definition->deactivate_sound_index, -1, global_origin3d, global_forward3d, 1.0f);
                    s_damage_owner damage_owner = equipment->creator_damage_owner;
                    object_deplete_body(equipment_index, &damage_owner, 16);
                }
                else if (age > mine->arm_time)
                {
                    bool triggered = false;
                    if (equipment->item.object.havok_component_index != -1)
                    {
                        c_havok_component *component = havok_component_get(equipment->item.object.havok_component_index);
                        for (long body_index = 0; body_index < component->get_bodies_in_phantoms_count(); body_index++)
                        {
                            long object_index = (*component->m_bodies_in_phantom)[body_index].object_index;
                            if (object_index != -1 && object_index != equipment_index)
                            {
                                real_vector3d velocity;
                                object_get_localized_velocities(
                                    havok_component_get(equipment_get(object_index)->item.object.havok_component_index)->get_object_index(), &velocity,
                                    NULL, NULL, NULL);
                                float i_squared = velocity.i * velocity.i;
                                float speed_squared = (i_squared + velocity.j * velocity.j) + velocity.k * velocity.k;
                                if (speed_squared >= mine->minimum_velocity_to_trigger * mine->minimum_velocity_to_trigger)
                                {
                                    triggered = true;
                                    break;
                                }
                            }
                        }
                    }
                    if (triggered)
                    {
                        equipment->proximity_triggered_counter = (unsigned char)MIN(equipment->proximity_triggered_counter + 1, 254);
                        if (game_ticks_to_seconds((float)equipment->proximity_triggered_counter) > mine->trigger_time)
                        {
                            if (mine->explosion_effect.index != -1)
                            {
                                real_point3d center;
                                object_get_center_of_mass(equipment_index, &center);
                                long effect_storage;
                                c_tag_index *effect = new (&effect_storage) c_tag_index(mine->explosion_effect.index);
                                effect_new_from_point_vector(*effect, &center, global_up3d, global_up3d, _match_all_markers, _effect_deterministic, NULL, &equipment->item.object.location);
                            }
                            if (mine->explosion_damage_effect.index != -1)
                            {
                                s_damage_data damage;
                                damage_data_new(&damage, mine->explosion_damage_effect.index);
                                damage.location = equipment->item.object.location;
                                object_get_center_of_mass(equipment_index, &damage.origin);
                                damage.epicenter = damage.origin;
                                damage.direction = equipment->item.object.forward;
                                damage.area_of_effect_forward = equipment->item.object.forward;
                                damage.damage_reporting_info = _damage_reporting_type_proximity_mine << 2;
                                damage.damage_owner = equipment->creator_damage_owner;
                                area_of_effect_cause_damage(&damage, -1, -1);
                            }
                            object_deplete_body(equipment_index, damage_owner_unknown(), 236);
                        }
                    }
                    else
                    {
                        equipment->proximity_triggered_counter = 0;
                    }
                }
                break;
            }
            case _equipment_type_motion_tracker_noise:
            {
                const s_equipment_type_motion_tracker_noise *orbit = equipment_get_orbit_definition(equipment->item.object.definition_index);
                real_point3d center;
                object_get_center_of_mass(equipment_index, &center);
                c_chud_manager::x_persistent_global_data->m_equipment_effect_manager.add_noisemaker_zone(equipment_index, &center, orbit->noise_radius,
                    orbit->flash_radius, orbit->noise_count);
                ai_handle_noisemaker(equipment_index);
                break;
            }
            case _equipment_type_treeoflife:
            {
                if (game_is_predicted() || equipment->item.object.havok_component_index == -1)
                    break;
                c_havok_component *component = havok_component_get(equipment->item.object.havok_component_index);
                for (long body_index = 0; body_index < component->get_bodies_in_phantoms_count(); body_index++)
                {
                    long object_index = (*component->m_bodies_in_phantom)[body_index].object_index;
                    if (object_index != -1 && object_index != equipment_index)
                    {
                        s_object_header *header = object_header_get(object_index);
                        if (header->object_type == _object_type_biped)
                        {
                            object_datum *biped = (object_datum *)header->datum;
                            biped->shield_stun_ticks = 0;
                            biped->body_stun_ticks = 0;
                        }
                    }
                }
                break;
            }
            default:
                UNREACHABLE();
            }
        }
    }

    return phantoms_updated || proximity_armed || animation_updated || active_fraction != 0.0f;
}

// @rdata 0x82022570
static const float k_equipment_camera_up_offset = 0.6f;
// @tu0-rdata 0x82035f08..0x82035f0c
static const real_decibel k_equipment_zero_gain = { 0.0f };
// @rdata-end
// @address 0x3b08c k_real_math_origin3d
// @address 0x7e6ad0 g_terminal_camera_forward_offset
extern "C" { float g_terminal_camera_forward_offset = 0.29f; }
static __forceinline _terminal_datum *camera_owner_get(long object_index)
{
    return (_terminal_datum *)object_get_and_verify_type(object_index, NONE);
}
static void camera_owner_clear_flag(short *flags)
{
    *flags &= ~FLAG(_terminal_start_bit);
}
// @address 0x37a7c0 terminal_start
extern "C" void terminal_start(long terminal_index)
{
    // match: 0x37a7c0: dead locals pin the fmuls fr0/fr12 sequencing in the offset multiplies below.
    float pad_a = 0.0f, pad_b = 0.0f, pad_c = 0.0f, pad_d = 0.0f;
    float pad_e = 0.0f, pad_f = 0.0f, pad_g = 0.0f, pad_h = 0.0f;
    float pad_i = 0.0f, pad_j = 0.0f, pad_k = 0.0f, pad_l = 0.0f;
    float pad_m = 0.0f, pad_n = 0.0f, pad_o = 0.0f, pad_p = 0.0f;
    _terminal_datum *object = camera_owner_get(terminal_index);
    terminal_definition *definition = (terminal_definition *)tag_get(0, object->definition_index);
    director_script_camera(true);
    object->can_exit = false;
    players_globals->reading_terminal = true;
    player_control_globals->action_test_flags &= ~FLAG(_player_control_action_test_dismiss_ui_bit);
    s_scripted_exposure *fx = scripted_exposure_game_globals;
    float exposure_scale = fx->m_exposure_blend;
    float exposure = definition->exposure_value;
    render_animate_exposure_full(exposure_scale == 0.0f ? exposure : fx->m_exposure_stops, exposure, exposure_scale, 1.0f, equipment_default_transition_time);
    if (definition->activation_sound.index != -1)
        scripted_sound_new_internal(definition->activation_sound.index, terminal_index, 1.0f, k_equipment_zero_gain, k_equipment_zero_gain, -1, NULL);

    if (tls_game_globals()->options.game_mode == _game_mode_campaign && players_get_active_and_in_game_count(true) > 1 && object->reader_unit_index != -1)
    {
        real_point3d position;
        unit_get_camera_position(object->reader_unit_index, &position);
        real_vector3d aiming_vector = ((unit_datum *)object_get_and_verify_type(object->reader_unit_index, NONE))->unit.aiming_vector;
        real_euler_angles3d angles;
        euler_angles2d_from_vector3d((real_euler_angles2d *)&angles, &aiming_vector);
        angles.roll = 0.0f;
        scripted_camera_set_internal(_scenario_camera_type_target_relative, &position, &angles, 0.0f, -1, -1);
    }

    real_euler_angles3d facing;
    memcpy(&facing, &k_real_math_origin3d, sizeof(facing));
    real_point3d position;
    real_vector3d forward;
    real_vector3d up;
    object_get_origin(terminal_index, &position);
    object_get_orientation(terminal_index, &forward, &up);
    real_vector3d offset;
    offset.i = g_terminal_camera_forward_offset * forward.i;
    offset.j = g_terminal_camera_forward_offset * forward.j;
    offset.k = g_terminal_camera_forward_offset * forward.k;
    offset.i += up.i * k_equipment_camera_up_offset;
    offset.j += up.j * k_equipment_camera_up_offset;
    offset.k += up.k * k_equipment_camera_up_offset;
    forward.i = forward.i * -1.0f;
    forward.j = forward.j * -1.0f;
    forward.k = forward.k * -1.0f;
    euler_angles2d_from_vector3d((real_euler_angles2d *)&facing, &forward);
    position.x += offset.i;
    position.y += offset.j;
    position.z += offset.k;
    scripted_camera_set_internal(_scenario_camera_type_target_relative, &position, &facing, equipment_default_transition_time, -1, -1);

    camera_owner_clear_flag(&object->flags);
    _terminal_datum *owner = camera_owner_get(terminal_index);
    owner->screen_state = _terminal_screen_intro;
    owner->screen_state_timer = 0;
    c_chud_manager::x_persistent_global_data->m_chud_scripting_globals.m_show_all = false;
    short fade_bit = definition->terminal_number;
    if (fade_bit > 0)
        players_globals->terminals_accessed |= 1 << (fade_bit - 1);
    object_set_hidden(object->reader_unit_index, true);
}
