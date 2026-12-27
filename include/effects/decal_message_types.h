#ifndef EFFECTS_DECAL_MESSAGE_TYPES_H
#define EFFECTS_DECAL_MESSAGE_TYPES_H

#include "objects/cluster_reference.h"

// Render-thread decal message: type 0 adds the cluster to the decal PVS, 1 removes it.
class s_decal_message {
public:
    unsigned long type;
    s_cluster_reference cluster_ref;
};

typedef char decal_message_union_size[(sizeof(s_decal_message) == 8) ? 1 : -1];

#endif
