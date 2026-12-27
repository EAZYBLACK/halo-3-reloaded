// ailibxbox/actor_stimulus.obj: from the records 0xaf858 0xb4f70 0xbf420 0x11fd90 0x513b38 0x513ca8 0x513dd8 0x513fc8 0x514600 0x514898 0x514a28 0x514bd8 0x514ed8 0x515070
// @compiler xdk6130
// @flags /TP /O2 /Oc
#include "tag_files/string_ids.h"
#include "memory/tls_globals.h"
#include "ai/behavior_stimulus_types.h"
#include "memory/data_types.h"
#include <string.h>
#include "game/game_globals_storage.h"
#include "math/real_math_types.h"
#include "tag_files/tag_types.h"
#include "game/game_time_types.h"
#include "game/player_types.h"
#include "units/unit_types.h"
#include "ai/squad_types.h"
#include "ai/squad_leader.h"
#include "objects/object_definitions.h"
#include "math/real_math_constants.h"
// @address 0x3b08c k_real_math_origin3d
#include "ai/actor_datum.h"
#include "ai/character_properties_types.h"
#include "ai/ai_information_data.h"
#include "ai/ai_player_types.h"
#include <math.h>
#include <stdlib.h>
#include "ai/actors.h"
#include "motor/motor_animation.h"
#include "objects/objects.h"
#include "ai/actor_perception.h"
#include "ai/actor_stimulus.h"
#include "ai/ai_player.h"
#include "ai/prop_dialogue.h"
#include "ai/props.h"
#include "ai/character_definitions.h"
#include "ai/pathfinding_utilities.h"
#include "game/game_allegiance.h"
#include "ai/prop_datum.h"
#include "ai/prop_ref_datum.h"
#include "ai/prop_dialogue_event_types.h"
#include "ai/prop_stimulus_types.h"
#include "cache/cache_files.h"
#include "motor/action_system.h"
#include "math/real_math.h"
#include "ai/actor_prop_ref_iterator.h"
#include "cseries/cseries.h"
#include "game/player_access.h"
#include "ai/prop_view_inline.h"
#include "math/random_math_range.h"
#include "memory/data_inline.h"
#include "tag_files/tag_groups.h"
#include "game/game_time_access.h"
#include "game/game_time_inline.h"
#include "objects/object_header.h"
#include "objects/object_type_access.h"
#include "items/projectile_definitions.h"
#include "ai/prop_ref_flags.h"
#include "objects/damage_aftermath_types.h"
#include "ai/dialogue_event_types.h"
// @address 0xbf638 ?actor_stimulus_allegiance_update@@YAXJJ@Z
// @address 0xc4d58 ?stimulus_register@@YA_NJW4e_behavior_stimulus@@FF@Z
// @address 0xcf210 ?actor_stimuli_update@@YAXJ@Z
// @address 0x52d978 ?actor_stimulus_surprise@@YAXJFJPBTreal_vector3d@@@Z
// @address 0x52dae8 ?actor_stimulus_prop_acknowledged@@YAXJJ_N@Z
// @address 0x52dc18 ?actor_stimulus_prop_sighted@@YAXJJE@Z
// @address 0x52de08 ?actor_stimulus_friend_body_sighted@@YAXJJ@Z
// @address 0xc4e88 ?actor_perception_danger_zone_interesting@@YA_NJJMF@Z
// @address 0x51ccb0 ?actor_initiate_combat@@YAXJ@Z
// @address 0xbe458 ?normalize2d@@YAMPATreal_vector2d@@@Z
// @address 0x36b8a0 ?motor_animation_busy@@YA_NJ@Z
// @address 0xbf7d0 ?prop_state_get@@YAPAUprop_state@@PBUprop_ref_datum@@@Z
// @address 0xd0fb0 ?prop_find_pathfinding_location@@YAXJJ@Z
// @address 0x52e0a8 ?actor_stimulus_acknowledged_danger_zone@@YAXJJ_N@Z
// @address 0x52e440 ?actor_stimulus_tracking_or_locking@@YAXJJF@Z
// @address 0xac7d8 ?game_team_is_enemy@@YA_NW4e_game_team@@0@Z
// @address 0xbc528 ?object_try_and_get_and_verify_type@@YAPAXJK@Z
// @address 0xbdf30 ?character_definition_movement_properties_get@@YAPAUcharacter_movement_properties@@J@Z
// @address 0x57e9f8 ?prop_dialogue_event_internal@@YAXJJW4e_prop_dialogue_event@@FM@Z
// @address 0x7f0f8c ?global_tag_instances@@3PBUcache_file_tag_instance@@B
// @address 0x52e6d8 ?actor_stimulus_switched_danger_zone@@YAXJJ@Z
// @address 0x52e868 ?actor_stimulus_damage@@YAXJFJJMPBTreal_vector3d@@@Z
// @address 0x52ea18 ?actor_stimulus_heard_shooting@@YAXJJJ@Z
// @address 0x52ed18 ?actor_stimulus_prop_just_killed@@YAXJJJ@Z
// @address 0x52eeb0 ?actor_stimulus_vehicle_eviction@@YAXJJ@Z




