#ifndef BINK_BINK_PLAYBACK_H
#define BINK_BINK_PLAYBACK_H

// Functions defined in tu/blamlibxbox/bink_playback.cpp.

bool netdebug_initialize(const char *title_string, const char *build_identifier_string, const char *system_identifier_string);

union rectangle2d;

extern "C" bool bink_playback_is_playing(void);
extern "C" void bink_playback_render(void);
extern "C" void bink_playback_stop(void);
extern "C" void play_bink_movie(long index);
extern "C" void play_bink_movie_from_tag(long tag_index);
extern "C" bool predict_bink_movie_fullpath(const char *fullpath, long tag_index, unsigned long flags);
extern "C" void bink_prediction_update(void);
extern "C" bool bink_is_idle_and_drive_empty(void);
extern "C" void bink_playback_start_internal(unsigned int flags);
extern "C" void attract_mode_start(void);
extern "C" void bink_display_frame(const rectangle2d *rect);
extern "C" void bink_playback_update(void);

enum e_map_memory_configuration;
struct _bink_globals;
struct s_bink_prediction_message;
struct s_bink_runtime;

extern "C" void bink_playback_memory_dispose(void);
extern "C" void bink_playback_memory_initialize(e_map_memory_configuration map_configuration);
extern "C" void bink_playback_terminate(void);
void bink_free(void *memory_block);
void *bink_alloc(unsigned int size_in_bytes);
bool bink_thread_get_prediction_message(s_bink_runtime *bink_runtime, s_bink_prediction_message *out_prediction_message);
extern "C" unsigned long bink_xmp_query_drive_empty(int *empty);
extern "C" unsigned long bink_xmp_send_message(unsigned long message, void *parameter0, void *parameter1);
extern "C" void bink_playback_build_log_filename(const char *);
bool prepare_bink_movie_for_playback_async(s_bink_runtime *bink_runtime, const s_bink_prediction_message *predict_message);
extern "C" void bink_draw_frame(void);
extern "C" void bink_playback_update_internal(long render_time_update);
extern "C" void bink_setup_rasterizer(long index);
extern "C" void bink_playback_prepare_for_game_state_load(void);

// Data defined in tu/blamlibxbox/bink_playback.cpp that other units use.
extern _bink_globals bink_globals;

void bink_playback_initialize();
void bink_playback_dispose(void);
extern "C" void bink_playback_initialize_for_new_map(void);
void bink_playback_dispose_from_old_map();
extern "C" void bink_playback_prepare_for_new_zone_set(unsigned long, unsigned long new_structure_bsp_mask);

#endif // BINK_BINK_PLAYBACK_H
