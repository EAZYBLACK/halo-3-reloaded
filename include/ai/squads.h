#ifndef AI_SQUADS_H
#define AI_SQUADS_H

#include "ai/pureform_types.h"

#include <string.h>

#include "units/action_request.h"
#include "ai/squad_types.h"

enum
{
    _unit_ai_seat_none = 0,
    _unit_ai_seat_passenger,
    _unit_ai_seat_gunner,
    _unit_ai_seat_small_cargo,
    _unit_ai_seat_large_cargo,
    _unit_ai_seat_driver,
    k_unit_ai_seat_type_count
};

enum
{
    _squad_major_upgrade_normal = 0,
    _squad_major_upgrade_few,
    _squad_major_upgrade_many,
    SQUAD_RANDOM_MAJOR_UPGRADE_MAX_TYPE = 2,
    _squad_major_upgrade_none,
    _squad_major_upgrade_all,
    NUMBER_OF_SQUAD_MAJOR_UPGRADE_TYPES
};

// Styles every squad allows; set in full when ai initializes.
extern "C" s_style_flags style_all;

// An action request zeroed on construction, for squad placement and vehicle entry.
struct squads_action_request : action_request {
    squads_action_request() { memset(this, 0, sizeof(*this)); }
};

// Functions defined in tu/ailibxbox/squads.cpp.

struct actor_datum;
struct actor_starting_location_definition;
struct s_tag_block;
struct s_task;
struct squad_actor_iterator;
struct squad_area_iterator;
struct squad_datum;

struct s_task * squad_get_task(struct squad_datum * squad);
short squad_area_iterator_next(squad_area_iterator *iterator);
void squad_actor_iterator_new(squad_actor_iterator *iterator, long squad_index, bool active_only);
struct actor_datum * squad_actor_iterator_next(struct squad_actor_iterator * iterator);
void squads_initialize_for_new_map(void);
void starting_location_new(struct actor_starting_location_definition * starting_location);
void ai_handle_squad_placement(long squad_index);
void squad_remove_vehicle(long _sym_p0, long vehicle_index);
bool squad_update_style(long squad_index, short style_global_index);
void squad_get_actor_character_definition_index(short squad_index, short fire_team_index, short starting_location_index, long * character_definition_index_out);
void squad_set_actor_starting_location(long actor_index, short squad_index, short fire_team_index, short starting_location_index);
bool squad_consider_major_upgrade(short squad_index, float upgrade_chance);
bool squad_force_activate(long squad_index);
bool squad_activate(long squad_index);
void squad_deactivate(long squad_index);
void squad_attach_actor(long actor_index, short squad_index, bool has_previous_team);
void squad_detach_actor(long actor_index, bool died);
void squadless_attach_actor(long actor_index);
float squad_adoption_distance_to_actor(long squad_index, long actor_index, short area_type);
void squads_update_dirty_status(void);
void actor_update_squad_status(long actor_index);
void ai_scripting_teleport_to_starting_location_if_outside_bsp(long ai_index);
void squad_load_in_squad(long child_squad_index, long parent_squad_index);
void squad_update_status(long squad_index);
void calculate_dynamic_areas(long squad_index, s_tag_block *zone_set, float follow_radius);
void squads_update(void);
void squad_create(long squad_index, short scripted_fire_team_index, short scripted_starting_location_index, short count, bool force, bool run_garbage_collection, bool multiplayer_cinematic);
extern "C" void squadless_detach_actor(int actor_index);

struct area_definition;
struct squad_definition;
struct squad_group_squad_iterator;

extern "C" bool squad_test_area_type(short area_type, area_definition *area);
void __tls_set_g_squad_data_allocator(void *new_address);
void squad_new(squad_definition *definition);
short squad_placement_find_seat(long vehicle_index, short p1, long * vehicle_index_ref, short * num_filled);
long squad_placement_find_vehicle(short vehicle_palette_index, short seat_type, long vehicle_list, short * vehicle_seat_index);
extern "C" squad_datum *squad_group_squad_iterator_next(squad_group_squad_iterator *iterator);
long squad_actor_adopt_squad(long actor_index, short area_type);
extern "C" void major_upgrade_chance(long character_definition_index, short upgrade_type, bool *force_major, bool *is_random,
    float *random_chance);
extern "C" void squad_vehicle_change_squad(unsigned int vehicle_index, int squad_index);
bool squad_area_iterator_new(squad_area_iterator *iterator, short squad_index, short area_type_flags, short area_type, bool goal_points_only, e_pureform pureform_type);

void __tls_set_g_squad_group_data_allocator(void *new_address);

#endif // AI_SQUADS_H