enum e_prop_stimulus;
const float actor_stimulus_half = 0.5f;
const float actor_stimulus_tracking_delay = 0.4f;
const float actor_stimulus_one = 1.0f;







extern "C" {
}
#define actor_data tls_actor_data()
#define player_data tls_player_data()
#define object_header_data tls_object_header_data()
#define game_time_globals_get() tls_game_time_globals()


extern "C" {
/* These calls do not retain the vector pointer. */


}
// @address 0x57ecf0 ?actor_dialogue_event@@YA_NJFJPAUai_information_data@@@Z
// @address 0x514b98 ?ai_player_state_get@@YAPAUai_player_state@@J@Z
extern "C" {



}
#include "ai/character_perception.h"

#include "ai/prop_view.h"





struct actor_stimulus_projectile_definition {
    _object_definition object;
    unsigned long flags;
};




struct actor_stimulus_tracking_datum {
    long header;
    prop_state state;
    prop_view view;
};

extern "C" {
}


static __forceinline prop_datum *actor_stimulus_prop_get(long prop_index)
{
    return datum_get<prop_datum>(prop_data, prop_index);
}

void actor_stimulus_allegiance_update(long actor_index, long prop_ref_index)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    if (actor->unit_index != NONE) {
        prop_ref_datum *prop_ref = datum_get<prop_ref_datum>(prop_ref_data, prop_ref_index);
        prop_state *state = prop_state_get(prop_ref);
        prop_datum *prop = actor_stimulus_prop_get(prop_ref->prop_index);
        if (!state->dead && prop->ally && (prop->flags & FLAG(_prop_flag_ally_status_changed))) {
            prop_view *view = prop_view_get(prop_ref);
            bool dead = prop->enemy;
            bool respond = prop_ref->distance < (dead ? 15.0f : (view && view->quantized_facing <= _prop_facing_central ? 10.0f : 3.0f));
            if (dead && prop_ref->stimulus == _prop_stimulus_damage)
                respond = true;
            if (respond) {
                actor_dialogue_event(actor_index, _dialogue_betray, prop->object_index, NULL);
                prop->flags &= ~FLAG(_prop_flag_ally_status_changed);
            }
        }
    }
}

static __forceinline void actor_stimulus_clear(actor_datum *actor, behavior_stimulus *stimulus)
{
    if (stimulus->type != NONE) {
        actor->stimulus_flags &= ~(1 << stimulus->type);
        stimulus->type = NONE;
    }
}

