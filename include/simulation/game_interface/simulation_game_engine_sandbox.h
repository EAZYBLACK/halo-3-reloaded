#ifndef SIMULATION_GAME_INTERFACE_SIMULATION_GAME_ENGINE_SANDBOX_H
#define SIMULATION_GAME_INTERFACE_SIMULATION_GAME_ENGINE_SANDBOX_H

#include "simulation/game_interface/simulation_game_map_variant.h"
#include "simulation/simulation_game_entity_definitions.h"

enum
{
    _simulation_sandbox_update_player_roles_bit = 6,
    _simulation_sandbox_update_edited_object_ids,
    _simulation_sandbox_budget_modified,
    _simulation_sandbox_variant_object_count_updated,
    _simulation_sandbox_gametype_changed
};

#endif // SIMULATION_GAME_INTERFACE_SIMULATION_GAME_ENGINE_SANDBOX_H
