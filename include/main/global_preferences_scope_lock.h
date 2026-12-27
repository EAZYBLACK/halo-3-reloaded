#ifndef MAIN_GLOBAL_PREFERENCES_SCOPE_LOCK_H
#define MAIN_GLOBAL_PREFERENCES_SCOPE_LOCK_H

// match: 0x91500, 0x1af3f8, 0x1a7be0: preserve the accepted inline constructor path.
enum e_inline_global_preferences_scope_lock { _inline_global_preferences_scope_lock };

class c_global_preferences_scope_lock
{
public:
    c_global_preferences_scope_lock();
    __forceinline c_global_preferences_scope_lock(e_inline_global_preferences_scope_lock);
    ~c_global_preferences_scope_lock();

private:
    bool m_master_lock;
};

#endif // MAIN_GLOBAL_PREFERENCES_SCOPE_LOCK_H