bool stimulus_register(long actor_index, e_behavior_stimulus stimulus_type, short ticks, short desire)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    short lowest_priority = desire;
    short stimulus_index = NONE;
    bool success = false;
    for (short index = 0; index < 5; index++) {
        behavior_stimulus *slot = &actor->behavior_stimulus[index];
        if (slot->type == NONE) {
            stimulus_index = index;
            break;
        } else if (stimulus_type == slot->type) {
            if (ticks > slot->ticks) {
                stimulus_index = index;
                desire = desire > slot->desire ? desire : slot->desire;
            } else {
                stimulus_index = NONE;
            }
            break;
        } else if (slot->desire < lowest_priority) {
            lowest_priority = slot->desire;
            stimulus_index = index;
        }
    }
    if (stimulus_index != NONE) {
        behavior_stimulus *slot = &actor->behavior_stimulus[stimulus_index];
        actor_stimulus_clear(actor, slot);
        slot->type = stimulus_type;
        slot->desire = desire;
        slot->ticks = ticks;
        actor->stimulus_flags |= 1 << stimulus_type;
        success = true;
    }
    return success;
}

void actor_stimuli_update(long actor_index)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    actor->stunned = 0;
    if (actor->tracking_projectile_last_time != NONE) {
        if (game_time_get() - actor->tracking_projectile_last_time > game_seconds_to_ticks_round(1.0f)) {
            actor->tracking_projectile_start_time = NONE;
            actor->tracking_projectile_last_time = NONE;
        }
    }
    for (short index = 0; index < 5; index++) {
        behavior_stimulus *stimulus = &actor->behavior_stimulus[index];
        if (stimulus->type != NONE) {
            stimulus->ticks--;
            if (stimulus->ticks <= 0) {
                actor->stimulus_flags &= ~(1 << stimulus->type);
                stimulus->type = NONE;
            }
        }
    }
}

void actor_stimulus_surprise(long actor_index, short surprise_level, long prop_index, const real_vector3d *surprise_vector)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    if (surprise_level > actor->surprise_level) {
        actor->surprise_level = surprise_level;
        actor->surprise_prop_index = prop_index;
        if (surprise_level >= _actor_surprise_unprepared_enemy_close) {
            long object_index = NONE;
            if (prop_index != NONE) {
                prop_ref_datum *prop_ref = datum_get<prop_ref_datum>(prop_ref_data, prop_index);
                object_index = prop_ref->object_index;
            }
            stimulus_register(actor_index, _stimulus_surprise, 1, _desire_important);
            actor_dialogue_event(actor_index, _dialogue_surprised, object_index, NULL);
            if (surprise_vector && actor->unit_index != NONE && !motor_animation_busy(actor->unit_index)) {
                real_vector2d direction = surprise_vector->xy;
                if (normalize2d(&direction) != 0.0f) {
                    float dot = dot_product2d(&actor->facing_vector.xy, &direction);
                    if (dot < -0.70710677f) {
                        real_vector3d reversed;
                        scale_vector3d(surprise_vector, -1.0f, &reversed);
                        ((bool)::actor_impulse_submit(actor_index, _string_id_global__surprise_back, false, &reversed));
                    } else {
                        ((bool)::actor_impulse_submit(actor_index, _string_id_global__surprise_front, false, surprise_vector));
                    }
                }
            }
        }
    }
}

void actor_stimulus_prop_acknowledged(long actor_index, long prop_ref_index, bool first_acknowledgement)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    prop_ref_datum *prop_ref = datum_get<prop_ref_datum>(prop_ref_data, prop_ref_index);
    if (first_acknowledgement && prop_ref->type == _prop_type_danger_zone)
        actor_stimulus_acknowledged_danger_zone(actor_index, prop_ref_index, first_acknowledgement);
    else if (prop_ref->line_of_sight > _ai_line_of_sight_clear)
        actor_stimulus_prop_sighted(actor_index, prop_ref_index, first_acknowledgement);
    if (prop_ref->type == _prop_type_enemy && first_acknowledgement && (prop_ref->flags.m_storage & FLAG(_prop_ref_valid_target_bit))) {
        character_perception_properties *perception = actor_perception_properties_get(actor_index);
        if (perception && (prop_ref->distance < perception->first_acknowledgement_surprise_distance || actor->combat_status == _actor_combat_status_asleep)) {
            prop_state *state = prop_state_get(prop_ref);
            real_vector3d direction;
            vector_from_points3d(&actor->position.body_position, &state->body_position, &direction);
            actor_stimulus_surprise(actor_index, _actor_surprise_unprepared_enemy_close, prop_ref_index, &direction);
        }
    }
}

