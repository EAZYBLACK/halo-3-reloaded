#ifndef NETWORKING_ONLINE_ONLINE_CONTEXT_TYPES_H
#define NETWORKING_ONLINE_ONLINE_CONTEXT_TYPES_H

// values of s_online_context::id
enum e_online_context_id
{
    k_online_context_id_none = -1,
    _online_context_id_game_mode,
    _online_context_id_game_type,
    _online_context_id_non_matchmade_game_mode,
    _online_context_id_game_size,
    _online_context_id_map_size,
    _online_context_game_rules,
    k_online_context_id_count
};

// values of s_online_context::value, c_recruiting_seeker::m_game_mode, c_recruiting_seeker::m_game_type
enum e_online_context_value
{
    k_online_context_value_none = -1,
    _online_context_value_default,
    _online_context_value_true,
    _online_context_value_false,
    _online_context_value_game_type_standard,
    _online_context_value_game_type_ranked,
    _online_context_value_game_size_small,
    _online_context_value_game_size_medium,
    _online_context_value_game_size_large,
    _online_context_value_map_size_small,
    _online_context_value_map_size_medium,
    _online_context_value_map_size_large,
    _online_context_value_game_rules_unknown,
    _online_context_value_game_rules_ctf,
    _online_context_value_game_rules_slayer,
    _online_context_value_game_rules_oddball,
    _online_context_value_game_rules_king,
    _online_context_value_game_rules_sandbox,
    _online_context_value_game_rules_vip,
    _online_context_value_game_rules_juggernaut,
    _online_context_value_game_rules_territories,
    _online_context_value_game_rules_assault,
    _online_context_value_game_rules_infection,
    _online_context_value_game_mode_non_matchmaking,
    _online_context_value_game_mode_hopper_0,
    _online_context_value_game_mode_hopper_1,
    _online_context_value_game_mode_hopper_2,
    _online_context_value_game_mode_hopper_3,
    _online_context_value_game_mode_hopper_4,
    _online_context_value_game_mode_hopper_5,
    _online_context_value_game_mode_hopper_6,
    _online_context_value_game_mode_hopper_7,
    _online_context_value_game_mode_hopper_8,
    _online_context_value_game_mode_hopper_9,
    _online_context_value_game_mode_hopper_10,
    _online_context_value_game_mode_hopper_11,
    _online_context_value_game_mode_hopper_12,
    _online_context_value_game_mode_hopper_13,
    _online_context_value_game_mode_hopper_14,
    _online_context_value_game_mode_hopper_15,
    _online_context_value_game_mode_hopper_16,
    _online_context_value_game_mode_hopper_17,
    _online_context_value_game_mode_hopper_18,
    _online_context_value_game_mode_hopper_19,
    _online_context_value_game_mode_hopper_20,
    _online_context_value_game_mode_hopper_21,
    _online_context_value_game_mode_hopper_22,
    _online_context_value_game_mode_hopper_23,
    _online_context_value_game_mode_hopper_24,
    _online_context_value_game_mode_hopper_25,
    _online_context_value_game_mode_hopper_26,
    _online_context_value_game_mode_hopper_27,
    _online_context_value_game_mode_hopper_28,
    _online_context_value_game_mode_hopper_29,
    _online_context_value_game_mode_hopper_30,
    _online_context_value_game_mode_hopper_31,
    _online_context_value_game_mode_custom,
    _online_context_value_game_mode_campaign,
    _online_context_value_game_mode_map_editor,
    _online_context_value_game_mode_theater,
    k_online_context_value_count
};

struct s_online_context
{
    unsigned long id;
    unsigned long value;
};

#endif // NETWORKING_ONLINE_ONLINE_CONTEXT_TYPES_H
