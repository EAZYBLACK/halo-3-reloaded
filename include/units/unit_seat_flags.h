#ifndef UNITS_UNIT_SEAT_FLAGS_H
#define UNITS_UNIT_SEAT_FLAGS_H

enum e_unit_seat_flags
{
    _unit_seat_is_driver_bit = 2,
    _unit_seat_is_gunner_bit = 3,
    _unit_seat_boarding_bit = 11,
    _unit_seat_boarding_enter_seat_bit = 13,
    _unit_seat_leader_preference = 21,
    _unit_seat_prevents_stowing_bit = 30
};

#endif // UNITS_UNIT_SEAT_FLAGS_H