void actor_stimulus_prop_sighted(long actor_index, long prop_ref_index, unsigned char initial)
{
    prop_ref_datum *prop_ref = datum_get<prop_ref_datum>(prop_ref_data, prop_ref_index);
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    prop_view *view = prop_view_get(prop_ref);
    prop_datum *prop = actor_stimulus_prop_get(prop_ref->prop_index);
    if (view && view->first_sighted_time == NONE) {
        initial = true;
        view->first_sighted_time = game_time_get();
    }
    if (actor->squad_index != NONE) {
        squad_datum *squad = datum_get<squad_datum>(tls_squad_data(), actor->squad_index);
        if (prop->type == _prop_type_enemy)
            squad->flags |= FLAG(_squad_runtime_sighted_enemy_bit);
        if (prop->player)
            squad->flags |= FLAG(_squad_runtime_sighted_player_bit);
    }
    if (view)
        ::actor_perception_unassailable(actor_index, prop_ref_index, false, true);
    if (initial && prop_ref->type == _prop_type_friend_body)
        actor_stimulus_friend_body_sighted(actor_index, prop_ref_index);
    short dialogue_index = NONE;
    if (view && prop_ref_index == actor->target_prop_index
        && (float)(game_time_get() - view->orphaned_time) * game_time_globals_get()->tick_length > 2.0f
        && ((view->flags & FLAG(_actor_view_abandoned_search_bit)) || view->location.type == _pursuit_location_position))
        dialogue_index = _dialogue_found_unit_pursuit;
    prop_dialogue_event_internal(actor_index, prop_ref_index, _prop_dialogue_event_sighted, dialogue_index, 0.3f);
}


static __forceinline void actor_stimulus_force_combat_status(long actor_index, short combat_status)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    actor->combat_status = combat_status;
    actor->combat_status_timer = 0;
}

void actor_stimulus_friend_body_sighted(long actor_index, long prop_ref_index)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    if (actor->combat_status < _actor_combat_status_active) {
        prop_ref_datum *body_ref = datum_get<prop_ref_datum>(prop_ref_data, prop_ref_index);
        object_datum *body = (object_datum *)object_get_and_verify_type(body_ref->object_index, NONE);
        if ((1 << body->object_identifier.m_source) & (FLAG(_object_source_structure_object) | FLAG(_object_source_editor)))
            return;
        long closest_prop_ref_index = NONE;
        bool success = false;
        float closest_distance = 3.402823466e38f;
        actor_prop_ref_iterator iterator;
        actor_prop_ref_iterator_new(&iterator, actor_index);
        prop_ref_datum *prop_ref;
        while ((prop_ref = actor_prop_ref_iterator_next(&iterator)) != 0) {
            if (prop_ref->type == _prop_type_enemy) {
                prop_datum *prop = actor_stimulus_prop_get(prop_ref->prop_index);
                if (prop->player) {
                    closest_prop_ref_index = iterator.index;
                    break;
                } else if (prop_ref->distance < closest_distance) {
                    closest_prop_ref_index = iterator.index;
                }
            }
        }
        if (closest_prop_ref_index != NONE) {
            prop_ref = datum_get<prop_ref_datum>(prop_ref_data, closest_prop_ref_index);
            if (::prop_perceive(actor_index, prop_ref->object_index, _perception_modality_intuition, (e_prop_stimulus)NONE, 0, closest_prop_ref_index, NONE, NONE)) {
                prop_state *body_state = prop_state_get(body_ref);
                prop_state *state = prop_state_get(prop_ref);
                if (body_state && state) {
                    prop_find_pathfinding_location(actor_index, prop_ref_index);
                    state->head_position = body_state->head_position;
                    state->body_position = body_state->body_position;
                    state->body_location = body_state->body_location;
                    state->pathfinding_sector_ref = body_state->pathfinding_sector_ref;
                    state->pathfinding_point = body_state->pathfinding_point;
                    success = true;
                }
            }
        }
        stimulus_register(actor_index, _stimulus_friendly_body, (short)game_seconds_to_ticks_round(2.0f), _desire_important);
        if (!success)
            actor_stimulus_force_combat_status(actor_index, _actor_combat_status_active);
    }
}


