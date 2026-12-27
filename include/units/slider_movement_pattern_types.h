#ifndef UNITS_SLIDER_MOVEMENT_PATTERN_TYPES_H
#define UNITS_SLIDER_MOVEMENT_PATTERN_TYPES_H
// Easing curve applied by c_mixing_board_slider::update.
enum e_slider_movement_pattern
{
    _movement_pattern_linear = 0,
    _movement_pattern_light_ease_in,
    _movement_pattern_full_ease_in,
    _movement_pattern_light_ease_out,
    _movement_pattern_full_ease_out,
    _movement_pattern_light_ease_in_and_out,
    _movement_pattern_full_ease_in_and_out,

    k_total_slider_movement_patterns
};
#endif // UNITS_SLIDER_MOVEMENT_PATTERN_TYPES_H
