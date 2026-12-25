#ifndef INTERFACE_SCREENSHOT_CAPTURE_STORAGE_TYPES_H
#define INTERFACE_SCREENSHOT_CAPTURE_STORAGE_TYPES_H

#include "main/saved_camera.h"
#include "memory/data_types.h"
#include "multithreading/synchronized_value.h"
#include "saved_games/saved_film_slot_types.h"

struct s_screenshot_capture_storage
{
    __forceinline s_screenshot_capture_storage() {}
    __forceinline ~s_screenshot_capture_storage() {}

    c_saved_film_scratch_memory::s_system_data *slot;
    void *buffer;
    long texture_size;
    long slot_size;
    long aligned_texture_size;
    char *scratch_buffer;
    unsigned long scratch_size;
    void *secondary_buffer;
    long secondary_size;
    unsigned long data_size;
    bool valid;
    short row;
    short column;
    unsigned short width;
    short height;
    short rows_per_block;
    // TU2 (12070): filled by the screenshot capture (screenshot_to_memory) and written into the screenshot
    // file as the new 'scnc' chunk (s_blf_saved_screenshot::write_into_buffer).
    s_saved_camera saved_camera;
    c_synchronized_long lock;
};

#endif // INTERFACE_SCREENSHOT_CAPTURE_STORAGE_TYPES_H
