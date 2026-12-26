#ifndef ANIMATIONS_IK_POINT_ITERATOR_H
#define ANIMATIONS_IK_POINT_ITERATOR_H
#include "cseries/cseries.h"

class ik_point_iterator
{
public:
    // values of ik_point_iterator::pass
    enum e_weapon_iterator_search_pass
    {
        _source_mode_and_weapon = 0,
        _source_mode_universal_weapon,
        _universal_mode_source_weapon,
        _universal_mode_universal_weapon,
        k_total_weapon_search_passes
    };

    __forceinline ik_point_iterator()
    {
        marker_name = NONE;
        attach_to_marker_name = NONE;
        index = NONE;
        pass = _source_mode_and_weapon;
        mode_name = NONE;
        weapon_class_name = NONE;
    }
    long marker_name;
    long attach_to_marker_name;
    short index;
    short pass;
    long mode_name;
    long weapon_class_name;
};

typedef char ik_point_iterator_size[(sizeof(ik_point_iterator) == 0x14) ? 1 : -1];

#endif
