#ifndef EFFECTS_TRANSPARENT_SORT_LAYER_TYPES_H
#define EFFECTS_TRANSPARENT_SORT_LAYER_TYPES_H

// The shader tag's sort layer field uses the same values: invalid, pre-pass, normal, post-pass.
enum e_transparent_sort_layer
{
    _transparent_sort_layer_invalid = 0,
    _transparent_sort_layer_pre,
    _transparent_sort_layer_normal,
    _transparent_sort_layer_post,
    k_number_of_transparent_sort_layers
};

#endif // EFFECTS_TRANSPARENT_SORT_LAYER_TYPES_H
