#ifndef MAIN_MAIN_TIME_H
#define MAIN_MAIN_TIME_H

// Functions defined in tu/blamlibxbox/main_time.cpp.

bool main_time_is_throttled();
void main_time_globals_post_copy_update(void *new_address);
void main_time_reset();
void main_time_restore(long game_state_flags);
int main_time_get_vblank_rate();
void __tls_set_g_game_save_globals_allocator(void *new_address);
#if !defined(_XBOX) || defined(__clang__)
bool main_time_wait_for_frame();
#endif
void main_time_throttle(__int64 target_display_vblank_index);
float main_time_update();
extern "C" void main_time_mark_publishing_start_time(void);

struct s_main_time_globals;

void __tls_set_g_main_time_globals(s_main_time_globals *globals);

// Lag-counter labels and the shared counter submission entry point.
extern "C" {
extern char k_main_time_input_lag_name[];
extern char k_main_time_camera_lag_name[];
void pix_add_named_counter(float lag, const char *name, ...);
}

#endif // MAIN_MAIN_TIME_H
