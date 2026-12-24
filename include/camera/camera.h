#ifndef CAMERA_CAMERA_H
#define CAMERA_CAMERA_H

#include "camera/camera_mode_types.h"
#include "shell/shell.h"

// Functions defined in tu/blamlibxbox/camera.cpp that other units call.

extern "C" void start_menu_screen_widget_close_start_menu(void);
unsigned char camera_input_inhibited(e_controller_index controller_index);

#endif // CAMERA_CAMERA_H
