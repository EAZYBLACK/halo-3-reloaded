// Aggregate on-foot behaviour on the exact Slayer layout. Only the normal
// picture of the match can supply an opponent's last reported position.
struct s_slayer_key {
    short x, y, z;
};
struct s_slayer_cell {
    s_slayer_key at, next;
    signed char traffic;
    unsigned char strength;
};
struct s_slayer_table {
    long map;
    unsigned long layout;
    int teams, first, count;
};
#include "mp_bots_slayer_data.inl"

static const s_slayer_table *slayer_table(long engine, long map, unsigned long layout, bool teams)
{
    if (engine == _game_engine_type_slayer) {
        for (const auto &t : k_slayer_tables)
            if (t.map == map && t.layout == layout && t.teams == (int)teams)
                return &t;
    }
    return nullptr;
}

// Same half-open bins as map_sense.py, including negative coordinates.
static int slayer_compare(const s_slayer_key &key, int x, int y, int z)
{
    if (key.x != x) return key.x < x ? -1 : 1;
    if (key.y != y) return key.y < y ? -1 : 1;
    return key.z == z ? 0 : key.z < z ? -1 : 1;
}

static const s_slayer_cell *slayer_cell(const s_slayer_table *t, const real_point3d &p)
{
    if (!t)
        return nullptr;
    const int x = (int)floorf(p.x / 5.0f), y = (int)floorf(p.y / 5.0f), z = (int)floorf(p.z / 1.5f);
    int lo = t->first, hi = lo + t->count;
    while (lo < hi) {
        const int i = lo + (hi - lo) / 2;
        const int d = slayer_compare(k_slayer_cells[i].at, x, y, z);
        if (!d) return &k_slayer_cells[i];
        if (d < 0) lo = i + 1;
        else hi = i;
    }
    return nullptr;
}

// Bias between otherwise similar patrol choices, at most +/-0.27. A place
// people frequent need not be safe. The ordinary danger penalties still apply.
static float slayer_patrol(const s_slayer_table *t, const real_point3d &centre)
{
    const s_slayer_cell *c = slayer_cell(t, centre);
    return c ? 0.006f * c->traffic : 0.0f;
}

// Only an identified sighting can suggest a route. A sound or radar contact
// alone has no identity. Weight peaks two seconds after losing sight.
static const s_slayer_cell *slayer_departure(const s_slayer_table *t, const s_pic_know &last, long age, bool bot)
{
    if (bot || (last.how != _pic_seen && last.how != _pic_told) || age <= 20 || age >= 120)
        return nullptr;
    const s_slayer_cell *c = slayer_cell(t, last.pos);
    return c && c->strength ? c : nullptr;
}

static float slayer_route(const s_slayer_cell &c, const real_point3d &centre, long age)
{
    if (slayer_compare(c.next, (int)floorf(centre.x / 5.0f), (int)floorf(centre.y / 5.0f),
                       (int)floorf(centre.z / 1.5f)))
        return 0.0f;
    const float time = age < 60 ? (float)(age - 20) / 40.0f : (float)(120 - age) / 60.0f;
    return time * (0.006f * c.strength);
}
