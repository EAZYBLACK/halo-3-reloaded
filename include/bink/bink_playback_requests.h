#ifndef BINK_BINK_PLAYBACK_REQUESTS_H
#define BINK_BINK_PLAYBACK_REQUESTS_H

extern "C" void bink_playback_start(const char *full_pathname, long tag_index, unsigned long flags);
extern "C" void netdebug_upload_file(const char *remote_name, const char *path,
    void (*update_routine)(long current, long total), void (*completion_routine)(bool success, void *context), void *context);

#endif // BINK_BINK_PLAYBACK_REQUESTS_H
