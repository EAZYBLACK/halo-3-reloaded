// port/sdk/online/bot_profiles.c: the bots' own statistics, asked of the Live server by the machine hosting them.
//
// Every bot profile (mp_bots.cpp's personas) has one xuid of its own, and the server keeps that bot's numbers as it
// keeps a player's: the host's game writes them at the start and end of each match like every player's, and the server
// takes a bot's only from the match's host. Here the host reads them back, with the same request a player's game makes
// for itself (POST .../stats/read: port_live_read_stats), on the Live worker so the game never waits. The game thread
// reads the answers through port_bot_profiles_get. Called from the game's thread and the Live worker; a spin lock keeps
// the table consistent.
#include "bot_profiles.h"
#include "live.h"
#include "lan_host.h"

typedef unsigned long long u64;

#define BOT_PROFILES 2048 // low 11 bits uniquely identify the full roster including the legacy block
#define BOT_PROFILES_BATCH 16                        // xuids the server answers about in one call
#define BOT_PROFILES_FRESH_US (3ull * 60 * 1000000)  // a bot's numbers are asked again after this (it may have played)

// What the server keeps (server/server.js GLOBAL_STATS, CUSTOM_STATS, PLAYLIST_STATS): view, then its columns.
#define VIEW_GLOBAL 1u
#define VIEW_CUSTOM 3u
enum { G_EXP = 4, G_PENALTY = 5, G_FIRST = 6, G_HIGHEST = 7, G_LAST = 8, G_RANKED_COMPLETED = 9, G_RANKED_PLAYED = 10,
    G_RANKED_WON = 11, G_SOCIAL_COMPLETED = 12, G_SOCIAL_PLAYED = 13, G_SOCIAL_WON = 14 };
enum { C_COMPLETED = 1, C_WON = 3 };
enum { P_COMPLETED = 1, P_PLAYED = 2, P_WON = 3, P_SKILL = 4 };
static const unsigned short k_global_columns[] = { G_EXP, G_PENALTY, G_FIRST, G_HIGHEST, G_LAST, G_RANKED_COMPLETED,
    G_RANKED_PLAYED, G_RANKED_WON, G_SOCIAL_COMPLETED, G_SOCIAL_PLAYED, G_SOCIAL_WON };
static const unsigned short k_custom_columns[] = { C_COMPLETED, C_WON };
static const unsigned short k_playlist_columns[] = { P_COMPLETED, P_PLAYED, P_WON, P_SKILL };
// the TrueSkill rating the server works out after each match, as doubles (server/server.js MU_COLUMN, SIGMA_COLUMN)
enum { R_MU = 63, R_SIGMA = 64 };
static const unsigned short k_rating_columns[] = { R_MU, R_SIGMA };
#define COUNT(a) ((unsigned int)(sizeof(a) / sizeof((a)[0])))

typedef struct {
    u64 xuid;            // 0: a free slot
    u64 asked_us;        // when the server was last asked about this bot
    unsigned int asked_view;
    unsigned int stats_view; // the playlist the playlist part of stats is from
    port_bot_stats stats;
    unsigned int asked_rating_view;
    unsigned int rating_view; // the playlist rating below is from (0: none known)
    int rating_valid;
    double mu, sigma;
} bot_entry;

static struct {
    int lock;
    bot_entry bots[BOT_PROFILES];
} g_profiles;

static void lock(void)
{
    while (__atomic_exchange_n(&g_profiles.lock, 1, __ATOMIC_ACQUIRE) != 0) {
    }
}

static void unlock(void) { __atomic_store_n(&g_profiles.lock, 0, __ATOMIC_RELEASE); }

static bot_entry *find_locked(u64 xuid)
{
    bot_entry *e = &g_profiles.bots[xuid & (BOT_PROFILES - 1)];
    return e->xuid == xuid ? e : 0;
}

typedef struct {
    unsigned int count;
    unsigned int playlist_view;
    unsigned int rating_view;
    u64 xuids[BOT_PROFILES_BATCH];
} fetch_job;

static int column_value(const port_live_stats_view *view, unsigned int row, unsigned int id, int *found)
{
    const port_live_property *c = view->columns + (unsigned long)row * view->column_count;
    for (unsigned int i = 0; i < view->rows[row].column_count; i++)
        if (c[i].id == id) {
            *found = 1;
            return (int)c[i].int_val;
        }
    return 0;
}

