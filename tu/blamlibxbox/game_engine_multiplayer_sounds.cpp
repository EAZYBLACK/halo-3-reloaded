// OBJ: from the records 0x28da88 0x28dbc0 0x28dc28 0x28dd08 0x28de08 0x28ded0 0x28df00
// @compiler xdk6130
#include "game/game_time_inline.h"
// @flags /TP /O2 /Oc
// @address 0x29f2b8 game_engine_intialize_queued_sounds

#include <string.h>
#include "sound/game_sound.h"
#include "game/game_engine_multiplayer_sounds.h"
#include "sound/game_sound_types.h"
#include "sound/game_sound_impulse_parameters.h"
#include "saved_games/game_state_lock.h"

#include "game/game_time_types.h"
#include "game/game_engine_event_data.h"
#include "sound/sound_tracker.h"
// @address 0x20d7c0 ?unspatialized_impulse_sound_new@@YAJJM@Z
// @address 0x20e1d8 ?game_sound_impulse_new_internal@@YAJJPAUs_game_sound_impulse_internal_parameters@@@Z

// @address 0x8129d8 multiplayer_sound_globals
s_game_engine_multiplayer_sound_queue multiplayer_sound_globals;
// @address 0x36628 k_game_engine_multiplayer_sound_tracker
// @rdata 0x82036628..0x82036648
const s_sound_tracker k_game_engine_multiplayer_sound_tracker =
{
    0, 0, 0, 0, game_engine_on_announcer_sound_stop_proc, 0, 0, 0
};
// @rdata-end

// 0x28da88: records sound_index as a listener of the event's recent-sound slot, then queues the sound
// (or plays it now when queue is false) if it is new and valid.
// @address 0x29ef38 game_engine_play_multiplayer_sound
extern "C" void game_engine_play_multiplayer_sound(long sound_tag_index, long delay_in_ticks, const s_game_engine_event_data *event_data, bool is_announcer)
{
    s_recent_sound_event *recent = get_sound_event(event_data);
    bool inserted = false;
    long index = 0;
    for (; index < 4; index++)
    {
        if (recent->sound_indices[index] == sound_tag_index)
            break;
        if (recent->sound_indices[index] == -1)
        {
            inserted = true;
            recent->sound_indices[index] = sound_tag_index;
            break;
        }
    }
    bool add = inserted;
    if (event_data->event_type == _game_engine_event_type_general && (event_data->event == _game_engine_general_event_respawn_tick || event_data->event == _game_engine_general_event_respawn_final_tick))
        add = true;
    if (add && sound_tag_index != -1)
    {
        if (is_announcer)
        {
            long count = multiplayer_sound_globals.sound_queue_count;
            if (count >= 5)
            {
                remove_stale_sounds();
                count = multiplayer_sound_globals.sound_queue_count;
            }
            if ((unsigned long)count > 4)
                return;
            multiplayer_sound_globals.sound_queue[count].sound_tag_index = sound_tag_index;
            multiplayer_sound_globals.sound_queue[multiplayer_sound_globals.sound_queue_count].delay_ticks = (short)delay_in_ticks;
            multiplayer_sound_globals.sound_queue[multiplayer_sound_globals.sound_queue_count].queued_tick = game_time_get();
            multiplayer_sound_globals.sound_queue_count = multiplayer_sound_globals.sound_queue_count + 1;
            return;
        }
        unspatialized_impulse_sound_new(sound_tag_index, 1.0f);
    }
}

// @address 0x29f070 remove_sound_from_queue
extern "C" long remove_sound_from_queue(long queue_index)
{
    multiplayer_sound_globals.sound_queue_count--;
    for (; queue_index < multiplayer_sound_globals.sound_queue_count; queue_index++)
        multiplayer_sound_globals.sound_queue[queue_index] = multiplayer_sound_globals.sound_queue[queue_index + 1];
    return queue_index;
}

// 0x28dc28: the queued sounds that have waited out their delay are dropped.
// @address 0x29f0d8 remove_stale_sounds
extern "C" void remove_stale_sounds()
{
    long index = 0;
    long count = multiplayer_sound_globals.sound_queue_count;
    while (index < count)
    {
        s_queued_multiplayer_sound *entry = &multiplayer_sound_globals.sound_queue[index];
        if (!entry->playing && game_time_get() - entry->queued_tick + entry->delay_ticks >= (long)((float)game_tick_rate() * 5.0f + 0.5f))
        {
            remove_sound_from_queue(index);
            count = multiplayer_sound_globals.sound_queue_count;
        }
        else
            index++;
    }
}