extern "C" {
}

static __forceinline unsigned long actor_stimulus_campaign_flags()
{
    return tls_game_globals()->options.game_mode == _game_mode_campaign ? tls_game_globals()->options.campaign_active_primary_skulls : 0;
}

static __forceinline actor_stimulus_projectile_definition *actor_stimulus_projectile_definition_get(long tag_index)
{
    return (actor_stimulus_projectile_definition *)tag_get('proj', tag_index);
}

static __forceinline long actor_stimulus_tracking_seconds_to_ticks_round(float seconds)
{
    return (long)((float)game_time_globals_get()->tick_rate * seconds + actor_stimulus_half);
}

void actor_stimulus_tracking_or_locking(long actor_index, long tracking_object_index, short flags)
{
    character_perception_properties *perception = actor_perception_properties_get(actor_index);
    bool allow_tracking = !perception || !((unsigned long)perception->flags & 4);
    if ((!perception || !((unsigned long)perception->flags & 2)) && tracking_object_index != NONE && (flags & 8)
        && ((1 << object_get_type(tracking_object_index)) & _object_mask_projectile)) {
        object_datum *projectile = (object_datum *)object_get_and_verify_type(tracking_object_index, NONE);
        actor_stimulus_projectile_definition *definition = actor_stimulus_projectile_definition_get(projectile->definition_index);
        actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
        real_vector3d displacement;
        vector_from_points3d(&actor->position.body_position, &projectile->relative_position, &displacement);
        float distance = sqrtf(displacement.i * displacement.i +
            (displacement.j * displacement.j + displacement.k * displacement.k));
        bool interesting;
        if ((bool)(_rotl(definition->flags, 32 - _projectile_ai_minor_tracking_threat) & 1)) {
            if (!allow_tracking)
                return;
            if (actor->tracking_projectile_start_time == NONE)
                actor->tracking_projectile_start_time = game_time_get();
            actor->tracking_projectile_last_time = game_time_get();
            interesting = game_time_get() - actor->tracking_projectile_start_time >
                actor_stimulus_tracking_seconds_to_ticks_round(actor_stimulus_tracking_delay);
        } else {
            interesting = true;
        }
        if (interesting && actor_perception_danger_zone_interesting(actor_index, tracking_object_index, distance, _actor_danger_zone_tracking_projectile)) {
            long source_object_index = NONE;
            memset(&actor->danger_zone, 0, sizeof(actor->danger_zone));
            actor->danger_zone.danger_type = _actor_danger_zone_tracking_projectile;
            actor->danger_zone.object_index = tracking_object_index;
            actor->danger_zone.danger_radius = actor_stimulus_one;
            actor->danger_zone.hostility = _actor_danger_hostility_enemy;
            actor->danger_zone.pref_index = NONE;
            if (projectile->damage_owner.damage_owner_object_index != NONE) {
                unit_datum *source = (unit_datum *)object_try_and_get_and_verify_type(projectile->damage_owner.damage_owner_object_index, NONE);
                if (source && ((1 << source->object.type) & _object_mask_unit)) {
                    source_object_index = projectile->damage_owner.damage_owner_object_index;
                    if (actor->unit_index != NONE && source_object_index == actor->unit_index)
                        actor->danger_zone.hostility = _actor_danger_hostility_self;
                    else if (!game_team_is_enemy((e_game_team)actor->team_index, source->unit.team_index))
                        actor->danger_zone.hostility = _actor_danger_hostility_friend;
                }
            }
            actor->danger_zone.owner_unit_index = source_object_index;
            actor_stimulus_switched_danger_zone(actor_index, tracking_object_index);
        }
    }
}

