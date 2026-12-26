// ailibxbox/ai_dialogue_queue.obj: from the records 0xd2ff0 0x5233b0 0x523550 0x5238d8 0x523a68 0x523ce8 0x523d68 0x523dd8 0x524070 0x524288 0x524338 0x524418
// @compiler xdk6130
// @flags /TP /O2 /Oc
#if !defined(_XBOX) || defined(__clang__)
#include "networking/simulation_campaign_state.h"
#endif
#include "ai/ai_dialogue_queue_data.h"
#include "ai/unit_dialogue_types.h"
#include "ai/ai_dialogue_globals.h"
#include "memory/tls_globals.h"
#include "memory/data_types.h"
#include "objects/object_header.h"
#include "tag_files/tag_groups.h"
#include "tag_files/tag_types.h"
#include "game/game_types.h"
#include "units/unit_types.h"
#include "ai/actor_globals.h"
#include "ai/ai_information_data.h"
#include "ai/ai_globals_definition.h"
#include "game/game_globals.h"
#include <stdlib.h>
#include <string.h>
#include "objects/object_reference_types.h"
#include "game/game_time_types.h"
#include "objects/object_datum.h"
#include "objects/objects.h"
#include "ai/ai_dialogue.h"
#include "ai/ai_dialogue_queue.h"
#include "sound/game_sound_deterministic.h"
#include "sound/game_sound_deterministic_permutation.h"
#include "units/unit_dialogue.h"
#include "memory/data.h"
#include "game/game_allegiance.h"
#include "scenario/scenario.h"
#include "ai/ai_information_packet.h"
#include "ai/team_dialogue_state.h"
#include "ai/actor_datum.h"
#include "ai/clump_datum.h"
#include "ai/ai_math_constants.h"
#include "ai/dialogue_event.h"
#include "ai/dialogue_event_types.h"
#include "units/dialogue_definitions.h"
#include "ai/ai_dialogue_definitions.h"
// @address 0x53d220 ?ai_dialogue_queue_unit_vocalization_weight@@YAMJF@Z
// @address 0x53e288 ?ai_dialogue_queue_handle_object_deleted@@YAXJ@Z
struct ai_dialogue_definitions;
struct team_dialogue_state;
struct s_data_array;

#include "units/unit_dialogue_internals.h"

