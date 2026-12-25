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

// A bot profile's xuid: 0009B070000080xx, xx the persona's number from 01. Bit 15 keeps it apart from the xuids bots
// had before profiles (the lobby slot and persona in the low 14 bits), which the server ignores.
static const unsigned __int64 k_bot_profile_xuid_flag = 0x8000ULL;

static unsigned __int64 bot_profile_xuid(int persona_index)
{
    return k_bot_xuid_base | k_bot_profile_xuid_flag | (unsigned __int64)((persona_index + 1) & 0xFF);
}

static int bot_profile_persona_of(unsigned __int64 xuid)
{
    if ((xuid & ~0xFFULL) != (k_bot_xuid_base | k_bot_profile_xuid_flag))
        return -1;
    const int index = (int)(xuid & 0xFF) - 1;
    return index >= 0 && index < k_bot_persona_count ? index : -1;
}

// The playlist this machine's matchmaking lobby is in (0xFFFF: none) and the Live view its skill is kept in (0: none):
// what a player's own game asks the server for (network_leaderboard_submit_query_for_user).
static unsigned int bot_profile_playlist_view(unsigned short *playlist)
{
    *playlist = network_leaderboard_globals.hopper_identifier;
    const long board = (long)network_leaderboard_globals.hopper_leaderboard_id;
    if (*playlist == 0xFFFF || board < 0)
        return 0;
    return (unsigned int)k_online_leaderboard_id_map[board];
}

// The Live view the playlist's TrueSkill ratings are kept in (0: none): network_leaderboard_globals.playlist_leaderboard
// (0xFFFF00xx ranked, 0xFFFE00xx social), from which a player's own game reads their mu and sigma.
static unsigned int bot_profile_rating_view(void)
{
    const long board = (long)network_leaderboard_globals.hopper_skill_leaderboard_id;
    if (network_leaderboard_globals.hopper_identifier == 0xFFFF || board < 0)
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
    cfg->global_statistics.highest_skill_attained = bot_profile_pin(s.highest_skill, 1, 50);

    s_queried_player_displayed_statistics &d = cfg->displayed_statistics;
    // a bot that has not played: "first played" is when it was first seen here, and stays so
    const long now = d.valid && d.first_game_played_date > 0 ? d.first_game_played_date : (long)_time64(0);
    memset(&d, 0, sizeof(d));
    d.valid = true;
    d.matchmade_ranked_games_played = bot_profile_pin(s.ranked_played, 0, 0x1ffff);
    d.matchmade_ranked_games_completed = bot_profile_pin(s.ranked_completed, 0, 0x1ffff);
    d.matchmade_ranked_games_won = bot_profile_pin(s.ranked_won, 0, 0x1ffff);
    d.matchmade_unranked_games_played = bot_profile_pin(s.unranked_played, 0, 0x1ffff);
    d.matchmade_unranked_games_completed = bot_profile_pin(s.unranked_completed, 0, 0x1ffff);
    d.hopper_experience_base = bot_profile_pin(s.unranked_won, 0, 0x1ffff);
    d.custom_games_completed = bot_profile_pin(s.custom_completed, 0, 0x1ffff);
    d.hopper_experience_penalty = bot_profile_pin(s.custom_won, 0, 0x1ffff);
    d.first_game_played_date = s.first_played > 0 ? s.first_played : now;
    d.last_game_played_date = s.last_played > 0 ? s.last_played : now;

    s_queried_player_hopper_statistics &h = cfg->hopper_statistics;
    memset(&h, 0, sizeof(h));
    if (view != 0) {
        h.valid = true;
        h.hopper_identifier = playlist;
        bot_profile_rating(cfg->xuid, &h.mu, &h.sigma); // as network_leaderboard_build_user_stats: 3 and 1 if none
        h.old_displayed_skill = bot_profile_pin(s.playlist_skill, 1, 50); // port_bot_profiles_get gave 0s if none in it yet
        h.games_played = bot_profile_pin(s.playlist_played, 0, 0x1ffff);
        h.games_completed = bot_profile_pin(s.playlist_completed, 0, 0x1ffff);
        h.games_won = bot_profile_pin(s.playlist_won, 0, 0x1ffff);
    }
}

// The persona for a new bot in this lobby. In a playlist, Xbox Live's matchmaking only ever put players together whose
// ratings were near each other's, so a bot comes from the personas whose rating (mu) is nearest the mean of the
// lobby's people's: picked at random among the nearest k_bot_pick_pool. Among millions of players Live hardly ever
// brought the same opponent back, and the game cuts how much a match counts when it does (the playlist's repeated
// opponents settings: from the 3rd time among the last 64 opponents in ranked ones). With 150 bots that would happen
// all the time, so a bot this machine's people have met that often lately is not picked while others are left.
// Anywhere else (a custom game, offline, nobody's rating known yet) any persona not in the lobby, as before.
static const int k_bot_pick_pool = 40;

// How many of a local player's last opponents in this playlist were this bot, as the game counts them
// (multiplayer_game_hopper_client_compute_repeated_play_adjustment_weight): its own record of them, per controller.
static long bot_profile_times_met(long controller_index, unsigned short hopper_identifier, long recent, unsigned __int64 xuid)
{
    if (controller_index < 0 || controller_index >= 4)
        return 0;
    const s_network_banhammer_controller_data &controller = g_network_banhammer_globals.controller_data[controller_index];
    if ((controller.flags & 1) == 0)
        return 0;
    const s_network_banhammer_repeated_play_list &history = controller.repeated_play_list;
    long met = 0, examined = 0;
    for (long i = history.entry_count < 384 ? history.entry_count : 384; i-- > 0 && examined < recent; ) {
        const s_files_user_recent_players_entry &entry = history.list[i];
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
        if (!pl || pl->peer_index != local || (pl->player_data.client.xuid & k_bot_xuid_mask) == k_bot_xuid_base)
            continue;
        // met that many times before, this match makes one more: from `start` it counts for less
        if (bot_profile_times_met(pl->controller_index, hopper->get_hopper_identifier(), recent, xuid) >= start)
            return true;
    }
    return false;
}

