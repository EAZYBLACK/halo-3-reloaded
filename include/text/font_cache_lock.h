#ifndef TEXT_FONT_CACHE_LOCK_H
#define TEXT_FONT_CACHE_LOCK_H

// Holds the font cache, and the menu state that is published along with it, while it exists.
// Inside an outer lock it does nothing: only the outermost one takes and releases the critical section.
class c_font_cache_scope_lock
{
public:
    c_font_cache_scope_lock();
    ~c_font_cache_scope_lock();

private:
    bool m_master_lock;
};
typedef char font_cache_scope_lock_size[(sizeof(c_font_cache_scope_lock) == 1) ? 1 : -1];

#endif // TEXT_FONT_CACHE_LOCK_H
