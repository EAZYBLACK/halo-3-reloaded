#ifndef STRUCTURES_CLUSTER_PARTITION_TYPES_H
#define STRUCTURES_CLUSTER_PARTITION_TYPES_H

struct s_data_array;

struct cluster_partition
{
    s_data_array *data_reference_data;
    s_data_array *cluster_reference_data;
    long *cluster_first_data_references;
};

// Both lists are made of data_reference records (objects/reference_lists.h): the first gives the objects of a cluster, the second the clusters of an object.
#if !defined(_WIN64) && !defined(__LP64__)
typedef char cluster_partition_size[(sizeof(cluster_partition) == 12) ? 1 : -1];
#endif

#endif // STRUCTURES_CLUSTER_PARTITION_TYPES_H
