#ifndef INTERFACE_SCREEN_TRANSITION_TYPES_H
#define INTERFACE_SCREEN_TRANSITION_TYPES_H

enum e_screen_transition_type
{
    _screen_transition_type_none = 0,
    _screen_transition_type_normal,
    _screen_transition_type_backwards,
    _screen_transition_type_cycle_previous,
    _screen_transition_type_cycle_next,
    _screen_transition_type_custom0,  // animates with custom transition in0 / out0
    _screen_transition_type_custom1
};

#endif // INTERFACE_SCREEN_TRANSITION_TYPES_H
