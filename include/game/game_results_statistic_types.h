#ifndef GAME_GAME_RESULTS_STATISTIC_TYPES_H
#define GAME_GAME_RESULTS_STATISTIC_TYPES_H

#include <stddef.h>

// values of s_integer_statistic_definition::aggregate_operation
enum e_integer_statistic_aggregate_operation
{
    _integer_statistic_aggregate_operation_sum = 0,
    _integer_statistic_aggregate_operation_minimum,
    _integer_statistic_aggregate_operation_maximum,
    k_integer_statistic_aggregate_operation_count
};

// The result tables use a 16-byte record (g_game_results_statistic_definitions).
// March game_results_statistics_encode names the bounds and encoding width;
// the bounds are unsigned halfwords and the encoding width is a word.
struct s_integer_statistic_definition
{
    const char *name;
    long aggregate_operation;
    unsigned short minimum_value;
    unsigned short maximum_value;
    long encoding_bits;
};

typedef char integer_statistic_definition_size[(sizeof(void *) != 4 || ((sizeof(s_integer_statistic_definition) == 0x10) )) ? 1 : -1];
typedef char integer_statistic_definition_minimum_value_offset[(sizeof(void *) != 4 || ((offsetof(s_integer_statistic_definition, minimum_value) == 8) )) ? 1 : -1];
typedef char integer_statistic_definition_maximum_value_offset[(sizeof(void *) != 4 || ((offsetof(s_integer_statistic_definition, maximum_value) == 10) )) ? 1 : -1];
typedef char integer_statistic_definition_bits_offset[(sizeof(void *) != 4 || ((offsetof(s_integer_statistic_definition, encoding_bits) == 12) )) ? 1 : -1];

#endif // GAME_GAME_RESULTS_STATISTIC_TYPES_H
