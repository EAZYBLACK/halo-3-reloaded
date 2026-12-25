#ifndef RASTERIZER_XENON_COMMAND_BUFFER_CACHE_ENTRY_TYPES_H
#define RASTERIZER_XENON_COMMAND_BUFFER_CACHE_ENTRY_TYPES_H

struct s_command_buffer_cache_entry
{
    unsigned long key_low;
    unsigned long key_high;
    long pad; // unreferenced; only the whole-array memset touches offset 8, and March has no class records
    // the console allocates these from the most significant bit (entry_point in
    // bits 31..26, state 25..23: render_method_submit.cpp reads it as (flags >> 23) & 7 through
    // s_cached_command_buffer); x86 allocates from the least, so clang declares them in reverse.
#if defined(_XBOX) && !defined(__clang__)
    unsigned long entry_point : 6;
    unsigned long state : 3;
    unsigned long has_extern_textures : 1;
    unsigned long has_volatile_parameters : 1;
    unsigned long first_constant : 13;
    unsigned long constant_count : 8;
#else
    unsigned long constant_count : 8;
    unsigned long first_constant : 13;
    unsigned long has_volatile_parameters : 1;
    unsigned long has_extern_textures : 1;
    unsigned long state : 3;
    unsigned long entry_point : 6;
#endif
    unsigned short first_resource_snapshot;
    unsigned short resource_snapshot_count;
};

#endif // RASTERIZER_XENON_COMMAND_BUFFER_CACHE_ENTRY_TYPES_H
