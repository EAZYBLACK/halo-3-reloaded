#ifndef SAVED_GAMES_CONTENT_CATALOGUE_TYPES_H
#define SAVED_GAMES_CONTENT_CATALOGUE_TYPES_H

struct s_content_catalogue_globals;
extern s_content_catalogue_globals g_content_catalogue_globals;

#include <stddef.h>
#include "saved_games/storage_device.h"
#include "saved_games/content_catalogue.h"
#include "saved_games/content_catalogue_task_types.h"
#include "saved_games/content_item_status_types.h"
#include "saved_games/content_catalogue_flush.h"
#include "saved_games/content_item_types.h"
#include "saved_games/game_content_types.h"
struct s_data_array;

class c_content_catalogue {
protected:
    void dispose_content_item_array();
    void content_enumeration_success(_XCONTENT_DATA *xcontent_data_array, long user_content_item_count, long dlc_content_item_count);
    friend class c_content_enumeration_overlapped_task;
public:
    // bits of c_content_catalogue::m_flags
    enum e_content_catalogue_flags
    {
        _need_to_enumerate_content_item_metadata_bit = 0,
        _enumeration_completed_bit,
        _render_debug_info_open_content_items_bit,
        _render_debug_info_all_content_items_bit,
        _dispose_recursion_lock_bit
    };

    c_content_catalogue();
    ~c_content_catalogue();
    s_content_item *content_item_try_and_get_by_file_reference(const s_file_reference *file, long *content_item_index) const;
    long content_item_try_and_get_personal_storage_item(const wchar_t *display_name);
    long find_content_item_index_from_name_and_type(const wchar_t *display_name, e_game_content_type game_content_type);
    bool begin_enumeration();
    void dispose();
    __forceinline void initialize(long controller_index);
public:
    __forceinline s_data_array *get_personal_storage_link() { return m_content_item_data_array; }
    __forceinline const s_content_item *get_content_item_for_deletion() const { return &m_content_item_to_delete; }
    __forceinline e_controller_index get_controller_index() const { return (e_controller_index)m_controller_index; }
    __forceinline c_content_item_overlapped_task *get_content_item_task() { return &m_content_item_task; }
    __forceinline void block_until_finished(const s_content_item *blocking_item, bool wait_for_enumeration_task, bool wait_for_content_item_task)
    { content_catalogue_block_until_finished(this, blocking_item, wait_for_enumeration_task, wait_for_content_item_task); }
    long m_controller_index;
    s_data_array *m_content_item_data_array;
    s_content_item *m_content_item_array;
    s_content_item m_content_item_to_delete;
    c_content_item_overlapped_task m_content_item_task;
    c_content_enumeration_overlapped_task m_enumeration_task;
    long m_enumeration_metadata_task;
    c_synchronized_long m_enumeration_metadata_complete;
    c_content_catalogue_flags m_flags;
};
struct s_content_catalogue_globals_base {
    __forceinline s_content_catalogue_globals_base(s_content_catalogue_globals *self)
    {
        // match: 0x293cd8: /INCLUDE root blocks singleton constant-propagation of this before member ctors
        __assume(self == &g_content_catalogue_globals);
    }
};
struct s_content_catalogue_globals : s_content_catalogue_globals_base {
    bool initialized;
    c_content_catalogue user_catalogues[4];
    c_storage_device user_storage_devices[4];
    s_content_catalogue_globals();
    __forceinline ~s_content_catalogue_globals() {}
};

typedef char content_catalogue_item_task_offset_check[(sizeof(void *) != 4 || ((offsetof(c_content_catalogue, m_content_item_task) == 0x250))) ? 1 : -1];
typedef char content_catalogue_enumeration_task_offset_check[
    (sizeof(void *) != 4 || ((offsetof(c_content_catalogue, m_enumeration_task) == 0x268))) ? 1 : -1];
typedef char content_user_catalogues_user_catalogues_offset_check[(offsetof(s_content_catalogue_globals, user_catalogues) == 8) ? 1 : -1];
typedef char content_catalogue_size_check[(sizeof(void *) != 4 || ((sizeof(c_content_catalogue) == 0x2a0))) ? 1 : -1];
typedef char content_catalogue_last_content_offset_check[(sizeof(void *) != 4 || ((offsetof(c_content_catalogue, m_enumeration_metadata_task) == 0x290))) ? 1 : -1];
typedef char content_catalogue_flags_offset_check[(sizeof(void *) != 4 || ((offsetof(c_content_catalogue, m_flags) == 0x298))) ? 1 : -1];


static __forceinline s_content_catalogue_globals &content_catalogues() { return g_content_catalogue_globals; }


#endif
