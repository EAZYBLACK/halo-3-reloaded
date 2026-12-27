#ifndef SIMULATION_GAME_INTERFACE_SIMULATION_GAME_OBJECT_CREATION_INLINE_H
#define SIMULATION_GAME_INTERFACE_SIMULATION_GAME_OBJECT_CREATION_INLINE_H

#include "simulation/game_interface/simulation_game_object_entity_definition.h"
#include "simulation/game_interface/simulation_game_generic_data_types.h"
#include "objects/object_header.h"

__forceinline void c_simulation_object_entity_definition::object_build_creation_data(
    long object_index, s_simulation_object_creation_data *object_creation_data)
{
    object_datum *object = (object_datum *)object_get_and_verify_type(object_index, ~0);
    object_creation_data->object_definition_index = object->definition_index;
    object_creation_data->scenario_datum_index = object->scenario_datum_index;
    object_creation_data->map_variant_index = object->map_variant_index;
    object_creation_data->object_respawned = (object->simulation_flags >> _object_simulation_is_respawned_object) & 1;
    object_creation_data->child_variant_index = object->child_variant_index;
}

#endif
