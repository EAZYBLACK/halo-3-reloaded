#ifndef INTERFACE_GUI_SCREEN_TAKE_SCREENSHOT_EXTERNS_H
#define INTERFACE_GUI_SCREEN_TAKE_SCREENSHOT_EXTERNS_H

// External dependencies used by gui_screen_take_screenshot.
template<long k_maximum_count> class c_static_wchar_string;
struct s_data_array;
struct s_level_datum;
class c_content_catalogue;
enum e_controller_index;
enum e_async_completion;
struct s_async_task;

extern "C" void string_list_get_interface_string(long tag_index, long string, c_static_wchar_string<1024> *buffer);
extern "C" bool levels_try_and_get_by_map_id(s_data_array *data_array, int map_id, s_level_datum *level);
extern "C" bool content_catalogue_verify_name_or_show_error(c_content_catalogue *catalogue, e_controller_index controller, const wchar_t *display_name, long game_content_type);
extern "C" e_async_completion create_and_copy_to_content_item_callback(s_async_task *task);

struct c_screenshots_uploader;
struct s_saved_camera;
struct s_file_reference;
extern "C" long D3DDevice_IsFencePending(long fence);
extern "C" long screenshots_uploader_begin_screenshot_upload(c_screenshots_uploader *playback, e_controller_index controller, long content_index,
    const s_file_reference *source, unsigned __int64 game_instance);

extern "C" {

extern c_screenshots_uploader *g_screenshots_uploader;

}

struct D3DBaseTexture;
#include "saved_games/saved_film_recording_types.h"
#include "main/main_screenshot.h"
extern "C" {
long XGSetTextureHeader(unsigned long, unsigned long, unsigned long, long, long, long, long, long, long, D3DBaseTexture *, long *, long *);

}

#endif // INTERFACE_GUI_SCREEN_TAKE_SCREENSHOT_EXTERNS_H
