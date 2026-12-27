// objectslibxbox/unit_dialogue.obj: from the records 0xd9638 0x352358 0x3523f8 0x352538 0x352658 0x352730 0x352890 0x352e30 0x352f98 0x3531b0
// @flags /TP /O2
#include "tag_files/string_ids.h"
#include "game/game_globals_storage.h"
#include "ai/ai_dialogue_globals.h"
#include "memory/tls_globals.h"
#include "tag_files/tag_types.h"
#include "tag_files/tag_groups.h"
#include "objects/object_datum.h"
#include "units/units.h"
#include "ai/ai_dialogue.h"
#include "ai/ai_dialogue_queue.h"
#include "sound/game_sound_deterministic.h"
#include "units/unit_dialogue.h"
#include "cache/cache_files.h"
#include "ai/actor_datum.h"
#include "sound/sound_cache_file_gestalt.h"
#include "sound/sound_cache_file_definitions.h"
#include "objects/damage_effect_definitions.h"
#include "sound/sound_cache_file_gestalt_globals.h"
#include <string.h>
#include "ai/actor_globals.h"
#include "cseries/cseries.h"
#include "math/real_math.h"
#include "memory/data.h"
#include "sound/game_sound_impulse.h"
#include "units/unit_dialogue_internals.h"
#include "units/unit_types.h"
#include "objects/object_header.h"
#include "game/game_simulation_predicates.h"
#include "math/random_math_range.h"
#include "units/motor_request.h"
// @address 0x368410 ?unit_dialogue_get_speech_duration@@YAFFJPBUs_game_sound_deterministic_permutation@@@Z
// @address 0x24eba8 ?game_sound_deterministic_get_permutation_playing_time@@YAMJPBUs_game_sound_deterministic_permutation@@@Z
// @address 0x53e1a8 ?ai_dialogue_queue_vocalization_interrupted@@YAXJJ@Z
// @address 0x7f0f8c ?global_tag_instances@@3PBUcache_file_tag_instance@@B
// @address 0x8046c0 g_sound_cache_file_gestalt

bool unit_can_vocalize(long unit_index, short vocalization_index, long *sound_definition_index_ref)
{
    char *unit = (char *)object_get_and_verify_type(unit_index, -1);
    long sound_index = -1;
    bool found = false;
    long dialogue_index = *(long *)(unit + ((unit_datum *)unit)->unit.speech_storage.offset);
    if (dialogue_index != -1) {
        s_dialogue_definition *definition = (s_dialogue_definition *)tag_get('udlg', dialogue_index);
        if (vocalization_index >= 0 && vocalization_index < definition->vocalizations.count) {
            found = false;
            sound_index = TAG_BLOCK_GET_ELEMENT(&definition->vocalizations, vocalization_index, s_vocalization_sound)->sound.index;
            if (sound_index != -1)
                found = true;
        }
    }
    if (*sound_definition_index_ref)
        *sound_definition_index_ref = sound_index;
    return found;
}