extern "C" void game_engine_intialize_queued_sounds()
{
    memset(&multiplayer_sound_globals, 0, sizeof(multiplayer_sound_globals));
    multiplayer_sound_globals.sound_queue_count = 1;
    multiplayer_sound_globals.sound_queue[0].sound_tag_index = -1;
    multiplayer_sound_globals.sound_queue[0].playing = false;
    multiplayer_sound_globals.sound_queue[0].delay_ticks = (short)(long)((float)game_tick_rate() * 2.0f + 0.5f);
    multiplayer_sound_globals.sound_queue[0].queued_tick = game_time_get();
    for (long slot_index = 0; slot_index < 4; slot_index++)
        multiplayer_sound_globals.saved_events[slot_index].event_time = -1000;
}

void game_engine_on_announcer_sound_stop_proc(long source_identifier, long sound_datum_index, e_sound_event_stop_reason reason)
{
    if (!game_state_is_locked())
    {
        if (multiplayer_sound_globals.sound_queue[0].sound_datum_index == sound_datum_index)
            multiplayer_sound_globals.sound_queue[0].playing = false;
    }
}

// @address 0x29f3b0 ?get_sound_event@@YAPAUs_recent_sound_event@@PBUs_game_engine_event_data@@@Z


static __forceinline long get_event_hash(const s_game_engine_event_data *event)
{
    return event->event_type ^ (event->event << 16) ^ (event->cause_team_index << 4)
        ^ ~(event->effect_team_index << 8) ^ event->cause_player_index ^ ~event->effect_player_index;
}


s_recent_sound_event *get_sound_event(const s_game_engine_event_data *event_data)
{
    long lifetime = game_seconds_to_ticks_round(0.9f);
    long hash = get_event_hash(event_data);
    long current_time = game_time_get();
    long event_index = -1;
    long oldest_elapsed_time = -1;
    bool new_event = true;
    for (long index = 0; index < 4; ++index) {
        if (multiplayer_sound_globals.saved_events[index].hash == hash &&
            current_time - multiplayer_sound_globals.saved_events[index].event_time < lifetime) {
            event_index = index;
            new_event = false;
            break;
        } else {
            long elapsed_time = current_time - multiplayer_sound_globals.saved_events[index].event_time;
            if (elapsed_time > oldest_elapsed_time) {
                oldest_elapsed_time = elapsed_time;
                event_index = index;
            }
        }
    }
    multiplayer_sound_globals.saved_events[event_index].event_time = current_time;
    if (new_event) {
        multiplayer_sound_globals.saved_events[event_index].hash = hash;
        memset(multiplayer_sound_globals.saved_events[event_index].sound_indices, -1,
            sizeof(multiplayer_sound_globals.saved_events[event_index].sound_indices));
    }
    return &multiplayer_sound_globals.saved_events[event_index];
}

// 0x28dd08: the queued sound at the head of the queue plays once its delay has run out (its impulse handle goes into
// the entry); otherwise the delay counts down, and an idle head entry is dropped from the queue.
static __forceinline long game_engine_multiplayer_sound_impulse_new(long sound_index, float scale, const s_sound_tracker *tracking)
{
    s_game_sound_impulse_internal_parameters parameters;
    parameters.valid_overrides = 0;
    parameters.source.volume_type_value = _sound_volume_sphere;
    parameters.source.flags = 0;
    parameters.source.spatialization = 0;
    parameters.source.scale = scale;
    parameters.source.gain_db = 0;
    parameters.object_index = -1;
    parameters.playback_designator = -1;
    parameters.attachment_data = 0;
    parameters.tracker = tracking;
    parameters.deterministic_permutation = 0;
    return game_sound_impulse_new_internal(sound_index, &parameters);
}

// @address 0x29f1b8 ?game_engine_update_multiplayer_sound@@YAXXZ
void game_engine_update_multiplayer_sound(void)
{
    remove_stale_sounds();
    if (multiplayer_sound_globals.sound_queue_count != 0)
    {
        short delay = multiplayer_sound_globals.sound_queue[0].delay_ticks;
        if (delay >= 0)
        {
            short next_delay = (short)(delay - 1);
            multiplayer_sound_globals.sound_queue[0].delay_ticks = next_delay;
            if (next_delay == -1)
            {
                long sound_index = multiplayer_sound_globals.sound_queue[0].sound_tag_index;
                long impulse = -1;
                if (sound_index != -1)
                    impulse = game_engine_multiplayer_sound_impulse_new(sound_index, 1.0f, &k_game_engine_multiplayer_sound_tracker);
                multiplayer_sound_globals.sound_queue[0].sound_datum_index = impulse;
                if (impulse != -1)
                    multiplayer_sound_globals.sound_queue[0].playing = true;
            }
            return;
        }
        if (!multiplayer_sound_globals.sound_queue[0].playing)
            remove_sound_from_queue(0);
    }
}
