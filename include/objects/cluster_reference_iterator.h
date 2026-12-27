#ifndef OBJECTS_CLUSTER_REFERENCE_ITERATOR_H
#define OBJECTS_CLUSTER_REFERENCE_ITERATOR_H

struct cluster_partition;

struct object_cluster_iterator
{
    const cluster_partition *cluster_partition;
    long reference_index;
};

#endif
