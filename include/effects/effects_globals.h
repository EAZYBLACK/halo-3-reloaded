#ifndef EFFECTS_EFFECTS_GLOBALS_H
#define EFFECTS_EFFECTS_GLOBALS_H
#include "effects/effect_message.h"
#include "cutscene/cinematic_globals_types.h"
#include "effects/effect_runtime_storage.h"

#include "effects/contrail_profile_data.h"
#include "game/players_global_data.h"
#include "game/player_mapping_globals.h"
#include "game/player_data.h"

#include "effects/particle_array_globals.h"

#include "effects/effect_event_data.h"
#include "effects/effect_array_globals.h"
#include "effects/effect_location_data.h"
#include "physics/breakable_surface_event_data.h"
#include "effects/effect_counts.h"
#include "effects/effect_lightprobe_slot_data.h"
#include "effects/effect_lightprobe_memory.h"

#include "cache/restricted_memory_regions.h"
#include "effects/effects.h"
#include "effects/contrails.h"
#include "game/player_control.h"
#include "physics/impacts.h"

class c_aoe_damage_batchifier;
struct s_effect_intermediate_location;
struct s_oriented_bounding_box;
struct s_data_array;
struct s_effect_globals_definition;

// Address tags stay in effects.cpp; these declarations emit no storage.
extern "C" {
extern unsigned int g_effect_render_message_count;
extern s_effect_intermediate_location g_effect_intermediate_locations[128];
extern unsigned long g_effect_intermediate_location_count;
extern c_aoe_damage_batchifier *global_batchifier_pointer;
extern const char k_effect_creation_random_name[];
extern float k_effect_non_looping_death_delay;
extern bool effects_corpse_nonviolent;
extern int g_effect_location_warning_count;
extern s_oriented_bounding_box effect_weather_occlusion_bounds;
extern long x_effect_holdback_type;
extern bool g_effect_last_allocation_succeeded[3];
extern bool g_event_last_allocation_succeeded[3];
extern bool g_effect_location_last_allocation_succeeded[3];
extern bool g_effect_scenery_limit_reached;
extern bool g_effect_lightprobe_last_allocation_succeeded[3];
extern bool g_light_volume_system_last_allocation_succeeded[3];
}

void __tls_set_g_effect_data_allocator(void *new_address);
typedef t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    __tls_set_g_effect_data_allocator> t_effect_data_allocator;
typedef t_restricted_allocation_manager<k_game_state_render_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_effect_lightprobe_data_allocator> t_effect_lightprobe_allocator;
extern t_effect_lightprobe_allocator g_effect_lightprobe_data_allocator;

extern t_effect_data_allocator g_effect_data_allocator;
typedef t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    __tls_set_g_event_data_allocator> t_event_data_allocator;
extern t_event_data_allocator g_event_data_allocator;
typedef t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_effect_location_data_allocator> t_effect_location_data_allocator;
extern t_effect_location_data_allocator g_effect_location_data_allocator;
void __tls_set_g_effect_lightprobe_slot_data_allocator(void *new_address);
typedef t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    __tls_set_g_effect_lightprobe_slot_data_allocator> t_effect_lightprobe_slot_data_allocator;
extern t_effect_lightprobe_slot_data_allocator g_effect_lightprobe_slot_data_allocator;
void __tls_set_g_effect_counts_allocator(void *new_address);
typedef t_restricted_allocation_manager<k_game_state_update_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_effect_counts_allocator> t_effect_counts_allocator;
extern t_effect_counts_allocator g_effect_counts_allocator;
typedef t_restricted_allocation_manager<k_game_state_shared_region, adopt_old_effect_render_message_queue, static_cast<void (*)(void *)>(0),
    __tls_set_g_effect_message_queue_allocator> t_effect_message_queue_allocator;
extern t_effect_message_queue_allocator g_effect_message_queue_allocator;

extern "C" {
#include "effects/effect_message_queue_tls.h"
#include "effects/effect_data.h"

extern __declspec(thread) s_data_array *g_beam_location_data;
#include "effects/effect_lightprobe_memory.h"
extern __declspec(thread) s_data_array *g_screen_effect_data;
}

struct data_array;
struct s_cinematic_globals_definition;
struct s_rasterizer_game_states;
#include "game/game_globals_storage.h"
struct s_damage_owner;
struct s_geometry_sample;
#include "game/game_time_types.h"
struct s_director_globals;
struct s_visibility_globals;
struct s_player_mapping_globals;
union real_vector3d;
struct first_person_weapon;

extern "C" {
#include "ai/command_script_tls.h"
extern __declspec(thread) s_rasterizer_game_states *g_rasterizer_game_states;
extern const float k_real_constant_pool[];
extern const float k_random_word_normalization;
extern __declspec(thread) first_person_weapon *g_first_person_weapon_data;
extern const float k_real_zero_storage;
extern __declspec(thread) s_director_globals *g_director_globals;
extern s_visibility_globals g_visibility_globals;
}


#endif // EFFECTS_EFFECTS_GLOBALS_H
