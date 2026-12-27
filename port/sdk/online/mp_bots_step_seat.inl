// Part of mp_bots.cpp, a step of a bot's turn (mp_bots_now.inl). Whose turn it is.
bool s_bot_self::take()
{
    players = tls_player_data();
    if (!players || !players->data)
        return false;
    me = (player_datum *)datum_try_and_get_absolute(players, player_absolute_index);
    if (!me || (me->flags & 2) != 0)
        return false;

    // Build full datum handle for engine APIs.
    my_player_index = ((long)(unsigned short)me->identifier << 16) | (player_absolute_index & 0xFFFF);

    now_tick = game_time_get();
    bots_shared_tick(now_tick, players);

    my_unit = (me->unit_index != NONE)
        ? (unit_datum *)object_try_and_get_unsafe_and_verify_type(me->unit_index, _object_mask_unit)
        : 0;
    const int profile = bot_player_persona(me->player_identifier);
    if (profile >= 256 || bot_league_lineup()) {
        bot_char_ensure((int)player_absolute_index, profile, now_tick);
        return true;
    }
    // Who this bot is (mp_bots_character.inl): by its name, or by its seat for a stand-in.
    bot_char_ensure((int)player_absolute_index, port_is_virtual_bot_player_id(&me->player_identifier)
        ? (long)me->player_identifier.identifier[4] : 1000 + player_absolute_index, now_tick);
    return true;
}