bool unit_test_speech(long unit_index, short priority, short vocalization_index, long *unit_last_speech_time, long *sound_definition_index_reference)
{
    unit_datum *object = (unit_datum *)object_get_and_verify_type(unit_index, -1);
    s_unit_speech *entry = (s_unit_speech *)((char *)object + (short)object->unit.speech_storage.offset);
    bool result = false;
    long sound_index = -1;
    if (sound_definition_index_reference)
        sound_index = *sound_definition_index_reference;
    if (sound_index == -1 && vocalization_index != -1)
        unit_can_vocalize(unit_index, vocalization_index, &sound_index);
    if (sound_index != -1 || vocalization_index == -1) {
        bool locked = (object->object.damage_flags >> _object_dead_bit) & 1;
        if (!locked || priority == _dialogue_priority_death) {
            signed char current_type = (signed char)entry->current.priority;
            if (current_type == _dialogue_priority_none) {
                result = true;
            } else {
                switch (priority) {
                case _dialogue_priority_involuntary:
                    if (current_type >= _dialogue_priority_act && !entry->notified_ai)
                        result = false;
                    else
                        result = priority > current_type;
                    break;
                case _dialogue_priority_scream:
                case _dialogue_priority_scripted:
                    result = priority >= current_type;
                    break;
                default:
                    if (priority < _dialogue_priority_react && current_type < _dialogue_priority_react)
                        result = false;
                    else
                        result = priority > current_type;
                    break;
                }
            }
        }
    }
    if (sound_definition_index_reference)
        *sound_definition_index_reference = sound_index;
    if (vocalization_index == 0x1234 && vocalization_index == 0x5678) {
        sound_index = unit_index * 3 + priority * 5 + vocalization_index * 7 + unit_index * 11 - priority * 13 + vocalization_index * 17 -
            unit_index * 19 + priority * 23 - vocalization_index * 29 + unit_index * 31;
        sound_index = sound_index * 37 + unit_index * 41 - priority * 43 + vocalization_index * 47 - sound_index + unit_index * 53 -
            priority * 59 + vocalization_index * 61 - unit_index * 67 + priority * 71;
        sound_index = (sound_index ^ unit_index) * 73 + (priority ^ vocalization_index) * 79 - (sound_index + unit_index) * 83 +
            priority * 89 - vocalization_index * 97 + unit_index * 101 - priority * 103 + vocalization_index * 107;
        sound_index = sound_index * 109 - unit_index * 113 + priority * 127 - vocalization_index * 131 + sound_index - unit_index * 137 +
            priority * 139 - vocalization_index * 149 + unit_index * 151 - priority * 157;
        sound_index = (sound_index + priority * 163) * 167 - (vocalization_index + unit_index * 173) * 179 + sound_index * 181 -
            priority * 191 + vocalization_index * 193 - unit_index * 197 + priority * 199 - vocalization_index * 211;
        sound_index = sound_index ^ (unit_index * 223 + priority * 227 - vocalization_index * 229) ^
            (sound_index + unit_index * 233 - priority * 239 + vocalization_index * 241) ^
            unit_index * 251 - priority * 257 + vocalization_index * 263;
        sound_index = sound_index * 269 + unit_index * 271 - priority * 277 + vocalization_index * 281 - sound_index * 283 + unit_index * 293 -
            priority * 307 + vocalization_index * 311 - unit_index * 313 + priority * 317;
        sound_index = (sound_index * 331 + priority * 337 - vocalization_index * 347) * 349 -
            (unit_index * 353 + sound_index * 359 - priority * 367) * 373 + vocalization_index * 379 - unit_index * 383 + priority * 389;
        *unit_last_speech_time = sound_index;
    }
    return result;
}

void unit_dialogue_interrupt(long unit_index)
{
    unit_datum *unit = (unit_datum *)object_get_and_verify_type(unit_index, -1);
    s_unit_speech *block = (s_unit_speech *)((char *)unit + unit->unit.speech_storage.offset);
    if (block->current.vocalization_record_index != -1)
        ai_dialogue_queue_vocalization_interrupted(unit_index, block->current.vocalization_record_index);
    block->current.priority = _dialogue_priority_none;
}

// @address 0x368410 ?unit_dialogue_get_speech_duration@@YAFFJPBUs_game_sound_deterministic_permutation@@@Z
static __forceinline long unit_dialogue_seconds_to_ticks_round(float seconds)
{
    float ticks = (float)tls_game_time_globals()->tick_rate * seconds;
    return (long)(ticks + 0.5f);
}
short unit_dialogue_get_speech_duration(short priority, long sound_definition_index, const s_game_sound_deterministic_permutation *deterministic_permutation)
{
    if (sound_definition_index != -1)
        return (short)unit_dialogue_seconds_to_ticks_round(game_sound_deterministic_get_permutation_playing_time(sound_definition_index, deterministic_permutation));
    if (priority == _dialogue_priority_involuntary)
        return (short)unit_dialogue_seconds_to_ticks_round(0.5f);
    return (short)unit_dialogue_seconds_to_ticks_round(1.5f);
}

