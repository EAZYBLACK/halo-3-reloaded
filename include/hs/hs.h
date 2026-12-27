#ifndef HS_HS_H
#define HS_HS_H

// Functions defined in tu/blamlibxbox/hs.cpp.

#include <stddef.h>
#include "tag_files/tag_types.h"

struct hs_script_parameter
{
    char name[32];
    short type;
    short : 16;
};

struct hs_script
{
    char name[32];
    unsigned short script_type;
    short return_type;
    long root_expression_index;
    s_tag_block parameters;
};

typedef char hs_script_parameter_size[(sizeof(hs_script_parameter) == 36) ? 1 : -1];
typedef char hs_script_definition_size[(sizeof(hs_script) == 52) ? 1 : -1];
typedef char hs_script_root_offset[(offsetof(hs_script, root_expression_index) == 36) ? 1 : -1];
typedef char hs_script_parameters_offset[(offsetof(hs_script, parameters) == 40) ? 1 : -1];

struct hs_global_internal
{
    char name[32];
    unsigned short type;
    short : 16;
    long initialization_expression_index;
};

// External globals are supplied by hs_globals_external.cpp.
struct hs_global_external
{
    int type;
    void *pointer;
};

typedef char hs_global_definition_size[(sizeof(hs_global_internal) == 40) ? 1 : -1];
typedef char hs_global_definition_type_offset[(offsetof(hs_global_internal, type) == 32) ? 1 : -1];
typedef char hs_global_definition_root_offset[(offsetof(hs_global_internal, initialization_expression_index) == 36) ? 1 : -1];

// bits of hs_syntax_node::flags
enum
{
    _hs_syntax_node_primitive_bit = 0,
    _hs_syntax_node_script_bit,
    _hs_syntax_node_variable_bit,
    _hs_syntax_node_permanent_bit,
    _hs_syntax_node_parameter_bit,
    _hs_syntax_node_line_number_bit,
    _hs_syntax_node_stripped_bit
};

struct hs_syntax_node
{
    unsigned short identifier;
    short script_index;
    unsigned short type;
    unsigned short flags;
    long next_node_index;
    long source_offset;
    union {
        long data;
        short short_value;
        TAG_POINTER(const char) string_value;
    };
    unsigned short line_number;
};

typedef char hs_syntax_node_size[(sizeof(void *) != 4 || sizeof(hs_syntax_node) == 24) ? 1 : -1];
typedef char hs_syntax_node_type_offset[(offsetof(hs_syntax_node, type) == 4) ? 1 : -1];
typedef char hs_syntax_node_flags_offset[(offsetof(hs_syntax_node, flags) == 6) ? 1 : -1];
typedef char hs_syntax_node_source_offset[(offsetof(hs_syntax_node, source_offset) == 12) ? 1 : -1];
typedef char hs_syntax_node_data_offset[(offsetof(hs_syntax_node, data) == 16) ? 1 : -1];

struct s_data_array;
extern s_data_array *g_hs_syntax_data;

short hs_global_get_type(short designator);
void hs_node_gc(void);
void hs_initialize(void);
void hs_initialize_for_new_map();
void hs_initialize_for_new_map(bool, bool);
void hs_dispose_from_old_map();
void hs_dispose();

// The external globals table (hs_globals_external.cpp), indexed by the low 15 bits of a global index whose top bit
// is set.
extern hs_global_external *hs_external_globals[];

// Script time runs at a fixed rate, independent of the game tick rate (March hs.cpp).
enum { k_hs_ticks_per_second = 30 };

static __forceinline float hs_ticks_to_seconds(long hs_ticks)
{
    return (float)hs_ticks / (float)k_hs_ticks_per_second;
}

static __forceinline long hs_seconds_to_ticks(float seconds)
{
    return (long)(seconds * (float)k_hs_ticks_per_second + 0.5f);
}

#endif // HS_HS_H
