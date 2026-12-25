#ifndef SIMULATION_SIMULATION_SERVICES_H
#define SIMULATION_SIMULATION_SERVICES_H

extern "C++" {
struct s_saved_film_update;
struct s_saved_film_history_archive_record;
struct s_world_update_queue;
struct s_saved_film_manager_user_director_state;

extern "C" void game_results_award_achievements_from_finalized_results(char *game_results);
extern "C" void simulation_add_view_to_world(int p0, const unsigned char *remote_machine_identifier, long remote_machine_index, const char *remote_machine_name);
extern "C" bool saved_film_manager_read_update(long *update_out);
extern "C" int saved_film_history_record_manager_chapter_count(const s_saved_film_history_archive_record *entries);
extern "C" s_saved_film_history_archive_record *saved_film_history_record_manager_get_new_working_record(s_saved_film_history_archive_record *entries, bool chapter);
extern "C" bool saved_film_manager_has_pending_global_state_change(void);
extern "C" void simulation_world_process_playback_events(s_world_update_queue *world);
extern "C" void saved_film_manager_set_director_state(s_saved_film_manager_user_director_state *director_state);
}

#endif // SIMULATION_SIMULATION_SERVICES_H
