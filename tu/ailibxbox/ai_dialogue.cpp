// ailibxbox/ai_dialogue.obj: from the records 0xad658 0x50a638 0x51e388 0x51e3b0 0x51e658 0x51e6d0 0x51e728 0x51e7d0 0x51e898 0x51e920 0x51ea28 0x51f3a0 0x51f560 0x51f900 0x520130 0x520248 0x5205d0 0x520748 0x520d98 0x521138 0x5211a0 0x521288 0x521488 0x522430 0x5227a0 0x522940 0x522b20 0x522dc8 0x522f08 0x523068 0x5230c8 0x523218 0x5232b8 0x5232d0 0x5232f0 0x523390
#include "tag_files/string_ids.h"
#include "sound/game_sound_deterministic_permutation.h"
#include "math/real_constant_pool.h"
// @address 0x22e1c k_real_constant_pool_half
#if !defined(_XBOX) || defined(__clang__)
const float k_real_constant_pool_half[] = { 0.5f };
#endif
#include "math/random_math_range.h"
#include "ai/joint_behavior.h"
#include "ai/command_script_data.h"
#include "ai/objective_storage.h"
// @flags /TP /O2 /Oc
#include "ai/squad_data.h"
#include "units/unit_types.h"
#include "units/unit_speech_item.h"
#include "units/dialogue_definitions.h"
#include "objects/object_definitions.h"
#include "objects/object_ai_properties.h"
#include "items/projectile_definitions.h"
#include "multithreading/thread_tls.h"
#include "ai/ai_dialogue_globals.h"
// @address 0x1201efc vocalization_record_data
// @address 0x1202058 g_team_dialogue_state
#include "ai/character_weapon_properties.h"
#include "ai/actor_nearby_iterator_types.h"
#include "creatures/creature_datum.h"
#include "ai/actor_type_flood_types.h"
#include "ai/ai_globals_definition.h"
#include "ai/ai_information_data.h"
#include "tag_files/tag_groups.h"
#include "ai/clump_importance_types.h"
#include "memory/tls_globals.h"
#include "units/unit_seat.h"
#include "units/unit_seat_source.h"
#include "memory/data_types.h"
#include "game/game_globals_storage.h"
#include "math/real_math_types.h"
#include "math/matrix_math_types.h"
#include "game/game_types.h"
#include "units/vehicle_types.h"
#include "ai/actor_globals.h"
#include "memory/data.h"
#include "memory/datum_storage_access.h"
#include "game/player_types.h"
#include "math/real_math.h"
#include "ai/prop_ref_datum.h"
#include "ai/ai_actions.h"
#include "ai/clump_datum.h"
#include "ai/prop_datum.h"
#include "cseries/cseries.h"
// @address 0x53b0f8 actor_can_vocalize
// @address 0x5381f8 ?__tls_set_g_team_dialogue_state_allocator@@YAXPAX@Z
// @address 0x53cf38 ?dialogue_choose_option@@YAFPAVc_dialogue_option@@F@Z
// @address 0xbde78 ?ai_get_root_vehicle@@YAJJ@Z
// @address 0x12fb70 ?unit_set_emotional_state@@YAXJJMM@Z
// @address 0x1fccf8 ?data_set_new_base_address@@YAXPAPAUs_data_array@@PAU1@@Z
// @address 0x1e6a08 ?restricted_region_free_member@@YAXJJ@Z
// @address 0x53a440 ?dialogue_speak@@YA_NPAUai_dialogue_definitions@@JPAVc_dialogue_option@@PAJ@Z
// @address 0xbc528 ?object_try_and_get_and_verify_type@@YAPAXJK@Z
// @address 0xa9e58 ?object_get_origin@@YAPATreal_point3d@@JPAT1@@Z
// @address 0x51f110 ?actor_nearby_actors_iterator_next@@YAPAUactor_datum@@PAUactor_nearby_actors_iterator@@@Z
// @address 0xac870 ?game_team_is_ally@@YA_NW4e_game_team@@0@Z
// @address 0x51f0a0 ?actor_nearby_actors_iterator_new@@YAXPAUactor_nearby_actors_iterator@@PBTreal_point3d@@MFF@Z
// @address 0x36a770 ?vehicle_get_ultimate_parent@@YAJJ@Z
// @address 0x51f9c0 ?actor_is_leader@@YA_NJJ@Z
// @address 0xac7d8 ?game_team_is_enemy@@YA_NW4e_game_team@@0@Z
#include <stdlib.h>
#include <string.h>
#include "tag_files/tag_types.h"
#include "ai/squad_types.h"
#include "scenario/scenario_tag.h"
#include <math.h>
#include <float.h>
#include "game/game_time_types.h"
#include "objects/object_datum.h"
#include "ai/actors.h"
#include "cache/restricted_memory_regions.h"
#include "motor/motor_animation.h"
#include "objects/objects.h"
#include "units/units.h"
#include "ai/actor_moving.h"
#include "ai/actor_perception.h"
#include "ai/ai_dialogue_queue.h"
#include "ai/ai_dialogue_queue_data.h"
#include "ai/ai_vehicles.h"
#include "ai/behavior.h"
#include "ai/event_handling.h"
#include "ai/objectives.h"
#include "ai/props.h"
#include "ai/squads.h"
#include "ai/squad_leader.h"
#include "render/render_objects_static_lighting.h"
#include "units/unit_animation.h"
#include "units/unit_dialogue.h"
#include "units/vehicles.h"
#include "ai/ai_dialogue.h"
#include "ai/actor_types.h"
#include "ai/character_definitions.h"
#include "ai/styles.h"
#include "game/game_globals.h"
#include "ai/clump.h"
#include "game/game_allegiance.h"
#include "ai/actor_datum.h"
#include "ai/task_actor_iterator_types.h"
#include "cache/cache_files.h"
#include "game/game_results.h"
#include "scenario/scenario.h"
#include "cache/restricted_memory_layout.h"
#include "cache/restricted_memory.h"
#include "ai/objective_definitions.h"
#include "ai/behavior_posture_table.h"
#include "ai/behavior_info.h"
#include "ai/actor_type_grunt_types.h"
#include "units/biped_types.h"
#include "units/unit_definitions.h"
#include "math/real_math_constants.h"
#include "ai/ai_math_constants.h"
// @address 0x22578 k_ai_dialogue_real_constants
#include "ai/ai_information_packet.h"
#include "ai/team_dialogue_state.h"
#include "units/unit_dialogue_internals.h"

#include "ai/dialogue_option.h"

#include "ai/ai_dialogue_definitions.h"


#include "ai/dialogue_event.h"
#include "ai/dialogue_event_types.h"
#include "cache/restricted_memory_region_members.h"
#include "ai/actor_posture.h"
#include "ai/event_handling_sound_types.h"
#include "units/unit_seat_helpers.h"
#include "ai/clump_iterator.h"
#include "ai/actor_behavior_state.h"
#include "ai/swarms.h"
#include "ai/dialogue_pattern_types.h"
#include "game/game_time_access.h"
#include "game/game_globals_inline.h"
#include "units/unit_seat_flags.h"
#include "ai/ai_sound_volume_types.h"
#include "ai/dialogue_state_types.h"
#include "ai/sound_types.h"

__declspec(thread) s_data_array *vocalization_record_data;
__declspec(thread) team_dialogue_state *g_team_dialogue_state;

extern "C" {
// @address 0x22728 k_real_seven_tenths_storage
const float k_real_seven_tenths_storage = 0.7f;
}

struct e_game_results_damage_type_description;
struct s_dialogue_character_voice { float fraction; };
struct s_reply_vocalization_pattern : vocalization_pattern {
    s_reply_vocalization_pattern() {}
};


static __forceinline s_game_globals *dialogue_scenario_get_game_globals()
{
    return (s_game_globals *)global_game_globals;
}
static __forceinline void *dialogue_tag_get(unsigned long group_tag, long index)
{
    const cache_file_tag_instance *instance = &(global_tag_instances)[(unsigned short)index];
    return instance->definition;
}

namespace {
static __forceinline ai_dialogue_definitions *dialogue_globals_get_inline()
{
    ai_dialogue_definitions *result = 0;
    s_game_globals *game_globals = dialogue_scenario_get_game_globals();
    if (game_globals && game_globals->ai_globals.count() > 0) {
        s_ai_globals_definition *ai_globals = (s_ai_globals_definition *)game_globals->ai_globals.address;
        if (ai_globals->dialogue_globals != NONE)
            result = (ai_dialogue_definitions *)dialogue_tag_get('adlg', ai_globals->dialogue_globals);
    }
    return result;
}
}
// @address 0x5384c8 ?ai_dialogue_get_involuntary_vocalization_index@@YAFF@Z

namespace {
static __forceinline bool ai_dialogue_aggregate_enabled()
{
    return tls_actor_globals()->dialogue_enabled && tls_actor_globals()->dialogue_suppression_ticks <= 0;
}
}
// @address 0x538598 ?ai_dialogue_event_aggregate_options@@YAXPAVc_dialogue_event@@PAVc_dialogue_option@@PAFF@Z


// @address 0x538640 ?ai_dialogue_event@@YAFPAVc_dialogue_option@@F@Z

// @address 0x538708 ?ai_dialogue_event@@YA_NPAVc_dialogue_event@@@Z

static __forceinline unit_datum *dialogue_object_get_and_verify_type(long index, unsigned long mask)
{
    return (unit_datum *)datum_get<s_object_header>(tls_object_header_data(), index)->datum;
}
static __forceinline long dialogue_object_get_type(long index) { return datum_get<s_object_header>(tls_object_header_data(), index)->type; }
static __forceinline long dialogue_unit_inventory_get_weapon(long index, short slot)
{
    long result = -1;
    unit_datum *unit = dialogue_object_get_and_verify_type(index, _object_mask_unit);
    if (slot != -1)
        result = unit->unit.weapon_object_indices[slot];
    return result;
}

// @address 0x539fa0 ?ai_dialogue_event_internal@@YA_NPAUai_dialogue_definitions@@PAVc_dialogue_event@@PAVc_dialogue_option@@FPAF@Z


// @address 0x524478 play_line_compare
extern "C" bool play_line_compare(long actor_index1, long actor_index2, const void *ignored)
{
    actor_datum *first = datum_get<actor_datum>(tls_actor_data(), actor_index1);
    actor_datum *second = datum_get<actor_datum>(tls_actor_data(), actor_index2);
    bool result = false;
    if (first->unit_index != NONE)
    {
        float first_weight = dialogue_player_weighting(first->unit_index);
        float second_weight = dialogue_player_weighting(second->unit_index);
        if (second_weight > first_weight)
            result = true;
    }
    else
    {
        result = true;
    }
    return result;
}

static __forceinline long ai_dialogue_creature_get_actor(long index)
{
    unit_datum *creature = dialogue_object_get_and_verify_type(index, _object_mask_creature);
    long result = NONE;
    if (((creature_datum *)creature)->creature.ai_state_type == _ai_creature_state_swarm) {
        swarm_creature_state *block = (swarm_creature_state *)((char *)creature + ((creature_datum *)creature)->creature.ai_state_storage.offset);
        result = block->actor_index;
    }
    return result;
}
// @address 0x538220 ??0c_dialogue_event@@QAA@FJJJFPAUai_information_data@@@Z

// @address 0x53afa8 ?dialogue_emotion@@YAXJFF@Z


// @address 0x53c610 ?dialogue_find_speaker@@YAJPAUai_dialogue_definitions@@PAVc_dialogue_event@@PAUvocalization_pattern@@_N33PAJPAFPAM6@Z

// @address 0x53c7b0 ?dialogue_find_speaker_vehicle@@YAJPAUai_dialogue_definitions@@PAVc_dialogue_event@@PAUvocalization_pattern@@_NPAJPAFPAM6@Z

// @address 0x53c990 ?dialogue_find_speaker_joint@@YAJPAUai_dialogue_definitions@@PAVc_dialogue_event@@PAUvocalization_pattern@@_NPAJPAFPAM6@Z




// @address 0x53cc38 ?dialogue_find_speaker_clump@@YAJPAUai_dialogue_definitions@@PAVc_dialogue_event@@PAUvocalization_pattern@@PAJPAFPAM5@Z
long dialogue_find_speaker_clump(ai_dialogue_definitions *dialogue_globals, c_dialogue_event *event, vocalization_pattern *pattern,
    long *sound_definition_index, short *chosen_vocalization_index, float *vocalization_factor, float *player_factor)
{
    const float zero = k_real_zero_storage;
    actor_datum *speaker = event->subject_actor;
    long best_unit = NONE;
    short best_index = NONE;
    long best_sound = NONE;
    float best_weight = zero;
    float best_vocalization = zero;
    float best_player = zero;
    if (speaker != 0)
    {
        long clump_index = speaker->clump_index;
        if (clump_index != NONE)
        {
            clump_datum *clump = datum_get<clump_datum>(tls_clump_data(), clump_index);
            clump_actor_iterator iterator;
            clump_actor_iterator_new(&iterator, clump);
            actor_datum *actor;
            while ((actor = clump_actor_iterator_next(&iterator)) != 0)
            {
                if (actor->unit_index != NONE)
                {
                    float factor;
                    long sound;
                    short vocalization = dialogue_unit_can_vocalize(dialogue_globals, event, pattern, actor->unit_index, &sound, &factor);
                    if (vocalization != NONE && factor > zero)
                    {
                        float current_factor = factor;
                        float current_player = dialogue_player_weighting(actor->unit_index);
                        float weight = current_player * current_factor;
                        if (weight > best_weight)
                        {
                            best_unit = actor->unit_index;
                            best_weight = weight;
                            best_index = vocalization;
                            best_sound = sound;
                            best_vocalization = current_factor;
                            best_player = current_player;
                        }
                    }
                }
            }
        }
    }
    *vocalization_factor = best_vocalization;
    *player_factor = best_player;
    *sound_definition_index = best_sound;
    *chosen_vocalization_index = best_index;
    return best_unit;
}

