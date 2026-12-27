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
        const unsigned char pid[8] = {0, 0, 0, 0, (unsigned char)i, (unsigned char)(i >> 8), 3, 9};
        assert(bot_persona_from_id(pid) == i);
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

    s_bot_target lobby[] = {{4, .25f}, {3, 1}, {2, .25f}, {6, .25f}};
    const float expected[] = {3, 6, 2, 4, 3, 6};
    for (int i = 0; i < 6; ++i)
        assert(bot_match_target(lobby, 4, i).mean == expected[i]);
    float distance[k_bot_roster_size];
    for (float &d : distance) d = -1;
    assert(bot_nearest_persona(distance, 0) == -1);
    for (float &d : distance) d = 3;
    assert(bot_nearest_persona(distance, 999) == 999);
    distance[0] = -1; // occupied
    distance[999] = .05f;
    distance[632] = .15f;
    assert(bot_nearest_persona(distance, 0) == 632);
    assert(bot_nearest_persona(distance, 999) == 999);
    for (int i = 1; i <= 20; ++i) distance[i] = (21 - i) * .001f;
    for (int i = 0; i < 25; ++i) {
        const int pick = bot_nearest_persona(distance, i);
        assert(pick >= 9 && pick <= 20);
    }
}
