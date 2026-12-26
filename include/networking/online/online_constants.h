#ifndef NETWORKING_ONLINE_ONLINE_CONSTANTS_H
#define NETWORKING_ONLINE_ONLINE_CONSTANTS_H
#include "networking/online/online_context_types.h"

static __forceinline long online_constant_get_game_mode_by_xlast_index(long xlast_index)
{
    return xlast_index + 23;
}
static __forceinline long online_constant_get_game_type(bool ranked)
{
    if (ranked) return _online_context_value_game_type_ranked;
    else return _online_context_value_game_type_standard;
}

enum e_online_data_type { _online_data_context };
extern e_online_data_type k_online_property_data_type_map[];

#endif
