#ifndef SAVED_GAMES_AUTOSAVE_QUEUE_H
#define SAVED_GAMES_AUTOSAVE_QUEUE_H

#include "cseries/async_types.h"
#include "shell/shell_types.h"
#include "saved_games/autosave_queue_functions.h"

// Functions defined in tu/blamlibxbox/autosave_queue.cpp.

struct c_screenshots_handler;

extern "C" long g_maximum_film_autosave_bytes[];

extern "C" void levels_begin_dlc_enumeration(void);
extern "C" bool screenshots_handler_begin_screenshot_delete(c_screenshots_handler *queue, long screenshot_index);
extern "C" bool screenshots_handler_begin_screenshot_change_title_description(c_screenshots_handler *queue, long screenshot_index, const wchar_t *screenshot_title, const wchar_t *screenshot_description);
extern "C" void screenshots_handler_update(c_screenshots_handler *queue);

struct s_autosave_queue_enumeration_task;
struct s_file_reference;

#if defined(_XBOX) && !defined(__clang__)
// The Xbox symbol is mangled with a bool return; elsewhere this returns e_async_completion.
bool levels_dlc_enumeration_callback(s_autosave_queue_enumeration_task *task);
#else
e_async_completion levels_dlc_enumeration_callback(s_autosave_queue_enumeration_task *task);
#endif
extern "C" bool saved_game_files_filename_match(long game_file_type, const s_file_reference *file);
extern "C" void screenshots_handler_update_screenshot_enumeration(c_screenshots_handler *queue);

extern "C" void autosave_queue_initialize_for_new_map();

#endif // SAVED_GAMES_AUTOSAVE_QUEUE_H
