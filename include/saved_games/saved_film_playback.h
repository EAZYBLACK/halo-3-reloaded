#ifndef SAVED_GAMES_SAVED_FILM_PLAYBACK_H
#define SAVED_GAMES_SAVED_FILM_PLAYBACK_H

#include "shell/shell.h"
#include "networking/tools/http_stream.h"
#include "networking/logic/storage/network_http_buffer_downloader.h"
#include "networking/logic/storage/network_http_buffer_url.h"
#include "tag_files/file_reference.h"
#include <stddef.h>

// What the screenshot uploader is busy with.
enum e_screenshots_uploader_task
{
    _screenshots_uploader_task_none,
    _screenshots_uploader_task_upload
};

// Sends a finished screenshot to the player's file share.
struct c_screenshots_uploader
{
    c_http_post_source m_http_post_source;
    c_http_stored_buffer_downloader<1024> m_http_uploader;
    e_controller_index m_controller_index;
    long m_screenshots_uploader_task; // e_screenshots_uploader_task
    unsigned long m_screenshot_upload_time;
    s_network_http_buffer_url m_screenshots_uploader_url;
    long m_content_item_index;
    s_file_reference m_screenshot_file;
    unsigned char m_progress_spinner_active;
};
typedef char screenshots_uploader_size[(sizeof(void *) != 4 || ((sizeof(c_screenshots_uploader) == 0xdfc))) ? 1 : -1];
typedef char screenshots_uploader_task_offset[(sizeof(void *) != 4 || ((offsetof(c_screenshots_uploader, m_screenshots_uploader_task) == 0xbcc))) ? 1 : -1];
extern "C" c_screenshots_uploader *g_screenshots_uploader;

#endif