struct s_priority_definition;
struct s_game_globals;
namespace {

static __forceinline s_vocalization_record *vocalization_record_get(long index)
{
    s_data_array *data = (s_data_array *)vocalization_record_data;
    return datum_get<s_vocalization_record>(data, index);
}
static __forceinline unit_datum *dialogue_unit_get(long index)
{
    return (unit_datum *)object_get_and_verify_type(index, NONE);
}
static __forceinline s_unit_speech *unit_dialogue_state_get(unit_datum *unit)
{
    return (s_unit_speech *)object_header_block_get(unit, &unit->unit.speech_storage);
}
static __forceinline void vocalization_record_delete(long index)
{
    s_vocalization_record *record = vocalization_record_get(index);
    if (record->speaker_unit_index != -1) {
        unit_datum *unit = dialogue_unit_get(record->speaker_unit_index);
        s_unit_speech *dialogue = unit_dialogue_state_get(unit);
        if (dialogue->current.vocalization_record_index == index)
            dialogue->current.vocalization_record_index = -1;
    }
    ::datum_delete((s_data_array *)vocalization_record_data, index);
}
}
void multi_deletion_remove_marked(team_dialogue_state *dialogue_state)
{
    long *link = &dialogue_state->first_record_index;
    long next;
    while (*link != -1) {
        s_vocalization_record *record = vocalization_record_get(*link);
        if (record->remove) {
            next = record->next_record_index;
            vocalization_record_delete(*link);
            *link = next;
            dialogue_state->queued_records--;
        } else {
            link = &record->next_record_index;
        }
    }
}
static __forceinline ai_dialogue_definitions *dialogue_queue_globals_get()
{
    ai_dialogue_definitions *result = 0;
    s_game_globals *game_globals = ((s_game_globals *)global_game_globals);
    if (game_globals && game_globals->ai_globals.count() > 0) {
        s_ai_globals_definition *ai_globals = (s_ai_globals_definition *)tag_block_get_element_with_size(
            &game_globals->ai_globals, 0, sizeof(s_ai_globals_definition));
        if (ai_globals->dialogue_globals != -1)
            result = (ai_dialogue_definitions *)tag_get('adlg', ai_globals->dialogue_globals);
    }
    return result;
}
static __forceinline long dialogue_queue_time_get();
static __forceinline long dialogue_queue_seconds_to_ticks_round(float seconds);
// 0x5233b0
float ai_dialogue_queue_unit_vocalization_weight(long unit_index, short vocalization_index)
{
    float weight = 1.0f;
    ai_dialogue_definitions *definitions = dialogue_queue_globals_get();
    if (definitions) {
        unit_datum *unit = dialogue_unit_get(unit_index);
        s_unit_speech *dialogue = unit_dialogue_state_get(unit);
        team_dialogue_state *team = team_dialogue_state_get((short)unit->unit.team_index);
        long record_index = team->first_record_index;
        long now = dialogue_queue_time_get();
        long end_time = (long)((float)now + 0.5f);
        short extra_ticks = (short)(long)((float)tls_game_time_globals()->tick_rate + 0.5f);
        if (dialogue->current.priority > _dialogue_priority_none && now + dialogue->sound_timer > end_time) {
            weight = 0.5f;
        } else {
            while (record_index != -1) {
                s_vocalization_record *record = vocalization_record_get(record_index);
                if (record->start_time > end_time + extra_ticks) {
                    break;
                } else if (record->speaker_unit_index == unit_index) {
                    weight = 0.5f;
                    break;
                } else {
                    record_index = record->next_record_index;
                }
            }
        }
    }
    return weight;
}

