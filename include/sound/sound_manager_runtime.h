#ifndef INCLUDE_SOUND_SOUND_MANAGER_RUNTIME_H
#define INCLUDE_SOUND_SOUND_MANAGER_RUNTIME_H

#include "memory/static_arrays.h"
struct s_sound_impulse_definition;
struct s_sound_tracker;
struct real_decibel;
struct s_sound_output_parameters;
enum e_sound_impulse_new_failure_reason;
enum e_sound_datum_flag_bits;
enum e_sound_event_stop_reason;
enum e_sound_pause_state;

extern "C++" bool sound_definition_can_start_new_impulse_sound(long definition_index, const s_sound_impulse_definition *impulse_definition,
    long *out_listener_index, e_sound_impulse_new_failure_reason *out_failure_reason);
extern "C" unsigned char sound_update_readiness(unsigned short sound_index, bool *out_failed_initiating_io);
bool sound_track_and_update(long sound_index, const s_sound_tracker *tracker, c_flags<e_sound_datum_flag_bits, unsigned short, 11> *out_sound_flags);
extern "C" void sound_stop_and_notify(unsigned long sound_index, e_sound_event_stop_reason reason);
void sound_pause(e_sound_pause_state mode, bool paused);
short sound_find_channel(long sound_index, e_sound_event_stop_reason *reason);
void update_channel_for_looping_sound(short channel_index, real_decibel fade_db, const s_sound_output_parameters *channel_output_parameters);
void update_channel_for_impulse_sound(short channel_index, real_decibel fade_db, const s_sound_output_parameters *output);

struct c_game_audibility;
struct s_sound_transmission_listener;
struct s_game_sound_obstruction_parameters;
extern "C" {
void platform_sound_get_status(void *out_platform_status);
void actor_perception_initialize_audibility_table(c_game_audibility *table, long scenario_index, long zone_set_index);
void game_sound_calculate_obstruction(
    c_game_audibility *table, s_sound_transmission_listener *listener, s_game_sound_obstruction_parameters *parameters);
}

#endif // INCLUDE_SOUND_SOUND_MANAGER_RUNTIME_H
