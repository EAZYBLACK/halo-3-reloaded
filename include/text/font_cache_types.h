#ifndef TEXT_FONT_CACHE_TYPES_H
#define TEXT_FONT_CACHE_TYPES_H

#include "text/font_id_types.h"
#include "text/character_data_index_types.h"
#include "interface/chud/utf32_types.h"
#include "text/font_cache.h"
#include "text/font_cache_lock.h"
#include "text/font_cache_globals_types.h"
#include "multithreading/synchronization.h"

struct s_font_character;

// Looks characters up in the font cache, which it keeps locked while it exists.
class c_font_cache_base
{
public:
    c_font_cache_base();
    // match: 0x4a8d70: inline cleanup across the caller's inline_depth(0) region.
    // match: 0x4a9f00: retain inline vtable reset and scope-lock cleanup here too.
    __forceinline ~c_font_cache_base() {}
    virtual long character_data_get_hardware_block_index(e_character_data_index character_data_index);
    virtual void character_data_set_hardware_block_index(e_character_data_index character_data_index, long hardware_block_index);
    virtual void character_data_hardware_block_touched(e_character_data_index character_data_index);
    virtual bool get_pixels(e_font_id font, utf32 character, const s_font_character *font_character, unsigned short *pixels);
    virtual bool character_predict(e_font_id font, utf32 character);
    virtual bool character_load(
        e_font_id font, utf32 character, bool precache, unsigned long *out_key, long *out_index, const s_font_character **out_character);
private:
    c_font_cache_scope_lock m_lock;
};

#endif // TEXT_FONT_CACHE_TYPES_H