// @address 0x53cd78 ?dialogue_task_find_speaker@@YAJPAUai_dialogue_definitions@@PAVc_dialogue_event@@PAUvocalization_pattern@@PAJPAFPAM5@Z
long dialogue_task_find_speaker(ai_dialogue_definitions *dialogue_globals, c_dialogue_event *event, vocalization_pattern *pattern,
    long *sound_definition_index, short *chosen_vocalization_index, float *vocalization_factor, float *player_factor)
{
    actor_datum *speaker = event->subject_actor;
    long best_unit = -1;
    short best_index = -1;
    long best_datum = -1;
    float best_total = 0.0f;
    float best_score = 0.0f;
    float best_weight = 0.0f;
    if (speaker != 0)
    {
        long squad_index = speaker->squad_index;
        if (squad_index != -1)
        {
            squad_datum *squad = datum_get<squad_datum>(squad_data, squad_index);
            if (squad_valid_task(squad))
            {
                task_actor_iterator iterator;
                task_actor_iterator_new(squad->objective_index, squad->task_index, &iterator);
                actor_datum *actor = task_actor_iterator_next(&iterator);
                while (actor != 0)
                {
                    if (actor->unit_index != -1)
                    {
                        float score;
                        long datum;
                        short can_speak = dialogue_unit_can_vocalize(dialogue_globals, event, pattern, actor->unit_index, &datum, &score);
                        if (can_speak != -1 && score > 0.0f)
                        {
                            float speaker_score = score;
                            float weight = dialogue_player_weighting(actor->unit_index);
                            float total = weight * speaker_score;
                            if (total > best_total)
                            {
                                best_unit = actor->unit_index;
                                best_total = total;
                                best_index = can_speak;
                                best_datum = datum;
                                best_score = speaker_score;
                                best_weight = weight;
                            }
                        }
                    }
                    actor = task_actor_iterator_next(&iterator);
                }
            }
        }
    }
    *vocalization_factor = best_score;
    *player_factor = best_weight;
    *sound_definition_index = best_datum;
    *chosen_vocalization_index = best_index;
    return best_unit;
}

static __forceinline short dialogue_team_get(short team_index)
{
    if (team_index != _campaign_team_player && !game_team_is_ally((e_game_team)team_index, _campaign_team_player))
        return 1;
    else
        return 0;
}
// @address 0x53ced8 ?team_dialogue_state_get@@YAPAUteam_dialogue_state@@F@Z

static __forceinline void *dialogue_restricted_region_get_member_address(long region, long member)
{
    char *base = restricted_region_get_base_address(region);
    long offset = g_restricted_regions[region].get_member_offset(member);
    return base + offset;
}
static __forceinline long dialogue_restricted_region_add_member(long region, const char *name,
    const char *type, unsigned int size, long alignment_bits, field_proc_t set_address)
{
    long member = g_restricted_regions[region].add_member(name, type, size, alignment_bits, set_address, 0, 0);
    void *address = dialogue_restricted_region_get_member_address(region, member);
    set_address(address);
    return member;
}
// @address 0x53d088 ?reserve_memory@?$t_restricted_allocation_manager@$00$0A@$0A@$1?__tls_set_g_team_dialogue_state_allocator@@YAXPAX@Z@@QAAPAXPBD0IJ@Z

// @address 0x53d128 ?allocate@?$t_restricted_allocation_manager@$00$0A@$0A@$1?__tls_set_g_team_dialogue_state_allocator@@YAXPAX@Z@@UAAPAXIPBD@Z

// 0xad658
ai_dialogue_definitions *ai_dialogue_globals_get()
{
    ai_dialogue_definitions *result = 0;
    s_game_globals *game_globals = dialogue_scenario_get_game_globals();
    if (game_globals && game_globals->ai_globals.count() > 0) {
        s_ai_globals_definition *ai_globals = (s_ai_globals_definition *)game_globals->ai_globals.address;
        if (ai_globals->dialogue_globals != -1)
            result = (ai_dialogue_definitions *)dialogue_tag_get('adlg', ai_globals->dialogue_globals);
    }
    return result;
}

// 0x51e388
void __tls_set_g_team_dialogue_state_allocator(void *new_address)
{
    g_team_dialogue_state = (team_dialogue_state *)new_address;
}

// 0x51e3b0
c_dialogue_event::c_dialogue_event(short event_type, long event_unit_index, long event_target_index, long event_subtype,
    short event_vocalization, ai_information_data *event_information)
{
    dialogue_index = event_type;
    subject_unit_index = event_unit_index;
    cause_object_index = event_target_index;
    record_im_responding_to_index = event_subtype;
    damage_type = event_vocalization;
    required_state = _prop_dialogue_state_none;
    if (event_information)
        info = *event_information;
    else
        info.information_type = _ai_information_none;
    subject_unit = 0;
    subject_team_index = NONE;
    subject_actor_type = NONE;
    subject_actor = 0;
    if (event_unit_index != NONE) {
        subject_unit = dialogue_object_get_and_verify_type(event_unit_index, _object_mask_unit);
        subject_team_index = (short)subject_unit->unit.team_index;
        if (subject_unit->unit.actor_index != NONE) {
            subject_actor = datum_get<actor_datum>(tls_actor_data(), subject_unit->unit.actor_index);
            subject_actor_type = subject_actor->type;
        }
    }
    cause_unit = 0;
    cause_unit_index = NONE;
    cause_team_index = NONE;
    cause_actor = 0;
    cause_actor_type = NONE;
    cause_object_index = event_target_index;
    if (cause_object_index != NONE) {
        unit_datum *object = (unit_datum *)object_try_and_get_and_verify_type(cause_object_index, -1);
        if (object) {
            if ((1 << object->object.type) & _object_mask_unit) {
                cause_unit_index = cause_object_index;
                cause_unit = object;
                cause_team_index = (short)cause_unit->unit.team_index;
                if (cause_unit->unit.actor_index != NONE) {
                    cause_actor = datum_get<actor_datum>(tls_actor_data(), cause_unit->unit.actor_index);
                    cause_actor_type = cause_actor->type;
                }
            } else if ((1 << object->object.type) & _object_mask_creature) {
                long actor_index = ai_dialogue_creature_get_actor(cause_object_index);
                if (actor_index != NONE) {
                    cause_actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
                    cause_actor_type = cause_actor->type;
                }
            }
        } else {
            cause_object_index = NONE;
        }
    }
    if (cause_team_index == NONE && subject_team_index == NONE)
        hostility = _dialogue_hostility_none;
    else if (cause_team_index == subject_team_index)
        hostility = _dialogue_hostility_friend;
    else if (::game_team_is_traitor((e_game_team)subject_team_index, (e_game_team)cause_team_index))
        hostility = _dialogue_hostility_traitor;
    else if (!game_team_is_enemy((e_game_team)subject_team_index, (e_game_team)cause_team_index))
        hostility = _dialogue_hostility_friend;
    else if (game_team_is_enemy((e_game_team)subject_team_index, (e_game_team)cause_team_index))
        hostility = _dialogue_hostility_enemy;
}

// 0x51e658
short ai_dialogue_get_involuntary_vocalization_index(short involuntary_index)
{
    short result = NONE;
    ai_dialogue_definitions *definitions = dialogue_globals_get_inline();
    if (definitions && involuntary_index >= 0 &&
        involuntary_index < definitions->involuntary_data.s_tag_block::count) {
        s_involuntary_vocalization *vocalization =
            &((s_involuntary_vocalization *)definitions->involuntary_data.address)[involuntary_index];
        result = vocalization->vocalization_index;
    }
    return result;
}

// 0x51e6d0
// @address 0x538540 actor_grunt
extern "C" bool actor_grunt(long actor_index, short grunt_type)
{
    actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
    if (actor->unit_index != NONE)
        unit_grunt(actor->unit_index, grunt_type, NONE, _dialogue_priority_react, 0);
    return false;
}

// 0x51e728
void ai_dialogue_event_aggregate_options(c_dialogue_event *event, c_dialogue_option *options, short *num_options, short)
{
    ai_dialogue_definitions *definitions = dialogue_globals_get_inline();
    if (ai_dialogue_aggregate_enabled() && definitions) {
        ai_dialogue_event_internal(definitions, event, options, 100, num_options);
    }
}

// 0x51e7d0
short ai_dialogue_event(c_dialogue_option *options, short num_options)
{
    ai_dialogue_definitions *definitions = dialogue_globals_get_inline();
    short result = NONE;
    if (definitions) {
        if (num_options > 0) {
            short option = dialogue_choose_option(options, num_options);
            if (option != NONE) {
                if (dialogue_speak(definitions, game_time_get(), &options[option], 0))
                    result = option;
            }
        }
    }
    return result;
}

// 0x51e898
bool ai_dialogue_event(c_dialogue_event *event)
{
    c_dialogue_option options[100];
    short count = 0;
    bool result = false;
    ai_dialogue_event_aggregate_options(event, options, &count, 100);
    if (count > 0)
        result = ai_dialogue_event(options, count) != NONE;
    return result;
}

// @address 0x538790 ai_dialogue_test
extern "C" bool ai_dialogue_test(c_dialogue_event *event)
{
    ai_dialogue_definitions *definitions = dialogue_globals_get_inline();
    bool result = false;
    if (definitions && event->dialogue_index >= 0 && event->dialogue_index < definitions->dialogue_data.s_tag_block::count) {
        vocalization_pattern_range *range = &((vocalization_pattern_range *)definitions->dialogue_data.address)[event->dialogue_index];
        if (range->count > 0) {
            for (short index = range->start; index < range->start + range->count; index++) {
                result = ai_dialogue_event_evaluate_pattern(definitions, event, &((vocalization_pattern *)definitions->patterns.address)[index], NULL, 0, NULL);
                if (result)
                    break;
            }
        }
    }
    return result;
}

// 0x51f3a0
// @address 0x539210 ?pattern_match_ai_type_name@@YA_NJJPAM@Z
bool pattern_match_ai_type_name(long object_index, long type_name, float * pattern_specificity)
{
    bool matched = false;
    if (object_index != -1) {
        unit_datum *o = dialogue_object_get_and_verify_type(object_index, -1);
        _object_definition *d = (_object_definition *)dialogue_tag_get(0x6f626a65, o->object.definition_index);
        if (d->ai_properties.count > 0) {
            object_ai_properties *p = (object_ai_properties *)d->ai_properties.address;
            if (p->type_name == type_name)
                matched = true;
        }
        if (!matched && ((1 << o->object.type) & _object_mask_unit)) {
            unit_datum *unit = o;
            if (unit->unit.parent_seat_index != -1 && dialogue_object_get_type(unit->object.parent_object_index) == _object_type_vehicle) {
                long root = ai_get_root_vehicle(unit->object.parent_object_index);
                if (root != -1) {
                    unit_datum *vehicle = dialogue_object_get_and_verify_type(root, _object_mask_vehicle);
                    _object_definition *vd = (_object_definition *)dialogue_tag_get(0x76656869, vehicle->object.definition_index);
                    if (vd->ai_properties.count > 0) {
                        object_ai_properties *p = (object_ai_properties *)vd->ai_properties.address;
                        if (p->type_name == type_name)
                            matched = true;
                    }
                }
            }
            if (!matched) {
                long weapon = dialogue_unit_inventory_get_weapon(object_index, dialogue_object_get_and_verify_type(object_index,
                    _object_mask_unit)->unit.current_weapon_index);
                if (weapon != -1) {
                    unit_datum *w = dialogue_object_get_and_verify_type(weapon, _object_mask_weapon);
                    _object_definition *wd = (_object_definition *)dialogue_tag_get(0x77656170, w->object.definition_index);
                    if (wd->ai_properties.count > 0) {
                        object_ai_properties *p = (object_ai_properties *)wd->ai_properties.address;
                        if (p->type_name == type_name)
                            matched = true;
                    }
                }
            }
        }
        if (matched && pattern_specificity)
            *pattern_specificity *= 2.0f;
    }
    return matched;
}

// 0x520130
bool ai_dialogue_event_internal(
    ai_dialogue_definitions *dialogue_globals, c_dialogue_event *event, c_dialogue_option *options, short max_num_options, short *num_options)
{
    bool result = false;
    if (event->dialogue_index < 0 || event->dialogue_index >= dialogue_globals->dialogue_data.s_tag_block::count) {
        if (num_options)
            *num_options = 0;
    } else {
        vocalization_pattern_range *range = &((vocalization_pattern_range *)dialogue_globals->dialogue_data.address)[event->dialogue_index];
        if (range->count > 0) {
            for (short index = range->start;
                 index < range->start + range->count && (!options || *num_options < max_num_options);
                 index++) {
                vocalization_pattern *pattern = &((vocalization_pattern *)dialogue_globals->patterns.address)[index];
                result |= ai_dialogue_event_evaluate_pattern(dialogue_globals, event, pattern, options, max_num_options, num_options);
                if (result && !options)
                    break;
            }
        }
    }
    return result;
}


// 0x5205d0
bool dialogue_speak(ai_dialogue_definitions *dialogue_globals, long vocalization_start_time, c_dialogue_option *option, long *record_index_out)
{
    bool result = false;
    ai_information_packet ai_packet = { 0 };
    long game_time = tls_game_time_globals()->time;
    long speaker_object_index = option->speaker_unit_index;
    unit_datum *object = dialogue_object_get_and_verify_type(speaker_object_index, _object_mask_unit);
    long *team_state = (long *)team_dialogue_state_get((short)object->unit.team_index);
    if (record_index_out)
        *record_index_out = -1;
    memset(&ai_packet, 0, sizeof(ai_packet));
    ai_packet.dialogue_index = option->event.dialogue_index;
    ai_packet.listener_object_index = option->listener_object_index;
    ai_packet.information_data = option->event.info;
    long index = ai_queue_dialogue((c_dialogue_event *)&option->event, speaker_object_index, option->vocalization_index, option->sound_definition_index,
        vocalization_start_time, option->event.record_im_responding_to_index, &ai_packet);
    if (index != -1) {
        if (record_index_out)
            *record_index_out = index;
        result = true;
    }
    if (result) {
        team_state[option->vocalization_index] = game_time +
            (long)(((s_dialogue_vocalization *)dialogue_globals->vocalizations.address)[option->vocalization_index].repeat_delay
            * (float)tls_game_time_globals()->tick_rate +
                0.5f);
    }
    return result;
}

