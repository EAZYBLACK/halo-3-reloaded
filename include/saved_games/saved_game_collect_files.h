#ifndef SAVED_GAMES_SAVED_GAME_COLLECT_FILES_H
#define SAVED_GAMES_SAVED_GAME_COLLECT_FILES_H

#include "tag_files/files_windows_types.h"
#include "multithreading/synchronized_value.h"
#include <stddef.h>
#include "tag_files/file_reference.h"
#include "tag_files/file_last_modification_date.h"
#include "saved_games/saved_game_item_metadata_packed.h"

// The same memory as s_saved_game_item_enumeration_data (interface/gui_screens/start_menu/panes/hq_service_record_file_share/gui_start_menu_hq_service_record_file_share_choose_item.h), seen the way the code here uses it.
struct s_saved_game_queue_item
{
    s_file_reference file;
    long state;
    s_saved_game_item_metadata_packed metadata;
    s_file_last_modification_date modification_date;
};

typedef char saved_game_queue_metadata_offset[(sizeof(void *) != 4 || ((offsetof(s_saved_game_queue_item, metadata) == 0x118))) ? 1 : -1];

typedef char saved_game_queue_item_size[(sizeof(void *) != 4 || ((sizeof(s_saved_game_queue_item) == 0x218))) ? 1 : -1];

// The original calls this c_autosave_queue_enumerator.
struct s_saved_game_queue
{
    s_saved_game_queue() : m_state(0), m_enumerated_file_count(0), m_dequeued_item_count(0), done(1), m_async_cancelled(0) {}
    s_saved_game_queue(long initial_category, long initial_thread_id) :
        m_game_file_type(initial_category), m_state(0), m_enumerated_file_count(0), m_dequeued_item_count(0),
        thread_id(initial_thread_id), done(1), m_async_cancelled(0) {}

    long m_game_file_type;
    c_synchronized_long m_state;
    s_saved_game_queue_item m_enumerated_files[26];
    c_synchronized_long m_enumerated_file_count;
    c_synchronized_long m_dequeued_item_count;
    s_find_file_data m_find_file_data;
    long thread_id;
    c_synchronized_long done;
    c_synchronized_long m_async_cancelled;

    __forceinline bool has_items() const { return m_enumerated_file_count.peek() > m_dequeued_item_count.peek(); }
};

extern "C" void autosave_queue_enumerator_start(s_saved_game_queue *queue, long category);
extern "C" unsigned char autosave_queue_enumerator_dequeue_item(s_saved_game_queue *queue, s_saved_game_queue_item *item);

// match: 0x239548: write_map_autosave keeps count in r27 across the call; without it count spills to 80(r1), reloads into r11, frame saves r27.
extern "C" { __declspec(noalias) bool enumerate_synchronously( long category,
    s_saved_game_queue_item *items, long *file_sizes, long maximum_count, long *count, long *total_size); }

#endif // SAVED_GAMES_SAVED_GAME_COLLECT_FILES_H
