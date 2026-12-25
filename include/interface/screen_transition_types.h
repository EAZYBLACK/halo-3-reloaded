#ifndef INTERFACE_SCREEN_TRANSITION_TYPES_H
#define INTERFACE_SCREEN_TRANSITION_TYPES_H

enum e_screen_transition_type {
    _screen_transition_type_none = 0,
    _screen_transition_type_normal = 1,
    _screen_transition_type_cycle_previous = 3,
    _screen_transition_type_cycle_next = 4,
    _screen_transition_type_custom0 = 5, // animates with custom transition in0 / out0
    _screen_transition_type_custom1 = 6,
};

#endif // INTERFACE_SCREEN_TRANSITION_TYPES_H
