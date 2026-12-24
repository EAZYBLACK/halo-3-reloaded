#ifndef INTERFACE_GUI_SCREEN_TAKE_SCREENSHOT_EXTERNS_H
#define INTERFACE_GUI_SCREEN_TAKE_SCREENSHOT_EXTERNS_H

// External dependencies used by gui_screen_take_screenshot.
template<long k_maximum_count> class c_static_wchar_string;
struct s_data_array;
struct levels_map_datum;
class c_content_catalogue;
enum e_controller_index;
enum e_async_completion;
struct s_async_task;

extern "C" void string_list_get_interface_string(long tag_index, long string_id, c_static_wchar_string<1024> *string);
extern "C" bool levels_try_and_get_by_map_id(s_data_array *data, int unique_id, levels_map_datum *definition);
extern "C" bool content_catalogue_verify_name_or_show_error(c_content_catalogue *catalogue, e_controller_index controller, const wchar_t *name, long content_type);
extern "C" e_async_completion create_and_copy_to_content_item_callback(s_async_task *task);

struct c_screenshots_uploader;
struct s_file_reference;
extern "C" long D3DDevice_IsFencePending(long fence);
extern "C" void saved_film_encode_screenshot_header(char *buffer, long size, e_controller_index controller, long content_type,
    const wchar_t *title, const wchar_t *description, __int64 length, long flags, const void *camera_data);
extern "C" long screenshots_uploader_begin_screenshot_upload(c_screenshots_uploader *playback, e_controller_index controller, long content_index,
    const s_file_reference *source, unsigned __int64 game_instance);

extern "C" {

extern c_screenshots_uploader *g_screenshots_uploader;

}

struct D3DBaseTexture;
#include "saved_games/saved_film_recording_types.h"
extern "C" {
long XGSetTextureHeader(unsigned long, unsigned long, unsigned long, long, long, long, long, long, long, D3DBaseTexture *, long *, long *);
unsigned char main_screenshot_start_capture(
    long width, long height, unsigned long texture_width, unsigned long texture_height, void *buffer, long buffer_size,
    void *camera_data, long volatile *lock);

}

#endif // INTERFACE_GUI_SCREEN_TAKE_SCREENSHOT_EXTERNS_H
