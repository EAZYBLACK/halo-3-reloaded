// blamlibxbox/game_engine_scoring.obj: from the records 0x29e388 0x29e418 0x29e4a8 0x29e7b0 0x29e930 0x29ec68 0x29efa0 0x29f058 0x29f0c8 0x29f1f8 0x29f300 0x708a30
// @flags /TP /O2 /Oc
#include "memory/tls_globals.h"
#include "memory/data.h"
#include "memory/data_types.h"
#include "memory/data_typed_access.h"
#include <string.h>
#include "game/game_globals_storage.h"
#include "game/game_types.h"
#include "game/game_engine_score_types.h"

#include "game/game_engine_scoring.h"
#include "game/game_engine_team.h"
#include "game/game_engine_util.h"
#include "memory/data.h"


#include "game/game_engine_default.h"
#include "game/game_engine_list.h"
#include "game/game_engine_get_inline.h"
#include "game/game_engine_event_data.h"
#include "game/game_engine.h"

#include "game/game_engine_scoring_globals.h"


#include "game/player_in_game_iterator.h"

#include "game/game_time_types.h"
#include "cseries/long_sort.h"

#include "cseries/cseries.h"
#include "game/game_simulation_types.h"
// @address 0x217898 ?game_engine_get_score_to_win_round@@YAJXZ
// @address 0x289310 ?game_engine_has_teams@@YA_NXZ
// @address 0x21a640 ?game_engine_player_is_out_of_lives@@YA_NJ@Z
// @address 0xb07f0 ?current_game_engine@@YAPBVc_game_engine@@XZ

extern "C" {
s_game_engine_ranking_cache g_game_engine_score_cache[2];
}

struct s_team_comparison
{
    const char *keys;
    bool descending;
};

struct s_player_comparison
{
    const char *keys;
    bool deep;
};






static __forceinline c_game_statborg *game_engine_get_statborg()
{
    return game_engine_get() ? &tls_game_engine_globals()->stats : 0;
}

long game_engine_scoring_get_player_compound_rank(long player_index, long scoring_type)
{
    s_game_engine_score_list score_list;
    game_engine_scoring_build_score_list(&score_list, scoring_type, false);
    long rank = NONE;
    for (long index = 0; index < score_list.player_count; index++)
    {
        if (player_index == score_list.player_indices[index])
        {
            rank = score_list.player_compound_ranks[index];
            break;
        }
    }
    return rank;
}

// @address 0x2afbb8 game_engine_scoring_get_team_compound_rank
extern "C" long game_engine_scoring_get_team_compound_rank(long team_index, long scoring_type)
{
    s_game_engine_score_list score_list;
    game_engine_scoring_build_score_list(&score_list, scoring_type, false);
    long rank = NONE;
    for (long index = 0; index < score_list.team_count; index++)
    {
        if (team_index == score_list.team_indices[index])
        {
            rank = score_list.team_compound_ranks[index];
            break;
        }
    }
    return rank;
}

// @address 0x41642 k_game_engine_scoring_keys_default
// @address 0x41644 k_game_engine_scoring_keys_mode0
// @address 0x4164c k_game_engine_scoring_keys_mode1
#if !defined(_XBOX) || defined(__clang__)
const char k_game_engine_scoring_keys_default[] = {'\xff'};
const char k_game_engine_scoring_keys_mode0[] = {
    _game_engine_rank_compare_key_left_game, _game_engine_rank_compare_key_out_of_lives,
    _game_engine_rank_compare_key_observer, _game_engine_rank_compare_key_team_active,
    _game_engine_rank_compare_key_team_round_score, _game_engine_rank_compare_key_team_index,
    _game_engine_rank_compare_key_round_score, '\xff'};