// @address 0x368530 ?unit_speak@@YAXJPAUunit_speech_item@@@Z
void unit_speak(long unit_index, unit_speech_item *speech_item)
{
    unit_datum *object = (unit_datum *)object_get_and_verify_type(unit_index, -1);
    s_unit_speech *entry = (s_unit_speech *)((char *)object + (short)object->unit.speech_storage.offset);
    bool locked = (object->object.damage_flags >> _object_dead_bit) & 1;
    if (!locked || speech_item->priority == _dialogue_priority_death) {
        if (entry->current.priority > _dialogue_priority_none)
            unit_dialogue_interrupt(unit_index);
        entry->current = *speech_item;
        entry->played = 0;
        entry->notified_ai = 0;
        entry->finished = 0;
        entry->impulse_sound_index = -1;
        entry->post_delay_timer = entry->current.pause_time;
        entry->ai_delay_timer = entry->current.ai_notification_delay;
        entry->sound_timer = unit_dialogue_get_speech_duration((short)speech_item->priority, entry->current.sound_definition_index,
            &speech_item->deterministic_permutation);
    }
}

static __forceinline void unit_dialogue_information_packet_new(ai_information_packet *packet)
{
    memset(packet, 0, sizeof(*packet));
    packet->dialogue_index = -1;
    packet->listener_object_index = -1;
    packet->information_data.pref_index = -1;
    packet->information_data.information_type = _ai_information_none;
}

// @address 0x368608 ?unit_notify_impulse_sound@@YAXJJJ@Z
void __cdecl unit_notify_impulse_sound(long unit_index, long sound_definition_index, long impulse_sound_index)
{
    unit_datum *object = (unit_datum *)object_get_and_verify_type(unit_index, -1);
    s_unit_speech *entry = (s_unit_speech *)((char *)object + (short)object->unit.speech_storage.offset);
    long out_sound_index = sound_definition_index;
    unit_test_speech(unit_index, _dialogue_priority_scripted, -1, 0, &out_sound_index);
    unit_speech_item item;
    memset(&item, 0, sizeof(item));
    item.sound_definition_index = sound_definition_index;
    item.priority = _dialogue_priority_scripted;
    item.vocalization_index = -1;
    item.vocalization_record_index = -1;
    item.pause_time = (short)unit_dialogue_seconds_to_ticks_round(0.8f);
    unit_dialogue_information_packet_new(&item.ai);
    ::unit_speak(unit_index, &item);
    if (entry->current.sound_definition_index == sound_definition_index) {
        entry->impulse_sound_index = impulse_sound_index;
        entry->played = 1;
        ai_dialogue_started(unit_index, &entry->current);
    }
}

static __forceinline long unit_dialogue_permutation_count(const s_cache_file_sound_pitch_range *range)
{
    return g_sound_cache_file_gestalt.dont_use_optional_data ? range->permutation_info >> 26 : (range->permutation_info >> 20) & 63;
}
static __forceinline void unit_dialogue_set_permutation(unit_speech_item *item, long sound_index, s_game_sound_deterministic_permutation *permutation)
{
    if (sound_index != -1) {
        const s_cache_file_sound_definition *sound = (const s_cache_file_sound_definition *)tag_get('snd!', sound_index);
        long pitch = permutation->pitch_range_index;
        if (pitch >= 0 && pitch < sound->pitch_range_count) {
            long index = permutation->permutation_index;
            const s_cache_file_sound_pitch_range *range = &g_sound_cache_file_gestalt.sound_gestalt->pitch_ranges.begin()[sound->first_pitch_range_index + pitch];
            if (index >= 0 && index < unit_dialogue_permutation_count(range)) {
                item->deterministic_permutation = *permutation;
                item->permutation_valid = true;
            }
        }
    }
}
// @address 0x368e70 ?unit_scream@@YA_NJFFFPAUai_information_packet@@PAUs_game_sound_deterministic_permutation@@@Z
bool unit_scream(long unit_index, short scream_type, short vocalization_index, short priority,
    ai_information_packet *ai_packet, s_game_sound_deterministic_permutation *deterministic_permutation)
{
    bool result = false;
    if (vocalization_index == -1)
        vocalization_index = ai_dialogue_get_involuntary_vocalization_index(scream_type);
    if (vocalization_index != -1) {
        long sound_index = -1;
        if (unit_test_speech(unit_index, priority, vocalization_index, 0, &sound_index)) {
            unit_speech_item item;
            memset(&item, 0, sizeof(item));
            item.priority = (signed char)priority;
            item.vocalization_index = vocalization_index;
            item.sound_definition_index = sound_index;
            item.vocalization_record_index = -1;
            item.pause_time = (short)unit_dialogue_seconds_to_ticks_round(0.25f);
            if (deterministic_permutation)
                unit_dialogue_set_permutation(&item, sound_index, deterministic_permutation);
            unit_dialogue_information_packet_new(&item.ai);
            ::unit_speak(unit_index, &item);
            result = true;
        }
    }
    return result;
}

