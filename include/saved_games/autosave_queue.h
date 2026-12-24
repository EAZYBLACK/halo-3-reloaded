#ifndef SAVED_GAMES_AUTOSAVE_QUEUE_H
#define SAVED_GAMES_AUTOSAVE_QUEUE_H

#include "cseries/async_types.h"
#include "shell/shell_types.h"
#include "saved_games/autosave_queue_functions.h"

// Functions defined in tu/blamlibxbox/autosave_queue.cpp.

struct s_autosave_queue;

extern "C" long g_saved_game_category_size_limits[];

extern "C" void levels_begin_dlc_enumeration(void);
extern "C" bool screenshots_handler_begin_screenshot_delete(s_autosave_queue *queue, long item_index);
extern "C" bool screenshots_handler_begin_screenshot_change_title_description(s_autosave_queue *queue, long item_index, const wchar_t *name, const wchar_t *description);
extern "C" void screenshots_handler_update(s_autosave_queue *queue);

struct s_autosave_queue_enumeration_task;
struct s_file_reference;

#if defined(_XBOX) && !defined(__clang__)
// The Xbox symbol is mangled with a bool return; elsewhere this returns e_async_completion.
bool levels_dlc_enumeration_callback(s_autosave_queue_enumeration_task *task);
#else
e_async_completion levels_dlc_enumeration_callback(s_autosave_queue_enumeration_task *task);
#endif
extern "C" bool saved_game_files_filename_match(long category, const s_file_reference *reference);
extern "C" void screenshots_handler_update_screenshot_enumeration(s_autosave_queue *queue);

extern "C" void delete_incomplete_files();

#endif // SAVED_GAMES_AUTOSAVE_QUEUE_H
