#ifndef INTERFACE_GUI_CUSTOM_BITMAP_STORAGE_H
#define INTERFACE_GUI_CUSTOM_BITMAP_STORAGE_H

// Functions defined in tu/interfacelibxbox/gui_custom_bitmap_storage.cpp that other units call.

#include "interface/gui_custom_bitmap_storage_item.h"
#include "interface/gui_custom_bitmap_storage_manager.h"
#include "memory/data_types.h"

struct c_screenshots_handler;
struct c_gui_custom_bitmap_widget;

extern "C" { extern c_gui_custom_bitmap_storage_manager g_gui_custom_bitmap_storage_manager; }

extern "C" c_screenshots_handler *g_screenshots_handler;

extern "C" c_screenshots_handler *screenshots_handler_acquire(long controller_index);
extern "C" bool screenshots_handler_build_image(
    c_screenshots_handler *queue, c_gui_custom_bitmap_widget *image, bool use_compressed_destination, long desired_aspect_ratio);
extern "C" void screenshots_handler_release(void);
extern "C" void screenshots_handler_terminate_with_extreme_prejudice(void);

#endif // INTERFACE_GUI_CUSTOM_BITMAP_STORAGE_H