static int column(const port_live_stats_view *view, unsigned int row, unsigned int id)
{
    int found = 0;
    return column_value(view, row, id, &found);
}

static double column_double(const port_live_stats_view *view, unsigned int row, unsigned int id, int *found)
{
    const port_live_property *c = view->columns + (unsigned long)row * view->column_count;
    for (unsigned int i = 0; i < view->rows[row].column_count; i++)
        if (c[i].id == id && (c[i].type == PORT_LIVE_PROP_DOUBLE || c[i].type == PORT_LIVE_PROP_FLOAT)) {
            *found = 1;
            return c[i].double_val;
        }
    *found = 0;
    return 0;
}

static int row_of(const port_live_stats_view *view, u64 xuid)
{
    for (unsigned int r = 0; r < view->row_count; r++)
        if (view->rows[r].xuid == xuid)
            return (int)r;
    return -1;
}

static PORT_MS_ABI void fetch(const void *data)
{
    const fetch_job *job = (const fetch_job *)data;
    port_live_stats_row rows[4][BOT_PROFILES_BATCH];
    port_live_property global[BOT_PROFILES_BATCH * COUNT(k_global_columns)];
    port_live_property custom[BOT_PROFILES_BATCH * COUNT(k_custom_columns)];
    port_live_property playlist[BOT_PROFILES_BATCH * COUNT(k_playlist_columns)];
    port_live_property rating[BOT_PROFILES_BATCH * COUNT(k_rating_columns)];
    port_live_stats_view views[4];
    __builtin_memset(views, 0, sizeof(views));
    // global, custom, then the playlist's numbers and its rating when there is a playlist (the rating's index is 3
    // either way: with no playlist view there is no rating view either)
    const unsigned short *ids[4] = { k_global_columns, k_custom_columns, k_playlist_columns, k_rating_columns };
    const unsigned int counts[4] = { COUNT(k_global_columns), COUNT(k_custom_columns), COUNT(k_playlist_columns),
        COUNT(k_rating_columns) };
    port_live_property *columns[4] = { global, custom, playlist, rating };
    const unsigned int view_ids[4] = { VIEW_GLOBAL, VIEW_CUSTOM, job->playlist_view, job->rating_view };
    const unsigned int view_count = !job->playlist_view ? 2u : job->rating_view ? 4u : 3u;
    for (unsigned int v = 0; v < view_count; v++) {
        views[v].view_id = view_ids[v];
        views[v].column_count = counts[v];
        for (unsigned int c = 0; c < counts[v]; c++)
            views[v].column_ids[c] = ids[v][c];
        views[v].rows = rows[v];
        views[v].columns = columns[v];
    }
    port_live_read_stats(job->xuids, job->count, views, view_count);

    lock();
    for (unsigned int i = 0; i < job->count; i++) {
        bot_entry *e = find_locked(job->xuids[i]);
        const int g = row_of(&views[0], job->xuids[i]);
        if (e == 0 || g < 0)
            continue; // a bot that has not played yet, or no answer: what was known stays
        port_bot_stats s = e->stats;
        s.global_valid = 1;
        s.experience_base = column(&views[0], (unsigned int)g, G_EXP);
        s.experience_penalty = column(&views[0], (unsigned int)g, G_PENALTY);
        s.highest_skill = column(&views[0], (unsigned int)g, G_HIGHEST);
        s.first_played = column(&views[0], (unsigned int)g, G_FIRST);
        s.last_played = column(&views[0], (unsigned int)g, G_LAST);
        s.ranked_played = column(&views[0], (unsigned int)g, G_RANKED_PLAYED);
        s.ranked_completed = column(&views[0], (unsigned int)g, G_RANKED_COMPLETED);
        s.ranked_won = column(&views[0], (unsigned int)g, G_RANKED_WON);
        s.unranked_played = column(&views[0], (unsigned int)g, G_SOCIAL_PLAYED);
        s.unranked_completed = column(&views[0], (unsigned int)g, G_SOCIAL_COMPLETED);
        s.unranked_won = column(&views[0], (unsigned int)g, G_SOCIAL_WON);
        const int c = row_of(&views[1], job->xuids[i]);
        s.custom_completed = c < 0 ? 0 : column(&views[1], (unsigned int)c, C_COMPLETED);
        s.custom_won = c < 0 ? 0 : column(&views[1], (unsigned int)c, C_WON);
        unsigned int stats_view = e->stats_view;
        if (job->playlist_view) {
            // the server answered (the bot has numbers), so no row here means none in this playlist yet
            const int p = row_of(&views[2], job->xuids[i]);
            stats_view = job->playlist_view;
            s.playlist_valid = p >= 0;
            s.playlist_skill = p < 0 ? 0 : column(&views[2], (unsigned int)p, P_SKILL);
            s.playlist_played = p < 0 ? 0 : column(&views[2], (unsigned int)p, P_PLAYED);
            s.playlist_completed = p < 0 ? 0 : column(&views[2], (unsigned int)p, P_COMPLETED);
            s.playlist_won = p < 0 ? 0 : column(&views[2], (unsigned int)p, P_WON);
        }
        e->stats = s;
        e->stats_view = stats_view;
        if (view_count == 4) {
            // no row: the server has no rating for this bot in this playlist (it has not played there yet)
            const int r = row_of(&views[3], job->xuids[i]);
            int has_mu = 0, has_sigma = 0;
            const double mu = r < 0 ? 0 : column_double(&views[3], (unsigned int)r, R_MU, &has_mu);
            const double sigma = r < 0 ? 0 : column_double(&views[3], (unsigned int)r, R_SIGMA, &has_sigma);
            e->rating_view = job->rating_view;
            e->rating_valid = has_mu && has_sigma && sigma > 0;
            e->mu = e->rating_valid ? mu : 0;
            e->sigma = e->rating_valid ? sigma : 0;
        }
    }
    unlock();
}

