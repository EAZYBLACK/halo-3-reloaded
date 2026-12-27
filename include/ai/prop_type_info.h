#ifndef AI_PROP_TYPE_INFO_H
#define AI_PROP_TYPE_INFO_H

#include <stddef.h>

// values of prop_type::update_policy
enum
{
    _prop_update_always = 0,
    _prop_update_on_observation,
    _prop_update_never
};

// values of prop_type::track_policy
enum
{
    _prop_track_never = 0,
    _prop_track_status_only,
    _prop_track_always
};

// values of prop_type::acknowledgement_policy
enum
{
    _prop_acknowledge_always = 0,
    _prop_acknowledge_once,
    _prop_acknowledge_never
};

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
