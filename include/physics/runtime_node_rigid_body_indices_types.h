#ifndef PHYSICS_RUNTIME_NODE_RIGID_BODY_INDICES_TYPES_H
#define PHYSICS_RUNTIME_NODE_RIGID_BODY_INDICES_TYPES_H

struct s_node_to_rigid_body_mapping
{
    signed char rigid_body_indices[64];
    long rigid_body_count;
};

#endif // PHYSICS_RUNTIME_NODE_RIGID_BODY_INDICES_TYPES_H
