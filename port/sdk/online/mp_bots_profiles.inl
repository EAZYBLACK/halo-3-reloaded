// Bot profiles: each bot is a player of its own, with its own statistics and rank.
// (Part of mp_bots.cpp, which includes this file. It is not compiled on its own.)
//
// A bot's name, service tag, armour and natural skill come from its persona (k_bot_personas). Its xuid comes from the
// persona too, the same in every match on every host, so the Live server keeps that bot's numbers (EXP, highest skill,
// games played and won, skill in each playlist) under it as it keeps a player's (server/server.js takes a bot's
// numbers only from the match's host). The host asks for them in the background (bot_profiles.c) and puts them in
// the bot's player configuration, where a player's own game puts the player's: the lobby, the carnage report and
// matchmaking's team balance then see the bot's rank, not the host's.
//
// A bot with no numbers yet (it has never played, or the server has not answered yet, or the game is offline) starts
// where a new player starts: no EXP, skill 1, TrueSkill mu 3 and sigma 1. It earns its rank and skill as anyone does:
// the server works its TrueSkill rating out after every match, as Xbox Live did a player's, and the game works its
// skill level out of that rating and the games it has won (multiplayer_game_hopper_compute_skill_level). Its rating
// also goes, as a player's does, into the match quality and update weight of everyone it plays (Live only ever matched
// players near each other's rating, so bots are picked near the lobby's people: bot_profile_pick_persona).

} // namespace: the game's own globals are named outside it

#include "bot_profiles.h"
#include "networking/logic/network_leaderboard_globals_types.h"
#include "networking/logic/network_banhammer_controller_types.h"

extern unsigned long k_online_leaderboard_id_map[]; // online_statistics_xenon.cpp: the game's leaderboards' Live views

