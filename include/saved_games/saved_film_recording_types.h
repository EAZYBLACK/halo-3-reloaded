#ifndef SAVED_GAMES_SAVED_FILM_RECORDING_TYPES_H
#define SAVED_GAMES_SAVED_FILM_RECORDING_TYPES_H
#include <stddef.h>
#include "camera/observer_globals_types.h"
#include "cseries/async_double_buffer.h"
#include "memory/static_arrays.h"
#include "game/game_options.h"
#include "networking/tools/blf_chunk_author_types.h"
#include "saved_games/saved_game_item_metadata_packed.h"
#include "saved_games/saved_film_recording_state.h"
#include "saved_games/saved_film_runtime.h"
#include "tag_files/file_reference.h"
#include "camera/camera_mode_types.h"
#include "math/real_math_types.h"
enum e_map_memory_configuration;
class c_overlapped_task;
class c_saved_film;


struct s_blf_chunk_start_of_file
{
    s_blf_header header;
    short byte_order_mark;
    char file_type[32];
    char pad[2];

    __forceinline s_blf_chunk_start_of_file()
    {
        header.setup('_blf', sizeof(*this), 1, 2);
        byte_order_mark = -2;
        memset(file_type, 0, sizeof(file_type));
        for (long i = 0; i < 2; i++)
            pad[i] = 0;
    }
};


#pragma pack(push, 4)
struct s_blf_chunk_content_header
{
    s_blf_header header;
    unsigned short build_major;
    unsigned short build_minor;
    s_saved_game_item_metadata_packed metadata;

    s_blf_chunk_content_header();
};
#pragma pack(pop)

typedef char saved_film_content_header_size[(sizeof(s_blf_chunk_content_header) == 0x108) ? 1 : -1];
typedef char saved_film_content_header_metadata_offset[(offsetof(s_blf_chunk_content_header, metadata) == 0x10) ? 1 : -1];

// TU2 (12070): new last argument, the saved camera of the 'scnc' (screenshot camera) chunk.
struct s_saved_camera;
extern "C" void saved_film_encode_screenshot_header(char *buffer, long, e_controller_index, long, const wchar_t *, const wchar_t *, __int64, long, const s_saved_camera *);

class s_blffile_saved_game_file
{
public:
    s_blffile_saved_game_file();
    s_saved_game_item_metadata_packed &get_metadata() { return m_content_header.metadata; }
    const s_saved_game_item_metadata_packed &get_metadata() const { return m_content_header.metadata; }
private:
    friend class c_saved_film;
    friend void saved_film_encode_screenshot_header(char *, long, e_controller_index, long, const wchar_t *, const wchar_t *, __int64, long, const s_saved_camera *);
    friend bool saved_film_open_for_write(c_saved_film *, const char *, const s_game_options *, e_controller_index);
    friend bool saved_film_history_revert_internal(long index);
    s_blf_chunk_start_of_file m_start_of_file;
    s_blf_chunk_content_header m_content_header;
};




// blf chunks are packed to 4 (the game options inside sit at 0x2e4 in the saved-film globals, life_cycle_handler_in_game)
#pragma pack(push, 4)
struct s_blf_chunk_saved_film_header
{
    s_blf_header header;
    char pad_0c[4];
    char build_compatibility[32];
    long executable_type;
    long network_executable_version;
    long compatible_version;
    long language;
    long minor_version;
    bool minor_version_tracked;
    char pad_45[0x50 - 0x45];
    unsigned long map_signature_size;
    char map_signature_bytes[60];
    bool is_host_film;
    bool contains_gamestate;
    bool is_snippet;
    char pad_93[5];
    char session_id[128];
    game_options options;
    unsigned long recorded_time;
    long length_in_ticks;
    long snippet_start_tick;
    char pad_f934[0xfe6c - 0xf934];

    __forceinline s_blf_chunk_saved_film_header()
    {
        header.setup('flmh', sizeof(*this), 10, 1);
    }
};
#pragma pack(pop)