// @address 0x53d748 queued_vocalization_push_back
extern "C" void queued_vocalization_push_back(s_vocalization_record *queued, s_vocalization_record *record)
{
    ai_dialogue_definitions *dialogue_definitions = dialogue_queue_globals_get();
    if (record->start_time >= queued->start_time && record->start_time < queued->start_time + queued->duration)
    {
        bool push_back = false;
        bool close_start = abs(record->start_time - queued->start_time) < 3;
        s_dialogue_vocalization *vocalization = (s_dialogue_vocalization *)tag_block_get_element_with_size(
            &dialogue_definitions->vocalizations, record->vocalization_index, sizeof(s_dialogue_vocalization));

        if (queued->started && queued->speaker_unit_index == record->speaker_unit_index && record->priority < _dialogue_priority_react)
        {
            push_back = true;
        }
        else if (global_dialogue_priorities[vocalization->priority].overlap_priority >= queued->priority)
        {
            push_back = false;
        }
        else if (!queued->started && record->priority > queued->priority && close_start)
        {
            push_back = false;
        }
        else if (!queued->started && record->priority == queued->priority && close_start &&
            record->responding_to_record_index != -1 && queued->responding_to_record_index == -1)
        {
            push_back = false;
        }
        else
        {
            push_back = true;
        }

        if (push_back)
            record->start_time = queued->start_time + queued->duration;
    }
}
// @address 0x53db58 ?queue_remove_record@@YA_NPAUteam_dialogue_state@@J@Z
bool queue_remove_record(struct team_dialogue_state * dialogue_state, long record_index)
{
    bool removed = false;
    long *link = &dialogue_state->first_record_index;
    while (*link != -1) {
        s_vocalization_record *node = vocalization_record_get(*link);
        if (*link == record_index) {
            *link = node->next_record_index;
            removed = true;
            break;
        }
        link = &node->next_record_index;
    }
    if (removed)
        dialogue_state->queued_records--;
    return removed;
}
// @address 0x53dbd8 ?record_delete@@YAXJ@Z
void record_delete(long record_index)
{
    vocalization_record_delete(record_index);
}
static __forceinline unit_datum *dialogue_queue_unit_get(long index)
{
    return (unit_datum *)object_get_and_verify_type(index, NONE);
}
static __forceinline actor_datum *dialogue_queue_actor_get(long index)
{
    return datum_get<actor_datum>(tls_actor_data(), index);
}
static __forceinline clump_datum *dialogue_queue_clump_get(long index)
{
    return datum_get<clump_datum>(tls_clump_data(), index);
}
static __forceinline bool dialogue_queue_enabled()
{
    return tls_actor_globals()->dialogue_enabled && tls_actor_globals()->dialogue_suppression_ticks <= 0;
}
static __forceinline long dialogue_queue_time_get()
{
    return tls_game_time_globals()->time;
}
static __forceinline long dialogue_queue_seconds_to_ticks_round(float seconds)
{
    return (long)(seconds * (float)tls_game_time_globals()->tick_rate + AI_REAL_CONSTANTS[0]);
}
static __forceinline bool dialogue_queue_retry(long index)
{
    bool result = false;
    if (vocalization_record_get(index)->ai_packet.information_data.information_type != _ai_information_none)
        result = true;
    return result;
}
// @address 0x53dc48 dialogue_still_desirable
// match: 0x53dc48: pointer __restrict qualifier prevents alias reload
extern "C" bool dialogue_still_desirable(ai_dialogue_definitions *dialogue_globals, long record_index, bool *__restrict still_notify)
{
    bool result = false;
    long now = dialogue_queue_time_get();
    s_vocalization_record *record = vocalization_record_get(record_index);
    s_dialogue_vocalization *def = &dialogue_globals->vocalizations[record->vocalization_index];
    if (still_notify)
        *still_notify = false;
    if (!dialogue_queue_enabled())
        result = false;
    else if (now - record->creation_time <= dialogue_queue_seconds_to_ticks_round(def->allowable_queue_delay))
    {
        result = true;
        unit_datum *u = dialogue_queue_unit_get(record->speaker_unit_index);
        if ((unsigned char)((u->object.damage_flags >> _object_dead_bit) & 1))
            result = false;
        else if (u->unit.actor_index != -1)
        {
            actor_datum *a = dialogue_queue_actor_get(u->unit.actor_index);
            if (a->combat_status > def->max_combat_status)
                result = false;
            else if (record->required_dialogue_state &&
                (a->clump_index == -1 || dialogue_queue_clump_get(a->clump_index)->dialogue_state != record->required_dialogue_state))
                result = false;
            else if (record->ai_packet.dialogue_index >= 0 && record->ai_packet.dialogue_index < k_dialogue_type_count && record->ai_packet.listener_object_index != -1)
            {
                switch (record->ai_packet.dialogue_index)
                {
                case _dialogue_curse:
                case _dialogue_threaten:
                case _dialogue_strike:
                case _dialogue_gloat:
                case _dialogue_betray:
                case _dialogue_forgive:
                case _dialogue_reanimate:
                    unit_datum *object = (unit_datum *)object_try_and_get_and_verify_type(record->ai_packet.listener_object_index, -1);
                    if (!object || (unsigned char)((object->object.damage_flags >> _object_dead_bit) & 1))
                        result = false;
                    break;
                }
            }
        }
    }
    if (!result && still_notify)
        *still_notify = dialogue_queue_retry(record_index);
    return result;
}
static __forceinline s_vocalization_record *ai_dialogue_queue_record_try_and_get(long index)
{
    s_data_array *data = (s_data_array *)vocalization_record_data;
    s_vocalization_record *record = 0;
    unsigned short absolute_index = (unsigned short)index;
    if (absolute_index < data->count) {
        s_vocalization_record *candidate = (s_vocalization_record *)datum_get(data, absolute_index);
        if (candidate->identifier != 0 && candidate->identifier == (index >> 16))
            record = candidate;
    }
    return record;
}
// @address 0x53e0f8 multi_deletion_mark
extern "C" void multi_deletion_mark(team_dialogue_state *, long root_record_index)
{
    s_vocalization_record *head = vocalization_record_get(root_record_index);
    head->remove = true;
    long next = head->next_record_index;
    while (next != -1) {
        s_vocalization_record *record = vocalization_record_get(next);
        if (record->responding_to_record_index != -1) {
            s_vocalization_record *linked = ai_dialogue_queue_record_try_and_get(record->responding_to_record_index);
            if (linked && linked->remove)
                record->remove = true;
        }
        next = record->next_record_index;
    }
}

