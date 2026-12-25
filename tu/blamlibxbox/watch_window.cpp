// blamlibxbox/watch_window.obj: from the records 0x243780 0x243788 0x2437c8
// @flags /TP /O2 /Oc
#include <malloc.h>
#include <string.h>
#include "cseries/cseries.h"
#include "interface/watch_window.h"

struct s_watch_object_results
{
    const char *description;
    void *datum;
};

static char g_watch_window_buffer[512];
static s_watch_object_results g_watch_object_results;

// @address 0x254378 ?clear_watch_window_globals@@YAKXZ
unsigned long clear_watch_window_globals(void)
{
    csstrnzcpy(g_watch_window_buffer, "failed to get object information", sizeof(g_watch_window_buffer));
    memset(&g_watch_object_results, 0, sizeof(g_watch_object_results));
    return NONE;
}

// the only caller (watch_window_initialize) passes NONE
s_watch_object_results &watch_object(long object_index)
{
    clear_watch_window_globals();
    object_index = NONE;
    g_watch_object_results.description = g_watch_window_buffer;
    if (object_index != NONE) {
        char *buffer = (char *)_alloca(sizeof(g_watch_window_buffer));
        csstrnzcpy(buffer, g_watch_window_buffer, sizeof(g_watch_window_buffer));
    }
    return g_watch_object_results;
}

void watch_window_initialize(void)
{
    watch_object(NONE);
}

// @address 0x233de8 ?watch_window_dispose@@YAXXZ
void watch_window_dispose(void)
{
}
