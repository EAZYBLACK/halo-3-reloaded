#ifndef SOUND_SOUND_TRACKER_H
#define SOUND_SOUND_TRACKER_H

#include "sound/sound_event_callbacks.h"

struct s_sound_attachment_data;
struct s_cache_file_sound_permutation;
struct s_sound_output_parameters;

// Eight callback slots; the signatures are the March 2007 sound_effect_manager.obj callbacks that fill them.
struct s_sound_tracker
{
    bool (*track_proc)(long object_index, long definition_index, const void *parameters, s_sound_source *source);
    void (*notify_channel_proc)(long object_index, long definition_index, long sound_index, void *parameters);
    void (*notify_proc)(long object_index, const void *event_parameters, long definition_index, long pitch_range_index,
        const s_cache_file_sound_permutation *permutation, float channel_position);
    bool (*update_output_proc)(long object_index, long definition_index, const void *parameters, s_sound_output_parameters *output);
    void (*on_stop_proc)(long object_index, long sound_index, e_sound_event_stop_reason stop_reason);
    void (*on_scripted_stop_proc)(long object_index, long sound_index);
    // The looping-sound detail table fills this slot with are_detail_sounds_equivalent (two parameter blocks -> bool).
    bool (*is_equivalent_track_data_proc)(const void *parameters, const void *other_parameters);
    bool (*identifiers_are_equivalent)(long object_index, const void *parameters, long other_object_index, const void *other_parameters);
};
typedef char sound_event_callbacks_size[(sizeof(void *) != 4 || sizeof(s_sound_tracker) == 0x20) ? 1 : -1];
typedef char sound_event_update_offset[(sizeof(void *) != 4 || offsetof(s_sound_tracker, notify_proc) == 8) ? 1 : -1];
typedef char sound_event_spatialization_offset[(sizeof(void *) != 4 || offsetof(s_sound_tracker, update_output_proc) == 12) ? 1 : -1];
typedef char sound_tracker_layout_size[(sizeof(void *) != 4 || sizeof(s_sound_tracker) == 0x20) ? 1 : -1];

#endif
