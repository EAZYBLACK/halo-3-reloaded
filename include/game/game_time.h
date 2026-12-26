#ifndef GAME_GAME_TIME_H
#define GAME_GAME_TIME_H

enum e_game_time_holiday
{
    _game_time_holiday_none = 0,
    _game_time_holiday_new_years,
    _game_time_holiday_earth_day,
    _game_time_cinco_de_mayo,
    _game_time_holiday_american_independence,
    _game_time_holiday_bungie_day,
    _game_time_holiday_american_halloween,
    _game_time_holiday_veterans_day,
    _game_time_holiday_kenyan_independence,
    _game_time_holiday_christmas,
    k_game_time_holiday_count
};

// Functions defined in tu/blamlibxbox/game_time.cpp.

enum e_game_time_holiday;
extern "C" e_game_time_holiday game_time_get_holiday(void);

float game_time_get_safe_in_seconds();
void game_time_set_rate_scale_direct(float rate_scale);
void __tls_set_g_cinematic_globals_allocator(void *new_address);
bool game_time_update(float world_dt, float *elapsed_game_dt, long *game_ticks_elapsed_out);
extern "C" bool game_time_get_paused(void);
extern "C" void game_time_set_paused(bool paused, long reason);

extern "C" void game_time_update_paused_flags(void);
extern "C" unsigned char saved_film_manager_seeking(long *seek_time_available_out);

extern "C" const long k_game_time_pause_reason_for_controller[];

void game_time_initialize(void);
void game_time_dispose(void);
void game_time_initialize_for_new_map(void);
void game_time_dispose_from_old_map(void);
#endif // GAME_GAME_TIME_H
