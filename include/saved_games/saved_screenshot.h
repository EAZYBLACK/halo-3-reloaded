#ifndef SAVED_GAMES_SAVED_SCREENSHOT_H
#define SAVED_GAMES_SAVED_SCREENSHOT_H

#include "main/saved_camera.h"
#include "networking/tools/blf_header_types.h"
#include "saved_games/saved_film_recording_types.h"

// TU2 (12070): the screenshot's camera, written by the capture (screenshot_to_memory), stored in a
// new 'scnc' chunk (version 2.1, 0x170 bytes) between the content header and the 'scnd' data chunk.
struct s_blf_chunk_saved_screenshot_camera
{
    s_blf_header header;
    long dummy_data_size;
    s_saved_camera camera;
    long game_time;
    long film_tick;
};

// The front of a saved screenshot's file: the usual saved-game chunks, the camera, then the header of the picture itself.
struct s_blf_saved_screenshot : public s_blffile_saved_game_file
{
    __forceinline s_blf_saved_screenshot() {}
    static void write_into_buffer(char *data, long data_size, e_controller_index controller_index, long saved_game_file_type,
        const wchar_t *name, const wchar_t *description, __int64 size, long length_in_seconds, const s_saved_camera *saved_camera);

    s_blf_chunk_saved_screenshot_camera screenshot_camera;
    s_blf_header screenshot;
    long data_size;
};

typedef char saved_film_screenshot_camera_chunk_size[(sizeof(s_blf_chunk_saved_screenshot_camera) == 0x170) ? 1 : -1];
typedef char saved_film_screenshot_header_size[(sizeof(s_blf_saved_screenshot) == 0x2b8) ? 1 : -1];

#endif // SAVED_GAMES_SAVED_SCREENSHOT_H
