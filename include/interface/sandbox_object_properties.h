#ifndef INTERFACE_SANDBOX_OBJECT_PROPERTIES_H
#define INTERFACE_SANDBOX_OBJECT_PROPERTIES_H

#include <stddef.h>
#include "tag_files/tag_types.h"
#include "cseries/cseries_wrapped.h"
#include "text_value_pair_types.h"

struct s_text_value_pair
{
    unsigned char flags;
    // March 83725c00/83725c40: assignment and conversion use the byte enum wrapper.
    c_enum<e_text_value_pair_parameter_type, char, 0, 3> type;
    short pad2;
    long integer_value;
    long string_id_value;
    long text_label;
    long description_text;
};

struct s_sandbox_property_allowed_values_block
{
    long property_name;
    c_typed_tag_block<s_text_value_pair> allowed_values;
};

struct s_object_properties_tag_block_definition
{
    c_typed_tag_block<s_sandbox_property_allowed_values_block> property_values;
};

#if defined(_M_PPCBE) || defined(_XBOX)
typedef char sandbox_text_value_pair_size[(sizeof(s_text_value_pair) == 20) ? 1 : -1];
typedef char sandbox_text_integer_value_pair_integer_offset[(offsetof(s_text_value_pair, integer_value) == 4) ? 1 : -1];
typedef char sandbox_object_property_size[(sizeof(s_sandbox_property_allowed_values_block) == 16) ? 1 : -1];
typedef char sandbox_object_property_allowed_values_offset[(offsetof(s_sandbox_property_allowed_values_block, allowed_values) == 4) ? 1 : -1];
typedef char sandbox_object_properties_size[(sizeof(s_object_properties_tag_block_definition) == 12) ? 1 : -1];
#endif

#endif // INTERFACE_SANDBOX_OBJECT_PROPERTIES_H
