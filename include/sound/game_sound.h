#ifndef SOUND_GAME_SOUND_H
#define SOUND_GAME_SOUND_H
#include "cache/restricted_memory_region_types.h"

// Functions defined in tu/blamlibxbox/game_sound.cpp.

union real_point3d;
union real_vector3d;
struct s_game_sound_impulse_internal_parameters;
struct s_location;
struct s_sound_location;
struct s_sound_source;
struct real_decibel;

void game_sound_disable_at_game_finish();
void game_sound_restore(long game_state_proc_flags);
long game_looping_sound_attachment_new(long object_index, long definition_index, long attachment_index, long object_function_reference);
void __tls_set_g_ai_players_allocator(void *new_address);
long scripted_sound_time_legacy_do_not_use(long definition_index);
long scripted_sound_language_time_explicit_hs_ticks(long definition_index);
long scripted_sound_time_explicit_game_ticks(long definition_index, long total_playing_time_in_hs_ticks);
void scripted_sound_stop(long definition_index);
long impact_looping_sound_start(long p0, long p1);
long scripted_looping_sound_get_sound_index(long definition_index);
void scripted_looping_sound_start_with_effect(long definition_index, long source_object_index, float scale, long playback_label);
float unattached_looping_sound_get_amplitude(long looping_sound_index);
long game_sound_impulse_new_internal(long definition_index, s_game_sound_impulse_internal_parameters *internal_impulse_parameters);
void game_sound_reset_at_round_finish();
long unspatialized_impulse_sound_new(long definition_index, float scale);
long unattached_looping_sound_start(long definition_index, long source_object_index, float scale);
long unattached_impulse_sound_new(long definition_index, const s_sound_location *location, float scale);
void scripted_sound_new_3d(long definition_index, float azimuth, float scale);
bool projectile_flyby_sound_try_new(long user_index, long owner_player_index, long definition_index,
    const real_point3d *projectile_position, const real_vector3d *travel_distance, const s_location *projectile_location);
void scripted_sound_trigger(long definition_index, long source_object_index, float scale, long count);
void scripted_sound_new_internal(long definition_index, long source_object_index, float scale,
    real_decibel positional_gain, real_decibel first_person_gain, long playback_label, float *out_play_time_seconds);
long object_impulse_sound_new(long object_index, long definition_index, short node_index,
    const real_point3d *position, const real_vector3d *forward, float scale);
long unattached_looping_sound_start_with_effect(long definition_index, long source_object_index, float scale, long playback_label);
void game_looping_sound_get_source(long game_looping_sound_index, s_sound_source *out_source);
void game_sound_update(float elapsed_time);
extern "C" void sound_location_set_forward(s_sound_location *sound_location, const real_vector3d *forward);
extern "C" bool material_effect_create_sounds(long *definition_indices, const real_point3d *origin, const real_vector3d *forward,
    const real_vector3d *normal, const long *location, long object_index, float scale);
extern "C" long game_sound_compute_group_item_offset(long count, long offset);
extern "C" void scripted_sound_mark_as_outro(long definition_index);
extern "C" void cortana_effect_update(void);
extern "C" long object_unattached_impulse_sound_new(long object_index, long definition_index, const s_sound_location *location, float scale);

struct s_game_sound_deterministic_permutation;
struct s_sound_attachment_data;

void game_sound_clear(long game_state_proc_flags);
void __tls_set_g_game_looping_sound_data_allocator(void *new_address);
void __tls_set_g_game_sound_globals_allocator(void *new_address);
void __tls_set_g_game_sound_scripted_impulses_allocator(void *new_address);
extern "C" bool should_actually_spatialize_for_object_sound(long object_index, long definition_index, long *out_user_index);
bool sound_attachment_is_sky(long object_index);
bool looping_sound_definition_is_music(long definition_index);
void update_spatialization_if_first_person(long owner_object_index, char *in_out_new_spatialization, long *out_optional_user_index);
void data_mine_insert_sp_audio_event(const char *event_name, long definition_index, long source_object_index, float scale);
extern "C" void game_sound_register_shared_empty_destructor(void);
long scripted_sound_create_internal(long definition_index, const s_game_sound_deterministic_permutation *deterministic_permutation);
void game_sound_impulses_update(void);
long first_person_impulse_sound_new_internal(long user_index, long object_index, long definition_index,
    bool attached_to_head, const real_point3d *position, float scale);
void compute_combined_pas(void);
bool track_object_impulse_sound(long object_index, long definition_index, const s_sound_attachment_data *attachment_data, s_sound_source *source);
bool track_scripted_impulse_sound(long object_index, long definition_index, const s_sound_attachment_data *attachment_data, s_sound_source *source);
void game_sound_update_listeners(float delta);

struct s_portal_reference;
struct s_cluster_reference;
struct s_sound_tracker;
struct s_sound_attachment_data;
struct s_music_identifier_generator;
template<long k_maximum_count> class c_static_flags;
template<long, void (*)(void *), void (*)(void *), void (*)(void *)>
class t_restricted_allocation_manager;

s_portal_reference game_sound_find_closest_portal(const real_point3d *position, s_cluster_reference cluster, float *out_closest_distance);
void object_impulse_playing_in_channel(long, long, long, void *);
inline void scripted_looping_sound_reset_internal(long definition_index, long sound_index);
extern "C" bool are_sound_attachments_equivalent(const s_sound_attachment_data *lhs_attachment, const s_sound_attachment_data *rhs_attachment);

enum e_sound_class_ducker
{
    _sound_class_ducker_none = -1,
    _sound_class_ducker_cutscene,
    _sound_class_ducker_scripted_dialog,
    _sound_class_ducker_cortana_gravemind,
    k_number_of_sound_class_duckers
};

#if defined(_XBOX) && !defined(__clang__)
extern const s_sound_tracker k_object_impulse_sound_trackers[]; // both share one base address in the shipped code
#define g_object_sound_tracker k_object_impulse_sound_trackers[0]
#define g_weapon_sound_tracker k_object_impulse_sound_trackers[1]
#else
extern const s_sound_tracker g_object_sound_tracker;
extern const s_sound_tracker g_weapon_sound_tracker;
#endif
extern c_static_flags<256> g_combined_pas;
extern c_static_flags<32> g_valid_skies;
extern t_restricted_allocation_manager<k_game_state_update_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_game_looping_sound_data_allocator> g_game_looping_sound_data_allocator;
extern t_restricted_allocation_manager<k_game_state_update_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_game_sound_globals_allocator> g_game_sound_globals_allocator;
extern t_restricted_allocation_manager<k_game_state_update_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_game_sound_scripted_impulses_allocator> g_game_sound_scripted_impulses_allocator;
extern "C" {
extern s_music_identifier_generator g_game_sound_identifier_generator;
extern const s_sound_tracker g_scripted_sound_tracker;
}

void game_sound_initialize();
void game_sound_dispose();
void game_sound_initialize_for_new_map();
void game_sound_dispose_from_old_map();
void game_sound_initialize_for_new_structure_bsp(unsigned long activating_structure_bsp_mask);

void game_sound_dispose_from_old_structure_bsp(unsigned long deactivating_structure_bsp_mask);
#endif // SOUND_GAME_SOUND_H
