#ifndef AI_RESERVED_HINTS_H
#define AI_RESERVED_HINTS_H

#include <stddef.h>

// actor_moving_compute_reserved_hints fills four hint reservations.
// path_state_new copies this 18-byte list to path_state +0x280d8; the separate
// 242-byte flying-area evaluation cache starts at +0x280ea.
struct s_hint_penalty
{
    short hint_index;
    signed char structure_bsp_index;
    signed char usage_count;
};

struct s_hint_penalty_cache
{
    s_hint_penalty penalties[4];
    short count;
};

typedef char reserved_hint_size[(sizeof(s_hint_penalty) == 4) ? 1 : -1];
typedef char reserved_hints_size[(sizeof(s_hint_penalty_cache) == 18) ? 1 : -1];
typedef char reserved_hints_alignment[(__alignof(s_hint_penalty_cache) == 2) ? 1 : -1];
typedef char reserved_hints_count_offset[((offsetof(s_hint_penalty_cache, count)) == 16) ? 1 : -1];

#endif // AI_RESERVED_HINTS_H