void actor_stimulus_switched_danger_zone(long actor_index, long object_index)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    actor->danger_zone.allow_brace_evasion = false;
    if (actor->danger_zone.attached_to_us) {
        actor->danger_zone.allow_dive_evasion = false;
        actor_dialogue_event(actor_index, _dialogue_panic_grenade_attached, object_index, NULL);
    } else {
        if (actor->danger_zone.hostility == _actor_danger_hostility_enemy && actor->danger_zone.danger_type != _actor_danger_zone_suicide && !flag_test(actor_stimulus_campaign_flags(), 2L)) {
            character_movement_properties *movement = character_definition_movement_properties_get(actor->character_definition_index);
            actor->danger_zone.allow_dive_evasion = _real_random_range(tls_random_seed(), 0.0f, 1.0f) < movement->grenade_dive_chance;
        } else {
            actor->danger_zone.allow_dive_evasion = true;
        }
        if (actor->danger_zone.danger_type != _actor_danger_zone_tracking_projectile)
            actor->danger_zone.allow_brace_evasion = true;
        switch (actor->danger_zone.danger_type) {
        case _actor_danger_zone_suicide:
            actor_dialogue_event(actor_index, _dialogue_flood_boom, object_index, NULL);
            break;
        case _actor_danger_zone_exploding:
            if ((1 << object_get_type(object_index)) & _object_mask_vehicle)
                actor_dialogue_event(actor_index, _dialogue_vehicle_boom, object_index, NULL);
            break;
        }
    }
}

void actor_stimulus_damage(long actor_index, short, long damage_aftermath_flags, long prop_index, float, const real_vector3d *damage_velocity)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    prop_ref_datum *prop_ref = 0;
    prop_view *view = 0;
    const real_vector3d *direction = 0;
    real_vector3d scaled;
    if (prop_index != NONE) {
        prop_ref = datum_get<prop_ref_datum>(prop_ref_data, prop_index);
        view = prop_view_get(prop_ref);
    }
    if (view) {
        direction = &view->actor_to_prop;
    } else if (damage_velocity) {
        float magnitude_squared = damage_velocity->i * damage_velocity->i + damage_velocity->j * damage_velocity->j + damage_velocity->k * damage_velocity->k;
        if (magnitude_squared > 0.25f) {
            scale_vector3d(damage_velocity, -1.0f / sqrtf(magnitude_squared), &scaled);
            direction = &scaled;
        }
    }
    if (damage_aftermath_flags & FLAG(_object_damage_aftermath_shield_depleted_bit))
        stimulus_register(actor_index, _stimulus_shield_depleted, 1, _desire_important);
    if (!prop_ref || actor_stimulus_prop_get(prop_ref->prop_index)->enemy) {
        if (actor->state_mode < _actor_mode_combat)
            actor_stimulus_surprise(actor_index, _actor_surprise_unprepared_damage, prop_index, direction);
    }
    if (prop_ref && actor_stimulus_prop_get(prop_ref->prop_index)->enemy)
        actor_initiate_combat(actor_index);
}

