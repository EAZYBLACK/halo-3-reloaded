#ifndef AI_AI_RELEASABLE_ENTRY_H
#define AI_AI_RELEASABLE_ENTRY_H

struct potentially_releasable_squad
{
    bool squadless_actor;
    long squad_index;
    long last_active_time;
};

struct potentially_releasable_storage
{
    short releasable_count;
    short next_release_index;
    potentially_releasable_squad releasable[256];
};

extern "C" int compare_releasable_inactive_squads(const potentially_releasable_squad *a, const potentially_releasable_squad *b);

#endif // AI_AI_RELEASABLE_ENTRY_H