const char k_game_engine_scoring_keys_mode1[] = {
    _game_engine_rank_compare_key_left_game, _game_engine_rank_compare_key_observer,
    _game_engine_rank_compare_key_team_active, _game_engine_rank_compare_key_team_total_score,
    _game_engine_rank_compare_key_out_of_lives, _game_engine_rank_compare_key_team_index,
    _game_engine_rank_compare_key_total_score, _game_engine_rank_compare_key_game_type_custom_team,
    _game_engine_rank_compare_key_team_rounds_won, _game_engine_rank_compare_key_rounds_won,
    _game_engine_rank_compare_key_game_type_custom_player, _game_engine_rank_compare_key_kills,
    _game_engine_rank_compare_key_deaths, _game_engine_rank_compare_key_assists, '\xff'};
#endif

static __forceinline const char *game_engine_scoring_get_keys(unsigned long mode)
{
    const char *keys;
    switch (mode)
    {
    case 0:
        keys = k_game_engine_scoring_keys_mode0;
        break;
    case 1:
        keys = k_game_engine_scoring_keys_mode1;
        break;
    default:
        keys = k_game_engine_scoring_keys_default;
        break;
    }
    return keys;
}

static __forceinline bool game_engine_scoring_has_teams()
{
    return game_engine_get() && TEST_BIT(tls_game_engine_globals()->flags, _game_engine_variant_has_teams_bit);
}

static __forceinline int game_engine_scoring_team_out_of_range(long team)
{
    if (team < 0)
        return 1;
    if (team >= k_multiplayer_team_count)
        return 1;
    return 0;
}

static __forceinline bool game_engine_scoring_is_team_ever_active(long team)
{
    return game_engine_scoring_has_teams() && !game_engine_scoring_team_out_of_range(team)
        && TEST_BIT(tls_game_engine_globals()->ever_active_teams, team);
}

// @address 0x94740 ?data_iterator_next@@YAPAXPAUs_data_iterator@@@Z

// 0x29e4a8
void game_engine_scoring_build_score_list(s_game_engine_score_list *out_list, long scoring_type, bool used_for_display)
{
    if (tls_game_time_globals()->time != g_game_engine_score_cache[scoring_type].last_ranking_calculation_tick)
    {
        s_game_engine_score_list *list = &g_game_engine_score_cache[scoring_type].cached_score_list;
        const char *keys = game_engine_scoring_get_keys(scoring_type);
        memset(list, 0, sizeof(*list));
        c_data_iterator<player_datum> iterator;
        iterator.begin(tls_player_data());
        while (iterator.next())
        {
            list->player_indices[list->player_count] = iterator.get_index();
            list->player_count++;
        }
        s_player_comparison player_context = { keys, false };
        s_team_comparison team_context;
        long player_count = list->player_count;
        if ((unsigned long)player_count >= 2)
            templated_sort<long>::qsort(list->player_indices, player_count, game_engine_scoring_sort_players_compare_function, &player_context);
        for (long index = 0; index < list->player_count; index++)
            list->player_compound_ranks[index] = game_engine_scoring_build_player_compound_rank_from_score_list(list->player_indices[index], list, scoring_type);
        if (game_engine_scoring_has_teams())
        {
            for (long team = 0; team < 8; team++)
            {
                if (game_engine_scoring_is_team_ever_active(team))
                {
                    list->team_indices[list->team_count] = team;
                    list->team_count++;
                }
            }
            team_context.keys = keys;
            team_context.descending = false;
            long team_count = list->team_count;
            if ((unsigned long)team_count >= 2)
                templated_sort<long>::qsort(list->team_indices, team_count,
                    (bool (*)(long, long, const void *))game_engine_scoring_sort_teams_compare_function, &team_context);
            for (long index = 0; index < list->team_count; index++)
                list->team_compound_ranks[index] = game_engine_scoring_build_team_compound_rank_from_score_list((e_game_team)list->team_indices[index], list, scoring_type);
        }
        g_game_engine_score_cache[scoring_type].last_ranking_calculation_tick = tls_game_time_globals()->time;
    }
    *out_list = g_game_engine_score_cache[scoring_type].cached_score_list;
}

