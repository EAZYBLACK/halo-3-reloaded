// interfacelibxbox/overhead_map.obj: from the records 0x47c790
// @flags /TP /O2
// @address 0x493710 ?overhead_map_initialize_for_new_map@@YAXXZ
#include <string.h>
#include "interface/overhead_map.h"

struct s_overhead_map_globals
{
    char users[144];
};

s_overhead_map_globals overhead_map_globals;

// @address 0x233de8 ?overhead_map_initialize@@YAXXZ
void overhead_map_initialize(void)
{
}

// @address 0x233de8 ?overhead_map_dispose@@YAXXZ
void overhead_map_dispose(void)
{
}

void overhead_map_initialize_for_new_map(void)
{
    memset(&overhead_map_globals, 0, sizeof(overhead_map_globals));
}

// @address 0x233de8 ?overhead_map_dispose_from_old_map@@YAXXZ
void overhead_map_dispose_from_old_map(void)
{
}
