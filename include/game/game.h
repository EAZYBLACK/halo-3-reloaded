#ifndef GAME_GAME_H
#define GAME_GAME_H

// Functions defined in tu/blamlibxbox/game.cpp.

struct game_options;
struct s_cluster_reference;
struct s_date_and_time;
struct s_game_cluster_bit_vectors;
enum e_game_simulation_type;

void game_simulation_set(e_game_simulation_type game_simulation);

bool game_is_playback(void);
bool game_is_distributed(void);
bool game_is_predicted(void);
extern "C" void game_options_validate_for_saved_game(void);
bool game_is_authoritative(void);
bool game_is_cooperative(void);
short game_difficulty_level_get(void);
bool game_test_cluster_activation(const s_cluster_reference *cluster_reference);
void game_clusters_or(const s_game_cluster_bit_vectors *clusters0, const s_game_cluster_bit_vectors *clusters1, s_game_cluster_bit_vectors *clusters_destination);
void game_lost(bool lost);
void game_initialize(void);
void game_dispose_from_old_map(void);
void game_initialize_for_new_map(const game_options *options);
void game_create_players();
bool game_options_verify(const game_options *options, char *error_string, long error_string_length);
bool game_options_match(const game_options *options1, const game_options *options2);
void game_options_setup_default_players(long player_count, game_options *options);
void game_finish();
void game_time_get_date_and_time(s_date_and_time *date_and_time);
void game_won(void);
void game_tick();

class c_bitstream;

extern "C" bool game_in_startup_phase(void);
extern "C" void game_options_new(game_options *options);
extern "C" void game_options_validate(game_options *options);
extern "C" void game_options_encode(c_bitstream *bitstream, const game_options *options);
extern "C" bool game_is_or_was_cooperative(void);
extern "C" bool game_is_authoritative_playback();
extern "C" bool game_coop_allow_respawn();
extern "C" float compute_holiday(void);
extern "C" void saved_film_manager_request_end_film(void);
extern "C" void saved_film_manager_replay_film(void);
extern "C" void game_award_level_complete_achievements(void);
extern "C" void game_update(long tick_count, float *game_seconds_elapsed);

struct simulation_update;

extern "C" void game_insertion_point_unlock(short insertion_point_index);
extern "C" void game_update_pvs();
void game_tick_pulse_random_seed_deterministic(struct simulation_update const * _sym_p0);
void __tls_set_g_game_globals_allocator(void *new_address);


// Shared declarations used by game.cpp.
extern bool global_playtest_mode;
extern "C" const float k_game_time_july_seventh;
enum e_game_create_mode
{
    _game_create_from_main,
    _game_create_inside_game_tick,

    k_number_of_game_create_mode_count
};
void game_create_objects(e_game_create_mode mode);
void game_start(e_game_create_mode create_mode);

#endif // GAME_GAME_H
