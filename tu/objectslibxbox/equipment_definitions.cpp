// objectslibxbox/equipment_definitions.obj: from the records 0xe5898
// @compiler xdk6021
// @flags /TP /O2 /Oc
// @address 0xf56f0 ?equipment_definition_get_type@@YA?AW4e_equipment_type@@JJ@Z

#include "tag_files/tag_groups.h"
#include "items/equipment_definitions.h"

e_equipment_type equipment_definition_get_type(long equipment_definition_index, long type_index)
{
    long order[9];
    long result = -1;
    long found;
    long *p;
    equipment_definition *definition = TAG_GET('eqip', equipment_definition, equipment_definition_index);
    order[0] = _equipment_type_super_shield; order[1] = _equipment_type_multiplayer_powerup; order[2] = _equipment_type_spawner; order[3] = _equipment_type_proximity_mine; order[4] = _equipment_type_motion_tracker_noise; order[5] = _equipment_type_showme;
    p = order;
    found = 0;
    p[6] = 6; p[7] = 7; p[8] = 8;
    for (unsigned int i = 0; i < 9; i++, p++) {
        if (definition->equipment_types[*p].count != 0) {
            if (found == type_index) {
                result = order[i];
                break;
            }
            found++;
        }
    }
    return static_cast<e_equipment_type>(result);
}
