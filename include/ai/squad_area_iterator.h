#ifndef AI_SQUAD_AREA_ITERATOR_H
#define AI_SQUAD_AREA_ITERATOR_H

#include <stddef.h>

#include "tag_files/tag_types.h"

// values of squad_area_iterator::iterator_type
enum
{
    _squad_area_iterator_none = 0,
    _squad_area_iterator_follow_unit,
    _squad_area_iterator_zone_set,
    _squad_area_iterator_initial_zone
};

// values of squad_area_iterator::area_type
enum
{
    _squad_area_infantry = 0,
    _squad_area_vehicle,
    _squad_area_turret,
    _squad_area_any
};

struct squad_area_iterator {
    short iterator_type;
    short squad_index;
    short area_index;
    short next_area_index;
    short area_ref_index;
    short zone_index;
    short area_type_flags;
    short area_type;
    long pureform_type;
    bool goal_points_only;
    s_tag_block *zone_set;
};

typedef char squad_area_iterator_size[(sizeof(void *) != 4 || sizeof(squad_area_iterator) == 0x1c) ? 1 : -1];
typedef char squad_area_iterator_zone_set_offset[(offsetof(squad_area_iterator, zone_set) == 0x18) ? 1 : -1];

#endif // AI_SQUAD_AREA_ITERATOR_H
