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
