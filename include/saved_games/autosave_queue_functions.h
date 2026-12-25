#ifndef SAVED_GAMES_AUTOSAVE_QUEUE_FUNCTIONS_H
#define SAVED_GAMES_AUTOSAVE_QUEUE_FUNCTIONS_H

#include "shell/shell_types.h"

struct c_screenshots_handler;
long screenshots_handler_begin_screenshot_load(c_screenshots_handler *queue, e_controller_index screenshot_index);

#endif // SAVED_GAMES_AUTOSAVE_QUEUE_FUNCTIONS_H