// @address 0x2aff50 ?game_engine_get_best_player_score@@YAJXZ
long game_engine_get_best_player_score(void)
{
    long best_score = -32768;
    c_game_statborg *statborg = game_engine_get_statborg();
    if (statborg)
    {
        bool round_to_win = false;
        if (game_engine_get_score_to_win_round() == 1)
            round_to_win = true;
        if (game_engine_has_teams())
        {
            for (long team = 0; team < 8; team++)
            {
                if (::game_engine_is_team_active((e_game_team)(unsigned int)team))
                {
                    long score = statborg->get_team_stat(team, round_to_win ? _statborg_entry_rounds_won : _statborg_entry_round_score);
                    if (score > best_score)
                        best_score = score;
                }
            }
        }
        else
        {
            c_player_in_game_iterator iterator;
            iterator.begin();
            while (iterator.next())
            {
                long score = statborg->get_player_stat(iterator.get_index(), round_to_win ? _statborg_entry_rounds_won : _statborg_entry_round_score);
                if (score > best_score)
                    best_score = score;
            }
        }
        return best_score;
    }
    return 0;
}




long game_engine_scoring_compare_players_by_key(long player_index_a, long player_index_b, char key, bool building_list_for_display)
{
    c_game_statborg *statborg = 0;
    if (game_engine_get())
        statborg = &tls_game_engine_globals()->stats;
    player_datum *first_player = datum_get_typed<player_datum>(tls_player_data(), player_index_a);
    player_datum *second_player = datum_get_typed<player_datum>(tls_player_data(), player_index_b);
    long result = 0;
    switch (key)
    {
    case _game_engine_rank_compare_key_left_game:
        if (!game_engine_has_teams())
            result = ((second_player->flags & FLAG(_player_left_game_bit)) == 0) - ((first_player->flags & FLAG(_player_left_game_bit)) == 0);
        break;
    case _game_engine_rank_compare_key_connecting_to_game:
        result = ((second_player->flags & FLAG(_player_active_in_game_bit)) != 0) - ((first_player->flags & FLAG(_player_active_in_game_bit)) != 0);
        break;
    case _game_engine_rank_compare_key_out_of_lives:
    {
        bool first_alive = !game_engine_player_is_out_of_lives(player_index_a);
        bool second_alive = !game_engine_player_is_out_of_lives(player_index_b);
        result = second_alive - first_alive;
        break;
    }
    case _game_engine_rank_compare_key_observer:
        result = 0;
        break;
    case _game_engine_rank_compare_key_rounds_won:
        result = statborg->get_player_stat(player_index_b, _statborg_entry_rounds_won) - statborg->get_player_stat(player_index_a, _statborg_entry_rounds_won);
        break;
    case _game_engine_rank_compare_key_round_score:
        result = statborg->get_player_stat(player_index_b, _statborg_entry_round_score) - statborg->get_player_stat(player_index_a, _statborg_entry_round_score);
        break;
    case _game_engine_rank_compare_key_total_score:
        result = statborg->get_player_stat(player_index_b, _statborg_entry_total_score) - statborg->get_player_stat(player_index_a, _statborg_entry_total_score);
        break;
    case _game_engine_rank_compare_key_kills:
        if (building_list_for_display)
            result = statborg->get_player_stat(player_index_b, _statborg_entry_kills) - statborg->get_player_stat(player_index_a, _statborg_entry_kills);
        break;
    case _game_engine_rank_compare_key_deaths:
        if (building_list_for_display)
            result = statborg->get_player_stat(player_index_a, _statborg_entry_deaths) - statborg->get_player_stat(player_index_b, _statborg_entry_deaths);
        break;
    case _game_engine_rank_compare_key_assists:
        if (building_list_for_display)
            result = statborg->get_player_stat(player_index_b, _statborg_entry_assists) - statborg->get_player_stat(player_index_a, _statborg_entry_assists);
        break;
    case _game_engine_rank_compare_key_game_type_custom_player:
        if (building_list_for_display)
        {
            const c_game_engine *engine = current_game_engine();
            if (engine)
                result = engine->compare_players(player_index_a, player_index_b);
        }
        break;
    case _game_engine_rank_compare_key_team_active:
    case _game_engine_rank_compare_key_team_out_of_lives:
    case _game_engine_rank_compare_key_team_rounds_won:
    case _game_engine_rank_compare_key_team_round_score:
    case _game_engine_rank_compare_key_team_total_score:
    case _game_engine_rank_compare_key_team_kills:
    case _game_engine_rank_compare_key_team_deaths:
    case _game_engine_rank_compare_key_team_assists:
    case _game_engine_rank_compare_key_team_index:
    case _game_engine_rank_compare_key_game_type_custom_team:
        result = game_engine_scoring_compare_teams_by_key(
            (e_game_team)first_player->configuration.host.team_index,
            (e_game_team)second_player->configuration.host.team_index, key, building_list_for_display);
        break;
    }
    return result;
}