// 0x521138
void dialogue_emotion(long actor_index, short emotion, short duration)
{
    actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
    if (emotion >= 0 && emotion < 9)
    {
        unit_set_emotional_state(actor->unit_index, emotion, 1.0f, 0.5f);
        actor->emotion_ticks = duration;
    }
}

// @address 0x53b010 dialogue_category_survives_suppression
extern "C" unsigned char dialogue_category_survives_suppression(short type)
{
    bool result = false;
    switch (type - 62) {
    case _dialogue_vehicle_evict_driver - 62: case _dialogue_vehicle_evict_gunner - 62: case _dialogue_vehicle_evict_passenger - 62:
    case _dialogue_player_look - 62: case _dialogue_player_look_longtime - 62:
    case _dialogue_weapon_trade_better - 62: case _dialogue_weapon_trade_worse - 62: case _dialogue_weapon_trade_equal - 62:
    case _dialogue_thank - 62: case _dialogue_ok - 62:
        result = true;
        break;
    default:
        break;
    }
    return result;
}

// 0x521288
extern "C" {
// @address 0x23a38 k_behavior_posture_info
}
// match: 0x53b0f8: actor_get_posture receives the full actor index without a 16-bit mask.
extern "C" bool actor_can_vocalize(long actor_index, c_dialogue_event *event, s_dialogue_vocalization *vocalization)
{
    actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
    character_general_properties *properties = character_definition_general_properties_get(actor->character_definition_index);
    bool can_vocalize = true;
    if (!properties || (properties->flags & FLAG(_character_general_gravemind_chorus_bit)) == 0)
    {
        if (actor->state_mode == _actor_mode_asleep && actor != event->subject_actor && actor != event->cause_actor)
        {
            can_vocalize = false;
        }
        else if ((actor->berserk || actor_executing_layer(actor_index, _retreat_behavior) != NONE) && vocalization->priority < _dialogue_priority_scream)
        {
            can_vocalize = false;
        }
        else if (actor->squad_index != NONE)
        {
            squad_datum *squad = datum_get<squad_datum>(squad_data, actor->squad_index);
            if (squad_valid_task(squad))
            {
                unsigned short task_index = squad->task_index;
                unsigned short objective_index = squad->objective_index;
                s_objective *objective = &((s_objective *)global_scenario->ai_objectives.address)[(short)objective_index];
                s_task *task = &((s_task *)objective->tasks.address)[(short)task_index];
                if ((_rotl(task->flags, 32 - _task_suppress_combat_bit) & 1) != 0)
                {
                    s_objective_datum *record = &((s_objective_datum *)g_objectives_data->data)[objective_index];
                    s_task_record *task_record = &g_tasks_records[(short)((unsigned short)record->first_task_record_index + task_index)];
                    if ((_rotl((unsigned short)task_record->flags.get_unsafe(), 32 - _task_record_engage_allowed_bit) & 1) != 0)
                        can_vocalize = true;
                    else
                        can_vocalize = dialogue_category_survives_suppression(event->dialogue_index) != 0;
                }
            }
        }
    }
    if (can_vocalize)
    {
        long posture = actor_get_posture(actor_index);
        if (posture != _ai_posture_none)
        {
            s_posture_info *posture_info = &k_behavior_posture_info[posture];
            if (posture_info && posture_info->debilitated_value != 0)
                return false;
        }
    }
    return can_vocalize;
}

// 0x5227a0
long dialogue_find_speaker(ai_dialogue_definitions *dialogue_globals, c_dialogue_event *event, vocalization_pattern *pattern, bool friendly,
    bool leader, bool peer, long *sound_definition_index, short *chosen_vocalization_index, float *vocalization_factor,
    float *player_factor)
{
#if defined(_XBOX) && !defined(__clang__)
    const float zero = k_ai_dialogue_real_constants[0];
#else
    const float zero = 0.0f;
#endif
    long speaker = NONE;
    s_dialogue_vocalization *vocalization = 0;
    float best_weight = zero;
    float best_vocalization = zero;
    float best_player = zero;
    short best_index = NONE;
    long best_sound = NONE;
    real_point3d origin;
    object_get_origin(event->subject_unit_index, &origin);
    actor_nearby_actors_iterator nearby;
#if defined(_XBOX) && !defined(__clang__)
    // match: 0x53c610: the float loads through the constant-pool base register the function already holds
    actor_nearby_actors_iterator_new(&nearby, &origin, k_ai_dialogue_real_constants[424], (short)event->subject_unit->unit.team_index, (short)!friendly);
#else
    actor_nearby_actors_iterator_new(&nearby, &origin, 15.0f, (short)event->subject_unit->unit.team_index, (short)!friendly);
#endif
    for (;;) {
        actor_datum *actor = actor_nearby_actors_iterator_next(&nearby);
        if (!actor)
            break;
        long actor_index = nearby.actor_index;
        if (actor->unit_index != event->subject_unit_index && actor->unit_index != event->cause_object_index && actor->unit_index != NONE) {
            bool valid = true;
            if (!event->subject_actor)
                valid = true;
            else if (peer)
                valid = event->subject_actor->type == actor->type;
            if (valid) {
                long sound;
                float factor;
                short vocalization = dialogue_unit_can_vocalize(dialogue_globals, event, pattern, actor->unit_index, &sound, &factor);
                if (vocalization != NONE && factor > zero) {
                    float player = dialogue_player_weighting(actor->unit_index);
                    float weight = player * factor;
                    if (weight > best_weight) {
                        best_weight = weight;
                        best_vocalization = factor;
                        best_player = player;
                        speaker = actor->unit_index;
                        best_index = vocalization;
                        best_sound = sound;
                    }
                }
            }
        }
    }
    *sound_definition_index = best_sound;
    *chosen_vocalization_index = best_index;
    *vocalization_factor = best_vocalization;
    *player_factor = best_player;
    return speaker;
}

// 0x522940
long dialogue_find_speaker_vehicle(ai_dialogue_definitions *dialogue_globals, c_dialogue_event *event, vocalization_pattern *pattern,
    bool friendly, long *sound_definition_index, short *chosen_vocalization_index, float *vocalization_factor, float *player_factor)
{
    long speaker = NONE;
    s_dialogue_vocalization *vocalization = 0;
    float best_weight = 0.0f;
    float best_vocalization = 0.0f;
    float best_player = 0.0f;
    short best_index = NONE;
    long best_sound = NONE;
    if (event->subject_unit && event->subject_unit->object.parent_object_index != NONE && event->subject_unit->unit.parent_seat_index != NONE
        && dialogue_object_get_type(event->subject_unit->object.parent_object_index) == _object_type_vehicle) {
        long vehicle_index = vehicle_get_ultimate_parent(event->subject_unit->object.parent_object_index);
        unit_seat_source seats[64];
        short seat_count = unit_get_all_seats(vehicle_index, seats, 64);
        for (short i = 0; i < seat_count; i++) {
            long occupant = ::unit_seat_get_occupant(seats[i].unit_index, seats[i].seat_index);
            if (occupant != event->subject_unit_index && occupant != event->cause_unit_index && occupant != NONE) {
                unit_datum *unit = dialogue_object_get_and_verify_type(occupant, _object_mask_unit);
                if (!game_team_is_enemy((e_game_team)unit->unit.team_index, (e_game_team)event->subject_unit->unit.team_index) && unit->unit.actor_index != NONE) {
                    long sound;
                    float factor;
                    short vocalization = dialogue_unit_can_vocalize(dialogue_globals, event, pattern, occupant, &sound, &factor);
                    if (vocalization != NONE && factor > 0.0f) {
                        float player = dialogue_player_weighting(occupant);
                        float weight = player * factor;
                        if (weight > best_weight) {
                            best_weight = weight;
                            best_vocalization = factor;
                            best_player = player;
                            best_index = vocalization;
                            best_sound = sound;
                            speaker = occupant;
                        }
                    }
                }
            }
        }
    }
    *vocalization_factor = best_vocalization;
    *player_factor = best_player;
    *sound_definition_index = best_sound;
    *chosen_vocalization_index = best_index;
    return speaker;
}

