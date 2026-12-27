#ifndef AI_PUREFORM_TYPES_H
#define AI_PUREFORM_TYPES_H

// Each pureform selects its matching morph-definition slot.
enum e_pureform
{
    _pureform_none = -1,
    _pureform_ranged = 0,
    _pureform_tank = 1,
    _pureform_stealth = 2,
    k_pureform_count = 3
};

enum e_morph_priority
{
    _morph_priority_behavior = 0,
    _morph_priority_order_change,
    k_morph_priority_count
};

#endif // AI_PUREFORM_TYPES_H