long game_engine_scoring_compare_teams_by_key(e_game_team team_index_a, e_game_team team_index_b, char key, bool building_list_for_display)
{
    e_game_team first = team_index_a;
    e_game_team second = team_index_b;
    c_game_statborg *statborg = 0;
    if (game_engine_get())
        statborg = &tls_game_engine_globals()->stats;
    long result = 0;
    if (first >= 0 && first < k_multiplayer_team_count && second >= 0 && second < k_multiplayer_team_count && game_engine_has_teams() && first != second)
    {
        switch (key)
        {
        case _game_engine_rank_compare_key_team_active:
        {
            bool first_active = ::game_engine_is_team_active((e_game_team)(unsigned int)first);
            bool second_active = ::game_engine_is_team_active((e_game_team)(unsigned int)second);
            result = !!second_active - !!first_active;
            break;
        }
        case _game_engine_rank_compare_key_team_out_of_lives:
            result = !game_engine_team_is_out_of_lives(second) - !game_engine_team_is_out_of_lives(first);
            break;
        case _game_engine_rank_compare_key_team_rounds_won:
            result = statborg->get_team_stat(second, _statborg_entry_rounds_won) - statborg->get_team_stat(first, _statborg_entry_rounds_won);
            break;
        case _game_engine_rank_compare_key_team_round_score:
            result = statborg->get_team_stat(second, _statborg_entry_round_score) - statborg->get_team_stat(first, _statborg_entry_round_score);
            break;
        case _game_engine_rank_compare_key_team_total_score:
            result = statborg->get_team_stat(second, _statborg_entry_total_score) - statborg->get_team_stat(first, _statborg_entry_total_score);
            break;
        case _game_engine_rank_compare_key_team_kills:
            if (building_list_for_display)
                result = statborg->get_team_stat(second, _statborg_entry_kills) - statborg->get_team_stat(first, _statborg_entry_kills);
            break;
        case _game_engine_rank_compare_key_team_deaths:
            if (building_list_for_display)
                result = statborg->get_team_stat(first, _statborg_entry_deaths) - statborg->get_team_stat(second, _statborg_entry_deaths);
            break;
        case _game_engine_rank_compare_key_team_assists:
            if (building_list_for_display)
                result = statborg->get_team_stat(second, _statborg_entry_assists) - statborg->get_team_stat(first, _statborg_entry_assists);
            break;
        case _game_engine_rank_compare_key_team_index:
            if (building_list_for_display)
                result = first - second;
            break;
        case _game_engine_rank_compare_key_game_type_custom_team:
            if (building_list_for_display)
            {
                const c_game_engine *engine = current_game_engine();
                if (engine)
                    result = engine->compare_teams(first, second);
            }
            break;
        }
    }
    return result;
}

static __forceinline long game_engine_scoring_compare_teams_by_key_set(e_game_team team_index_a, e_game_team team_index_b, const char *key_set, bool building_list_for_display)
{
    long key_index = 0;
    long result = 0;
    while ((unsigned char)key_set[key_index] != 255)
    {
        result = game_engine_scoring_compare_teams_by_key(team_index_a, team_index_b, key_set[key_index], building_list_for_display);
        if (result != 0)
            break;
        key_index++;
    }
    return result;
}

static __forceinline long game_engine_scoring_compare_players_by_key_set(long player_index_a, long player_index_b, const char *key_set, bool building_list_for_display)
{
    long key_index = 0;
    long result = 0;
    while ((unsigned char)key_set[key_index] != 255)
    {
        result = game_engine_scoring_compare_players_by_key(player_index_a, player_index_b, key_set[key_index], building_list_for_display);
        if (result != 0)
            break;
        key_index++;
    }
    return result;
}

