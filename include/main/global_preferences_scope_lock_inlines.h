#ifndef MAIN_GLOBAL_PREFERENCES_SCOPE_LOCK_INLINES_H
#define MAIN_GLOBAL_PREFERENCES_SCOPE_LOCK_INLINES_H
#include "main/game_preferences_types.h"

#include "main/global_preferences_scope_lock.h"
#include "multithreading/synchronization.h"
#include "cache/critical_sections_types.h"

extern s_global_preferences_internals_type g_global_preferences;

__forceinline c_global_preferences_scope_lock::c_global_preferences_scope_lock(e_inline_global_preferences_scope_lock)
{
    m_master_lock = false;
    if (thread_global_preferences == 0)
    {
        internal_critical_section_enter(k_crit_section_global_preferences);
        m_master_lock = true;
        thread_global_preferences = &g_global_preferences;
    }
}

#endif // MAIN_GLOBAL_PREFERENCES_SCOPE_LOCK_INLINES_H
