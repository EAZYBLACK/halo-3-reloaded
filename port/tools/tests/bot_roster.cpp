#include "../../sdk/online/bot_roster.h"
#include <assert.h>
#include <string.h>

struct s_bot_persona {
    const char *name, *tag;
    int tier, model, helmet, left, right, chest, primary, secondary, tertiary, fg, bg;
};
#include "../../sdk/online/mp_bots_personas.inl"

int main()
{
    static_assert(sizeof(k_bot_personas) / sizeof(*k_bot_personas) == k_bot_roster_size, "profile count");
    bool used[2048] = {};
    for (int i = 0; i < k_bot_roster_size; ++i) {
        const auto &p = k_bot_personas[i];
        assert(strlen(p.name) <= 15 && strlen(p.tag) == 3 && p.tier >= 0 && p.tier <= 3);
        for (int j = 0; j < i; ++j)
            assert(strcmp(p.name, k_bot_personas[j].name) != 0);
        const unsigned suffix = bot_profile_suffix(i + 1);
        assert(bot_profile_index(suffix) == i && !used[suffix & 2047]);
        used[suffix & 2047] = true;
        if (i < 150)
            assert(suffix == 0x8001u + i);
    }
    assert(bot_profile_index(0x8097) == -1 && bot_profile_index(0x80ff) == -1);
    assert(bot_profile_suffix(151) == 0x8100 && bot_profile_suffix(1000) == 0x8451);
    int roster[6];
    assert(bot_parse_lineup("1,150,151,256,512,1000", roster));
    assert(roster[0] == 0 && roster[5] == 999);
    assert(!bot_parse_lineup("1,2,3,4,5,1", roster));
    assert(!bot_parse_lineup("1,2,3,4,5,1001", roster));
    assert(!bot_parse_lineup("1,2,3,4,5", roster));
    assert(!bot_parse_lineup("1,2,3,4,5,6,7", roster));
}