bool game_engine_scoring_sort_players_compare_function(long player_index_a, long player_index_b, const void *compare_data)
{
    bool result = false;
    if (game_engine_get())
    {
        const s_player_comparison *context = (const s_player_comparison *)compare_data;
        long comparison = game_engine_scoring_compare_players_by_key_set(player_index_a, player_index_b, context->keys, context->deep);
        result = comparison > 0;
    }
    return result;
}

// @address 0x2b07f8 game_engine_scoring_sort_teams_compare_function
extern "C" bool game_engine_scoring_sort_teams_compare_function(e_game_team team_index_a, e_game_team team_index_b, const s_team_comparison *compare_data)
{
    return game_engine_scoring_compare_teams_by_key_set(team_index_a, team_index_b, compare_data->keys, compare_data->descending) > 0;
}

// @address 0x2b0868 game_engine_scoring_build_player_compound_rank_from_score_list
extern "C" long game_engine_scoring_build_player_compound_rank_from_score_list(long player_index, const s_game_engine_score_list *score_list, unsigned long scoring_type)
{
    long better = 0;
    long tied = 0;
    const char *keys = game_engine_scoring_get_keys(scoring_type);
    for (long index = 0; index < score_list->player_count; index++)
    {
        long other = score_list->player_indices[index];
        if (player_index == (long)score_list->player_indices[index]) continue;
        if (other != NONE && datum_get_typed<player_datum>(tls_player_data(), other)->configuration.host.team_index == NONE) continue;
        long comparison = game_engine_scoring_compare_players_by_key_set(player_index, score_list->player_indices[index], keys, false);
        if (comparison > 0)
            better++;
        else if (comparison == 0)
            tied++;
        else
            break;
    }
    return (better << 1) + (tied > 0 ? 1 : 0);
}

// @address 0x2b0998 game_engine_scoring_build_team_compound_rank_from_score_list
extern "C" long game_engine_scoring_build_team_compound_rank_from_score_list(e_game_team team_index, const s_game_engine_score_list *teams, unsigned long scoring_type)
{
    long better = 0;
    long tied = 0;
    const char *keys;
    switch (scoring_type)
    {
    case _team_scoring_sum:
        keys = k_game_engine_scoring_keys_mode0;
        break;
    case _team_scoring_minimum:
        keys = k_game_engine_scoring_keys_mode1;
        break;
    default:
        keys = k_game_engine_scoring_keys_default;
        break;
    }
    for (long index = 0; index < (teams->team_count > 8 ? 8 : teams->team_count); index++)
    {
        e_game_team other = (e_game_team)teams->team_indices[index];
        if (team_index != other)
        {
            long comparison = game_engine_scoring_compare_teams_by_key_set(team_index, other, keys, false);
            if (comparison > 0)
                better++;
            else if (comparison == 0)
                tied++;
            else
                break;
        }
    }
    return (better << 1) + (tied > 0 ? 1 : 0);
}


// @address 0x261080 ?game_engine_send_event@@YAXPAUs_game_engine_event_data@@@Z

static __forceinline int game_engine_scoring_engine_index_out_of_range(long index)
{
    if (index < 1)
        return 1;
    if (index > 10)
        return 1;
    return 0;
}

static __forceinline c_game_engine *game_engine_scoring_leaders_engine()
{
    long index = tls_game_engine_globals()->game_engine_index;
    c_game_engine *engine;
    if (!game_engine_scoring_engine_index_out_of_range(index))
        engine = game_engines[index];
    else
        engine = 0;
    return engine;
}

static __forceinline bool game_engine_scoring_is_predicted()
{
    bool result = false;
    if ((unsigned char)tls_game_globals()->options.game_simulation == _game_simulation_distributed_client)
        result = true;
    return result;
}

