#ifndef INTERFACE_GUI_SCREENS_CAMPAIGN_GUI_SCREEN_DOWNLOAD_WIDGET_H
#define INTERFACE_GUI_SCREENS_CAMPAIGN_GUI_SCREEN_DOWNLOAD_WIDGET_H

#include "interface/gui_screens/campaign/gui_screen_screenshot_viewer.h"
#include "networking/logic/storage/network_http_buffer_downloader.h"
#include "networking/online/online_file_work_item_types.h"
#include <stddef.h>

class c_screenshots_file_share_previewer_screen_widget : public c_screenshots_screen_widget_base
{
public:
    // values of c_screenshots_file_share_previewer_screen_widget::m_state
    enum e_preview_state
    {
        _preview_state_none = 0,
        _preview_state_staging,
        _preview_state_downloading,
        _preview_state_done
    };

    __forceinline c_screenshots_file_share_previewer_screen_widget(long name) : c_screenshots_screen_widget_base(name), m_state(_preview_state_none) {}

    virtual void initialize();
    virtual void dispose();
    virtual void update(unsigned long current_milliseconds);
    virtual wchar_t *get_screenshot_title(wchar_t *buffer, long buffer_length);
    virtual wchar_t *get_screenshot_description(wchar_t *buffer, long buffer_length);

    __forceinline void setup(unsigned __int64 owner_xuid, unsigned __int64 share_xuid, long slot_index, const char *server_identifier,
        const s_online_file_description *description);

    unsigned __int64 m_owner_xuid;
    unsigned __int64 m_share_xuid;
    long m_slot_index;
    char m_server_identifier[33];
    s_online_file_description m_description;
    long m_state;
    c_http_stored_buffer_downloader<0x1000> m_request_downloader;
    c_http_stored_buffer_downloader<0x4d800> m_image_downloader;
    char m_uncompress_buffer[0x4d800];
    unsigned long m_uncompress_buffer_length;
};

typedef char download_filename_offset[(sizeof(void *) != 4 || ((offsetof(c_screenshots_file_share_previewer_screen_widget, m_server_identifier) == 0x1a9c))) ? 1 : -1];
typedef char download_description_offset[(sizeof(void *) != 4 || ((offsetof(c_screenshots_file_share_previewer_screen_widget, m_description) == 0x1ac0))) ? 1 : -1];
typedef char download_state_offset[(sizeof(void *) != 4 || ((offsetof(c_screenshots_file_share_previewer_screen_widget, m_state) == 0x1bc8))) ? 1 : -1];
typedef char download_manifest_offset[(sizeof(void *) != 4 || ((offsetof(c_screenshots_file_share_previewer_screen_widget, m_request_downloader) == 0x1bcc))) ? 1 : -1];
typedef char download_content_offset[(sizeof(void *) != 4 || ((offsetof(c_screenshots_file_share_previewer_screen_widget, m_image_downloader) == 0x325c))) ? 1 : -1];
typedef char download_decompressed_offset[(sizeof(void *) != 4 || ((offsetof(c_screenshots_file_share_previewer_screen_widget, m_uncompress_buffer) == 0x510ec))) ? 1 : -1];
typedef char download_screen_size[(sizeof(void *) != 4 || ((sizeof(c_screenshots_file_share_previewer_screen_widget) == 0x9e8f0))) ? 1 : -1];

#endif
