// Replay every exported bin through the production lookup, without a map or game.
#include <cassert>
#include <cmath>
#include <cstdio>

enum { _game_engine_type_slayer = 2, _pic_seen = 1, _pic_told, _pic_heard, _pic_tracker };
struct real_point3d { float x, y, z; };
struct s_pic_know { real_point3d pos; long tick; short place; unsigned char how; };
#include "../../sdk/online/mp_bots_slayer.inl"

static real_point3d centre(const s_slayer_key &p)
{
    return { (p.x + .5f) * 5, (p.y + .5f) * 5, (p.z + .5f) * 1.5f };
}

int main()
{
    int cells = 0, routes = 0;
    for (const auto &t : k_slayer_tables) {
        assert(t.first == cells && t.count > 0);
        assert(slayer_table(2, t.map, t.layout, t.teams) == &t);
        assert(!slayer_table(1, t.map, t.layout, t.teams));
        assert(!slayer_table(2, -1, t.layout, t.teams));
        assert(!slayer_table(2, t.map, 0, t.teams));
        assert(slayer_table(2, t.map, t.layout, !t.teams) != &t);
        assert(!slayer_cell(&t, { 9999, 0, 0 }));
        for (int i = 0; i < t.count; ++i) {
            const auto &c = k_slayer_cells[cells++];
            const auto p = centre(c.at);
            assert(slayer_cell(&t, p) == &c);
            assert(slayer_cell(&t, {p.x - 2.5f, p.y - 2.5f, p.z - .75f}) == &c);
            assert(slayer_cell(&t, {p.x, p.y, p.z + .75f}) != &c);
            assert(fabsf(slayer_patrol(&t, p)) <= .271f);
            assert(slayer_patrol(nullptr, p) == 0);
            s_pic_know k = {p, 100, 0, _pic_seen};
            assert(!slayer_departure(nullptr, k, 60, false));
            assert(!slayer_departure(&t, k, 20, false));
            assert(!slayer_departure(&t, k, 120, false));
            assert(!slayer_departure(&t, k, 60, true));
            if (!c.strength) {
                assert(!slayer_departure(&t, k, 60, false));
                continue;
            }
            ++routes;
            assert(slayer_departure(&t, k, 60, false) == &c);
            k.how = _pic_told;
            assert(slayer_departure(&t, k, 60, false) == &c);
            k.how = _pic_heard;
            assert(!slayer_departure(&t, k, 60, false));
            k.how = _pic_tracker;
            assert(!slayer_departure(&t, k, 60, false));
            const auto next = centre(c.next);
            const float peak = slayer_route(c, next, 60);
            assert(peak > 0 && peak <= .6f);
            assert(slayer_route(c, p, 60) == 0);
            assert(slayer_route(c, next, 30) < peak && slayer_route(c, next, 90) < peak);
        }
    }
    assert(cells == (int)(sizeof(k_slayer_cells) / sizeof(k_slayer_cells[0])));
    printf("bot map sense: %d cells, %d routes ok\n", cells, routes);
}
