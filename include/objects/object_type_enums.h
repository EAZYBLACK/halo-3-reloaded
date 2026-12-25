#ifndef OBJECTS_OBJECT_TYPE_ENUMS_H
#define OBJECTS_OBJECT_TYPE_ENUMS_H

enum e_object_type {
    _object_type_none = -1,
    _object_type_first = 0,
    _object_type_biped = 0,
    _object_type_vehicle = 1,
    _object_type_weapon = 2,
    _object_type_equipment = 3,
    _object_type_terminal = 4,
    _object_type_projectile = 5,
    _object_type_scenery = 6,
    _object_type_machine = 7,
    _object_type_control = 8,
    _object_type_sound_scenery = 9,
    _object_type_crate = 10,
    _object_type_creature = 11,
    _object_type_giant = 12,
    _object_type_effect_scenery = 13,
    k_object_types_count = 14
};

#endif // OBJECTS_OBJECT_TYPE_ENUMS_H
