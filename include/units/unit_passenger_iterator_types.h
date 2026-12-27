#ifndef UNITS_UNIT_PASSENGER_ITERATOR_TYPES_H
#define UNITS_UNIT_PASSENGER_ITERATOR_TYPES_H

struct unit_passenger_iterator
{
    long unit_index;
    long passenger_unit_index;
    short passenger_seat_index;
    long next_child_index;
};

#endif // UNITS_UNIT_PASSENGER_ITERATOR_TYPES_H