typedef char saved_film_header_size[(sizeof(s_blf_chunk_saved_film_header) == 0xfe6c) ? 1 : -1];
typedef char saved_film_header_build_compatibility_offset[(offsetof(s_blf_chunk_saved_film_header, build_compatibility) == 0x10) ? 1 : -1];
typedef char saved_film_header_map_signature_size_offset[(offsetof(s_blf_chunk_saved_film_header, map_signature_size) == 0x50) ? 1 : -1];
typedef char saved_film_header_session_id_offset[(offsetof(s_blf_chunk_saved_film_header, session_id) == 0x98) ? 1 : -1];
typedef char saved_film_header_options_offset[(offsetof(s_blf_chunk_saved_film_header, options) == 0x118) ? 1 : -1];
typedef char saved_film_header_recorded_time_offset[(offsetof(s_blf_chunk_saved_film_header, recorded_time) == 0xf928) ? 1 : -1];
typedef char saved_film_header_snippet_start_tick_offset[(offsetof(s_blf_chunk_saved_film_header, snippet_start_tick) == 0xf930) ? 1 : -1];

struct s_blf_chunk_saved_film_data
{
    s_blf_header header;

    __forceinline s_blf_chunk_saved_film_data()
    {
        header.setup('flmd', sizeof(*this), 1, 1);
    }
};

class s_blf_saved_film
{
public:
    s_blf_saved_film();
private:
    friend class c_saved_film;
    friend bool saved_film_open_for_write(c_saved_film *, const char *, const s_game_options *, e_controller_index);
    friend bool saved_film_history_revert_internal(long index);
    s_blffile_saved_game_file m_start;
    s_blf_chunk_author author;
    s_blf_chunk_saved_film_header film_header;
    s_blf_chunk_saved_film_data film_data;
};


class c_saved_film;

extern "C" bool saved_film_snippet_finished_revert_for_seek(long zone_set_index, const void *data, long data_size);

extern "C" {
bool saved_film_manager_read_update(long *output);
unsigned char saved_film_read_gamestate(c_saved_film *, long *, void *, long, long *, long *);
bool saved_film_write_data(c_saved_film *film, const void *data, long size);
bool saved_film_open_for_read(c_saved_film *film, const char *file_path, long controller_index, bool ignore_version);
bool saved_film_manager_open_film_for_reading(long controller_index, const char *name);
bool saved_film_manager_load_pending_gamestate_to_compressor(void);
void saved_film_manager_memory_initialize(e_map_memory_configuration configuration);
void saved_film_manager_write_simulation_update(const simulation_update *update);
}

class c_saved_film
{
public:
    c_saved_film();
    void reset_internal_state();
    __forceinline void dispose();
    bool close();
    long get_mode() const { return m_film_state; }
    const s_saved_game_item_metadata_packed *get_metadata() const
    {
        return &m_film_header.m_start.m_content_header.metadata;
    }
    const game_options *get_options() const { return &m_film_header.film_header.options; }
    __forceinline unsigned long get_content_name_size() const { return m_film_header.film_header.map_signature_size; }
    __forceinline const unsigned char *get_content_name() const { return reinterpret_cast<const unsigned char *>(m_film_header.film_header.map_signature_bytes); }
    __forceinline bool allocate_storage();
    __forceinline void write_game_state();
    bool header_valid(const s_blf_saved_film *film, bool ignore_version);
    bool read_simulation_update(const struct s_saved_film_update *update_header, simulation_update *update);
    long get_ticks_remaining() const
    {
        long tick = 0;
        if (m_film_state == 0)
            tick = m_film_header.film_header.length_in_ticks - m_current_tick;
        return tick;
    }
    long get_current_tick() const { return m_current_tick; }
    c_async_double_buffer *get_async_double_buffer() { return &m_async_double_buffer; }
    bool contains_gamestate() const { return m_film_header.film_header.contains_gamestate; }
    void set_snippet_start_tick(long start_tick)
    {
        m_film_header.film_header.is_snippet = true;
        m_film_header.film_header.snippet_start_tick = start_tick;
    }
private:
    friend bool saved_film_open_for_write(c_saved_film *, const char *, const s_game_options *, e_controller_index);
    friend bool saved_film_history_revert_internal(long index);
    friend bool saved_film_manager_read_update(long *output);
    friend unsigned char saved_film_read_gamestate(c_saved_film *, long *, void *, long, long *, long *);
    friend bool saved_film_write_data(c_saved_film *film, const void *data, long size);
    friend bool saved_film_open_for_read(c_saved_film *film, const char *file_path, long controller_index, bool ignore_version);
    friend bool saved_film_manager_open_film_for_reading(long controller_index, const char *name);
#ifdef HALO3_64BIT
    friend bool saved_film_is_recording_to_file(const s_file_reference *file);
#endif
    friend bool saved_film_manager_load_pending_gamestate_to_compressor(void);
    friend void saved_film_manager_memory_initialize(e_map_memory_configuration configuration);
    friend bool saved_film_write_simulation_update(c_saved_film *film, const simulation_update *update);
    friend void saved_film_manager_write_simulation_update(const simulation_update *update);
    friend void saved_film_manager_memory_dispose(void);
    friend void saved_film_encode_screenshot_header(char *, long, e_controller_index, long, const wchar_t *, const wchar_t *, __int64, long, const s_saved_camera *); // TU2
    friend bool saved_film_snippet_finished_revert_for_seek(long, const void *, long);
    bool write_game_state_internal(long zone_set_index, void *buffer, long size);
#ifdef HALO3_64BIT
    bool restore_variant_vtable();
#endif
    bool write_finish();
    bool read_data(void *data, long size);
    long m_film_state;
    s_blf_saved_film m_film_header;
    long m_start_of_film_data_offset;
    long m_current_film_offset;
    long m_current_tick;
    c_async_double_buffer m_async_double_buffer;
    s_file_reference m_file_reference;
    long m_content_controller_index;
    bool m_fatal_error_encountered_during_write;
    bool m_finalizing_film;
};