namespace {

// A profile keeps its identity across hosts, seasons and roster expansions.
static unsigned __int64 bot_profile_xuid(int persona_index)
{
    return k_bot_xuid_base | bot_profile_suffix((unsigned int)persona_index + 1);
}

static int bot_profile_persona_of(unsigned __int64 xuid)
{
    return (xuid & k_bot_xuid_mask) == k_bot_xuid_base ? bot_profile_index((unsigned int)xuid & 0xffff) : -1;
}

// The playlist this machine's matchmaking lobby is in (0xFFFF: none) and the Live view its skill is kept in (0: none):
// what a player's own game asks the server for (network_leaderboard_submit_query_for_user).
static unsigned int bot_profile_playlist_view(unsigned short *playlist)
{
    *playlist = network_leaderboard_globals.playlist;
    const long board = (long)network_leaderboard_globals.playlist_skill_leaderboard;
    if (*playlist == 0xFFFF || board < 0)
        return 0;
    return (unsigned int)k_online_leaderboard_id_map[board];
}

// The Live view the playlist's TrueSkill ratings are kept in (0: none): network_leaderboard_globals.playlist_leaderboard
// (0xFFFF00xx ranked, 0xFFFE00xx social), from which a player's own game reads their mu and sigma.
static unsigned int bot_profile_rating_view(void)
{
    const long board = (long)network_leaderboard_globals.playlist_leaderboard;
    if (network_leaderboard_globals.playlist == 0xFFFF || board < 0)
        return 0;
    return (unsigned int)k_online_leaderboard_id_map[board];
}

// A bot's rating in this machine's playlist: the server's, or a new player's when it has none there (yet).
static void bot_profile_rating(unsigned __int64 xuid, float *mu, float *sigma)
{
    double m, s;
    if (port_bot_profiles_get_rating(xuid, bot_profile_rating_view(), &m, &s)) {
        *mu = (float)m;
        *sigma = (float)s;
    } else {
        *mu = 3.0f;
        *sigma = 1.0f;
    }
}

static long bot_profile_pin(long value, long lowest, long highest)
{
    return value < lowest ? lowest : value > highest ? highest : value;
}

// Puts the bot's own numbers (none yet: a new player's) into its player configuration, in place of whatever was there
// (a new bot's configuration starts as a copy of the host's).
static void bot_profile_fill_statistics(s_player_configuration_from_client *cfg)
{
    unsigned short playlist;
    const unsigned int view = bot_profile_playlist_view(&playlist);
    port_bot_stats s;
    port_bot_profiles_get(cfg->xuid, view, &s);

    // as network_leaderboard_build_user_stats builds a player's from the same server columns
    memset(&cfg->global_statistics, 0, sizeof(cfg->global_statistics));
    cfg->global_statistics.valid = true;
    cfg->global_statistics.experience_base = bot_profile_pin(s.experience_base, 0, 0x1ffff);
    cfg->global_statistics.experience_penalty = bot_profile_pin(s.experience_penalty, -0x1ffff, 0x1ffff);
    cfg->global_statistics.highest_skill = bot_profile_pin(s.highest_skill, 1, 50);

    s_player_displayed_statistics &d = cfg->displayed_statistics;
    // a bot that has not played: "first played" is when it was first seen here, and stays so
    const long now = d.valid && d.first_played > 0 ? d.first_played : (long)_time64(0);
    memset(&d, 0, sizeof(d));
    d.valid = true;
    d.ranked_played = bot_profile_pin(s.ranked_played, 0, 0x1ffff);
    d.ranked_completed = bot_profile_pin(s.ranked_completed, 0, 0x1ffff);
    d.ranked_won = bot_profile_pin(s.ranked_won, 0, 0x1ffff);
    d.unranked_played = bot_profile_pin(s.unranked_played, 0, 0x1ffff);
    d.unranked_completed = bot_profile_pin(s.unranked_completed, 0, 0x1ffff);
    d.unranked_won = bot_profile_pin(s.unranked_won, 0, 0x1ffff);
    d.custom_completed = bot_profile_pin(s.custom_completed, 0, 0x1ffff);
    d.custom_won = bot_profile_pin(s.custom_won, 0, 0x1ffff);
    d.first_played = s.first_played > 0 ? s.first_played : now;
    d.last_played = s.last_played > 0 ? s.last_played : now;

    s_queried_player_hopper_statistics &h = cfg->hopper_statistics;
    memset(&h, 0, sizeof(h));
    if (view != 0) {
        h.valid = true;
        h.hopper_identifier = playlist;
        bot_profile_rating(cfg->xuid, &h.mu, &h.sigma); // as network_leaderboard_build_user_stats: 3 and 1 if none
        h.old_skill = bot_profile_pin(s.playlist_skill, 1, 50); // port_bot_profiles_get gave 0s if none in it yet
        h.games_played = bot_profile_pin(s.playlist_played, 0, 0x1ffff);
        h.games_completed = bot_profile_pin(s.playlist_completed, 0, 0x1ffff);
        h.games_won = bot_profile_pin(s.playlist_won, 0, 0x1ffff);
    }
}

// Vary opponents without drawing from the entire range of nearby ratings.
static const int k_bot_pick_pool = 12;

// How many of a local player's last opponents in this playlist were this bot, as the game counts them
// (multiplayer_game_hopper_client_compute_repeated_play_adjustment_weight): its own record of them, per controller.
static long bot_profile_times_met(long controller_index, unsigned short hopper_identifier, long recent, unsigned __int64 xuid)
{
    if (controller_index < 0 || controller_index >= 4)
        return 0;
    const s_network_banhammer_controller_data &controller = g_network_banhammer_globals.controllers[controller_index];
    if ((controller.flags & 1) == 0)
        return 0;
    const s_network_banhammer_repeated_play_list &history = controller.repeated_play_list;
    long met = 0, examined = 0;
    for (long i = history.entry_count < 384 ? history.entry_count : 384; i-- > 0 && examined < recent; ) {
        const s_network_banhammer_repeated_play_entry &entry = history.entries[i];
        if (entry.hopper_identifier != hopper_identifier)
            continue;
        if (memcmp(entry.player_identifier, &xuid, sizeof(xuid)) == 0)
            met++;
        examined++;
    }
    return met;
}

// Whether any person playing on this machine has met this bot often enough lately that meeting it again would cut how
// much the match counts for them.
static bool bot_profile_met_too_often(const c_network_session_membership *membership, unsigned __int64 xuid)
{
    const c_hopper_configuration *hopper = multiplayer_game_hoppers_get_current_hopper_configuration();
    if (!hopper)
        return false;
    const long recent = hopper->get_repeated_opponents_to_consider_for_penalty();
    const long start = hopper->get_repeated_opponents_skill_throttle_start();
    if (recent <= 0 || start <= 0)
        return false; // the playlist does not count repeats
    const long local = membership->local_peer_index();
    for (long p = membership->get_first_player(); p != -1; p = membership->get_next_player(p)) {
        const s_network_session_player *pl = membership->get_player(p);
        if (!pl || pl->peer_index != local || (pl->configuration.client.xuid & k_bot_xuid_mask) == k_bot_xuid_base)
            continue;
        // met that many times before, this match makes one more: from `start` it counts for less
        if (bot_profile_times_met(pl->controller_index, hopper->get_hopper_identifier(), recent, xuid) >= start)
            return true;
    }
    return false;
}

// Prefer similar ability and uncertainty. A fresh profile at mu 3, sigma 1
// should not crowd out established opponents with means near 3.
static int bot_profile_measure_personas(const c_network_session_membership *membership,
    float target, float uncertainty, bool skip_met,
    float *distance)
{
    int count = 0;
    for (int idx = 0; idx < k_bot_persona_count; idx++) {
        wchar_t candidate[16];
        format_bot_gamertag(candidate, k_bot_personas[idx].name);
        bool used = false;
        for (long p = membership->get_first_player(); p != -1 && !used; p = membership->get_next_player(p)) {
            const s_network_session_player *pl = membership->get_player(p);
            used = pl && wchar_eq_ci(pl->configuration.client.name, candidate);
        }
        if (!used && skip_met)
            used = bot_profile_met_too_often(membership, bot_profile_xuid(idx));
        float mu, sigma;
        bot_profile_rating(bot_profile_xuid(idx), &mu, &sigma);
        distance[idx] = used ? -1.0f : (float)(fabs(mu - target) + fabs(sigma - uncertainty));
        if (!used)
            count++;
    }
    return count;
}

static int bot_profile_pick_persona(const c_network_session_membership *membership)
{
    const unsigned int rating_view = bot_profile_rating_view();
    if (rating_view == 0)
        return pick_unused_persona(membership);
    const unsigned short playlist = network_leaderboard_globals.playlist;
    double target = 0;
    int people = 0;
    float means[16], deviations[16];
    for (long p = membership->get_first_player(); p != -1; p = membership->get_next_player(p)) {
        const s_network_session_player *pl = membership->get_player(p);
        if (!pl || (pl->configuration.client.xuid & k_bot_xuid_mask) == k_bot_xuid_base)
            continue; // a bot
        const s_queried_player_hopper_statistics &h = pl->configuration.client.hopper_statistics;
        target += h.valid && h.hopper_identifier == playlist ? h.mu : 3.0; // as the game itself takes a player's
        const bool rated = h.valid && h.hopper_identifier == playlist && h.sigma > 0;
        means[people] = rated ? h.mu : 3.0f;
        deviations[people++] = rated ? h.sigma : 0.0f;
    }
    if (!people)
        return pick_unused_persona(membership);
    // Take turns matching individual people. Use the lobby mean for a
    // player with no rating for this playlist yet.
    const int seat = (membership->get_player_count() - people) % people;
    const float mean = deviations[seat] > 0 ? means[seat] : (float)(target / people);
    const float sigma = deviations[seat] > 0 ? deviations[seat] : 1.0f;
    static float distance[k_bot_persona_count];
    int count = bot_profile_measure_personas(membership, mean, sigma, true, distance);
    if (count == 0)
        count = bot_profile_measure_personas(membership, mean, sigma, false, distance);
    if (count == 0)
        return pick_unused_persona(membership);
    // the k_bot_pick_pool-th nearest distance: every persona at most that far is in the pool (ties all in)
    float limit = 0;
    for (int round = 0, taken = 0; taken < k_bot_pick_pool && taken < count; round++) {
        float next = -1;
        for (int idx = 0; idx < k_bot_persona_count; idx++)
            if (distance[idx] >= 0 && (round == 0 ? true : distance[idx] > limit) && (next < 0 || distance[idx] < next))
                next = distance[idx];
        if (next < 0)
            break;
        limit = next;
        for (int idx = 0; idx < k_bot_persona_count; idx++)
            if (distance[idx] == next)
                taken++;
    }
    int pool = 0;
    for (int idx = 0; idx < k_bot_persona_count; idx++)
        if (distance[idx] >= 0 && distance[idx] <= limit)
            pool++;
    int pick = (int)(bot_rand() % (unsigned int)pool);
    for (int idx = 0; idx < k_bot_persona_count; idx++)
        if (distance[idx] >= 0 && distance[idx] <= limit && pick-- == 0)
            return idx;
    return pick_unused_persona(membership);
}

// A new bot: its configuration starts as a copy of the host's, so none of the host's numbers may stay.
static void bot_profile_start_statistics(s_player_configuration_from_client *cfg)
{
    // no Bungie.net mark: every person has one (user_interface_controller.cpp), so this is what tells a bot apart
    cfg->bungienet_user = 0;
    memset(&cfg->displayed_statistics, 0, sizeof(cfg->displayed_statistics));
    bot_profile_fill_statistics(cfg);
}

// From port_bots_session_idle on the host, once a second for each session (the party's and matchmaking's are both
// looked after): keeps the server asked about the lobby's bots, and puts their numbers on them again whenever the
// numbers change (an answer arrived, the playlist changed, a match ended). Not during a match: a player's rank does
// not change in the middle of one either.
static struct {
    const c_network_session *session;
    unsigned long checked_ms;
} g_bot_profiles_checked[4];

static bool bot_profiles_due(const c_network_session *session, unsigned long now_ms)
{
    int slot = 0;
    for (int i = 0; i < 4; i++) {
        if (g_bot_profiles_checked[i].session == session) {
            slot = i;
            break;
        }
        if (now_ms - g_bot_profiles_checked[i].checked_ms > now_ms - g_bot_profiles_checked[slot].checked_ms)
            slot = i; // the one looked at longest ago, for a session not seen before
    }
    if (g_bot_profiles_checked[slot].session == session && now_ms - g_bot_profiles_checked[slot].checked_ms < 1000)
        return false;
    g_bot_profiles_checked[slot].session = session;
    g_bot_profiles_checked[slot].checked_ms = now_ms;
    return true;
}

static void bot_profiles_session_update(c_network_session *session)
{
    if (!bot_profiles_due(session, bot_time_ms()))
        return;
    c_network_session_parameters *params = session->get_session_parameters();
    if (params) {
        const long mode = params->m_parameters.session_mode.get();
        if (mode == _network_session_mode_in_game || mode == _network_session_mode_end_game)
            return;
    }
    c_network_session_membership *membership = session->get_session_membership_for_update();
    if (!membership || !membership->has_membership())
        return;

    unsigned short playlist;
    const unsigned int view = bot_profile_playlist_view(&playlist);
    const unsigned int rating_view = bot_profile_rating_view();
    // Stagger the background scan, leaving space for lobby traffic. The
    // stride visits all 1,000 profiles without queuing all 63 requests at once.
    if (session->m_session_class == _network_session_class_xbox_live && view && rating_view) {
        static unsigned long last_ms;
        static int cursor;
        const unsigned long now = bot_time_ms();
        if (!last_ms || now - last_ms >= 900) {
            last_ms = now;
            unsigned long long batch[32];
            for (int i = 0; i < 32; ++i) {
                batch[i] = bot_profile_xuid(cursor);
                cursor = (cursor + 137) % k_bot_persona_count;
            }
            port_bot_profiles_request(batch, 32, view, rating_view);
        }
    }
    unsigned long long xuids[16];
    unsigned int count = 0;
    for (long pl = membership->get_first_player(); pl != -1 && count < 16; pl = membership->get_next_player(pl)) {
        const unsigned __int64 xuid = membership->get_player_xuid(pl);
        if (bot_profile_persona_of(xuid) >= 0)
            xuids[count++] = xuid;
    }
    if (count == 0)
        return;
    if (session->m_session_class == _network_session_class_xbox_live)
        port_bot_profiles_request(xuids, count, view, rating_view);

    for (long pl = membership->get_first_player(); pl != -1; pl = membership->get_next_player(pl)) {
        s_network_session_player *player = membership->get_player(pl);
        if (!player || bot_profile_persona_of(player->configuration.client.xuid) < 0)
            continue;
        s_player_configuration_from_client cfg = player->configuration.client;
        bot_profile_fill_statistics(&cfg);
        if (memcmp(&cfg, &player->configuration.client, sizeof(cfg)) == 0)
            continue;
        membership->set_player_properties(pl, player->desired_configuration_version,
            (e_controller_index)player->controller_index, &cfg, player->voice_settings);
        if (bot_log_enabled()) {
            char line[160];
            csnzprintf(line, sizeof(line), "mp-bots: profile %s exp=%ld penalty=%ld highest=%ld view=%u skill=%ld played=%ld\n",
                k_bot_personas[bot_profile_persona_of(cfg.xuid)].name, cfg.global_statistics.experience_base,
                cfg.global_statistics.experience_penalty, cfg.global_statistics.highest_skill, view,
                (long)cfg.hopper_statistics.old_skill,
                cfg.displayed_statistics.ranked_played + cfg.displayed_statistics.unranked_played);
            bot_log(line);
            csnzprintf(line, sizeof(line), "mp-bots: profile %s rating mu=%ld/1000 sigma=%ld/1000\n",
                k_bot_personas[bot_profile_persona_of(cfg.xuid)].name, (long)(cfg.hopper_statistics.mu * 1000.0f),
                (long)(cfg.hopper_statistics.sigma * 1000.0f));
            bot_log(line);
        }
    }
}
