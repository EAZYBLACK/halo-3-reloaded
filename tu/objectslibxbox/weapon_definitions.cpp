// objectslibxbox/weapon_definitions.obj: from the records 0x11a000
// @compiler xdk6130
// @flags /TP /O2 /Oc
#include "tag_files/tag_groups.h"
#include "items/weapon_definitions.h"
#include "objects/weapon_first_person_interface_definition_types.h"
#include "game/game_globals.h"

const weapon_first_person_interface_definition *weapon_definition_get_first_person_interface_by_character(
    const weapon_definition *definition, long player_character_type)
{
    const weapon_first_person_interface_definition *result = 0;
    long interface_index = 0;
    switch (player_character_type)
    {
    case _player_character_type_masterchief:
    case _player_character_type_chief_multiplayer:
        interface_index = 0;
        break;
    case _player_character_type_dervish:
    case _player_character_type_elite_multiplayer:
    case _player_character_type_elite_coop:
        interface_index = 1;
        break;
    default:
        break;
    }

    if (interface_index >= 0 && interface_index < definition->first_person.count)
        result = (const weapon_first_person_interface_definition *)tag_block_get_element_with_size(
            &definition->first_person, interface_index,
            sizeof(weapon_first_person_interface_definition));
    else if (definition->first_person.count > 0)
        result = (const weapon_first_person_interface_definition *)tag_block_get_element_with_size(
            &definition->first_person, 0,
            sizeof(weapon_first_person_interface_definition));
    return result;
}
