#ifndef SOUND_SOUND_CHANNEL_SUMMARY_TYPES_H
#define SOUND_SOUND_CHANNEL_SUMMARY_TYPES_H

struct sound_channel_summary
{
    short like_definition_count;
    short like_definition_channels[16];
    short maximum_instance_count;
    bool like_source_any_other_sound_started_playing_this_tick;
    short like_source_count;
    short like_source_channels[16];
    short maximum_source_instance_count;
};

#endif // SOUND_SOUND_CHANNEL_SUMMARY_TYPES_H
