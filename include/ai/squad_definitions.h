#ifndef AI_SQUAD_DEFINITIONS_H
#define AI_SQUAD_DEFINITIONS_H
#include <stddef.h>
#include "ai/ai_point3d.h"
#include "tag_files/tag_types.h"
__declspec(align(4)) struct squads_group_definition {
    char name[32];
    short parent_index;
    __declspec(align(4)) short objective;
};

typedef char squads_group_definition_size[(sizeof(squads_group_definition) == 0x28) ? 1 : -1];
typedef char squads_group_definition_objective_offset[(offsetof(squads_group_definition, objective) == 0x24) ? 1 : -1];

struct actor_starting_location_definition;
struct s_fire_team_definition {
    short difficulty_flags;
    short spare_after_difficulty_mask;
    short spawn_count;
    short major_upgrade;
    union { short character_palette_index; short character_index; };
    short weapon_palette_index;
    short secondary_weapon_palette_index;
    short grenade_type;
    short equipment_palette_index;
    short vehicle_type_index;
    long vehicle_variant_name;
    char placement_script_name[32];
    short placement_script_index;
    long activity_name;
    short deprecated_activity;
    short point_set_index;
    short patrol_mode;
    s_tag_block patrol_points;
    union {
        s_tag_block starting_locations;
        struct {
            union { long location_count; long count; };
            TAG_POINTER(actor_starting_location_definition) locations;
            long location_definition;
        };
    };
};
typedef s_fire_team_definition s_new_location;
// bits of squad_definition::flags
enum
{
    _squad_unused_bit = 0,
    _squad_blind_bit,
    _squad_deaf_bit,
    _squad_braindead_bit,
    _squad_initially_placed,
    _squad_units_not_enterable_by_player
};

struct squad_definition {
    char name[32];
    unsigned long flags;
    short team_index;
    short parent_index;
    short initial_zone_index;
    short trigger_index;
    short initial_objective_index;
    short initial_task_index;
    union {
        s_tag_block fire_teams;
        struct {
            long fire_team_count;
            TAG_POINTER(s_fire_team_definition) fire_team_elements;
            long fire_teams_definition;
        };
    };
    short editor_folder_index;
};
// bits of actor_starting_location_definition::flags
enum
{
    _actor_infection_form_explode_bit = 0,
    _actor_swarm_lock_on_position_bit,
    _actor_starting_location_always_place_bit,
    _actor_starting_location_initially_hidden_bit,
    _actor_starting_location_vehicles_destroyed_when_no_driver_bit,
    _actor_starting_location_vehicle_open_bit
};

// values of actor_starting_location_definition::seat_preference
enum
{
    _ai_placement_seat_preference_default_bit = 0,
    _ai_placement_seat_preference_passenger_bit,
    _ai_placement_seat_preference_gunner_bit,
    _ai_placement_seat_preference_driver_bit,
    _ai_placement_seat_preference_small_cargo_bit,
    _ai_placement_seat_preference_large_cargo_bit,
    _ai_placement_seat_preference_no_driver_bit,
    _ai_placement_seat_preference_no_vehicle_bit,
    k_ai_placement_seat_preference_count
};

// values of actor_starting_location_definition::initial_movement_mode
enum
{
    _actor_starting_movement_default = 0,
    _actor_starting_movement_climb,
    _actor_starting_movement_flying,
    k_actor_starting_movement_modes
};

struct actor_starting_location_definition
{
    union { long name; short difficulty_flags; };
    long starting_location_name;
    c_ai_point3d position;
    real_euler_angles2d facing_angles;
    float roll;
    long flags;
    short character_palette_index;
    short weapon_palette_index;
    short secondary_weapon_palette_index;
    char spare_after_secondary_weapon[0x30 - 0x2e];
    short vehicle_type_index;
    short seat_preference;
    short grenade_type;
    short swarm_count;
    long variant_name;
    long vehicle_variant_name;
    float initial_movement_distance;
    short emitter_index;
    short giant_index;
    short biped_index;
    short initial_movement_mode;
    char placement_script_name[32];
    short placement_script_index;
    short equipment_palette_index;
    long activity_name;
    short deprecated_activity;
    short deprecated_activity_variant;
    short point_set_index;
    short patrol_mode;
    s_tag_block patrol_points;
};
typedef char starting_location_seat_preference_offset[(offsetof(actor_starting_location_definition, seat_preference) == 0x32) ? 1 : -1];
typedef char squad_definition_editor_folder_offset
    [(offsetof(squad_definition, editor_folder_index) == 0x3c) ? 1 : -1];