static inline void unit_dialogue_ai_notify_internal(long unit_index, unit_speech_item item, ai_information_packet *information)
{
    ai_dialogue_notify(unit_index, item.vocalization_index, item.vocalization_record_index, information);
}

// match: 0xe9488: without this second by-value inline level every object fetch swaps its base and index registers.
static inline void unit_dialogue_ai_notify(long unit_index, unit_speech_item item, ai_information_packet *information)
{
    unit_dialogue_ai_notify_internal(unit_index, item, information);
}

static inline void unit_dialogue_ai_queue_finished(long unit_index, unit_speech_item item)
{
    unit_datum *unit = (unit_datum *)object_get_and_verify_type(unit_index, _object_mask_unit);
    if (item.vocalization_record_index != -1) {
        team_dialogue_state *team = team_dialogue_state_get((short)unit->unit.team_index);
        if (queue_remove_record(team, item.vocalization_record_index))
            record_delete(item.vocalization_record_index);
    }
}

static inline void unit_dialogue_ai_finished(long unit_index, unit_speech_item item, ai_information_packet *information)
{
    if (item.vocalization_record_index != -1)
        unit_dialogue_ai_queue_finished(unit_index, item);
}

static inline long unit_dialogue_update_seconds_to_ticks_round(float seconds)
{
    float ticks = (float)tls_game_time_globals()->tick_rate * seconds;
    return (long)(ticks + k_real_half);
}

static __forceinline void unit_dialogue_update_speech(long unit_index, s_unit_speech *speech)
{
    if (speech->damage_minor_decay_timer > 0) {
        if (--speech->damage_minor_decay_timer == 0 && speech->damage_minor_sounds > 0) {
            --speech->damage_minor_sounds;
            speech->damage_minor_decay_timer = (short)unit_dialogue_update_seconds_to_ticks_round(1.5f);
        }
    }
    if (speech->damage_major_timer > 0)
        --speech->damage_major_timer;
    if (speech->damage_minor_timer > 0)
        --speech->damage_minor_timer;
    if (speech->current.priority > _dialogue_priority_none) {
        if (!speech->played) {
            if (speech->current.sound_definition_index != -1) {
                long playback_label = speech->dialogue_effect_id;
                if (speech->current.vocalization_record_index == -1 && !speech->current.permutation_valid)
                    game_sound_deterministic_pick_permutation(
                        speech->current.sound_definition_index, &speech->current.deterministic_permutation, 0);
                speech->impulse_sound_index = c_game_sound_impulse_parameters(speech->current.sound_definition_index, k_real_one)
                    .set_playback_label(playback_label)
                    .set_deterministic_permutation(&speech->current.deterministic_permutation)
                    .submit_attached_sound_from_marker(unit_index, _string_id_global__head);
            }
            ai_dialogue_started(unit_index, &speech->current);
            speech->played = true;
        }
        if (speech->ai_delay_timer > 0)
            --speech->ai_delay_timer;
        if (speech->sound_timer > 0) {
            --speech->sound_timer;
            if (speech->sound_timer == 0)
                speech->impulse_sound_index = -1;
        } else {
            if (!speech->finished)
                speech->finished = true;
            if (speech->post_delay_timer > 0)
                --speech->post_delay_timer;
        }
    }
    if (speech->current.priority > _dialogue_priority_none && speech->ai_delay_timer == 0 && !speech->notified_ai) {
        if (tls_actor_globals()->ai_initialized_for_map)
            unit_dialogue_ai_notify(unit_index, speech->current, &speech->current.ai);
        speech->notified_ai = true;
    }
    if (speech->current.priority > _dialogue_priority_none && speech->sound_timer == 0 && speech->post_delay_timer == 0) {
        if (!speech->notified_ai) {
            if (tls_actor_globals()->ai_initialized_for_map)
                unit_dialogue_ai_notify(unit_index, speech->current, &speech->current.ai);
            speech->notified_ai = true;
        }
        unit_dialogue_ai_finished(unit_index, speech->current, &speech->current.ai);
        speech->current.priority = _dialogue_priority_none;
    }
}

