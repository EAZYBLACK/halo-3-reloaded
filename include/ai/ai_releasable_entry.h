#ifndef AI_AI_RELEASABLE_ENTRY_H
#define AI_AI_RELEASABLE_ENTRY_H

struct s_ai_releasable_entry
{
    bool squadless_actor;
    long index;
    long last_active_time;
};

struct potentially_releasable_storage
{
    short releasable_count;
    short next_release_index;
    s_ai_releasable_entry releasable[256];
};

extern "C" int compare_releasable_inactive_squads(const s_ai_releasable_entry *a, const s_ai_releasable_entry *b);

#endif // AI_AI_RELEASABLE_ENTRY_H