// @address 0x53dee0 ?ai_dialogue_queue_update@@YAXXZ
void ai_dialogue_queue_update(void)
{
    ai_dialogue_definitions *defs = dialogue_queue_globals_get();
    long now = dialogue_queue_time_get();
    for (short team_index = 0; team_index < 2; team_index++) {
        team_dialogue_state *team = &((team_dialogue_state *)g_team_dialogue_state)[team_index];
        long index = team->first_record_index;
        while (index != -1) {
            s_vocalization_record *record = vocalization_record_get(index);
            if (!record->remove) {
                if (record->start_time >= now)
                    break;
                if (!record->started) {
                    s_dialogue_vocalization *definition =
                        (s_dialogue_vocalization *)defs->vocalizations.address + record->vocalization_index;
                    bool retry = false;
                    if (dialogue_still_desirable((ai_dialogue_definitions *)defs, index, &retry)) {
                        if (::unit_test_speech(record->speaker_unit_index, record->priority, -1, (long *)(0), (long *)(0))) {
                            unit_speech_item item;
                            memset(&item, 0, sizeof(item));
                            item.vocalization_index = record->vocalization_index;
                            item.priority = (unsigned char)definition->priority;
                            item.sound_definition_index = record->sound_definition_index;
                            item.ai_notification_delay = record->notification_delay;
                            item.pause_time = record->post_delay;
                            item.vocalization_record_index = index;
                            item.ai = record->ai_packet;
                            item.deterministic_permutation = record->deterministic_permutation;
                            ::unit_speak(record->speaker_unit_index, &item);
#if !defined(_XBOX) || defined(__clang__)
                            simulation_campaign_state_send_speech(record->speaker_unit_index, &item);
#endif
                            record->started = true;
                        }
                    } else {
                        if (retry && tls_actor_globals()->ai_initialized_for_map)
                            ai_dialogue_notify(record->speaker_unit_index, -1, -1, &record->ai_packet);
                        multi_deletion_mark(team, index);
                    }
                }
            }
            index = record->next_record_index;
        }
        multi_deletion_remove_marked(team);
    }
}

// 0x524338
// @address 0x53e1a8 ?ai_dialogue_queue_vocalization_interrupted@@YAXJJ@Z
void ai_dialogue_queue_vocalization_interrupted(long unit_index, long record_index)
{
    unit_datum *unit = dialogue_unit_get(unit_index);
    if (record_index == -1)
        return;
    team_dialogue_state *team = team_dialogue_state_get((short)unit->unit.team_index);
    s_vocalization_record *record = vocalization_record_get(record_index);
    unsigned char retry = record->notified;
    if (retry == 0)
    {
        if (record->ai_packet.information_data.information_type != _ai_information_none)
            retry = 1;
        if (retry != 0 && tls_actor_globals()->ai_initialized_for_map)
            ai_dialogue_notify(record->speaker_unit_index, -1, -1, &record->ai_packet);
        multi_deletion_mark(team, record_index);
        multi_deletion_remove_marked(team);
        return;
    }
    record->remove = true;
    multi_deletion_remove_marked(team);
}

