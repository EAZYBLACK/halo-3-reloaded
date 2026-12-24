#ifndef ANIMATIONS_SUSPENSION_ANIMATION_ITERATOR_H
#define ANIMATIONS_SUSPENSION_ANIMATION_ITERATOR_H

#include "cseries/cseries.h"
#include "animations/animation_id.h"

class suspension_animation_iterator {
public:
    long marker;
    long region;
    float offset, extension_distance, compression_distance;
    float destroyed_offset, destroyed_extension_distance, destroyed_compression_distance;
    long suspension_index;
    c_animation_id animation;
    short subgraph, index;
    __forceinline suspension_animation_iterator() : marker(NONE), offset(0.0f), extension_distance(0.0f), compression_distance(0.0f),
        suspension_index(NONE), subgraph(NONE), index(NONE) {}
};

#endif
