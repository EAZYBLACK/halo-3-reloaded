#ifndef MEMORY_BYTE_SWAPPING_H
#define MEMORY_BYTE_SWAPPING_H

// Functions defined in tu/blamlibxbox/byte_swapping.cpp that other units call.

struct byte_swap_definition;

extern "C" void _byte_swap_data(byte_swap_definition *type, char *data, void *definition, int *out_size, int *out_count);
extern "C" void byte_swap_data(byte_swap_definition *type, char *data, int count);

#endif // MEMORY_BYTE_SWAPPING_H