// 0x524418
void ai_dialogue_queue_handle_object_deleted(long object_deleted_index)
{
    if (((1 << object_header_get(object_deleted_index)->object_type) & (_object_mask_biped | _object_mask_vehicle | _object_mask_projectile | _object_mask_creature | _object_mask_giant)) != 0) {
        s_vocalization_record *record;
        bool remove;
        long next;
        for (short team_index = 0; team_index < 2; team_index++) {
            team_dialogue_state *team = &((team_dialogue_state *)g_team_dialogue_state)[team_index];
            long record_index = team->first_record_index;
            while (record_index != -1) {
                record = vocalization_record_get(record_index);
                next = record->next_record_index;
                remove = false;
                if (record->speaker_unit_index == object_deleted_index) {
                    remove = true;
                } else if (record->ai_packet.listener_object_index == object_deleted_index) {
                    if (!record->started)
                        remove = true;
                    else
                        record->ai_packet.listener_object_index = -1;
                }
                if (remove) {
                    ::queue_remove_record(team, record_index);
                    vocalization_record_delete(record_index);
                } else if (record->ai_packet.information_data.information_type == _ai_information_target_knowledge
                    && record->ai_packet.information_data.target_knowledge.object_index == object_deleted_index) {
                    record->ai_packet.information_data.target_knowledge.object_index = -1;
                }
                record_index = next;
            }
        }
    }
}

static __forceinline bool dq_add_record_fits(s_vocalization_record *record, long previous)
{
    if (record->start_time - record->creation_time <= record->allowable_queue_delay) {
        if (record->same_team_response && record->responding_to_record_index != -1 && record->responding_to_record_index != previous)
            return false;
        return true;
    }
    return false;
}
// @address 0x53d8d8 ?queue_add_record@@YA_NPAUteam_dialogue_state@@J@Z
bool queue_add_record(team_dialogue_state *dialogue_state, long new_record_index)
{
    bool result = false;
    s_vocalization_record *record = vocalization_record_get(new_record_index);
    bool match = true;
    if (dialogue_state->obsess_unit_index != -1)
    {
        match = false;
        if (record->speaker_unit_index == dialogue_state->obsess_unit_index || record->ai_packet.listener_object_index == dialogue_state->obsess_unit_index)
            match = true;
    }
    if (match) {
        long previous = -1;
        long following = -1;
        long current = dialogue_state->first_record_index;
        while (current != -1) {
            s_vocalization_record *other = vocalization_record_get(current);
            queued_vocalization_push_back(other, record);
            if (record->start_time <= other->start_time) {
                following = current;
                break;
            }
            previous = current;
            current = other->next_record_index;
        }
        if (dq_add_record_fits(record, previous)) {
            s_vocalization_record *before = 0;
            if (previous != -1)
                before = vocalization_record_get(previous);
            if (before)
                before->next_record_index = new_record_index;
            else
                dialogue_state->first_record_index = new_record_index;
            record->next_record_index = following;
            dialogue_state->queued_records++;
            if (following != -1) {
                s_vocalization_record *tail = vocalization_record_get(new_record_index);
                do {
                    s_vocalization_record * other = vocalization_record_get(following);
                    long start = tail->start_time + (long)((float)tls_game_time_globals()->tick_rate * 0.2f + 0.5f);
                    long *older = &other->start_time;
                    long *chosen = (*older > start) ? older : &start;
                    *older = *chosen;
                    queued_vocalization_push_back(tail, other);
                    if (!other->remove) {
                        if (other->start_time - other->creation_time <= other->allowable_queue_delay &&
                            !(other->same_team_response && other->responding_to_record_index != -1 && other->responding_to_record_index != previous)) {
                            tail = other;
                            previous = following;
                        } else {
                            multi_deletion_mark(dialogue_state, following);
                        }
                    }
                    following = other->next_record_index;
                } while (following != -1);
            }
            result = true;
        }
    }
    multi_deletion_remove_marked(dialogue_state);
    return result;
}