PORT_MS_ABI void port_bot_profiles_request(const unsigned long long *xuids, unsigned int count, unsigned int playlist_view,
    unsigned int rating_view)
{
    if (xuids == 0 || count == 0 || !port_live_enabled() || !port_live_signed_in())
        return;
    const u64 now = lan_host_microseconds() | 1;
    fetch_job job;
    job.count = 0;
    job.playlist_view = playlist_view;
    job.rating_view = playlist_view ? rating_view : 0;
    for (unsigned int i = 0; i < count; i++) {
        if (xuids[i] == 0)
            continue;
        lock();
        bot_entry *e = find_locked(xuids[i]);
        if (e == 0) {
            e = &g_profiles.bots[xuids[i] & (BOT_PROFILES - 1)];
            __builtin_memset(e, 0, sizeof(*e));
            e->xuid = xuids[i];
        }
        const int due = e->asked_us == 0 || now - e->asked_us > BOT_PROFILES_FRESH_US || e->asked_view != playlist_view ||
            e->asked_rating_view != job.rating_view;
        if (due) {
            e->asked_us = now;
            e->asked_view = playlist_view;
            e->asked_rating_view = job.rating_view;
        }
        unlock();
        if (!due)
            continue;
        job.xuids[job.count++] = xuids[i];
        if (job.count == BOT_PROFILES_BATCH) {
            port_live_post(fetch, &job, sizeof(job));
            job.count = 0;
        }
    }
    if (job.count != 0)
        port_live_post(fetch, &job, sizeof(job));
}

PORT_MS_ABI int port_bot_profiles_get(unsigned long long xuid, unsigned int playlist_view, port_bot_stats *out)
{
    if (out == 0)
        return 0;
    __builtin_memset(out, 0, sizeof(*out));
    lock();
    const bot_entry *e = find_locked(xuid);
    const int known = e != 0 && xuid != 0;
    if (known) {
        *out = e->stats;
        if (e->stats_view != playlist_view || playlist_view == 0)
            out->playlist_valid = 0;
    }
    unlock();
    return known;
}

PORT_MS_ABI int port_bot_profiles_get_rating(unsigned long long xuid, unsigned int rating_view, double *mu, double *sigma)
{
    int known = 0;
    lock();
    const bot_entry *e = find_locked(xuid);
    if (e != 0 && xuid != 0 && rating_view != 0 && e->rating_view == rating_view && e->rating_valid) {
        known = 1;
        if (mu)
            *mu = e->mu;
        if (sigma)
            *sigma = e->sigma;
    }
    unlock();
    return known;
}
