#ifndef OBJECTS_MODEL_CUSTOMIZATION_TYPES_H
#define OBJECTS_MODEL_CUSTOMIZATION_TYPES_H

#include "tag_files/tag_types.h"
#include "objects/object_placement.h"

// bits of s_multiplayer_customized_model_selection::flags
enum e_model_customization_flags
{
    _model_customization_flag_initially_locked = 0,
    _model_customization_flag_initially_hidden,
    k_model_customization_flags_count
};

// The customization tag's character -> region -> permutation -> override hierarchy.
// c_player_profile.cpp and start_menu_settings_appearance_model.cpp also read the
// permutation's name, description, flags and unlockable at +0, +4, +8 and +0xc.
struct s_multiplayer_customized_model_selection
{
    long selection_name;
    long selection_description;
    short flags;
    short padding;
    long unlocked_by_achievement;
    c_typed_tag_block<s_model_customization_region> customized_bits;
};

struct s_multiplayer_customized_model_region
{
    long name;
    c_typed_tag_block<s_multiplayer_customized_model_selection> permutations;
};

struct s_multiplayer_customized_model_character
{
    long character_name;
    c_typed_tag_block<s_multiplayer_customized_model_region> customized_areas;
};

#if defined(_M_PPCBE) || defined(_XBOX)
typedef char multiplayer_customized_model_permutation_size[(sizeof(s_multiplayer_customized_model_selection) == 28) ? 1 : -1];
typedef char multiplayer_customized_model_region_size[(sizeof(s_multiplayer_customized_model_region) == 16) ? 1 : -1];
typedef char multiplayer_customized_model_character_size[(sizeof(s_multiplayer_customized_model_character) == 16) ? 1 : -1];
#endif

#endif
