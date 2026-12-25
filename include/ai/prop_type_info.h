#ifndef AI_PROP_TYPE_INFO_H
#define AI_PROP_TYPE_INFO_H

#include <stddef.h>

// Prop type table entry: refresh rate, kind, state-update policy, and tracking policy.
struct prop_type {
    short type;
    short refresh_weight;
    short acknowledgement_policy;
    unsigned short update_policy;
    short track_policy;
    short pad0a;
    long pad0c;
};
extern "C" const prop_type global_prop_types[];

#if defined(_XBOX)
typedef char prop_type_refresh_weight_check[(offsetof(prop_type, refresh_weight) == 2) ? 1 : -1];
typedef char prop_type_acknowledgement_policy_check[(offsetof(prop_type, acknowledgement_policy) == 4) ? 1 : -1];
typedef char prop_type_update_policy_check[(offsetof(prop_type, update_policy) == 6) ? 1 : -1];
typedef char prop_type_track_policy_check[(offsetof(prop_type, track_policy) == 8) ? 1 : -1];
typedef char prop_type_size_check[(sizeof(prop_type) == 0x10) ? 1 : -1];
#endif

#endif // AI_PROP_TYPE_INFO_H
