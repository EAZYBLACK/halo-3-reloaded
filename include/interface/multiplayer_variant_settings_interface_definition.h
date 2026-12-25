#ifndef INTERFACE_MULTIPLAYER_VARIANT_SETTINGS_INTERFACE_DEFINITION_H
#define INTERFACE_MULTIPLAYER_VARIANT_SETTINGS_INTERFACE_DEFINITION_H

#include <stddef.h>
#include "tag_files/tag_types.h"

// March's recursive settings readers name the interface/edit-reference types.
// Each option holds its category, display strings, flags, and parameter.
struct s_game_variant_category_block
{
    s_tag_reference subcategory_tag;
    s_tag_reference player_trait_template_tag;
    long player_trait_category;
    long category_name;
    long category_description;
    s_tag_reference value_pair_tag;
};

struct s_variant_setting_edit_reference
{
    long name;
    long category;
    s_tag_block editing_options_block;
};

struct s_multiplayer_variant_settings_interface_definition
{
    long unused_name;
    s_tag_block game_engine_setting_blocks;
};

#if defined(_M_PPCBE) || defined(_XBOX)
typedef char variant_setting_option_size[(sizeof(s_game_variant_category_block) == 0x3c) ? 1 : -1];
typedef char variant_setting_option_value_pair_tag_offset[(offsetof(s_game_variant_category_block, value_pair_tag) == 0x2c) ? 1 : -1];
typedef char variant_setting_edit_reference_size[(sizeof(s_variant_setting_edit_reference) == 0x14) ? 1 : -1];
typedef char multiplayer_variant_settings_interface_size[(sizeof(s_multiplayer_variant_settings_interface_definition) == 0x10) ? 1 : -1];
#endif

#endif // INTERFACE_MULTIPLAYER_VARIANT_SETTINGS_INTERFACE_DEFINITION_H