typedef char squad_definition_header_size[(sizeof(squad_definition) == 64) ? 1 : -1];
typedef char fire_team_definition_header_size[(sizeof(s_fire_team_definition) == 96) ? 1 : -1];
typedef char starting_location_definition_header_size[(sizeof(actor_starting_location_definition) == 136) ? 1 : -1];
typedef char fire_team_patrol_count_offset[(offsetof(s_fire_team_definition, patrol_mode) == 68) ? 1 : -1];
typedef char fire_team_patrol_points_offset[(offsetof(s_fire_team_definition, patrol_points) == 72) ? 1 : -1];
typedef char starting_location_patrol_count_offset[(offsetof(actor_starting_location_definition, patrol_mode) == 122) ? 1 : -1];
typedef char starting_location_patrol_points_offset[(offsetof(actor_starting_location_definition, patrol_points) == 124) ? 1 : -1];
typedef char actor_starting_location_definition_initial_movement_mode_offset
    [(offsetof(actor_starting_location_definition, flags) == 0x24) ? 1 : -1];
typedef char actor_starting_location_definition_swarm_count_offset[(offsetof(actor_starting_location_definition, swarm_count) == 0x36) ? 1 : -1];
typedef char actor_starting_location_definition_equipment_palette_index_offset
    [(offsetof(actor_starting_location_definition, equipment_palette_index) == 0x6e) ? 1 : -1];
typedef char actor_starting_location_definition_activity_name_offset[(offsetof(actor_starting_location_definition, activity_name) == 0x70) ? 1 : -1];
typedef char fire_team_definition_activity_name_offset[(offsetof(s_fire_team_definition, activity_name) == 0x3c) ? 1 : -1];
typedef char starting_location_starting_location_name_offset[(offsetof(actor_starting_location_definition, starting_location_name) == 0x4) ? 1 : -1];
typedef char starting_location_weapon_palette_index_offset[(offsetof(actor_starting_location_definition, weapon_palette_index) == 0x2a) ? 1 : -1];
typedef char starting_location_secondary_weapon_palette_index_offset[(offsetof(actor_starting_location_definition, secondary_weapon_palette_index) == 0x2c) ? 1 : -1];
typedef char starting_location_vehicle_type_index_offset[(offsetof(actor_starting_location_definition, vehicle_type_index) == 0x30) ? 1 : -1];
typedef char starting_location_seat_preference_offset[(offsetof(actor_starting_location_definition, seat_preference) == 0x32) ? 1 : -1];
typedef char starting_location_grenade_type_offset[(offsetof(actor_starting_location_definition, grenade_type) == 0x34) ? 1 : -1];
typedef char starting_location_variant_name_offset[(offsetof(actor_starting_location_definition, variant_name) == 0x38) ? 1 : -1];
typedef char starting_location_vehicle_variant_name_offset[(offsetof(actor_starting_location_definition, vehicle_variant_name) == 0x3c) ? 1 : -1];
typedef char starting_location_initial_movement_distance_offset[(offsetof(actor_starting_location_definition, initial_movement_distance) == 0x40) ? 1 : -1];
typedef char starting_location_emitter_index_offset[(offsetof(actor_starting_location_definition, emitter_index) == 0x44) ? 1 : -1];
typedef char starting_location_giant_index_offset[(offsetof(actor_starting_location_definition, giant_index) == 0x46) ? 1 : -1];
typedef char starting_location_biped_index_offset[(offsetof(actor_starting_location_definition, biped_index) == 0x48) ? 1 : -1];
typedef char starting_location_initial_movement_mode_offset[(offsetof(actor_starting_location_definition, initial_movement_mode) == 0x4a) ? 1 : -1];

typedef char fire_team_activity_type_offset
    [(offsetof(s_fire_team_definition, deprecated_activity) == 0x40) ? 1 : -1];
typedef char squad_trigger_index_offset
    [(offsetof(squad_definition, trigger_index) == 0x2a) ? 1 : -1];
typedef char starting_location_activity_type_offset
    [(offsetof(actor_starting_location_definition, deprecated_activity) == 0x74) ? 1 : -1];
typedef char starting_location_activity_variant_index_offset
    [(offsetof(actor_starting_location_definition, deprecated_activity_variant) == 0x76) ? 1 : -1];

#endif
