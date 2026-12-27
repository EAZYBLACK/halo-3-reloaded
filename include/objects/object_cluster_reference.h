#ifndef INCLUDE_OBJECTS_OBJECT_CLUSTER_REFERENCE_H
#define INCLUDE_OBJECTS_OBJECT_CLUSTER_REFERENCE_H

#include "objects/cluster_reference.h"
struct object_cluster_iterator;

extern "C" s_cluster_reference object_get_first_cluster(object_cluster_iterator *iterator, long object_index);
extern "C" s_cluster_reference object_get_next_cluster(object_cluster_iterator *iterator, long object_index);

#endif // INCLUDE_OBJECTS_OBJECT_CLUSTER_REFERENCE_H
