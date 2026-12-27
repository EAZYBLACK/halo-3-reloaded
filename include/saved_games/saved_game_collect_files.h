#ifndef SAVED_GAMES_SAVED_GAME_COLLECT_FILES_H
#define SAVED_GAMES_SAVED_GAME_COLLECT_FILES_H

#include "tag_files/files_windows_types.h"
#include "cseries/async.h"
#include "cseries/async_block.h"
#include "multithreading/synchronized_value.h"
#include "saved_games/saved_game_file_types.h"
#include <stddef.h>
#include "tag_files/file_reference.h"
#include "tag_files/file_last_modification_date.h"
#include "saved_games/saved_game_item_metadata.h"

enum e_autosave_queue_type
{
    _autosave_queue_type_game_variant = 0,
    _autosave_queue_type_map_variant,
    _autosave_queue_type_film,
    k_autosave_queue_type_count
};

struct s_saved_game_item_enumeration_data
{
    enum e_item_state
    {
        _item_state_none,
        _item_state_ready,
        _item_state_corrupt
    };

    s_file_reference file;
    long state;
    s_saved_game_item_metadata metadata;
    s_file_last_modification_date modification_date;
};

typedef char saved_game_item_enumeration_metadata_offset[(sizeof(void *) != 4 || ((offsetof(s_saved_game_item_enumeration_data, metadata) == 0x118))) ? 1 : -1];
typedef char saved_game_item_enumeration_date_offset[
    (sizeof(void *) != 4 || ((offsetof(s_saved_game_item_enumeration_data, modification_date) == 0x210))) ? 1 : -1];
typedef char saved_game_item_enumeration_size[(sizeof(void *) != 4 || ((sizeof(s_saved_game_item_enumeration_data) == 0x218))) ? 1 : -1];

// Lists the files of one kind in the autosave folder on another thread; the
// caller takes them out one at a time while the search is still going on.
class c_autosave_queue_enumerator
{
public:
    enum e_enumeration_state
    {
        _enumeration_state_none,
        _enumeration_state_starting,
        _enumeration_state_running,
        _enumeration_state_done
    };

    __forceinline c_autosave_queue_enumerator() :
        m_game_file_type(-1), m_state(_enumeration_state_none), m_enumerated_file_count(0), m_dequeued_item_count(0),
        m_async_task_id(-1), m_async_signal(1), m_async_cancelled(0) {}
    __forceinline ~c_autosave_queue_enumerator() { stop(); }

    void start(e_saved_game_file_type game_file_type);
    // Cancels the search and waits until it has ended.
    __forceinline void stop()
    {
        m_async_cancelled.set(1);
        internal_async_yield_until_done(&m_async_signal, simple_yield_function, 1, 0, 0, 0);
    }
    __forceinline bool is_busy() const { return m_state.peek() != _enumeration_state_none && m_state.peek() != _enumeration_state_done; }
    __forceinline bool are_items_available() const { return m_enumerated_file_count.peek() > m_dequeued_item_count.peek(); }
    bool dequeue_item(s_saved_game_item_enumeration_data *item);

private:
    static e_async_completion async_do_enumerate(s_async_task *work);

public:
    long m_game_file_type;
    c_synchronized_long m_state;
    s_saved_game_item_enumeration_data m_enumerated_files[26];
    c_synchronized_long m_enumerated_file_count;
    c_synchronized_long m_dequeued_item_count;
    s_find_file_data m_find_file_data;
    long m_async_task_id;
    c_synchronized_long m_async_signal;
    c_synchronized_long m_async_cancelled;
};

typedef char autosave_queue_enumerator_file_count_offset[(sizeof(void *) != 4 || ((offsetof(c_autosave_queue_enumerator, m_enumerated_file_count) == 0x3678))) ? 1 : -1];
typedef char autosave_queue_enumerator_find_file_offset[(sizeof(void *) != 4 || ((offsetof(c_autosave_queue_enumerator, m_find_file_data) == 0x3680))) ? 1 : -1];
typedef char autosave_queue_enumerator_task_id_offset[(sizeof(void *) != 4 || ((offsetof(c_autosave_queue_enumerator, m_async_task_id) == 0x3a08))) ? 1 : -1];
typedef char autosave_queue_enumerator_signal_offset[(sizeof(void *) != 4 || ((offsetof(c_autosave_queue_enumerator, m_async_signal) == 0x3a0c))) ? 1 : -1];
typedef char autosave_queue_enumerator_cancelled_offset[(sizeof(void *) != 4 || ((offsetof(c_autosave_queue_enumerator, m_async_cancelled) == 0x3a10))) ? 1 : -1];
typedef char autosave_queue_enumerator_size[(sizeof(void *) != 4 || ((sizeof(c_autosave_queue_enumerator) == 0x3a18))) ? 1 : -1];

// match: 0x239548: write_map_autosave keeps count in r27 across the call; without it count spills to 80(r1), reloads into r11, frame saves r27.
extern "C" { __declspec(noalias) bool enumerate_synchronously( long autosave_queue_type,
    s_saved_game_item_enumeration_data *autosave_items, long *autosave_items_size, long autosave_items_length, long *out_autosave_items_count, long *out_maximum_slot_size); }

#endif // SAVED_GAMES_SAVED_GAME_COLLECT_FILES_H
