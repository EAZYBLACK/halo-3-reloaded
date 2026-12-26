#ifndef MEMORY_BYTE_SWAPPING_TYPES_H
#define MEMORY_BYTE_SWAPPING_TYPES_H

enum e_byte_swap_code_constant
{
    _2byte = -2,
    _4byte = -4,
    _8byte = -8,
    _begin_bs_array = -100,
    _end_bs_array = -101,
    _extern_bs_definition = -102
};

struct byte_swap_definition
{
    void *name;
    int size;
    void *codes;
};

typedef char byte_swapping_element_type_size[(sizeof(void *) != 4 || ((sizeof(byte_swap_definition) == 12) )) ? 1 : -1];

#endif // MEMORY_BYTE_SWAPPING_TYPES_H
