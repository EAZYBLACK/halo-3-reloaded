#ifndef GAME_PLAYER_ITERATOR_H
#define GAME_PLAYER_ITERATOR_H

// Steps through the output users (screens) a player is shown on.
class c_player_output_user_iterator
{
public:
    void begin_player(long player_index)
    {
        m_player_index = player_index;
        m_output_user_index = -1;
    }
    bool next();
    long get_user_index() const { return m_output_user_index; }

    long m_player_index;
    long m_output_user_index;
};

typedef char player_output_user_iterator_size[(sizeof(c_player_output_user_iterator) == 8) ? 1 : -1];

#endif // GAME_PLAYER_ITERATOR_H
