#ifndef BINK_BINK_PLAYBACK_H
#define BINK_BINK_PLAYBACK_H

// Functions defined in tu/blamlibxbox/bink_playback.cpp.

bool netdebug_initialize(const char *project_name, const char *build_version, const char *system_name);

union rectangle2d;

extern "C" bool bink_playback_is_playing(void);
extern "C" void bink_playback_render_first_frame(void);
extern "C" void bink_playback_stop(void);
extern "C" void play_bink_movie(long index);
extern "C" void play_bink_movie_from_tag(long index);
extern "C" bool predict_bink_movie_fullpath(const char *path, long index, unsigned long flags);
extern "C" void bink_prediction_update(void);
extern "C" bool bink_is_idle_and_drive_empty(void);
extern "C" void bink_playback_start_internal(unsigned int flags);
extern "C" void attract_mode_start(void);
extern "C" void bink_playback_render_rect(const rectangle2d *rect);
extern "C" void bink_playback_update(void);

enum e_map_memory_configuration;
struct _bink_globals;
struct s_bink_prediction_message;
struct s_bink_runtime;

extern "C" void bink_playback_memory_dispose(void);
extern "C" void bink_playback_memory_initialize(e_map_memory_configuration configuration);
extern "C" void bink_playback_terminate(void);
void bink_free(void *memory_block);
void *bink_alloc(unsigned int size);
bool bink_thread_get_prediction_message(s_bink_runtime *runtime, s_bink_prediction_message *message);
extern "C" unsigned long bink_xmp_query_drive_empty(int *empty);
extern "C" unsigned long bink_xmp_send_message(unsigned long message, void *parameter0, void *parameter1);
extern "C" void bink_playback_build_log_filename(const char *);
bool prepare_bink_movie_for_playback_async(s_bink_runtime *runtime, const s_bink_prediction_message *message);
extern "C" void bink_draw_frame(void);
extern "C" void bink_playback_update_internal(long unused);
extern "C" void bink_playback_bind_frame_textures(long index);
extern "C" void bink_playback_prepare_for_game_state_load(void);

// Data defined in tu/blamlibxbox/bink_playback.cpp that other units use.
extern _bink_globals bink_globals;

void bink_playback_initialize();
void bink_playback_dispose(void);
extern "C" void bink_playback_initialize_for_new_map(void);
void bink_playback_dispose_from_old_map();
extern "C" void bink_playback_prepare_for_new_zone_set(unsigned long, unsigned long load_flags);

#endif // BINK_BINK_PLAYBACK_H