static __forceinline long ai_dialogue_queue_ticks(float seconds)
{
    return (long)(seconds * (float)tls_game_time_globals()->tick_rate + 0.5f);
}

static __forceinline bool ai_dialogue_queue_add_record(short team, long index)
{
    team_dialogue_state *state = team_dialogue_state_get(team);
    return queue_add_record(state, index);
}
static __forceinline short ai_dialogue_queue_team_get(short team)
{
    short result;
    if (team == _campaign_team_player || game_team_is_ally((e_game_team)team, _campaign_team_player))
        result = 0;
    else
        result = 1;
    return result;
}
static __forceinline long ai_dialogue_queue_variant_get(long unit_index)
{
    unit_datum *unit = dialogue_unit_get(unit_index);
    long dialogue_index = unit_dialogue_state_get(unit)->dialogue_index;
    long result = 0;
    if (dialogue_index != -1)
        result = ((s_dialogue_definition *)tag_get('udlg', dialogue_index))->designator;
    return result;
}
static __forceinline short ai_dialogue_queue_duration(short speech, short delay)
{
    float speech_ticks = (float)speech;
    float delay_ticks = (float)delay;
    return (short)(speech_ticks * 0.75f + delay_ticks);
}
// @address 0x53d3c0 ?ai_queue_dialogue@@YAJPAVc_dialogue_event@@JFJJJPAUai_information_packet@@@Z
long ai_queue_dialogue(c_dialogue_event *event, long unit_index, short vocalization_index, long sound_definition_index, long desired_start_time, long responding_to_record_index,
    ai_information_packet *ai_packet)
{
    s_data_array *queue = (s_data_array *)vocalization_record_data;
    long index = datum_new(queue);
    if (index != -1) {
        s_vocalization_record *record = vocalization_record_get(index);
        s_dialogue_vocalization *definition =
            (s_dialogue_vocalization *)(((ai_dialogue_definitions *)::ai_dialogue_globals_get()))->vocalizations.address +
            vocalization_index;
        bool exhausted = false;
        unit_datum *unit = dialogue_unit_get(unit_index);
        record->speaker_unit_index = unit_index;
        record->vocalization_index = vocalization_index;
        record->sound_definition_index = sound_definition_index;
        record->same_team_response = false;
        record->next_record_index = -1;
        short team = ai_dialogue_queue_team_get((short)unit->unit.team_index);
        record->dialogue_team_index = team;
        record->required_dialogue_state = event->required_state;
        if (responding_to_record_index != -1)
            record->same_team_response = vocalization_record_get(responding_to_record_index)->dialogue_team_index == team;
        record->started = false;
        record->notified = false;
        record->responding_to_record_index = responding_to_record_index;
        record->remove = false;
        record->priority = definition->priority;
        game_sound_deterministic_pick_permutation(sound_definition_index, &record->deterministic_permutation, &exhausted);
        record->creation_time = ai_dialogue_queue_ticks(definition->pre_delay) + desired_start_time;
        record->start_time = record->creation_time;
        record->notification_delay = (short)ai_dialogue_queue_ticks(definition->notification_delay);
        record->post_delay = (short)ai_dialogue_queue_ticks(definition->post_delay);
        record->allowable_queue_delay = (short)ai_dialogue_queue_ticks(definition->allowable_queue_delay);
        short duration = unit_dialogue_get_speech_duration(record->priority, record->sound_definition_index, &record->deterministic_permutation);
        record->duration = ai_dialogue_queue_duration(duration, record->post_delay);
        record->ai_packet = *ai_packet;
        if (responding_to_record_index != -1 && !record->same_team_response)
            record->allowable_queue_delay = (short)ai_dialogue_queue_ticks(0.25f);
        record->variant_designator = ai_dialogue_queue_variant_get(unit_index);
        if (!ai_dialogue_queue_add_record((short)unit->unit.team_index, index)) {
            ::datum_delete((s_data_array *)vocalization_record_data, index);
            index = -1;
        }
    }
    return index;
}