void actor_stimulus_heard_shooting(long actor_index, long prop_ref_index, long actor_source_index)
{
    prop_ref_datum *prop_ref = 0;
    if (prop_ref_index != NONE)
        prop_ref = datum_get<prop_ref_datum>(prop_ref_data, prop_ref_index);
    actor_initiate_combat(actor_index);
    if (prop_ref && datum_get<prop_datum>(prop_data, prop_ref->prop_index)->enemy) {
        ::prop_perceive(actor_index, prop_ref->object_index, _perception_modality_sound, _prop_stimulus_shooting,
            (short)game_seconds_to_ticks_round(1.0f), prop_ref_index, NONE, NONE);
        prop_ref = datum_get<prop_ref_datum>(prop_ref_data, prop_ref_index);
        prop_state *state = prop_state_get(prop_ref);
        state->shooting = true;
    } else {
        unit_datum *unit = 0;
        actor_datum *shooter = 0;
        if (actor_source_index != NONE)
            shooter = datum_get<actor_datum>(actor_data, actor_source_index);
        if (prop_ref)
            unit = (unit_datum *)object_get_and_verify_type(prop_ref->object_index, _object_mask_unit);
        else if (shooter)
            unit = (unit_datum *)object_get_and_verify_type(shooter->unit_index, _object_mask_unit);
        if (unit) {
            if (unit->unit.player_index != NONE) {
                player_datum *player = player_get(unit->unit.player_index);
                if (player->aim_assist_object_index != NONE) {
                    if (player->aim_assist_timestamp + game_seconds_to_ticks_round(3.0f) >= game_time_get()
                        && object_try_and_get_and_verify_type(player->aim_assist_object_index, NONE)
                        && ((1 << object_get_type(player->aim_assist_object_index)) & _object_mask_unit)) {
                        actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
                        unit_datum *target_unit = (unit_datum *)object_get_and_verify_type(player->aim_assist_object_index, _object_mask_unit);
                        if (game_team_is_enemy((e_game_team)actor->team_index, (e_game_team)target_unit->unit.team_index))
                            ::prop_perceive(actor_index, player->aim_assist_object_index, _perception_modality_intuition, (e_prop_stimulus)NONE, 0, NONE, NONE, NONE);
                    }
                }
            } else if (unit->unit.actor_index != NONE) {
                if (!shooter)
                    shooter = datum_get<actor_datum>(actor_data, unit->unit.actor_index);
                if (shooter->combat_status >= _actor_combat_status_certain) {
                    long target_prop_index = shooter->target_prop_index;
                    if (target_prop_index != NONE) {
                        prop_ref_datum *target_prop_ref = datum_get<prop_ref_datum>(prop_ref_data, target_prop_index);
                        ::prop_perceive(actor_index, target_prop_ref->object_index, _perception_modality_intuition, (e_prop_stimulus)NONE, 0, NONE,
                            unit->unit.actor_index, target_prop_index);
                    }
                }
            }
        }
    }
}


void actor_stimulus_prop_just_killed(long actor_index, long prop_ref_index, long actor_source_index)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    actor_datum *killed = datum_get<actor_datum>(actor_data, actor_source_index);
    if (!game_team_is_enemy((e_game_team)actor->team_index, (e_game_team)killed->team_index)) {
        if (prop_ref_index != NONE)
            ::prop_perceive(actor_index, datum_get<prop_ref_datum>(prop_ref_data, prop_ref_index)->object_index, _perception_modality_sound,
                _prop_stimulus_shooting, (short)game_seconds_to_ticks_round(1.0f), NONE, NONE, NONE);
        if (distance_squared3d(&killed->position.body_position, &actor->position.body_position) < 64.0f) {
            if (actor->squad_index != NONE && squad_get_leader((short)actor->squad_index) == actor_source_index)
                stimulus_register(actor_index, _stimulus_leader_dead, 1, _desire_important);
            else if (killed->type == actor->type)
                stimulus_register(actor_index, _stimulus_peer_dead, 1, _desire_important);
        }
        if (killed->type == actor->type)
            stimulus_register(actor_index, _stimulus_last_man, 1, _desire_important);
    }
}

