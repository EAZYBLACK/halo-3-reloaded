#ifndef GAME_CAMPAIGN_METAGAME_PLAYER_TYPES_H
#define GAME_CAMPAIGN_METAGAME_PLAYER_TYPES_H
#include <stddef.h>
// match: 0x22a0c8: byte alignment preserves the identifier-table memcpy codegen.
#pragma pack(push, 1)
struct s_metagame_state_secondary
{
    unsigned char player_identifier[8];
    union {
        struct { long deaths; long betrayals; };
        struct { long score_without_bonus; long bonus; long : 32; };
    };
    long secondary_subtotal;
};
#pragma pack(pop)
typedef char campaign_metagame_player_slot_deaths_offset[(offsetof(s_metagame_state_secondary, deaths) == 8) ? 1 : -1];
typedef char campaign_metagame_player_slot_betrayals_offset[(offsetof(s_metagame_state_secondary, betrayals) == 0xc) ? 1 : -1];
typedef char campaign_metagame_player_slot_size[(sizeof(s_metagame_state_secondary) == 0x18) ? 1 : -1];

struct s_campaign_metagame_runtime_globals_secondary
{
    long total_elapsed_tick_count;
    unsigned char initialized;
    char : 8;
    char : 8;
    char : 8;
    s_metagame_state_secondary stats[4];
};
typedef char campaign_metagame_player_globals_size[(sizeof(s_campaign_metagame_runtime_globals_secondary) == 0x68) ? 1 : -1];
extern "C" s_campaign_metagame_runtime_globals_secondary g_campaign_metagame_runtime_globals_secondary;

#endif
