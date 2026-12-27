#ifndef SAVED_GAMES_AUTOSAVE_QUEUE_TYPES_H
#define SAVED_GAMES_AUTOSAVE_QUEUE_TYPES_H

#include "saved_games/autosave_queue_functions.h"

#include "interface/gui_simple_selected_item.h"
#include "tag_files/file_reference.h"
#include "multithreading/synchronized_value.h"
#include <stddef.h>
#include <string.h>

class c_gui_saved_screenshot_selected_item : public c_gui_simple_selected_item
{
public:
    c_gui_saved_screenshot_selected_item();
    c_gui_saved_screenshot_selected_item(const s_saved_game_item_metadata *metadata, const char *author,
        unsigned __int64 date, unsigned __int64 size_in_bytes, e_gui_selected_item_location location,
        long controller_index, const s_file_reference *file_reference, bool corrupt);
    __forceinline c_gui_saved_screenshot_selected_item(const c_gui_saved_screenshot_selected_item &other) :
        c_gui_simple_selected_item(other)
    {
        m_controller_index = other.m_controller_index;
        m_file_reference = other.m_file_reference;
        memcpy(m_author, other.m_author, sizeof(m_author));
        m_date = other.m_date;
        m_size_in_bytes = other.m_size_in_bytes;
        m_list_item_index = other.m_list_item_index;
    }
    c_gui_saved_screenshot_selected_item &operator=(const c_gui_saved_screenshot_selected_item &other);
    virtual bool get_file_path(char *path, long maximum_characters) const;
    void set_corrupt(bool corrupt) { m_corrupt = corrupt; }

    long m_controller_index;
    s_file_reference m_file_reference;
    char m_author[16];
    unsigned __int64 m_date;
    unsigned __int64 m_size_in_bytes;
    long m_list_item_index;
};

struct s_autosave_queue_file_header;

// What the handler is busy with.
enum e_screenshots_handler_task
{
    _screenshots_handler_task_none,
    _screenshots_handler_task_enumerate,
    _screenshots_handler_task_load,
    _screenshots_handler_task_delete,
    _screenshots_handler_task_change_title_description
};

struct c_screenshots_handler
{
    // match: 0x2328b8: defer the lock and completion stores until after the manager pointer is published.
    __forceinline c_screenshots_handler()
        : m_initialized(false), m_reference_count(0),
          m_task_success(c_synchronized_long::s_defer_initialization()),
          m_task_done(c_synchronized_long::s_defer_initialization()) {}

    bool m_initialized;
    volatile long m_reference_count; // Bitmap storage manager retains/releases the queue at +4.
    c_gui_saved_screenshot_selected_item m_saved_screenshots[50];
    long m_saved_screenshot_count;
    long m_screenshots_handler_task;
    long m_screenshot_async_task;
    c_synchronized_long m_task_success;
    c_synchronized_long m_task_done;
    long m_controller_index;
    unsigned char m_enumeration_complete;
    long m_screenshot_load_content_item_index;
    s_autosave_queue_file_header *m_screenshot_load_buffer;
    unsigned long m_screenshot_load_buffer_length;
    unsigned long m_screenshot_load_file_size;
    long m_screenshot_load_index;
    long m_loaded_screenshot_index;
    unsigned char m_loaded_screenshot_valid;
    wchar_t m_screenshot_name[16];
    bool m_screenshot_name_renamed;
    wchar_t m_screenshot_description[128];
    bool m_screenshot_description_renamed;
    long m_renamed_screenshot_index;
};

typedef char autosave_queue_bitmap_index_offset[
    (sizeof(void *) != 4 || ((offsetof(c_gui_saved_screenshot_selected_item, m_list_item_index) == 0x2c8))) ? 1 : -1];
typedef char autosave_queue_bitmap_failed_offset[(sizeof(void *) != 4 || ((offsetof(c_gui_saved_screenshot_selected_item, m_corrupt) == 0x15))) ? 1 : -1];
typedef char autosave_queue_entry_type_offset[(sizeof(void *) != 4 || ((offsetof(c_gui_saved_screenshot_selected_item, m_selection_type) == 8))) ? 1 : -1];
typedef char autosave_queue_entry_metadata_offset[(sizeof(void *) != 4 || ((offsetof(c_gui_saved_screenshot_selected_item, m_metadata) == 0x18))) ? 1 : -1];

typedef char autosave_queue_entry_size[(sizeof(void *) != 4 || ((sizeof(c_gui_saved_screenshot_selected_item) == 0x2d0))) ? 1 : -1];
typedef char autosave_queue_items_offset[(offsetof(c_screenshots_handler, m_saved_screenshots) == 8) ? 1 : -1];
typedef char autosave_queue_count_offset[(sizeof(void *) != 4 || ((offsetof(c_screenshots_handler, m_saved_screenshot_count) == 0x8ca8))) ? 1 : -1];
typedef char autosave_queue_selected_offset[(sizeof(void *) != 4 || ((offsetof(c_screenshots_handler, m_loaded_screenshot_index) == 0x8cd8))) ? 1 : -1];
typedef char autosave_queue_selection_valid_offset[(sizeof(void *) != 4 || ((offsetof(c_screenshots_handler, m_loaded_screenshot_valid) == 0x8cdc))) ? 1 : -1];

#endif
