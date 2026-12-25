#ifndef PHYSICS_COLLISION_BSP_TEST_CONTEXT_H
#define PHYSICS_COLLISION_BSP_TEST_CONTEXT_H

struct structure_bsp;
struct s_structure_bsp_resources;
struct pathfinding_data;

struct structure_context
{
    long structure_bsp_index;
    structure_bsp *structure_bsp;
    s_structure_bsp_resources *structure_resources;
    void *collision_bsp;
    pathfinding_data *pf_data;
};

void collision_bsp_test_context_initialize(long structure_bsp_index, structure_context *context);

#if !defined(_WIN64) && !defined(__LP64__)
typedef char collision_bsp_test_context_size[(sizeof(structure_context) == 20) ? 1 : -1];
#endif

#endif // PHYSICS_COLLISION_BSP_TEST_CONTEXT_H
