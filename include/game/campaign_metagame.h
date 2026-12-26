#ifndef GAME_CAMPAIGN_METAGAME_H
#define GAME_CAMPAIGN_METAGAME_H

#include "cache/restricted_memory_region_types.h"
#include "game/campaign_metagame_level_types.h"

extern "C" c_level campaign_metagame_get_highest_level(void);

// Functions defined in tu/blamlibxbox/campaign_metagame.cpp.

// TU2 (12070): takes the difficulty too (TU0's caller only called it above easy).
extern "C" void campaign_metagame_award_level_completion_achivement(long controller_index, long key, long campaign_difficulty);
extern "C" void campaign_metagame_notify_reverting(void);
extern "C" void campaign_metagame_notify_reverting_finished(void);
extern "C" void metagame_postgame_end(void);
extern "C" void metagame_postgame_start(void);
extern "C" long campaign_metagame_get_highest_completed_campaign_difficulty_index(long controller_index);
void campaign_metagame_update();
extern "C" bool campaign_metagame_enabled(void);

struct s_metagame_state;
struct s_campaign_metagame_runtime_globals;
#include "game/campaign_metagame_player_types.h"

enum e_campaign_metagame_style_type
{
    _campaign_metagame_style_type_none = -1,
    _campaign_metagame_style_type_grenade_stick,
    _campaign_metagame_style_type_headshot,
    _campaign_metagame_style_type_melee_kill,
    _campaign_metagame_style_type_stealth_kill,
    _campaign_metagame_style_type_road_kill,
    _campaign_metagame_style_type_multi_kill,
    _campaign_metagame_style_type_needler_superdetonation_kill,
    _campaign_metagame_style_type_emp_kill,
    k_campaign_metagame_style_type_count
};

extern "C" void campaign_metagame_initialize_for_new_map(void);
extern "C" void campaign_metagame_dispose_from_old_map(void);
extern "C" void campaign_metagame_award_points(long object_index, short point_count);
extern "C" void campaign_metagame_award_secondary_skull(long object_index, short secondary_skull_index);
extern "C" void campaign_metagame_award_primary_skull(long object_index, short primary_skull_index);
extern "C" int campaign_metagame_style_from_damage_reporting_info(unsigned char flags);
extern "C" float campaign_metagame_scenario_completion_multiplier_get(long tick_count, float *optional_threshold_minutes);
extern "C" float campaign_metagame_scenario_difficulty_multiplier_get(void);
extern "C" float campaign_metagame_scenario_skull_multiplier_get(void);
extern "C" float campaign_metagame_scenario_subtotal_multiplier_get(void);
extern "C" void campaign_metagame_add_negative_points(long player_index, float negative_points);
s_metagame_state *template_metagame_state_get(s_campaign_metagame_runtime_globals *globals, long index,
    unsigned char allocate);
s_metagame_state_secondary *template_metagame_state_get(s_campaign_metagame_runtime_globals_secondary *globals,
    long player_index, int allocate);
extern "C" void campaign_metagame_initialize_atexit(void);
extern "C" void campaign_metagame_dispose_atexit(void);

// Named allocator objects owned by this unit.
template<long, void (*)(void *), void (*)(void *), void (*)(void *)>
class t_restricted_allocation_manager;
void __tls_set_g_campaing_metagame_allocator(void *allocation);
extern t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_campaing_metagame_allocator> g_campaing_metagame_allocator;
extern "C" void campaign_metagame_initialize_for_saved_game(unsigned int game_state_proc_flags);

void campaign_metagame_initialize(void);
void campaign_metagame_dispose(void);

#endif // GAME_CAMPAIGN_METAGAME_H
