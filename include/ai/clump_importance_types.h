#ifndef AI_CLUMP_IMPORTANCE_TYPES_H
#define AI_CLUMP_IMPORTANCE_TYPES_H

enum e_clump_importance
{
    _clump_importance_ignore = 0,
    _clump_importance_minimal,
    _clump_importance_moderate,
    _clump_importance_extreme,
    _clump_importance_critical = 6,
    _clump_importance_required,

    k_clump_importance_count
};

#endif // AI_CLUMP_IMPORTANCE_TYPES_H