void actor_stimulus_vehicle_eviction(long actor_index, long player_index)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    if (actor->root_vehicle_index != NONE) {
        player_datum *player = player_get(player_index);
        unit_datum *unit = (unit_datum *)object_get_and_verify_type(actor->unit_index, _object_mask_unit);
        long unit_field_246 = unit->unit.parent_seat_index;
        long unit_field_10 = unit->object.parent_object_index;
        short dialogue_event;
        if (actor->driver != 0) {
            dialogue_event = _dialogue_vehicle_evict_driver;
        } else {
            dialogue_event = _dialogue_vehicle_evict_gunner;
            if (!actor->gunner)
                dialogue_event = _dialogue_vehicle_evict_passenger;
        }
        actor_dialogue_event(actor_index, dialogue_event, player->unit_index, NULL);
        if (action_submit(actor->unit_index, _action_vehicle_exit)) {
            game_time_globals_definition *time = game_time_globals_get();
            actor->recent_vehicle_disallow_ticks = (short)(time->tick_rate * 15);
            if (player_index != NONE) {
                ai_player_state *state = ai_player_state_get(player_index);
                if (state != 0) {
                    state->recent_vehicle_index = unit_field_10;
                    state->recent_seat_index = (short)unit_field_246;
                    long ticks = time->tick_rate;
                    state->recent_vehicle_ticks = (unsigned short)(ticks + (ticks << 2));
                }
            }
        }
    }
}



static __forceinline prop_state *actor_stimulus_state_get(const prop_ref_datum *const &prop_ref)
{
    if (prop_ref->tracking_index != NONE) {
        return &datum_get<tracking_datum>(tls_prop_data(), prop_ref->tracking_index)->state;
    }
    return &actor_stimulus_prop_get(prop_ref->prop_index)->state;
}

static __forceinline void actor_stimulus_subtract_points(const real_point3d *const &a, const real_point3d *const &b, real_vector3d *const &result)
{
    result->i = a->x - b->x;
    result->j = a->y - b->y;
    result->k = a->z - b->z;
}


static __forceinline void actor_stimulus_record_awareness(prop_view *view, short awareness)
{
    view->orphan_los = view->line_of_sight;
    view->orphan_visibility = awareness;
}

// @address 0x12fc68 ?prop_orphan@@YAXJJ_N@Z
void prop_orphan(long actor_index, long orphan_prop_index, bool force_update)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    prop_ref_datum *prop_ref = datum_get<prop_ref_datum>(prop_ref_data, orphan_prop_index);
    prop_state *state = actor_stimulus_state_get(prop_ref);
    prop_view *view = prop_view_get(prop_ref);
    bool already_sighted = prop_ref->status >= _prop_status_orphan;
    prop_ref->status = _prop_status_orphan;
    if (view && (!already_sighted || force_update)) {
        view->orphan_inspection_ticks = 0;
        view->flags |= FLAG(_actor_view_last_new_position_valid_bit);
        view->last_new_position = state->body_position;
        actor_stimulus_record_awareness(view, prop_ref->line_of_sight);
        ::prop_ref_reset_search(orphan_prop_index, true);
        view->orphan_lifespan_ticks = (short)(long)((float)game_time_globals_get()->tick_rate * 30.0f + 0.5f);
        view->orphaned_time = game_time_get();
        view->flags &= ~FLAG(_actor_view_advancing_bit);
        view->advancing_ticks = 0;
        if (view->last_visible_time >= 0) {
            real_point3d origin;
            object_get_origin(prop_ref->object_index, &origin);
            actor_stimulus_subtract_points(&origin, &state->body_position, &view->orphan_hint_vector);
            normalize3d(&view->orphan_hint_vector);
        } else {
            union { const real_point3d *as_point; const real_vector3d *as_vector; } origin_alias;
            origin_alias.as_point = &k_real_math_origin3d;
            view->orphan_hint_vector = *origin_alias.as_vector;
        }
    }
    if (!already_sighted) {
        if (prop_ref->type == _prop_type_enemy)
            prop_dialogue_event_internal(actor_index, orphan_prop_index, _prop_dialogue_event_lost_contact,
                (short)-(orphan_prop_index == actor->target_prop_index), 2.0f);
    }
    if (!already_sighted)
        actor_compute_prop_salience(actor_index, orphan_prop_index, _prop_stimulus_none);
}
