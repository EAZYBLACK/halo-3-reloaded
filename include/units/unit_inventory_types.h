#ifndef UNITS_UNIT_INVENTORY_TYPES_H
#define UNITS_UNIT_INVENTORY_TYPES_H

enum e_unit_drop_type
{
    _unit_drop_type_default = 0,
    _unit_drop_type_delete,
    _unit_drop_type_dual_primary,
    _unit_drop_type_dual_secondary,
    _unit_drop_type_response_to_deletion,
    k_unit_drop_type_count
};

enum e_unit_hand
{
    _unit_hand_primary = 0,
    _unit_hand_secondary = 1
};

#endif // UNITS_UNIT_INVENTORY_TYPES_H
