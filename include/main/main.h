#ifndef MAIN_MAIN_H
#define MAIN_MAIN_H

// Functions defined in tu/blamlibxbox/main.cpp.

void publish_waiting_gamestate();
#include "main/main_render_resources.h"
void process_published_game_state(bool value);
void main_switch_zone_set(long zone_set_index);
void main_reset_zone_requests(long zone_set_index);
unsigned char main_kick_startup_masking_sequence(unsigned char use_alpha_texture);
bool main_startup_sequence(void);
void __tls_set_g_main_gamestate_timing_data_allocator(void *allocator);
void __tls_set_g_water_interaction_event_allocator(void *allocator);
void main_loop_body();
void main_loop_body_single_threaded();
void main_loop();
void main_halt_and_display_errors();

struct s_main_block_writer;

extern "C" unsigned char main_events_pending(void);
extern "C" void main_status(const char *status_type, const char *format, ...);
#include "main/main_idle.h"
extern "C" void main_activate_designer_zone(int bit_index);
void main_deactivate_cinematic_zone(int bit_index);
extern "C" void main_activate_cinematic_zone_for_debugging(int bit_index);
void main_prepare_for_switch_zone_set(int actor_index);
extern "C" void crash_uploading_render_pregame_safe(const char *text);
extern "C" int minidump_writer_write_memory_inclusive_internal_no_committed(s_main_block_writer *writer);
extern "C" int minidump_writer_write_memory_inclusive_internal_committed(s_main_block_writer *writer);
extern "C" int minidump_writer_write_memory_fulldump_internal_committed(s_main_block_writer *writer);
extern "C" int minidump_writer_write_memory_exclusive_internal_committed(s_main_block_writer *writer);
extern "C" void main_loop_pregame();
extern "C" void main_halt_and_catch_fire(void);
extern "C" long exceptions_update(void);

struct s_main_stream_block;

void __tls_set_g_main_render_timing_data_allocator(void *address);
void main_thread_combine_timing_data(void *address);
extern "C" const char *main_get_exception_name(unsigned long status);
extern "C" void main_crash_handle_minidump_upload(bool minidump_success, void *context);
extern "C" int write_crash_text_buffer_to_disk();
extern "C" void crash_user_input_upload_now(const char *source, long size);
extern "C" bool minidump_writer_should_ignore_memory_region(s_main_block_writer *writer, unsigned long start, long length);
extern "C" void main_encode_stream_block(s_main_stream_block *data);
extern "C" void main_encode_pair_entry(unsigned __int64 *data);
struct s_controller_signin_cache_entry;
extern "C" bool main_update_signin_cache_entry(s_controller_signin_cache_entry *signin_cache, long controller_index);
extern "C" void main_update_signin_cache(s_controller_signin_cache_entry *signin_cache);
extern "C" void main_update_profile_rank_grade(s_controller_signin_cache_entry *signin_cache);
extern "C" void main_update_campaign_achievements(s_controller_signin_cache_entry *signin_cache);
extern "C" bool minidump_writer_write_memory_region(s_main_block_writer *writer, const char *memory, long length);
void main_loop_exit();
void main_loop_enter();
extern "C" void main_loop_pregame_show_progress_screen();
void main_loop_process_global_state_changes();
extern "C" bool minidump_writer_write_internal(s_main_block_writer *writer);
struct s_thread_exception_record;
extern "C" long main_write_crash_minidump(unsigned long flags, const char *path, long exception_code, s_thread_exception_record *exception_record);
extern "C" void main_demand_update();

// Data defined in tu/blamlibxbox/main.cpp that other units use.

class c_interlocked_long;

extern c_interlocked_long g_render_thread_enabled;

extern "C" void main_reset_saved_film_state(void);
#endif // MAIN_MAIN_H