static __forceinline void game_engine_scoring_initialize_event(long type, long event, s_game_engine_event_data *event_data)
{
    event_data->event_type = type;
    event_data->event = event;
    event_data->event_identifier = -1;
    event_data->audience_player_index = -1;
    event_data->cause_player_index = -1;
    event_data->cause_team_index = -1;
    event_data->effect_player_index = -1;
    event_data->effect_team_index = -1;
    event_data->event_quantity = 0;
    event_data->territory_index = -1;
}

static __forceinline int game_engine_scoring_find_team_rank(const s_game_engine_score_list *source, long index, const s_game_engine_score_list *list)
{
    int rank = -1;
    long key = source->team_indices[index];
    for (long i = 0; i < list->team_count; i++)
    {
        if (key == list->team_indices[i])
        {
            rank = (signed char)list->team_compound_ranks[i];
            break;
        }
    }
    return rank;
}

static __forceinline int game_engine_scoring_find_player_rank(const s_game_engine_score_list *source, long index, const s_game_engine_score_list *list)
{
    int rank = -1;
    for (long i = 0; i < list->player_count; i++)
    {
        if (source->player_indices[index] == list->player_indices[i])
        {
            rank = (signed char)list->player_compound_ranks[i];
            break;
        }
    }
    return rank;
}

// @address 0x2b0aa0 ?game_engine_scoring_update_leaders_internal@@YAXPAUs_game_engine_score_list@@0@Z
void game_engine_scoring_update_leaders_internal(s_game_engine_score_list *old_list, s_game_engine_score_list *new_list)
{
    unsigned char teams = game_engine_has_teams();
    if (game_engine_scoring_is_predicted())
        return;
    if (!game_engine_scoring_leaders_engine()->enable_lead_change_messages())
        return;
    long old_count = teams ? old_list->team_count : old_list->player_count;
    for (long index = 0; index < old_count; index++)
    {
        signed char old_rank = teams ? old_list->team_compound_ranks[index] : old_list->player_compound_ranks[index];
        if (old_rank / 2 > 0)
            break;
        signed char new_rank = (signed char)(teams ? game_engine_scoring_find_team_rank(old_list, index, new_list)
                                                   : game_engine_scoring_find_player_rank(old_list, index, new_list));
        bool tied = old_rank & 1;
        if (new_rank != -1)
        {
            long event = -1;
            bool still_leading = new_rank < 2;
            bool same_lead = still_leading && new_rank == 1;
            if (still_leading)
            {
                if (tied && !same_lead)
                    event = (teams != 0) + 26;
            }
            else
            {
                event = (teams != 0) + 28;
            }
            if (event != -1)
            {
                s_game_engine_event_data event_data;
                game_engine_scoring_initialize_event(_game_engine_event_type_general, event, &event_data);
                if (teams)
                    event_data.cause_team_index = old_list->team_indices[index];
                else
                    event_data.cause_player_index = old_list->player_indices[index];
                game_engine_send_event(&event_data);
            }
        }
    }
    long new_count = teams ? new_list->team_count : new_list->player_count;
    for (long index = 0; index < new_count; index++)
    {
        signed char new_rank = teams ? new_list->team_compound_ranks[index] : new_list->player_compound_ranks[index];
        if (new_rank >= 2)
            break;
        signed char old_rank = (signed char)(teams ? game_engine_scoring_find_team_rank(new_list, index, old_list)
                                                   : game_engine_scoring_find_player_rank(new_list, index, old_list));
        if (old_rank != -1)
        {
            bool tied = new_rank - 1 == 0;
            long event = -1;
            bool old_leading = old_rank < 2;
            if (!old_leading)
            {
                if (tied)
                {
                    if (current_game_engine()->enable_tied_leader_messages())
                        event = (teams != 0) + 30;
                }
                else
                {
                    event = (teams != 0) + 26;
                }
            }
            if (event != -1)
            {
                s_game_engine_event_data event_data;
                game_engine_scoring_initialize_event(_game_engine_event_type_general, event, &event_data);
                if (teams)
                    event_data.cause_team_index = new_list->team_indices[index];
                else
                    event_data.cause_player_index = new_list->player_indices[index];
                game_engine_send_event(&event_data);
            }
        }
    }
}