// Each persona's distance from the people's rating (target) into distance[], -1 for one that cannot be picked: in the
// lobby already, or (skip_met) met too often lately. Gives how many can be picked.
static int bot_profile_measure_personas(const c_network_session_membership *membership, double target, bool skip_met,
    float *distance)
{
    int count = 0;
    for (int idx = 0; idx < k_bot_persona_count && idx < 256; idx++) {
        wchar_t candidate[16];
        format_bot_gamertag(candidate, k_bot_personas[idx].name);
        bool used = false;
        for (long p = membership->get_first_player(); p != -1 && !used; p = membership->get_next_player(p)) {
            const s_network_session_player *pl = membership->get_player(p);
            used = pl && wchar_eq_ci(pl->player_data.client.name, candidate);
        }
        if (!used && skip_met)
            used = bot_profile_met_too_often(membership, bot_profile_xuid(idx));
        float mu, sigma;
        bot_profile_rating(bot_profile_xuid(idx), &mu, &sigma);
        distance[idx] = used ? -1.0f : (float)fabs(mu - target);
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
    const unsigned short playlist = network_leaderboard_globals.hopper_identifier;
    double target = 0;
    int people = 0;
    for (long p = membership->get_first_player(); p != -1; p = membership->get_next_player(p)) {
        const s_network_session_player *pl = membership->get_player(p);
        if (!pl || (pl->player_data.client.xuid & k_bot_xuid_mask) == k_bot_xuid_base)
            continue; // a bot
        const s_queried_player_hopper_statistics &h = pl->player_data.client.hopper_statistics;
        target += h.valid && h.hopper_identifier == playlist ? h.mu : 3.0; // as the game itself takes a player's
        people++;
    }
    if (people == 0)
        return pick_unused_persona(membership);
    target /= people;

    // each persona not in the lobby, by how far its rating is from the people's: leaving out those met too often
    // lately, unless that leaves too few to choose from
    static float distance[256];
    int count = bot_profile_measure_personas(membership, target, true, distance);
    if (count < k_bot_pick_pool)
        count = bot_profile_measure_personas(membership, target, false, distance);
    if (count == 0)
        return pick_unused_persona(membership);
    // the k_bot_pick_pool-th nearest distance: every persona at most that far is in the pool (ties all in)
    float limit = 0;
    for (int round = 0, taken = 0; taken < k_bot_pick_pool && taken < count; round++) {
        float next = -1;
        for (int idx = 0; idx < k_bot_persona_count && idx < 256; idx++)
            if (distance[idx] >= 0 && (round == 0 ? true : distance[idx] > limit) && (next < 0 || distance[idx] < next))
                next = distance[idx];
        if (next < 0)
            break;
        limit = next;
        for (int idx = 0; idx < k_bot_persona_count && idx < 256; idx++)
            if (distance[idx] == next)
                taken++;
    }
    int pool = 0;
    for (int idx = 0; idx < k_bot_persona_count && idx < 256; idx++)
        if (distance[idx] >= 0 && distance[idx] <= limit)
            pool++;
    int pick = (int)(bot_rand() % (unsigned int)pool);
    for (int idx = 0; idx < k_bot_persona_count && idx < 256; idx++)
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
    // In a playlist, every bot's rating there is wanted before any is picked for the lobby (bot_profile_pick_persona):
    // asked once, then again only when old (port_bot_profiles_request leaves out bots asked about lately).
    if (session->m_session_class == _network_session_class_xbox_live && view != 0 && rating_view != 0) {
        unsigned long long all[16];
        unsigned int n = 0;
        for (int p = 0; p < k_bot_persona_count; p++) {
            all[n++] = bot_profile_xuid(p);
            if (n == 16 || p == k_bot_persona_count - 1) {
                port_bot_profiles_request(all, n, view, rating_view);
                n = 0;
            }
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
        if (!player || bot_profile_persona_of(player->player_data.client.xuid) < 0)
            continue;
        s_player_configuration_from_client cfg = player->player_data.client;
        bot_profile_fill_statistics(&cfg);
        if (memcmp(&cfg, &player->player_data.client, sizeof(cfg)) == 0)
            continue;
        membership->set_player_properties(pl, player->player_update_number,
            (e_controller_index)player->controller_index, &cfg, player->player_voice_settings);
        if (bot_log_enabled()) {
            char line[160];
            csnzprintf(line, sizeof(line), "mp-bots: profile %s exp=%ld penalty=%ld highest=%ld view=%u skill=%ld played=%ld\n",
                k_bot_personas[bot_profile_persona_of(cfg.xuid)].name, cfg.global_statistics.experience_base,
                cfg.global_statistics.experience_penalty, cfg.global_statistics.highest_skill_attained, view,
                (long)cfg.hopper_statistics.old_displayed_skill,
                cfg.displayed_statistics.matchmade_ranked_games_played + cfg.displayed_statistics.matchmade_unranked_games_played);
            bot_log(line);
            csnzprintf(line, sizeof(line), "mp-bots: profile %s rating mu=%ld/1000 sigma=%ld/1000\n",
                k_bot_personas[bot_profile_persona_of(cfg.xuid)].name, (long)(cfg.hopper_statistics.mu * 1000.0f),
                (long)(cfg.hopper_statistics.sigma * 1000.0f));
            bot_log(line);
        }
    }
}
