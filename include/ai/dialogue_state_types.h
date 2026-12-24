#ifndef AI_DIALOGUE_STATE_TYPES_H
#define AI_DIALOGUE_STATE_TYPES_H

enum e_dialogue_state
{
    _prop_dialogue_state_none = 0,
    _prop_dialogue_state_unacknowledged,
    _prop_dialogue_state_never_seen,
    _prop_dialogue_state_acknowledged,
    _prop_dialogue_state_hidden,
    _prop_dialogue_state_abandoned,
    _prop_dialogue_state_dead
};

#endif // AI_DIALOGUE_STATE_TYPES_H
