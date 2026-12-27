#ifndef UNITS_UNIT_INTERFACE_STATE_TYPES_H
#define UNITS_UNIT_INTERFACE_STATE_TYPES_H

struct unit_interface_state
{
    // Zeroed by the builder and never read; the first two words hold no live field in either build.
    long spare[2];
    bool is_single_wielding;
    bool is_dual_wielding;
    bool grenades_disabled;
    char padb;
};

#endif // UNITS_UNIT_INTERFACE_STATE_TYPES_H
