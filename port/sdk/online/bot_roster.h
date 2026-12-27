#pragma once

// One-based profile numbers. Preserve the first 150 XUIDs, and leave the rest of
// the historical 80xx block alone (some servers already have records there).
enum { k_bot_original_count = 150, k_bot_roster_size = 1000, k_bot_league_size = 6 };
static inline unsigned int bot_profile_suffix(unsigned int number)
{
    return number <= k_bot_original_count ? 0x8000u + number : 0x8100u + number - k_bot_original_count - 1;
}

static inline int bot_profile_index(unsigned int suffix)
{
    if (suffix > 0x8000 && suffix <= 0x8000 + k_bot_original_count)
        return (int)suffix - 0x8001;
    if (suffix >= 0x8100 && suffix <= bot_profile_suffix(k_bot_roster_size))
        return (int)suffix - 0x8100 + k_bot_original_count;
    return -1;
}

static inline int bot_persona_from_id(const unsigned char *bytes)
{
    const int index = bytes[4] | (bytes[5] << 8);
    return index < k_bot_roster_size ? index : -1;
}

struct s_bot_target {
    float mean, sigma;
};

// Match the two ends of a mixed lobby first, even when only two seats
// remain. Continue towards the middle, giving each player one turn.
static inline s_bot_target bot_match_target(s_bot_target *players, int count, int bots)
{
    for (int i = 1; i < count; ++i) {
        const s_bot_target p = players[i];
        int j = i;
        while (j && players[j - 1].mean - 3 * players[j - 1].sigma > p.mean - 3 * p.sigma) {
            players[j] = players[j - 1];
            --j;
        }
        players[j] = p;
    }
    const int turn = bots % count;
    return players[turn % 2 ? count - 1 - turn / 2 : turn / 2];
}

// Draw among the nearest twelve including ties. A large group of fresh
// profiles must not drown out a handful of close matches at the top end.
static inline int bot_nearest_persona(const float *distance, unsigned int random)
{
    float nearest[12];
    int size = 0;
    for (int i = 0; i < k_bot_roster_size; ++i) {
        const float d = distance[i];
        if (!(d >= 0) || (size == 12 && d >= nearest[11]))
            continue;
        int j = size < 12 ? size++ : 11;
        while (j && nearest[j - 1] > d) {
            nearest[j] = nearest[j - 1];
            --j;
        }
        nearest[j] = d;
    }
    if (!size)
        return -1;
    // One quarter of the initial standard deviation beyond the best fit.
    const float ceiling = nearest[0] + 0.25f;
    const float limit = nearest[size - 1] < ceiling ? nearest[size - 1] : ceiling;
    unsigned int pool = 0;
    for (int i = 0; i < k_bot_roster_size; ++i)
        if (distance[i] >= 0 && distance[i] <= limit)
            ++pool;
    unsigned int pick = random % pool;
    for (int i = 0; i < k_bot_roster_size; ++i)
        if (distance[i] >= 0 && distance[i] <= limit && pick-- == 0)
            return i;
    return -1;
}

// The first player in an offline simulation is the AI driving the host.
// Reject a partial or duplicate lineup instead of filling it with unrelated bots.
static inline bool bot_parse_lineup(const char *text, int *out)
{
    if (!text)
        return false;
    for (int i = 0; i < k_bot_league_size; ++i) {
        int number = 0;
        while (*text >= '0' && *text <= '9') {
            number = number * 10 + (*text++ - '0');
            if (number > k_bot_roster_size)
                return false;
        }
        if (!number || *text != (i + 1 == k_bot_league_size ? '\0' : ','))
            return false;
        ++text;
        for (int j = 0; j < i; ++j)
            if (out[j] == number - 1)
                return false;
        out[i] = number - 1;
    }
    return true;
}
