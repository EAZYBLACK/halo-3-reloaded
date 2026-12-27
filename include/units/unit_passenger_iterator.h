#ifndef UNITS_UNIT_PASSENGER_ITERATOR_H
#define UNITS_UNIT_PASSENGER_ITERATOR_H

struct c_multi_unit_passenger_iterator {
    long m_primary_unit_index;
    long m_current_unit_index;
    long m_next_child_index;
    long m_passenger_parent_unit_index;
    long m_passenger_unit_index;
    short m_passenger_seat_index;

    void begin(long unit_index);
    bool next();
};

typedef char unit_pass_iter_size[(sizeof(c_multi_unit_passenger_iterator) == 0x18) ? 1 : -1];

#endif // UNITS_UNIT_PASSENGER_ITERATOR_H