// 0x522b20
long dialogue_find_speaker_joint(ai_dialogue_definitions *dialogue_globals, c_dialogue_event *event, vocalization_pattern *pattern, bool leader,
    long *sound_definition_index, short *chosen_vocalization_index, float *vocalization_factor, float *player_factor)
{
    long speaker = NONE;
    s_dialogue_vocalization *vocalization = 0;
    float best_weight = 0.0f;
    float best_vocalization = 0.0f;
    float best_player = 0.0f;
    short best_index = NONE;
    long best_sound = NONE;
    if (event->subject_actor) {
        actor_datum *actor = event->subject_actor;
        short joint_layer = NONE;
        for (short layer = actor->leaf_layer; layer >= 0; layer--) {
            c_joint_behavior_data *state = (c_joint_behavior_data *)actor_behavior_state_get(actor, layer);
            if (state && state->behavior_index >= 0 && state->behavior_index < NUMBER_OF_BEHAVIORS) {
                Behavior_header *definition = ((behavior_info *)global_behavior_info)[state->behavior_index].pointer;
                if ((short)definition->type == _behavior_type_primitive || (short)definition->type == _behavior_type_mutex) {
                    if (static_cast<Behavior *>(definition)->joint) {
                        joint_state_datum *joint = datum_get<joint_state_datum>(joint_state_data(), state->jindex);
                        if (joint->joint_type == _joint_type_invitation) {
                            joint_layer = layer;
                            break;
                        }
                    }
                }
            }
        }
        if (joint_layer != NONE) {
            c_joint_behavior_data *state = (c_joint_behavior_data *)actor_behavior_state_get(actor, joint_layer);
            if (state) {
                joint_state_datum *joint = datum_get<joint_state_datum>(joint_state_data(), state->jindex);
                for (short i = 0; i < 10; i++) {
                    participant_entry *participant = &joint->participants[i];
                    if (participant->actor_index != NONE && participant->status == _joint_actor_accepted &&
                        participant->actor_index != event->subject_unit->unit.actor_index &&
                        (!leader || actor_is_leader(event->subject_unit->unit.actor_index, participant->actor_index)))
                    {
                        actor_datum *candidate = datum_get<actor_datum>(tls_actor_data(), participant->actor_index);
                        if (candidate->unit_index != NONE) {
                            long sound;
                            float factor;
                            short vocalization = dialogue_unit_can_vocalize(dialogue_globals, event, pattern, candidate->unit_index, &sound, &factor);
                            if (vocalization != NONE && factor > 0.0f) {
                                float player = dialogue_player_weighting(candidate->unit_index);
                                float weight = player * factor;
                                if (weight > best_weight) {
                                    best_weight = weight;
                                    best_vocalization = factor;
                                    best_player = player;
                                    best_index = vocalization;
                                    best_sound = sound;
                                    speaker = candidate->unit_index;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    *vocalization_factor = best_vocalization;
    *player_factor = best_player;
    *sound_definition_index = best_sound;
    *chosen_vocalization_index = best_index;
    return speaker;
}

// 0x523068
team_dialogue_state *team_dialogue_state_get(short team_index)
{
    return &((team_dialogue_state *)g_team_dialogue_state)[dialogue_team_get(team_index)];
}

// 0x5230c8
short dialogue_choose_option(c_dialogue_option *options, short num_options)
{
    short result = NONE;
    if (num_options == 1)
    {
        result = 0;
    }
    else
    {
        float maximum_weight = 0.0f;
        float total_weight = 0.0f;
        for (short i = 0; i < num_options; i++)
        {
            if (options[i].weight > maximum_weight)
                maximum_weight = options[i].weight;
        }
        for (short j = 0; j < num_options; j++)
        {
            if (options[j].weight >= 0.6f * maximum_weight)
                total_weight += options[j].weight;
            else
                options[j].weight = 0.0f;
        }
        float random_weight = _real_random_range(tls_random_seed(), 0.0f, total_weight);
        total_weight = 0.0f;
        for (short k = 0; k < num_options; k++)
        {
            if (options[k].weight > 0.0f)
            {
                total_weight += options[k].weight;
                if (random_weight <= total_weight)
                {
                    result = k;
                    break;
                }
            }
        }
    }
    return result;
}

// 0x523218
template<>
void *t_restricted_allocation_manager<k_game_state_update_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    __tls_set_g_team_dialogue_state_allocator>::reserve_memory(
    const char *name, const char *type, unsigned int size, long alignment_bits)
{
    // match: 0x53d088: value range assumption guides branch lowering
    __assume(alignment_bits == 0);
    valid();
    m_member_index = dialogue_restricted_region_add_member(k_game_state_update_region, name, type, size, alignment_bits,
                                                          __tls_set_g_team_dialogue_state_allocator);
    m_thread_id = get_current_thread_index();
    return dialogue_restricted_region_get_member_address(k_game_state_update_region, m_member_index);
}

// 0x5232b8
template<>
void *t_restricted_allocation_manager<k_game_state_update_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    __tls_set_g_team_dialogue_state_allocator>::allocate(
    unsigned int size, const char *name)
{
    return reserve_memory(name, "", size, 0);
}

// @address 0x53d140 ?deallocate@?$t_restricted_allocation_manager@$00$0A@$0A@$1?__tls_set_g_team_dialogue_state_allocator@@YAXPAX@Z@@UAAXPAX@Z
template<> void t_restricted_allocation_manager<k_game_state_update_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_team_dialogue_state_allocator>::deallocate(void *memory)
{
    int value = m_member_index;
    g_team_dialogue_state = 0;
    restricted_region_free_member(k_game_state_update_region, value);
}

// @address 0x53d160 ?allocate@?$t_restricted_allocation_manager@$00$0A@$0A@$1?__tls_set_g_vocalization_record_allocator@@YAXPAX@Z@@UAAPAXIPBD@Z
template<> void *t_restricted_allocation_manager<k_game_state_update_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_vocalization_record_allocator>::allocate(unsigned int size, const char *name)
{
    int member_index = g_restricted_regions[k_game_state_update_region].add_member(name, "", size, 0, __tls_set_g_vocalization_record_allocator, 0, 0);
    unsigned int offset = g_restricted_regions[k_game_state_update_region].get_member_offset(member_index);
    data_set_new_base_address((s_data_array **)&vocalization_record_data, (s_data_array *)(restricted_region_get_base_address(k_game_state_update_region) + offset));
    m_member_index = member_index;
    m_thread_id = get_current_thread_index();
    return restricted_region_get_base_address(k_game_state_update_region) + g_restricted_regions[k_game_state_update_region].get_member_offset(member_index);
}

// @address 0x53d200 ?deallocate@?$t_restricted_allocation_manager@$00$0A@$0A@$1?__tls_set_g_vocalization_record_allocator@@YAXPAX@Z@@UAAXPAX@Z
template<> void t_restricted_allocation_manager<k_game_state_update_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_vocalization_record_allocator>::deallocate(void *memory)
{
    vocalization_record_data = 0;
    restricted_region_free_member(k_game_state_update_region, m_member_index);
}

// ---------------------------------------------------------------------------
// 0x51ea28 pattern_match_object_type
// @address 0x538898 ?pattern_match_object_type@@YA_NFJPAM@Z
// ---------------------------------------------------------------------------
// @rdata 0x8202256c
static const float ai_dialogue_vocalization_fallback_scale = 0.8f;

static __forceinline actor_datum *pattern_actor_get(long actor_index)
{
    return datum_get<actor_datum>(tls_actor_data(), actor_index);
}
static __forceinline actor_datum *pattern_actor_get_from_object(unit_datum *object)
{
    actor_datum *result = 0;
    if (object->unit.actor_index != NONE)
        result = pattern_actor_get(object->unit.actor_index);
    return result;
}
static __forceinline clump_datum *pattern_clump_get(long clump_index)
{
    return datum_get<clump_datum>(tls_clump_data(), clump_index);
}
static __forceinline unit_datum *pattern_vehicle_get(long object_index)
{
    return (unit_datum *)dialogue_object_get_and_verify_type(object_index, _object_mask_unit);
}
static __forceinline long pattern_unit_get_dialogue(unit_datum *unit)
{
    return *(long *)((char *)unit + unit->unit.speech_storage_offset);
}
bool pattern_match_object_type(short pattern, long object_index, float *pattern_specificity)
{
    bool result = true;
    unit_seat_source seats[64];
    unit_seat_source scan_seats[64];
    if (object_index != NONE)
    {
        s_object_header *headers = (s_object_header *)tls_object_header_data()->data;
        unit_datum *object = (unit_datum *)datum_get<s_object_header>(headers, object_index)->datum;
        unit_datum *unit = 0;
        actor_datum *actor = 0;
        if (((1 << object->object.type) & _object_mask_unit) != 0)
        {
            unit = object;
            actor = pattern_actor_get_from_object(object);
        }
        else if (((1 << object->object.type) & _object_mask_creature) != 0 && ((creature_datum *)object)->creature.ai_state_type == _ai_creature_state_swarm)
        {
            long creature_actor = ((swarm_creature_state *)((char *)object + ((creature_datum *)object)->creature.ai_state_storage.offset))->actor_index;
            if (creature_actor != NONE)
                actor = pattern_actor_get(creature_actor);
        }

        result = false;
        switch (pattern)
        {
        case _pattern_cause_type_none:
            if (pattern_specificity != 0)
                *pattern_specificity = *pattern_specificity * ai_dialogue_vocalization_fallback_scale;
            result = true;
            break;
        case _pattern_cause_type_player:
            if (unit != 0)
                result = unit->unit.player_index + 1 != 0;
            break;
        case _pattern_cause_type_actor:
            result = actor != 0;
            break;
        case _pattern_cause_type_biped:
            result = object->object.type == _object_type_biped && (_rotl(object->object.damage_flags, 32 - _object_dead_bit) & 1) == 0;
            break;
        case _pattern_cause_type_body:
            result = object->object.type == _object_type_biped && (_rotl(object->object.damage_flags, 32 - _object_dead_bit) & 1) != 0;
            break;
        case _pattern_cause_type_vehicle:
            result = object->object.type == _object_type_vehicle && vehicle_get_type(object_index) != _vehicle_type_turret;
            break;
        case _pattern_cause_type_projectile:
            result = object->object.type - 5 == 0;
            break;
        case _pattern_cause_type_player_or_actor:
            if (actor != 0 || (unit != 0 && unit->unit.player_index != NONE))
                result = true;
            break;
        case _pattern_cause_type_turret:
            if (unit != 0 && unit->object.type == _object_type_vehicle)
            {
                long root = ai_get_root_vehicle(object_index);
                result = vehicle_get_type(root) - 5 == 0;
            }
            break;
        case _pattern_cause_type_unit_in_vehicle:
            if (unit != 0)
                result = (short)unit->unit.parent_seat_index + 1 != 0;
            break;
        case _pattern_cause_type_unit_in_turret:
            if (unit == 0 || unit->unit.parent_seat_index == (short)0xffff)
                break;
            if (datum_get<s_object_header>(headers, unit->object.parent_object_index)->type != _object_type_vehicle)
                break;
            result = vehicle_get_type(ai_get_root_vehicle(unit->object.parent_object_index)) - 5 == 0;
            break;
        case _pattern_cause_type_unit_carrying_turret:
            if (actor == 0)
                break;
            result = actor->carrying_turret;
            break;
        case _pattern_cause_type_driver:
            if (unit == 0 || unit->unit.parent_seat_index == (short)0xffff)
                break;
            if (datum_get<s_object_header>(headers, unit->object.parent_object_index)->type != _object_type_vehicle)
                break;
            result = object_index - ((unit_datum *)datum_get<s_object_header>(headers,
                unit->object.parent_object_index)->datum)->unit.motion_control_unit_index == 0;
            break;
        case _pattern_cause_type_gunner:
            if (unit == 0 || unit->unit.parent_seat_index == (short)0xffff)
                break;
            if (datum_get<s_object_header>(headers, unit->object.parent_object_index)->type != _object_type_vehicle)
                break;
            result = object_index - ((unit_datum *)datum_get<s_object_header>(headers,
                unit->object.parent_object_index)->datum)->unit.weapon_control_unit_index == 0;
            break;
        case _pattern_cause_type_passenger:
            if (unit == 0 || unit->unit.parent_seat_index == (short)0xffff)
                break;
            if (datum_get<s_object_header>(headers, unit->object.parent_object_index)->type != _object_type_vehicle)
                break;
            {
                unit_datum *parent = (unit_datum *)datum_get<s_object_header>(headers, unit->object.parent_object_index)->datum;
                result = parent->unit.motion_control_unit_index != object_index && parent->unit.weapon_control_unit_index != object_index;
            }
            break;
        case _pattern_cause_type_postcombat:
            if (actor == 0)
                break;
            if (actor->clump_index == NONE)
                break;
            result = pattern_clump_get(actor->clump_index)->behavior_current_state - 1 == 0;
            break;
        case _pattern_cause_type_postcombat_won:
            if (actor == 0)
                break;
            {
                long clump_index = actor->clump_index;
                if (clump_index == NONE)
                    break;
                result = pattern_clump_get(clump_index)->behavior_current_state == _group_state_postcombat && (short)clump_calculate_postombat_result(clump_index) == _clump_postcombat_won;
            }
            break;
        case _pattern_cause_type_postcombat_lost:
            if (actor == 0)
                break;
            {
                long clump_index = actor->clump_index;
                if (clump_index == NONE)
                    break;
                result = pattern_clump_get(clump_index)->behavior_current_state == _group_state_postcombat && (short)clump_calculate_postombat_result(clump_index) == _clump_postcombat_lost;
            }
            break;
        case _pattern_cause_type_player_masterchief:
            if (unit == 0)
                break;
            {
                long player_index = unit->unit.player_index;
                if (player_index == NONE)
                    break;
                result = player_get_character_type(player_index) == _player_character_type_masterchief;
            }
            break;
        case _pattern_cause_type_player_dervish:
            if (unit == 0)
                break;
            {
                long player_index = unit->unit.player_index;
                if (player_index == NONE)
                    break;
                result = player_get_character_type(player_index) - 1 == 0;
            }
            break;
        case _pattern_cause_type_heretic:
            if (actor != 0)
                result = (short)actor->team_index - 6 == 0;
            break;
        case _pattern_cause_type_majorly_scary:
            if (actor != 0 && unit != 0)
                result = actor_is_majorly_scary(unit->unit.actor_index);
            break;
        case _pattern_cause_type_last_man_in_vehicle:
            if (unit == 0 || unit->unit.parent_seat_index == (short)0xffff)
                break;
            if (datum_get<s_object_header>(headers, unit->object.parent_object_index)->type != _object_type_vehicle)
                break;
            {
                unit_datum *parent = (unit_datum *)datum_get<s_object_header>(headers, unit->object.parent_object_index)->datum;
                if (parent->unit.weapon_control_unit_index != object_index && parent->unit.motion_control_unit_index != object_index)
                    break;
            }
            result = true;
            {
                short seat_count = 0;
                long root = vehicle_get_ultimate_parent(unit->object.parent_object_index);
                ::unit_get_all_seats_internal(root, (unit_seat_source *)seats, (short *)(&seat_count), 64, false);
                for (short i = 0; i < seat_count; i++)
                {
                    long occupant = ::unit_seat_get_occupant(seats[i].unit_index, seats[i].seat_index);
                    if (occupant != NONE && occupant != object_index)
                    {
                        unit_datum *occupied = pattern_vehicle_get(seats[i].unit_index);
                        if (occupied->unit.weapon_control_unit_index == occupant || occupied->unit.motion_control_unit_index == occupant)
                        {
                            result = 0;
                            break;
                        }
                    }
                }
            }
            break;
        case _pattern_cause_type_male:
            if (unit == 0)
                break;
            {
                long dialogue_index = pattern_unit_get_dialogue(object);
                if (dialogue_index == NONE)
                    break;
                result = (((s_dialogue_definition *)dialogue_tag_get('udlg', dialogue_index))->flags & 1) == 0;
            }
            break;
        case _pattern_cause_type_female:
            if (unit == 0)
                break;
            {
                long dialogue_index = pattern_unit_get_dialogue(object);
                if (dialogue_index == NONE)
                    break;
                result = (((s_dialogue_definition *)dialogue_tag_get('udlg', dialogue_index))->flags & 1) != 0;
            }
            break;
        case _pattern_cause_type_grenade:
            if (object->object.type != _object_type_projectile)
                break;
            {
                unsigned char damage_type = ((projectile_definition *)dialogue_tag_get('proj', object->object.definition_index))->damage_reporting_type;
                if (damage_type > 60 || g_game_results_damage_type_descriptions[damage_type].breakdown_type != _game_results_damage_breakdown_type_grenade)
                    break;
            }
            result = true;
            break;
        case _pattern_cause_type_stealth:
            if (unit != 0)
                result = (unit->unit.unit_flags >> _unit_active_camouflaged_bit) & 1;
            break;
        case _pattern_cause_type_flood:
            if (unit != 0)
                result = unit->unit.team_index - 4 == 0;
            break;
        case _pattern_cause_type_pureform:
            if (actor != 0)
                result = ((1 << (short)actor->type) & (FLAG(_actor_pureform_stealth) | FLAG(_actor_pureform_tank) | FLAG(_actor_pureform_ranged))) != 0;
            break;
        case _pattern_cause_type_player_in_empty_vehicle:
            if (unit == 0 || unit->unit.player_index == NONE)
                break;
            {
                long parent = unit->object.parent_object_index;
                if (parent == NONE)
                    break;
                if (unit->unit.parent_seat_index == (short)0xffff)
                    break;
                do {
                    unit_datum *link = (unit_datum *)datum_get<s_object_header>(headers, parent)->datum;
                    if ((_rotl(link->object.flags, 32 - _object_created_with_parent_bit) & 1) == 0)
                        break;
                    parent = link->object.parent_object_index;
                } while (parent != NONE);

                short seat_count = 0;
                bool found = false;
                ::unit_get_all_seats_internal(parent, (unit_seat_source *)scan_seats, (short *)(&seat_count), 64, false);
                for (short i = 0; i < seat_count; i++)
                {
                    if ((_rotl(*(const unsigned int *)scan_seats[i].seat, 32 - _unit_seat_boarding_bit) & 1) == 0
                        && ::unit_seat_get_occupant(scan_seats[i].unit_index, scan_seats[i].seat_index) == NONE)
                    {
                        found = true;
                        break;
                    }
                }
                result = found;
            }
            break;
        }
    }
    else if (pattern != 0)
    {
        result = false;
    }
    return result;
}

__forceinline void c_dialogue_option::set(c_dialogue_event *source, short vocalization, long speaker, long listener, long parameter_value, float option_weight)
{
    event = *source;
    vocalization_index = vocalization;
    speaker_unit_index = speaker;
    listener_object_index = listener;
    sound_definition_index = parameter_value;
    weight = option_weight;
}

static __forceinline short vocalization_get_ultimate_parent(ai_dialogue_definitions *dialogue_globals, short vocalization_index)
{
    long ultimate_index = vocalization_index;
    while (vocalization_index != NONE)
    {
        if (vocalization_index >= 0 && vocalization_index < dialogue_globals->vocalizations.s_tag_block::count)
        {
            s_dialogue_vocalization *vocalization = &((s_dialogue_vocalization *)dialogue_globals->vocalizations.address)[vocalization_index];
            ultimate_index = vocalization_index;
            vocalization_index = vocalization->parent_index;
        }
    }
    return (short)ultimate_index;
}

// @address 0x539770 ?ai_dialogue_event_evaluate_pattern@@YA_NPAUai_dialogue_definitions@@PAVc_dialogue_event@@PAUvocalization_pattern@@PAVc_dialogue_option@@FPAF@Z
bool ai_dialogue_event_evaluate_pattern(ai_dialogue_definitions *dialogue_globals, c_dialogue_event *event, vocalization_pattern *pattern,
    c_dialogue_option *options, short max_num_options, short *num_options)
{
    long speaker = NONE;
    s_dialogue_vocalization *vocalization = 0;
    short out_vocalization = NONE;
    long parameter = NONE;
    float total_weight = 0.0f;
    float weight = 1.0f;
    float factor = 0.0f;
    float player_weight = 0.0f;
    bool valid = true;

    if (pattern->vocalization_index < 0 || pattern->vocalization_index >= dialogue_globals->vocalizations.s_tag_block::count)
    {
        valid = false;
    }
    else
    {
        vocalization = &((s_dialogue_vocalization *)dialogue_globals->vocalizations.address)[pattern->vocalization_index];
        total_weight = vocalization->weight;

        if (pattern->hostility == _dialogue_hostility_none)
        {
            if (event->hostility != _dialogue_hostility_none && event->hostility != NONE)
                weight *= 0.8f;
        }
        else if (pattern->hostility != event->hostility)
        {
            valid = false;
        }

        if (valid)
        {
            if (pattern->damage_type == _damage_category_none)
            {
                if (event->damage_type != NONE && event->damage_type != _damage_category_none)
                    weight *= 0.8f;
            }
            else if (event->damage_type != pattern->damage_type)
            {
                valid = false;
            }

            if (valid)
            {
                short pattern_speaker_team = (short)(pattern->subject_actor_type - 1);
                short pattern_target_team = (short)(pattern->cause_actor_type - 1);
                if (event->subject_actor_type != NONE && pattern_speaker_team == NONE)
                {
                    weight *= 0.6f;
                }
                else if (event->subject_actor_type != pattern_speaker_team)
                {
                    valid = false;
                }

                if (valid)
                {
                    if (event->cause_actor_type != NONE && pattern_target_team == NONE)
                    {
                        weight *= 0.6f;
                    }
                    else if (event->cause_actor_type != pattern_target_team)
                    {
                        valid = false;
                    }
                }
            }
        }

        if (valid)
            valid = pattern_match_object_type(pattern->cause_type, event->cause_object_index, &weight);
        if (valid)
            valid = pattern_match_object_type(pattern->subject_type, event->subject_unit_index, &weight);
        if (valid && pattern->cause_ai_type_name != 0)
            valid = pattern_match_ai_type_name(event->cause_object_index, pattern->cause_ai_type_name, &weight);
        if (valid && pattern->subject_ai_type_name != 0)
            valid = pattern_match_ai_type_name(event->subject_unit_index, pattern->subject_ai_type_name, &weight);

        if (valid && pattern->spatial_relation != _pattern_spatial_none)
        {
            valid = false;
            if (event->subject_unit_index != NONE && event->cause_object_index != NONE)
                valid = pattern_match_spatial(event->subject_unit_index, event->cause_object_index, pattern->spatial_relation);
            if (valid)
                weight *= 1.5f;
        }
    }

    total_weight *= weight;

    if (valid && options != 0 && vocalization != 0 && total_weight > 0.0f)
    {
        switch (pattern->speaker_type)
        {
        case _speaker_type_subject:
            if (event->subject_unit_index != NONE)
            {
                speaker = event->subject_unit_index;
                out_vocalization = dialogue_unit_can_vocalize(dialogue_globals, event, pattern, speaker, &parameter, &factor);
                if (factor > 0.0f)
                    player_weight = dialogue_player_weighting(speaker);
            }
            break;
        case _speaker_type_cause:
            if (event->cause_unit_index != NONE)
            {
                speaker = event->cause_unit_index;
                out_vocalization = dialogue_unit_can_vocalize(dialogue_globals, event, pattern, speaker, &parameter, &factor);
                if (factor > 0.0f)
                    player_weight = dialogue_player_weighting(speaker);
            }
            break;
        case _speaker_type_friend:
            speaker = dialogue_find_speaker(dialogue_globals, event, pattern, true, false, false, &parameter, &out_vocalization, &factor, &player_weight);
            break;
        case _speaker_type_peer:
            speaker = dialogue_find_speaker(dialogue_globals, event, pattern, true, false, true, &parameter, &out_vocalization, &factor, &player_weight);
            break;
        case _speaker_type_enemy:
            speaker = dialogue_find_speaker(dialogue_globals, event, pattern, false, false, false, &parameter, &out_vocalization, &factor, &player_weight);
            break;
        case _speaker_type_vehicle:
            if (event->subject_unit_index != NONE)
                speaker = dialogue_find_speaker_vehicle(dialogue_globals, event, pattern, false, &parameter, &out_vocalization, &factor, &player_weight);
            break;
        case _speaker_type_joint:
            if (event->subject_unit_index != NONE)
                speaker = dialogue_find_speaker_joint(dialogue_globals, event, pattern, false, &parameter, &out_vocalization, &factor, &player_weight);
            break;
        case _speaker_type_task:
            speaker = dialogue_task_find_speaker(dialogue_globals, event, pattern, &parameter, &out_vocalization, &factor, &player_weight);
            break;
        case _speaker_type_leader:
            if (event->subject_actor != 0 && event->subject_actor->squad_index != NONE)
            {
                long leader_index = squad_get_leader((short)event->subject_actor->squad_index);
                if (leader_index != NONE)
                {
                    actor_datum *leader = datum_get<actor_datum>(tls_actor_data(), leader_index);
                    if (leader->unit_index != NONE && leader != event->subject_actor)
                    {
                        speaker = leader->unit_index;
                        out_vocalization = dialogue_unit_can_vocalize(dialogue_globals, event, pattern, speaker, &parameter, &factor);
                        if (factor > 0.0f)
                            player_weight = dialogue_player_weighting(speaker);
                    }
                }
            }
            break;
        case _speaker_type_joint_leader:
            speaker = dialogue_find_speaker_joint(dialogue_globals, event, pattern, true, &parameter, &out_vocalization, &factor, &player_weight);
            break;
        case _speaker_type_clump:
            speaker = dialogue_find_speaker_clump(dialogue_globals, event, pattern, &parameter, &out_vocalization, &factor, &player_weight);
            break;
        case _speaker_type_none:
            speaker = NONE;
            player_weight = 0.0f;
            break;
        }

        total_weight *= factor * player_weight;

        if (speaker != NONE && total_weight > 0.0f)
        {
            unit_datum *object = (unit_datum *)datum_get<s_object_header>(tls_object_header_data(), speaker)->datum;
            long listener = NONE;
            switch (pattern->listener_type)
            {
            case _dialogue_listener_unit:
                listener = event->subject_unit_index;
                break;
            case _dialogue_listener_target:
                listener = event->cause_object_index;
                break;
            case _dialogue_listener_target_prop:
                if (object->unit.actor_index != NONE)
                {
                    actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), object->unit.actor_index);
                    if (actor->target_prop_index != NONE)
                    {
                        listener = datum_get<prop_ref_datum>(tls_prop_ref_data(), actor->target_prop_index)->object_index;
                        break;
                    }
                }
            case _dialogue_listener_none:
                listener = NONE;
                break;
            }

            options[*num_options].set(event, out_vocalization, speaker, listener, parameter, total_weight);
            *num_options = *num_options + 1;
        }

        long ultimate_index = vocalization_get_ultimate_parent(dialogue_globals, pattern->vocalization_index);
        if (ultimate_index != NONE)
        {
            s_dialogue_vocalization *ultimate = &((s_dialogue_vocalization *)dialogue_globals->vocalizations.address)[ultimate_index];
            if (ultimate->proxy_dialogue_index >= 0 && ultimate->proxy_dialogue_index < k_dialogue_type_count)
            {
                c_dialogue_event internal_event;
                memcpy(&internal_event, event, sizeof(internal_event));
                internal_event.dialogue_index = ultimate->proxy_dialogue_index;
                ai_dialogue_event_internal(dialogue_globals, &internal_event, options, 100, num_options);
            }
        }
    }
    return valid;
}

// Vocalization record layout expected by the dialogue queue.
typedef char dialogue_record_layout_0[(sizeof(s_vocalization_record) == 0x5c) ? 1 : -1];
typedef char dialogue_record_layout_1[(offsetof(s_vocalization_record, duration) == 0x1c) ? 1 : -1];
typedef char dialogue_record_layout_2[(offsetof(s_vocalization_record, ai_packet) + offsetof(ai_information_packet,
    listener_object_index) == 0x2c) ? 1 : -1];
typedef char dialogue_record_layout_3[(offsetof(s_vocalization_record, notified) == 0x49) ? 1 : -1];
typedef char dialogue_record_layout_4[(offsetof(s_vocalization_record, variant_designator) == 0x54) ? 1 : -1];
// @tu0-rdata 0x82022f04..0x82022f34
static const long g_involuntary_vocalization_names[12] = {
    0x0, _string_id_global__shakefist, _string_id_global__cheer,
    _string_id_global__surprise_front, _string_id_global__surprise_back, _string_id_global__taunt,
    _string_id_global__brace, _string_id_global__point, _string_id_global__hold,
    _string_id_global__wave, _string_id_global__advance, _string_id_global__fallback,
};
// @rdata-end
// @address 0x22f98 ?global_dialogue_priorities@@3QBUs_priority_definition@@B
#if !defined(_XBOX) || defined(__clang__)
const s_priority_definition global_dialogue_priorities[16] = {
    { _dialogue_priority_none, _dialogue_priority_none, 0.0f, 0.0f, 0.0f, 0.0f, _actor_combat_status_asleep, 0 },
    { _dialogue_priority_recall, _dialogue_priority_none, 180.0f, 0.0f, 0.5f, 0.0f, _actor_combat_status_alert, 0 },
    { _dialogue_priority_idle, _dialogue_priority_none, 3.0f, 0.0f, 0.5f, 0.0f, _actor_combat_status_alert, 0 },
    { _dialogue_priority_comment, _dialogue_priority_none, 5.0f, 0.0f, 0.5f, 0.0f, _actor_combat_status_alert, 0 },
    { _dialogue_priority_idle_response, _dialogue_priority_none, 1.0f, 0.0f, 0.5f, 0.0f, _actor_combat_status_alert, 0 },
    { _dialogue_priority_postcombat, _dialogue_priority_none, 5.0f, 0.0f, 0.5f, 0.0f, _actor_combat_status_alert, 0 },
    { _dialogue_priority_combat, _dialogue_priority_comment, 2.0f, 0.0f, 0.5f, 0.0f, _actor_combat_status_dangerous, 0 },
    { _dialogue_priority_status, _dialogue_priority_combat, 3.0f, 0.0f, 0.5f, 0.0f, _actor_combat_status_dangerous, 0 },
    { _dialogue_priority_respond, _dialogue_priority_combat, 1.0f, 0.0f, 0.5f, 0.0f, _actor_combat_status_dangerous, 0 },
    { _dialogue_priority_warn, _dialogue_priority_warn, 3.0f, 0.0f, 0.5f, 0.0f, _actor_combat_status_dangerous, 0 },
    { _dialogue_priority_act, _dialogue_priority_warn, 0.2f, 0.0f, 0.5f, 0.0f, _actor_combat_status_dangerous, 0 },
    { _dialogue_priority_react, _dialogue_priority_act, 0.2f, 0.0f, 0.5f, 0.0f, _actor_combat_status_dangerous, 0 },
    { _dialogue_priority_involuntary, _dialogue_priority_react, 0.0f, 0.0f, 0.5f, 0.0f, _actor_combat_status_dangerous, 0 },
    { _dialogue_priority_scream, _dialogue_priority_react, 0.0f, 0.0f, 0.5f, 0.0f, _actor_combat_status_dangerous, 0 },
    { _dialogue_priority_scripted, _dialogue_priority_involuntary, 0.0f, 0.0f, 0.5f, 0.0f, _actor_combat_status_dangerous, 0 },
    { _dialogue_priority_death, _dialogue_priority_scripted, 0.0f, 0.0f, 0.5f, 0.0f, _actor_combat_status_dangerous, 0 },
};
#endif

static __forceinline float ai_dialogue_ticks_to_seconds(long ticks)
{
    return tls_game_time_globals()->tick_length * (float)ticks;
}
static __forceinline short ai_dialogue_seconds_to_ticks_round(float seconds)
{
    return (short)(int)((float)tls_game_time_globals()->tick_rate * seconds + 0.5f);
}
static __forceinline void ai_dialogue_actor_move_freeze(long actor_index, short ticks)
{
    actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
    if (actor->move_freeze_ticks < ticks)
        actor->move_freeze_ticks = ticks;
}
// match: c_ai_direction::clear() with the forward vector by address: folds the const pointer
// global_forward3d (?global_forward3d@@3QBTreal_vector3d@@B) to &global_identity.forward here; the tree declares it non-const.
static __forceinline void ai_dialogue_direction_clear(c_ai_direction *direction)
{
    direction->m_type = NONE;
    direction->m_ai_point.set(global_z_axis3d);
}
static __forceinline void ai_dialogue_action_setup_animation(c_ai_action *action, const c_ai_direction *alignment, long animation_name)
{
    action->m_ai_action = _ai_action_animation;
    action->m_point_valid = false;
    if (alignment)
    {
        action->m_alignment = *alignment;
    }
    else
    {
        ai_dialogue_direction_clear(&action->m_alignment);
    }
    action->m_animation_name = animation_name;
}
static __forceinline void ai_dialogue_actor_look_at(actor_datum *actor, float seconds, const ai_information_packet *information)
{
    if (actor->glance_priority <= _glance_priority_aim)
    {
        actor->glance_timer = ai_dialogue_seconds_to_ticks_round(seconds);
        actor->glance_direction.to_object(information->listener_object_index);
        actor->glance_priority = _glance_priority_aim;
    }
}

// @address 0x53a5b8 ?ai_dialogue_started@@YAXJPAUunit_speech_item@@@Z
void ai_dialogue_started(long unit_index, unit_speech_item *speech)
{
    unit_datum *unit = dialogue_object_get_and_verify_type(unit_index, _object_mask_unit);
    unit_datum *target = 0;
    s_vocalization_record *record = 0;
    actor_datum *actor = 0;
    ai_information_packet *information = &speech->ai;
    if (information->listener_object_index != NONE)
        target = (unit_datum *)object_try_and_get_and_verify_type(information->listener_object_index, -1);
    if (speech->vocalization_record_index != NONE)
        record = datum_get<s_vocalization_record>((s_data_array *)vocalization_record_data, speech->vocalization_record_index);
    if (unit->unit.actor_index != NONE)
        actor = datum_get<actor_datum>(tls_actor_data(), unit->unit.actor_index);

    if (target && actor && information->listener_object_index != unit_index)
    {
        float seconds = 1.5f;
        if (record)
            seconds = ai_dialogue_ticks_to_seconds(record->duration);
        ai_dialogue_actor_look_at(actor, seconds, information);
    }

    ai_dialogue_definitions *definitions;
    if (speech->vocalization_index != NONE && (definitions = ai_dialogue_globals_get()) != 0)
    {
        s_dialogue_vocalization *vocalization = &((s_dialogue_vocalization *)definitions->vocalizations.address)[speech->vocalization_index];
        if (actor && vocalization->speaker_freeze_time > 0.0f)
            ai_dialogue_actor_move_freeze(unit->unit.actor_index, ai_dialogue_seconds_to_ticks_round(vocalization->speaker_freeze_time));
        if (vocalization->listener_freeze_time > 0.0f && target && ((1 << target->object.type) & _object_mask_unit) && target->unit.actor_index != NONE)
            ai_dialogue_actor_move_freeze(target->unit.actor_index, ai_dialogue_seconds_to_ticks_round(vocalization->listener_freeze_time));
        if (actor && !motor_animation_busy(unit_index))
        {
            if (vocalization->animation_impulse >= 0 && vocalization->animation_impulse < k_dialogue_animation_count)
            {
                long actor_index = unit->unit.actor_index;
                bool can_animate = true;
                if (actor_executing_layer(actor_index, _enter_vehicle_behavior) != NONE
                    || actor_executing_layer(actor_index, _vehicle_board_behavior) != NONE
                    || actor_executing_layer(actor_index, _melee_charge_behavior) != NONE
                    || actor_executing_layer(actor_index, _melee_leaping_charge_behavior) != NONE)
                {
                    can_animate = false;
                }
                if (can_animate)
                {
                    switch (vocalization->animation_impulse)
                    {
                    case _dialogue_animation_shakefist:
                    case _dialogue_animation_surprise_front:
                    case _dialogue_animation_surprise_back:
                    case _dialogue_animation_taunt:
                    case _dialogue_animation_brace:
                    case _dialogue_animation_point:
                    case _dialogue_animation_wave:
                        if (target)
                        {
                            ai_dialogue_actor_look_at(actor, 2.0f, information);
                            ai_dialogue_action_setup_animation(&actor->actions, &actor->glance_direction,
                                g_involuntary_vocalization_names[vocalization->animation_impulse]);
                            break;
                        }
                    case _dialogue_animation_cheer:
                    case _dialogue_animation_hold:
                    case _dialogue_animation_advance:
                    case _dialogue_animation_fallback:
                        actor_impulse_submit(actor_index, g_involuntary_vocalization_names[vocalization->animation_impulse], 0, 0);
                        break;
                    }
                }
            }
        }
        if (record && actor && vocalization->speaker_emotion > 0)
            dialogue_emotion(unit->unit.actor_index, vocalization->speaker_emotion, (short)(tls_game_time_globals()->tick_rate + record->duration));
    }

    if (actor && speech->vocalization_index != NONE && speech->vocalization_record_index != NONE && actor->clump_index != NONE)
    {
        character_general_properties *properties = character_definition_general_properties_get(actor->character_definition_index);
        if (properties && (properties->flags & FLAG(_character_general_gravemind_chorus_bit)))
        {
            clump_datum *clump = datum_get<clump_datum>(tls_clump_data(), actor->clump_index);
            clump_actor_iterator iterator;
            clump_actor_iterator_new(&iterator, clump);
            actor_datum *other;
            while ((other = clump_actor_iterator_next(&iterator)) != 0)
            {
                if (other != actor)
                {
                    other->chorus_vocalization_index = speech->vocalization_index;
                    other->chorus_pitch_range_index = speech->deterministic_permutation.pitch_range_index;
                    other->chorus_permutation_index = speech->deterministic_permutation.permutation_index;
                    other->chorus_vocalization_delay_ticks = ai_dialogue_seconds_to_ticks_round(_real_random_range(tls_random_seed(), 0.1f, 0.5f));
                }
            }
        }
    }
}

// @rdata 0x82021784
static const float ai_dialogue_range_maximum = FLT_MAX;
// @rdata 0x820222ec
static const float ai_dialogue_range_one = 1.0f;
// @rdata 0x8202449c
static const float ai_dialogue_range_nine = 9.0f;

static __forceinline real_vector3d *ai_dialogue_range_vector_from_points(const real_point3d *a, const real_point3d *b, real_vector3d *out)
{
    out->i = b->x - a->x;
    out->j = b->y - a->y;
    out->k = b->z - a->z;
    return out;
}
static __forceinline bool ai_dialogue_actor_get_range(long actor_index, float *range)
{
    bool result = false;
    *range = ai_dialogue_range_maximum;
    character_weapon_properties *properties = actor_weapon_properties_get(actor_index);
    if (properties) {
        *range = properties->maximum_firing_range;
        result = true;
    }
    return result;
}
static __forceinline float ai_dialogue_range_back_dot(const real_vector3d *facing, const real_vector3d *delta)
{
    float x = delta->i;
    return (facing->j * delta->j + facing->k * delta->k) + facing->i * x;
}
// @address 0x5393d0 pattern_match_spatial
extern "C" bool pattern_match_spatial(long object_index1, long object_index2, short spatial_relation)
{
    bool result = false;
    unit_datum *object = (unit_datum *)dialogue_object_get_and_verify_type(object_index1, _object_mask_all);
    real_point3d origin, target;
    object_get_origin(object_index1, &origin);
    object_get_origin(object_index2, &target);
    real_vector3d delta;
    ai_dialogue_range_vector_from_points(&origin, &target, &delta);
    float distance_squared = (delta.j * delta.j + delta.k * delta.k) + delta.i * delta.i;
    switch (spatial_relation) {
    case _pattern_spatial_extremely_near:
        result = distance_squared <= ai_dialogue_range_one;
        break;
    case _pattern_spatial_near:
        result = distance_squared <= 6.25f;
        break;
    case _pattern_spatial_medium:
        result = distance_squared <= 64.0f && distance_squared > 6.25f;
        break;
    case _pattern_spatial_far:
        result = distance_squared > 64.0f;
        break;
    case _pattern_spatial_extremely_far:
        result = distance_squared > 225.0f;
        break;
    case _pattern_spatial_in_front_of:
        if (distance_squared < ai_dialogue_range_nine) {
            real_vector3d facing_delta;
            ai_dialogue_range_vector_from_points(&origin, &target, &facing_delta);
            const real_vector3d *facing = &object->object.forward;
            float x = facing_delta.i;
            float facing_i = facing->i;
            float facing_j = facing->j;
            float facing_k = facing->k;
            float delta_j = facing_delta.j;
            float delta_k = facing_delta.k;
            float partial_dot = facing_j * delta_j + facing_k * delta_k;
            result = partial_dot + facing_i * x > 0.0f;
        }
        break;
    case _pattern_spatial_behind:
        if (distance_squared < ai_dialogue_range_nine)
            result = ai_dialogue_range_back_dot(&object->object.forward, &delta) < 0.0f;
        break;
    case _pattern_spatial_above:
        if (delta.k > ai_dialogue_range_one)
            result = (float)atan2(delta.k, sqrtf(distance_squared)) > 0.19198622f;
        break;
    case _pattern_spatial_below:
        if (delta.k < -1.0f)
            result = (float)atan2(delta.k, sqrtf(distance_squared)) < -0.19198622f;
        break;
    case _pattern_spatial_few:
        if (((1 << object->object.type) & _object_mask_unit) && object->unit.actor_index != -1) {
            long clump_index = pattern_actor_get(object->unit.actor_index)->clump_index;
            if (clump_index != -1 && datum_get<clump_datum>(tls_clump_data(), clump_index)->num_members <= 3)
                result = true;
        }
        break;
    case _pattern_spatial_in_combat_range:
        if (((1 << object->object.type) & _object_mask_unit) && object->unit.actor_index != -1) {
            float range;
            if (ai_dialogue_actor_get_range(object->unit.actor_index, &range))
                result = distance_squared <= range * range;
        }
        break;
    }
    return result;
}


static __forceinline bool dialogue_flags_test(unsigned long flags, long bit) { return (flags & (1UL << bit)) != 0; }
static __forceinline long ai_dialogue_unit_get_dialogue_variant(long unit_index)
{
    long variant = 0;
    unit_datum *unit = (unit_datum *)dialogue_object_get_and_verify_type(unit_index, _object_mask_unit);
    long dialogue_index = pattern_unit_get_dialogue(unit);
    if (dialogue_index != NONE)
        variant = ((s_dialogue_definition *)dialogue_tag_get('udlg', dialogue_index))->designator;
    return variant;
}
static __forceinline bool ai_dialogue_biped_is_stunned(long biped_index)
{
    bool stunned = false;
    unit_datum *biped = (unit_datum *)dialogue_object_get_and_verify_type(biped_index, _object_mask_biped);
    if (biped->object.type == _object_type_biped)
        stunned = ((biped_datum *)biped)->biped.stun_ticks > 0;
    return stunned;
}
static __forceinline void ai_dialogue_unreachable() {}
static __forceinline float ai_dialogue_danger_level(short level)
{
    float result = 0.0f;
    s_game_globals *game_globals = dialogue_scenario_get_game_globals();
    if (game_globals && game_globals->ai_globals.count() > 0)
    {
        s_ai_globals_definition *ai_globals = (s_ai_globals_definition *)game_globals->ai_globals.address;
        switch (level)
        {
        case _danger_none:
            break;
        case _danger_broadly_facing:
            result = ai_globals->danger_broadly_facing;
            break;
        case _danger_shooting_near:
            result = ai_globals->danger_shooting_near;
            break;
        case _danger_shooting_at:
            result = ai_globals->danger_shooting_at;
            break;
        case _danger_extremely_close:
            result = ai_globals->danger_extremely_close;
            break;
        case _danger_shield_damage:
            result = ai_globals->danger_shield_damage;
            break;
        case _danger_shield_extended_damage:
            result = ai_globals->danger_shield_extended_damage;
            break;
        case _danger_body_damage:
            result = ai_globals->danger_body_damage;
            break;
        case _danger_body_extended_damage:
            result = ai_globals->danger_body_extended_damage;
            break;
        default:
            ai_dialogue_unreachable();
        }
    }
    return result;
}
static __forceinline short ai_dialogue_actor_get_attitude(long actor_index)
{
    short attitude = _style_attitude_normal;
    style_definition *style = actor_get_task_style(actor_index);
    if (style)
        attitude = style->attitude;
    return attitude;
}
static __forceinline s_dialogue_character_voice *ai_dialogue_character_voice_get(long character_index)
{
    s_dialogue_character_voice *result = 0;
    while (character_index != NONE)
    {
        character_definition *definition = (character_definition *)dialogue_tag_get('char', character_index);
        if (definition->vocalization.count > 0)
        {
            result = (s_dialogue_character_voice *)definition->vocalization.address;
            break;
        }
        character_index = definition->parent_reference.index;
    }
    return result;
}
static __forceinline bool ai_dialogue_prop_is_acknowledged(long prop_index)
{
    prop_ref_datum *prop_ref = datum_get<prop_ref_datum>(tls_prop_ref_data(), prop_index);
    return prop_ref->status >= _prop_status_acknowledged && prop_ref->status <= _prop_status_becoming_orphaned;
}
static __forceinline long ai_dialogue_prop_ref_get_object(long prop_index)
{
    prop_ref_datum *prop_ref = datum_get<prop_ref_datum>(tls_prop_ref_data(), prop_index);
    return datum_get<prop_datum>(tls_ai_prop_data(), prop_ref->prop_index)->object_index;
}
static __forceinline bool ai_dialogue_actor_type_is_ally(actor_datum *actor)
{
    return ((1 << actor->type) & (FLAG(_actor_combat_form) | FLAG(_actor_infection_form) | FLAG(_actor_carrier_form) |
            FLAG(_actor_juggernaut) | FLAG(_actor_pureform_stealth) | FLAG(_actor_pureform_tank) |
            FLAG(_actor_pureform_ranged))) != 0;
}
// @address 0x53b2f8 ?dialogue_unit_can_vocalize@@YAFPAUai_dialogue_definitions@@PAVc_dialogue_event@@PAUvocalization_pattern@@JPAJPAM@Z
short dialogue_unit_can_vocalize(ai_dialogue_definitions *dialogue_globals, c_dialogue_event *event, vocalization_pattern *pattern,
    long unit_index, long *sound_definition_index_reference, float *vocalization_factor_reference)
{
    bool valid = true;
    unit_datum *unit = (unit_datum *)dialogue_object_get_and_verify_type(unit_index, _object_mask_unit);
    float factor = 1.0f;
    actor_datum *actor = 0;
    short vocalization_index = pattern->vocalization_index;
    long sound_index;
    if (vocalization_index < 0 || vocalization_index >= dialogue_globals->vocalizations.s_tag_block::count)
    {
        vocalization_index = NONE;
        valid = false;
    }
    else
    {
        s_dialogue_vocalization *vocalization = &((s_dialogue_vocalization *)dialogue_globals->vocalizations.address)[vocalization_index];
        long game_time = game_time_get();
        long *team_state = (long *)team_dialogue_state_get((short)unit->unit.team_index);
        if (unit->unit.actor_index != NONE)
            actor = datum_get<actor_datum>(tls_actor_data(), unit->unit.actor_index);
        if (valid && actor)
            valid = actor_can_vocalize(unit->unit.actor_index, event, vocalization);
        if (dialogue_flags_test(unit->unit.unit_flags, _unit_active_camouflaged_bit))
            valid = false;
        if (unit->object.type == _object_type_biped && ai_dialogue_biped_is_stunned(unit_index))
            valid = false;
        if (unit->object.parent_object_index != NONE)
        {
            short seat_index = unit->unit.parent_seat_index;
            if (seat_index != NONE)
            {
                unit_datum *vehicle = dialogue_object_get_and_verify_type(unit->object.parent_object_index, _object_mask_unit);
                unit_definition *definition = (unit_definition *)dialogue_tag_get('unit', vehicle->object.definition_index);
                if (seat_index >= 0 && seat_index < definition->seats.count())
                {
                    unit_seat *seat = &((unit_seat *)definition->seats.address)[seat_index];
                    if (dialogue_flags_test(seat->flags, _unit_seat_is_invisible_bit) || dialogue_flags_test(seat->flags, _unit_seat_is_invisible_under_major_damage_bit))
                        valid = false;
                }
            }
        }
        if (valid && event->record_im_responding_to_index != NONE)
        {
            s_vocalization_record *record = datum_get<s_vocalization_record>((s_data_array *)vocalization_record_data, event->record_im_responding_to_index);
            if (ai_dialogue_unit_get_dialogue_variant(unit_index) == record->variant_designator)
                valid = false;
        }
        if (valid)
        {
            if (actor)
            {
                long conditions = behavior_build_condition_flags(unit->unit.actor_index);
                if (((pattern->condition_flags | k_behavior_any_condition) & conditions) != conditions)
                {
                    vocalization_index = NONE;
                    valid = false;
                }
                else if (actor->first_command_script_index != NONE)
                {
                    valid = datum_get<command_script_datum>(tls_command_script_data(), actor->first_command_script_index)->enable_dialogue;
                }
            }
            if (valid && (pattern->flags & FLAG(_pattern_speaker_is_infantry_bit)) != 0 && unit->object.parent_object_index != NONE)
                valid = false;
            if (valid && actor && (pattern->flags & FLAG(_pattern_subject_visible_bit)) != 0 && unit_index != event->subject_unit_index)
            {
                bool acknowledged = false;
                if (event->subject_unit_index != NONE)
                {
                    long prop_index = prop_ref_get_acknowledged_by_object_index(unit->unit.actor_index, event->subject_unit_index);
                    if (prop_index != NONE)
                        acknowledged = ai_dialogue_prop_is_acknowledged(prop_index);
                }
                if (!acknowledged)
                {
                    vocalization_index = NONE;
                    valid = false;
                }
            }
            if (valid && actor && (pattern->flags & FLAG(_pattern_cause_visible_bit)) != 0 && unit_index != event->cause_unit_index)
            {
                bool acknowledged = false;
                if (event->cause_object_index != NONE)
                {
                    long prop_index = prop_ref_get_acknowledged_by_object_index(unit->unit.actor_index, event->cause_object_index);
                    if (prop_index != NONE)
                        acknowledged = ai_dialogue_prop_is_acknowledged(prop_index);
                }
                if (!acknowledged)
                {
                    vocalization_index = NONE;
                    valid = false;
                }
            }
            if (valid)
            {
                bool grouped = false;
                bool group_required = (pattern->flags & FLAG(_pattern_friends_present_bit)) != 0;
                if (game_is_campaign() && !game_team_is_enemy((e_game_team)unit->unit.team_index, _campaign_team_player))
                {
                    grouped = true;
                }
                else if (actor && actor->clump_index != NONE)
                {
                    clump_datum *clump = datum_get<clump_datum>(tls_clump_data(), actor->clump_index);
                    if (clump->num_members > 1)
                        grouped = true;
                }
                if (group_required && !grouped)
                {
                    vocalization_index = NONE;
                    valid = false;
                }
                else if (!group_required && grouped)
                {
                    factor *= 0.6f;
                }
            }
            if (valid && actor && (pattern->flags & FLAG(_pattern_subject_is_target_bit)) != 0)
            {
                bool targeted = false;
                if (event->subject_unit_index != NONE && actor->target_prop_index != NONE)
                    targeted = ai_dialogue_prop_ref_get_object(actor->target_prop_index) == event->subject_unit_index;
                if (!targeted)
                {
                    vocalization_index = NONE;
                    valid = false;
                }
                else
                {
                    factor *= 1.1f;
                }
            }
            if (valid && actor && (pattern->flags & FLAG(_pattern_cause_is_target_bit)) != 0)
            {
                bool targeted = false;
                if (event->cause_unit_index != NONE && actor->target_prop_index != NONE)
                    targeted = ai_dialogue_prop_ref_get_object(actor->target_prop_index) == event->cause_unit_index;
                if (!targeted)
                {
                    vocalization_index = NONE;
                    valid = false;
                }
                else
                {
                    factor *= 1.1f;
                }
            }
            if (valid && (pattern->flags & FLAG(_pattern_cause_is_player_or_speaker_is_player_ally_bit)) != 0)
            {
                if (!(event->cause_unit && event->cause_unit->unit.player_index != NONE)
                    && !(game_is_campaign() && !game_team_is_enemy((e_game_team)unit->unit.team_index, _campaign_team_player)))
                    valid = false;
            }
            if (valid && (pattern->flags & FLAG(_pattern_cause_is_infantry_bit)) != 0 && event->cause_unit)
                valid = event->cause_unit->object.parent_object_index == NONE;
            if (valid && (pattern->flags & FLAG(_pattern_subject_is_infantry_bit)) != 0 && event->subject_unit)
                valid = event->subject_unit->object.parent_object_index == NONE;
            if (valid && actor && pattern->speaker_behavior != _speaker_behavior_any)
            {
                valid = false;
                switch (pattern->speaker_behavior)
                {
                case _speaker_behavior_combat:
                    valid = (actor_executing_layer(unit->unit.actor_index, _combat_behavior) != NONE);
                    break;
                case _speaker_behavior_engage:
                    valid = (actor_executing_layer(unit->unit.actor_index, _engage_behavior) != NONE) && !actor->suppress_combat;
                    break;
                case _speaker_behavior_search:
                    valid = (actor_executing_layer(unit->unit.actor_index, _search_behavior) != NONE) || (actor_executing_layer(unit->unit.actor_index, _presearch_behavior) != NONE);
                    break;
                case _speaker_behavior_cover:
                    valid = (actor_executing_layer(unit->unit.actor_index, _self_preservation_behavior) != NONE);
                    break;
                case _speaker_behavior_retreat:
                    valid = (actor_executing_layer(unit->unit.actor_index, _retreat_behavior) != NONE) || (actor_executing_layer(unit->unit.actor_index, _flee_behavior) != NONE);
                    break;
                case _speaker_behavior_follow:
                    if (actor->squad_index != NONE)
                    {
                        s_task *task = squad_get_task(datum_get<squad_datum>(squad_data, actor->squad_index));
                        valid = task && task->follow_type == _task_follow_player;
                    }
                    break;
                case _speaker_behavior_shoot:
                    if ((actor_executing_layer(unit->unit.actor_index, _engage_behavior) != NONE) && !actor->suppress_combat
                        && (unsigned int)(actor->fire_state - 2) <= 1)
                        valid = true;
                    break;
                case _speaker_behavior_clump_idle:
                    if (actor->clump_index != NONE)
                        valid = datum_get<clump_datum>(tls_clump_data(), actor->clump_index)->behavior_current_state == _group_state_idle;
                    break;
                case _speaker_behavior_clump_combat:
                    if (actor->clump_index != NONE)
                        valid = datum_get<clump_datum>(tls_clump_data(), actor->clump_index)->behavior_current_state >= _group_state_searching;
                    break;
                case _speaker_behavior_fought_brutes:
                    if (actor->clump_index != NONE)
                        valid = ((short)datum_get<clump_datum>(tls_clump_data(), actor->clump_index)->fought_flags & FLAG(_clump_fought_brutes)) != 0;
                    break;
                case _speaker_behavior_fought_flood:
                    if (actor->clump_index != NONE)
                        valid = ((short)datum_get<clump_datum>(tls_clump_data(), actor->clump_index)->fought_flags & FLAG(_clump_fought_flood)) != 0;
                    break;
                default:
                    valid = true;
                    break;
                }
            }
            if (valid && (pattern->flags & FLAG(_pattern_cause_is_primary_player_ally_bit)) != 0)
            {
                valid = false;
                if (game_is_campaign() && event->cause_unit && event->cause_unit->unit.player_index != NONE)
                {
                    if (unit->unit.team_index == _campaign_team_player)
                    {
                        valid = true;
                    }
                    else if (!game_team_is_enemy((e_game_team)unit->unit.team_index, _campaign_team_player))
                    {
                        long character = player_get_character_type(event->cause_unit->unit.player_index);
                        switch (unit->unit.team_index)
                        {
                        case _campaign_team_human:
                            valid = character == _player_character_type_masterchief;
                            break;
                        case _campaign_team_covenant:
                        case _campaign_team_prophet:
                            valid = character == _player_character_type_dervish || character == _player_character_type_elite_coop;
                            break;
                        default:
                            valid = false;
                            break;
                        }
                    }
                }
            }
            if (valid && pattern->danger_level > _danger_none)
            {
                if (actor->perceived_danger < ai_dialogue_danger_level(pattern->danger_level))
                {
                    vocalization_index = NONE;
                    valid = false;
                }
            }
            if (valid)
            {
                if (actor)
                {
                    short attitude = ai_dialogue_actor_get_attitude(unit->unit.actor_index);
                    if (pattern->attitude != attitude)
                    {
                        if (pattern->attitude == _style_attitude_normal)
                        {
                            factor *= 0.6f;
                        }
                        else
                        {
                            vocalization_index = NONE;
                            valid = false;
                        }
                    }
                }
                else if (pattern->attitude != _style_attitude_normal)
                {
                    vocalization_index = NONE;
                    valid = false;
                }
            }
            if (actor && actor->combat_status > vocalization->max_combat_status)
            {
                vocalization_index = NONE;
                valid = false;
            }
            if (valid && pattern->speaker_subject_spatial_relation != _pattern_spatial_none)
            {
                if (event->subject_unit_index != NONE)
                {
                    valid = pattern_match_spatial(unit_index, event->subject_unit_index, pattern->speaker_subject_spatial_relation);
                    if (valid)
                        factor *= 1.5f;
                }
                else
                {
                    valid = false;
                }
            }
            if (valid && pattern->speaker_cause_spatial_relation != _pattern_spatial_none)
            {
                if (event->cause_object_index != NONE)
                {
                    valid = pattern_match_spatial(unit_index, event->cause_object_index, pattern->speaker_cause_spatial_relation);
                    if (valid)
                        factor *= 1.5f;
                }
                else
                {
                    valid = false;
                }
            }
            if (valid)
                valid = pattern_match_object_type(pattern->speaker_object_type, unit_index, 0);
            if (valid)
                factor *= ai_dialogue_queue_unit_vocalization_weight(unit_index, vocalization_index);
        }
        if (valid)
        {
            if (unit->unit.player_index != NONE)
            {
                vocalization_index = NONE;
                valid = false;
            }
            else
            {
                bool player_involved = false;
                bool ally_involved = false;
                float danger = 0.0f;
                if ((event->subject_unit && event->subject_unit->unit.player_index != NONE)
                    || (event->cause_unit && event->cause_unit->unit.player_index != NONE))
                {
                    player_involved = true;
                }
                else if ((event->subject_actor && ai_dialogue_actor_type_is_ally(event->subject_actor))
                    || (event->cause_actor && ai_dialogue_actor_type_is_ally(event->cause_actor)))
                {
                    ally_involved = true;
                }
                if (actor)
                {
                    s_dialogue_character_voice *voice = ai_dialogue_character_voice_get(actor->character_definition_index);
                    if (voice)
                        danger = voice->fraction;
                }
                float best_factor = 0.0f;
                long best_sound_index = NONE;
                long best_vocalization_index = NONE;
                valid = false;
                while (vocalization_index != NONE && vocalization)
                {
                    float skip_fraction;
                    if (player_involved)
                        skip_fraction = vocalization->player_skip_fraction;
                    else if (ally_involved)
                        skip_fraction = vocalization->flood_skip_fraction;
                    else
                        skip_fraction = vocalization->skip_fraction;
                    bool skip = false;
                    if (vocalization->priority < _dialogue_priority_react && danger > 0.0f)
                        skip_fraction = 1.0f - (1.0f - skip_fraction) * (1.0f - danger);
                    if (_real_random_range(tls_random_seed(), 0.0f, 1.0f) < skip_fraction)
                        skip = true;
                    sound_index = NONE;
                    if (!skip && unit_can_vocalize(unit_index, vocalization_index, &sound_index)
                        && team_state[vocalization_index] <= game_time)
                    {
                        if (danger > 0.0f)
                            factor = (1.0f - danger) * factor;
                        best_factor = factor;
                        best_sound_index = sound_index;
                        best_vocalization_index = vocalization_index;
                        valid = true;
                        break;
                    }
                    factor *= ai_dialogue_vocalization_fallback_scale;
                    vocalization_index = vocalization->parent_index;
                    if (vocalization_index != NONE)
                        vocalization = &((s_dialogue_vocalization *)dialogue_globals->vocalizations.address)[vocalization_index];
                }
                if (valid)
                {
                    factor = best_factor;
                    sound_index = best_sound_index;
                    vocalization_index = (short)best_vocalization_index;
                }
            }
        }
    }
    if (!valid)
    {
        *vocalization_factor_reference = 0.0f;
        *sound_definition_index_reference = NONE;
    }
    else
    {
        *vocalization_factor_reference = factor;
        *sound_definition_index_reference = sound_index;
    }
    return vocalization_index;
}


// @address 0x53a0b8 ?dialogue_reply_event@@YA_NJJJPAVc_dialogue_option@@PAJ@Z
bool dialogue_reply_event(long speaker_unit_index, long listener_object_index, long original_record_index, c_dialogue_option *, long *)
{
    ai_dialogue_definitions *definitions = dialogue_globals_get_inline();
    s_data_array *record_data = (s_data_array *)vocalization_record_data;
    s_vocalization_record *record = datum_get<s_vocalization_record>(record_data, original_record_index);
    void *object = object_try_and_get_and_verify_type(listener_object_index, -1);
    short vocalization_index = record->vocalization_index;
    short option_count = 0;
    c_dialogue_option options[100];
    bool result = false;
    while (vocalization_index != NONE)
    {
        s_dialogue_vocalization *chain = &((s_dialogue_vocalization *)definitions->vocalizations.address)[vocalization_index];
        if (chain->responses_count > 0)
        {
            c_dialogue_event event(-1, speaker_unit_index, listener_object_index, original_record_index, -1, 0);
            for (short i = 0; i < chain->responses_count; i++)
            {
                if (option_count >= 100)
                    break;
                s_dialogue_reply_option *reply = &chain->responses[i];
                s_reply_vocalization_pattern pattern;
                unsigned short entry_vocalization = reply->vocalization_index;
                if (entry_vocalization != 0xFFFF)
                {
                    pattern.dialogue_type = -1;
                    pattern.vocalization_index = entry_vocalization;
                    pattern.speaker_type = _speaker_type_subject;
                    pattern.hostility = _dialogue_hostility_none;
                    pattern.vocalization_name = reply->vocalization_name;
                    pattern.flags = 0;
                    pattern.cause_actor_type = 0;
                    pattern.cause_type = 0;
                    pattern.cause_ai_type_name = 0;
                    pattern.speaker_behavior = _speaker_behavior_any;
                    pattern.danger_level = -1;
                    pattern.attitude = _style_attitude_normal;
                    pattern.speaker_object_type = 0;
                    pattern.padding1a = 0;
                    pattern.speaker_subject_spatial_relation = _pattern_spatial_none;
                    pattern.speaker_cause_spatial_relation = _pattern_spatial_none;
                    pattern.condition_flags = k_behavior_always;
                    pattern.spatial_relation = _pattern_spatial_none;
                    pattern.damage_type = _damage_category_none;
                    pattern.subject_actor_type = 0;
                    pattern.subject_type = 0;
                    pattern.subject_ai_type_name = 0;
                    switch (reply->response_type)
                    {
                    case _response_type_friend:
                        pattern.speaker_type = _speaker_type_friend;
                        break;
                    case _response_type_enemy:
                        pattern.speaker_type = _speaker_type_enemy;
                        pattern.speaker_subject_spatial_relation = _pattern_spatial_near;
                        break;
                    case _response_type_listener:
                        pattern.speaker_type = _speaker_type_cause;
                        break;
                    case _response_type_joint:
                        pattern.speaker_type = _speaker_type_joint;
                        break;
                    case _response_type_peer:
                        pattern.speaker_type = _speaker_type_peer;
                        break;
                    case _response_type_leader:
                        pattern.speaker_type = _speaker_type_leader;
                        break;
                    case _response_type_friend_infantry:
                        pattern.flags = FLAG(_pattern_speaker_is_infantry_bit);
                        pattern.speaker_type = _speaker_type_friend;
                        break;
                    default:
                        break;
                    }
                    pattern.listener_type = _dialogue_listener_unit;
                    ai_dialogue_event_evaluate_pattern(definitions, &event, (vocalization_pattern *)&pattern, options, 100, &option_count);
                }
                else if ((reply->flags & FLAG(_response_trigger_bit)) != 0)
                {
                    unsigned short vocalization = reply->dialogue_index;
                    if (vocalization != 0xFFFF && object != 0
                        && (((1 << ((unit_datum *)object )->object.type) & _object_mask_unit) != 0))
                    {
                        c_dialogue_event reply_event((short)vocalization, listener_object_index, speaker_unit_index, original_record_index, -1, 0);
                        ai_dialogue_event_internal(definitions, &reply_event, options, 100, &option_count);
                    }
                }
            }
        }
        if (option_count > 0)
            break;
        vocalization_index = chain->parent_index;
    }
    short chosen = dialogue_choose_option(options, option_count);
    if (chosen != -1)
    {
        __int64 time = tls_game_time_globals()->tick_rate;
        long param = (long)((float)(double)time * 0.2f + 0.5f) + record->duration + record->start_time;
        long queue_index;
        if (dialogue_speak(definitions, param, &options[chosen], &queue_index))
            result = true;
    }
    return result;
}

static __forceinline long ai_dialogue_player_get_vehicle(long unit_index)
{
    s_object_header *headers = (s_object_header *)tls_object_header_data()->data;
    long result;
    const long &index = unit_index & 0xffff;
    long parent = ((unit_datum *)(*datum_get<s_object_header>(headers, index)).datum )->object.parent_object_index;
    if (parent == NONE)
    {
        result = NONE;
    }
    else
    {
        do
        {
            unit_datum *object = (unit_datum *)datum_get<s_object_header>(headers, parent)->datum;
            if ((_rotl(object->object.flags, 32 - _object_created_with_parent_bit) & 1) == 0)
                break;
            parent = object->object.parent_object_index;
        } while (parent != NONE);
        result = parent;
    }
    return result;
}


static __forceinline void ai_dialogue_player_get_aiming_vector(long unit_index, real_vector3d *vector)
{
    *vector = ((unit_datum *)((s_object_header *)object_header_data->data)[(unsigned short)unit_index].datum )->unit.aiming_vector;
}

static __forceinline long ai_dialogue_player_vehicle_index(const actor_datum *actor)
{
    const long &index = +actor->root_vehicle_index;
    return index;
}

// @address 0x53c2a0 ?dialogue_player_weighting@@YAMJ@Z
float dialogue_player_weighting(long unit_index)
{
    float weight = 0.0f;
    unit_datum *unit = dialogue_object_get_and_verify_type(unit_index, _object_mask_unit);
    actor_datum *actor = 0;
    bool cached = false;
    if (unit->unit.actor_index != NONE)
    {
        actor = datum_get<actor_datum>(tls_actor_data(), unit->unit.actor_index);
        if (actor->player_weighting_valid)
        {
            weight = actor->player_weighting;
            cached = true;
        }
    }
    if (!cached && actor)
    {
        float maximum_weight = 0.0f;
        bool found_player = false;
        c_data_iterator<player_datum> players;
        for (players.begin(player_data); players.next();)
        {
            player_datum *player = players.get_datum();
            if (player->unit_index != NONE)
            {
                long vehicle_index = ai_dialogue_player_get_vehicle(player->unit_index);
                weight = 0.0f;
                found_player = true;
                real_point3d player_position;
                object_get_origin(player->unit_index, &player_position);
                float distance_squared = distance_squared3d(&actor->position.body_position, &player_position);
                if (vehicle_index != NONE && vehicle_index == ai_dialogue_player_vehicle_index(actor))
                {
                    weight = _real_random_range(tls_random_seed(), 0.98f, 1.0f);
                }
                else if (distance_squared > 20.0f * 20.0f)
                {
                    weight = 0.0f;
                }
                else
                {
                    real_vector3d aiming_vector;
                    real_vector3d direction;
                    ai_dialogue_player_get_aiming_vector(player->unit_index, &aiming_vector);
                    direction.i = actor->position.body_position.x - player_position.x;
                    direction.j = actor->position.body_position.y - player_position.y;
                    direction.k = actor->position.body_position.z - player_position.z;
                    if (normalize3d(&direction) > 0.0f)
                    {
                        weight = 1.0f - distance_squared / (20.0f * 20.0f);
                        float dot = dot_product3d(&aiming_vector, &direction);
                        if (dot < 0.0f)
                            weight = (PIN(dot + 1.0f, 0.0f, 1.0f) + 1.0f) * weight * 0.5f;
                        long prop_ref_index = prop_ref_get_by_object_index(unit->unit.actor_index, player->unit_index, false, _clump_importance_ignore);
                        if (prop_ref_index != NONE)
                        {
                            prop_ref_datum *prop_ref = datum_get<prop_ref_datum>(tls_prop_ref_data(), prop_ref_index);
                            if (prop_ref->line_of_sight < _ai_line_of_sight_occluded)
                                weight *= 0.5f;
                        }
                    }
                    weight = 0.7f + 0.3f * weight;
                }
            }
            if (weight > maximum_weight)
                maximum_weight = weight;
        }
        if (!found_player)
            maximum_weight = 1.0f;
        actor->player_weighting = maximum_weight;
        actor->player_weighting_valid = true;
        weight = maximum_weight;
    }
    return weight;
}


// @address 0x53ac08 ai_dialogue_notify
extern "C" void ai_dialogue_notify(long unit_index, short vocalization_index, long record_index, ai_information_packet *information)
{
    ai_information_data data = {0};
    short clump_count = 1;
    unit_datum *unit = dialogue_object_get_and_verify_type(unit_index, _object_mask_unit);
    ai_dialogue_definitions *definitions = dialogue_globals_get_inline();
    s_dialogue_vocalization *vocalization = 0;
    if (vocalization_index != NONE && definitions)
        vocalization = &((s_dialogue_vocalization *)definitions->vocalizations.address)[vocalization_index];
    if (record_index != NONE)
    {
        s_vocalization_record *record = datum_get<s_vocalization_record>((s_data_array *)vocalization_record_data, record_index);
        bool *notified = &record->notified;
        *notified = true;
        dialogue_reply_event(unit_index, record->ai_packet.listener_object_index, record_index, 0, 0);
    }
    data.information_type = _ai_information_none;
    if (information->information_data.information_type == _ai_information_none)
    {
        if (vocalization)
        {
            switch (vocalization->perception_type)
            {
            case _dialogue_perception_type_speaker:
                data.information_type = _ai_information_target_knowledge;
                data.target_knowledge.object_index = unit_index;
                clump_count = 2;
                break;
            case _dialogue_perception_type_listener:
                if (information->listener_object_index != NONE)
                {
                    bool enemy = true;
                    unit_datum *target = (unit_datum *)object_try_and_get_and_verify_type(information->listener_object_index, -1);
                    if (target)
                    {
                        if (((1 << target->object.type) & _object_mask_unit) && target->unit.actor_index != NONE &&
                            !game_team_is_enemy((e_game_team)unit->unit.team_index, (e_game_team)target->unit.team_index))
                            enemy = false;
                        if (enemy)
                        {
                            data.information_type = _ai_information_target_knowledge;
                            data.target_knowledge.object_index = information->listener_object_index;
                        }
                    }
                }
                break;
            }
        }
    }
    else
    {
        data = information->information_data;
    }
    if (data.information_type != _ai_information_none)
    {
        ai_sound_data sound;
        sound.type = _sound_type_speech;
        sound.volume = _ai_sound_volume_medium;
        sound.comm = data;
        handle_sound(unit->unit.actor_index, unit_index, clump_count, true, &sound);
    }
    if (information->listener_object_index != NONE && information->listener_object_index != unit_index)
    {
        unit_datum *target = (unit_datum *)object_try_and_get_and_verify_type(information->listener_object_index, -1);
        if (target && ((1 << target->object.type) & _object_mask_unit))
        {
            if (target->unit.actor_index != NONE)
            {
                actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), target->unit.actor_index);
                s_vocalization_record *record = 0;
                float seconds = 1.5f;
                if (record_index != NONE)
                    record = datum_get<s_vocalization_record>((s_data_array *)vocalization_record_data, record_index);
                if (record)
                    seconds = ai_dialogue_ticks_to_seconds(record->duration) + 1.0f;
                if (actor->glance_priority <= _glance_priority_aim)
                {
                    actor->glance_timer = ai_dialogue_seconds_to_ticks_round(seconds);
                    actor->glance_direction.to_object(unit_index);
                    actor->glance_priority = _glance_priority_aim;
                }
                if (vocalization && record && vocalization->listener_emotion > 0)
                    dialogue_emotion(target->unit.actor_index, vocalization->listener_emotion,
                        (short)(tls_game_time_globals()->tick_rate + record->duration));
            }
        }
    }
}

extern "C" {
t_restricted_allocation_manager<k_game_state_update_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_team_dialogue_state_allocator> g_team_dialogue_state_layout;
t_restricted_allocation_manager<k_game_state_update_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_vocalization_record_allocator> g_ai_dialogue_records_allocator;
}
