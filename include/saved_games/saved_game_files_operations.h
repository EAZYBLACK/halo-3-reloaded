#ifndef INCLUDE_SAVED_GAMES_SAVED_GAME_FILES_OPERATIONS_H
#define INCLUDE_SAVED_GAMES_SAVED_GAME_FILES_OPERATIONS_H

#include "cseries/async_types.h"
#include "saved_games/game_content_types.h"
#include "saved_games/metadata_file_type.h"
class c_synchronized_long;
struct s_file_reference;
#include "saved_games/saved_game_item_metadata.h"
struct s_saved_game_item_metadata;

// values of s_copy_file_task::state
enum e_copy_file_work_state
{
    _copy_file_task_state_create_src = 0,
    _copy_file_task_state_create_dst,
    _copy_file_task_state_read,
    _copy_file_task_state_write,
    _copy_file_task_close,
    k_number_of_copy_file_work_states
};

struct s_saved_game_file_copy_task
{
    long state;
    long controller_index;
    s_file_reference *source;
    s_file_reference *destination;
    s_saved_game_item_metadata *metadata;
    long content_item_index;
    unsigned long file_size;
    c_synchronized_long *completion;
};

typedef char saved_game_file_copy_task_size[(sizeof(void *) != 4 || ((sizeof(s_saved_game_file_copy_task) == 0x20))) ? 1 : -1];

extern "C" bool saved_game_files_get_default_film_save_name(long controller_index, unsigned long type, const wchar_t *first_string, const wchar_t *second_string,
    long campaign_difficulty, long unused, wchar_t *output);
extern "C" long saved_game_files_read(long controller_index, long content_item_index, void *buffer, unsigned long buffer_size,
    c_synchronized_long *success, c_synchronized_long *done);
extern "C" long saved_game_files_write(long controller_index, long content_item_index, long game_file_type, const void *buffer,
    unsigned long buffer_size, c_synchronized_long *success, void *done);
extern "C" bool saved_game_files_create_saved_game_file_reference(long controller_index, e_game_content_type content_type,
    const wchar_t *display_name, const char *file_name, s_file_reference *out_file, long *out_content_item_index);
extern "C" void saved_game_item_metadata_initialize(s_saved_game_item_metadata *out, unsigned int controller_index, int file_type, const wchar_t *in_name,
    const wchar_t *in_description, unsigned __int64 unique_id, unsigned __int64 size_in_bytes);
#include "saved_games/saved_game_files_metadata.h"
extern "C" e_async_completion autosave_queue_copy_to_content_item_callback(s_saved_game_file_copy_task *task);


extern "C" long saved_game_files_create(int controller_index, const unsigned short *display_name, int game_file_type,
    c_synchronized_long *success, c_synchronized_long *done, c_synchronized_long *new_content_item_index);

#endif // INCLUDE_SAVED_GAMES_SAVED_GAME_FILES_OPERATIONS_H