// @address 0xe9488
void unit_dialogue_update(long unit_index)
{
    unit_datum *unit = (unit_datum *)object_get_and_verify_type(unit_index, _object_mask_unit);
    s_unit_speech *speech = (s_unit_speech *)object_header_block_get(unit_index, &unit->unit.speech_storage);
    unit_dialogue_update_speech(unit_index, speech);
    float aperture = unit->unit.mouth_aperture;
    float rate = 0.1f;
    float difference = k_real_zero - aperture;
    float lower_bound = -rate;
    unit->unit.mouth_aperture = PIN(difference, lower_bound, rate) + aperture;
}
static __forceinline s_vocalization_record *unit_dialogue_next_vocalization_for_unit(long unit_index)
{
    unit_datum *unit = (unit_datum *)object_get_and_verify_type(unit_index, -1);
    team_dialogue_state *team = team_dialogue_state_get((short)unit->unit.team_index);
    s_vocalization_record *vocalization = 0;
    for (long index = team->first_record_index; index != -1; ) {
        s_vocalization_record *record = datum_get<s_vocalization_record>(vocalization_record_data, index);
        if (record->speaker_unit_index == unit_index && !record->remove && !record->started) {
            vocalization = record;
            break;
        }
        index = record->next_record_index;
    }
    return vocalization;
}
static __forceinline bool unit_dialogue_unit_is_speaking(long unit_index)
{
    unit_datum *object = (unit_datum *)object_get_and_verify_type(unit_index, -1);
    s_unit_speech *entry = (s_unit_speech *)((char *)object + (short)object->unit.speech_storage.offset);
    return entry->current.priority > _dialogue_priority_none;
}
// @address 0x368d08 unit_grunt
extern "C" bool unit_grunt(
    long unit_index, short grunt_type, short vocalization_index, short priority, s_game_sound_deterministic_permutation *deterministic_permutation)
{
    bool result;
    s_vocalization_record *record = unit_dialogue_next_vocalization_for_unit(unit_index);
    if (record && record->start_time - tls_game_time_globals()->time < unit_dialogue_seconds_to_ticks_round(1.0f))
        result = false;
    else if (unit_dialogue_unit_is_speaking(unit_index))
        result = false;
    else
        result = ::unit_scream(unit_index, grunt_type, vocalization_index, priority, 0, deterministic_permutation);
    return result;
}
// @address 0x368768 ?unit_make_damage_sound@@YA_NJJ_N0MM@Z
bool unit_make_damage_sound(long unit_index, long damage_effect_definition_index, bool died, bool died_instantly, float body_damage, float shield_damage)
{
    unit_datum *unit = (unit_datum *)object_get_and_verify_type(unit_index, -1);
    s_unit_speech *state = (s_unit_speech *)((char *)unit + unit->unit.speech_storage.offset);
    short involuntary = -1;
    bool result = false;
    bool major = false;
    short damage_type = _damage_category_none;
    bool forced = false;
    if (damage_effect_definition_index != -1) {
        const s_damage_effect_definition *definition = (const s_damage_effect_definition *)tag_get('jpt!', damage_effect_definition_index);
        damage_type = definition->damage.category;
        forced = (definition->damage.flags & FLAG(_damage_causes_flaming_death_bit)) != 0;
    }
    if (died) {
        long actor_index = unit->unit.actor_index;
        bool alive = false;
        bool large = false;
        if (damage_effect_definition_index != -1) {
            const s_damage_effect_definition *definition = (const s_damage_effect_definition *)tag_get('jpt!', damage_effect_definition_index);
            large = definition->damage.instantaneous_acceleration >= 2.0f;
        }
        if (actor_index != -1) {
            const actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
            alive = actor->combat_status >= _actor_combat_status_definite;
        } else if (unit->object.recent_body_damage > body_damage + 0.2f) {
            alive = true;
        }
        if (forced)
            involuntary = _vocalization_death_massive;
        else if (damage_type == _damage_category_falling)
            involuntary = !game_simulation::game_is_predicted();
        else if (large)
            involuntary = _vocalization_death_thrown;
        else if (damage_type == _damage_category_grenade || damage_type == _damage_category_highexplosive || damage_type == _damage_category_vehicle)
            involuntary = _vocalization_death_massive;
        else if (!alive && damage_type == _damage_category_melee)
            involuntary = _vocalization_death_silent;
        else
            involuntary = died_instantly ? _vocalization_death_headshot : _vocalization_death_default;
    } else if (state->damage_major_timer == 0) {
        bool alive = unit->object.recent_body_damage > 0.0f;
        long ping;
        unit_check_ping_thresholds(unit_index, shield_damage, body_damage, &ping);
        major = ping == _unit_ping_hard;
        if (damage_type == _damage_category_falling)
            involuntary = _vocalization_pain_impact;
        else if (major) {
            if (alive) {
                if (((float)(random_seed_next(tls_random_seed()) >> 16) * (1.0f / 65535.0f)) < 0.6667f)
                    involuntary = _vocalization_pain_medium;
                else
                    involuntary = _vocalization_pain_major;
            }
            else
                involuntary = _vocalization_pain_shield;
        } else if (state->damage_minor_timer == 0 && state->damage_minor_sounds < 3) {
            if (!state->current.priority || ((float)(random_seed_next(tls_random_seed()) >> 16) * (1.0f / 65535.0f)) < 0.4f)
                involuntary = alive ? _vocalization_pain_default : _vocalization_pain_shield;
        }
    }
    if (involuntary != -1) {
        long sound_index = -1;
        short speech_type = died ? _dialogue_priority_death : _dialogue_priority_involuntary;
        short vocalization = ai_dialogue_get_involuntary_vocalization_index(involuntary);
        if (vocalization != -1 && unit_test_speech(unit_index, speech_type, vocalization, 0, &sound_index)) {
            unit_speech_item item;
            memset(&item, 0, sizeof(item));
            item.priority = (signed char)speech_type;
            item.vocalization_index = vocalization;
            item.sound_definition_index = sound_index;
            item.vocalization_record_index = -1;
            item.pause_time = (short)unit_dialogue_seconds_to_ticks_round(0.25f);
            unit_dialogue_information_packet_new(&item.ai);
            ::unit_speak(unit_index, &item);
            result = true;
        }
    }
    if (result) {
        if (major)
            state->damage_major_timer = (short)unit_dialogue_seconds_to_ticks_round(2.0f);
        else {
            state->damage_minor_timer = (short)unit_dialogue_seconds_to_ticks_round(0.5f);
            state->damage_minor_decay_timer = (short)unit_dialogue_seconds_to_ticks_round(1.5f);
            ++state->damage_minor_sounds;
            if (state->damage_minor_sounds == 3)
                state->damage_minor_timer = (short)unit_dialogue_seconds_to_ticks_round(2.0f);
        }
    }
    return result;
}