struct s_saved_film_snippet_player_state
{
    long camera_target_player_absolute_index;
    bool valid;
};
struct s_saved_film_manager_user_director_state
{
    union {
        s_observer_result observer_result;
        struct {
            real_point3d position;
            s_location location;
            real_vector3d velocity, angular_velocity, forward, up;
            float horizontal_field_of_view;
            s_observer_depth_of_field depth_of_field;
            float aspect_ratio;
            real_vector2d view_offset;
            float direction_error, vertical_field_of_view, field_of_view_scale;
        };
    };
    e_camera_mode camera_mode;
    long desired_camera_mode;
    s_saved_film_snippet_player_state player;
};

struct s_saved_film_snippet_globals
{
    __forceinline s_saved_film_snippet_globals() : camera_file(2) {}
    ~s_saved_film_snippet_globals() {}

    c_async_double_buffer camera_file;
    c_saved_film destination_film;
    union { char start_recording_director_state_bytes[0x200]; s_saved_film_manager_user_director_state start_recording_director_state[4]; };
    long recording_start_tick;
    long recording_stop_tick;
    c_static_wchar_string<16> snippet_name;
    c_static_wchar_string<128> snippet_description;
    c_overlapped_task *virtual_keyboard_task;
    long controller_index;
    long snippet_save_task_id;
    long snippet_content_item_index;
    c_synchronized_long snippet_save_done;
    c_synchronized_long snippet_save_success;
    unsigned char progress_spinner_active;
    long current_state;
};
typedef char saved_film_snippet_camera_result_offset[(offsetof(s_saved_film_manager_user_director_state, observer_result) == 0) ? 1 : -1];
typedef char saved_film_snippet_camera_mode_offset[(offsetof(s_saved_film_manager_user_director_state, camera_mode) == 0x70) ? 1 : -1];
typedef char saved_film_snippet_camera_player_offset[(offsetof(s_saved_film_manager_user_director_state, player) == 0x78) ? 1 : -1];
typedef char saved_film_recording_camera_size[(sizeof(s_saved_film_manager_user_director_state) == 0x80) ? 1 : -1];
typedef char saved_film_recording_recording_start_tick_offset[(sizeof(void *) != 4 || ((offsetof(s_saved_film_snippet_globals, recording_start_tick) == 0x10438))) ? 1 : -1];
typedef char saved_film_recording_camera_offset[(sizeof(void *) != 4 || ((offsetof(s_saved_film_snippet_globals, start_recording_director_state) == 0x10238))) ? 1 : -1];
typedef char saved_film_recording_current_state_offset[(sizeof(void *) != 4 || ((offsetof(s_saved_film_snippet_globals, current_state) == 0x1057c))) ? 1 : -1];
extern "C" s_saved_film_snippet_globals saved_film_snippet_globals;
#endif
