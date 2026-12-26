#ifndef TEXT_FONT_CACHE_H
#define TEXT_FONT_CACHE_H

enum e_character_status
{
    _character_status_invalid = 0,
    _character_status_loading,
    _character_status_ready,
    k_character_status_count
};

// Functions defined in tu/blamlibxbox/font_cache.cpp.

void internal_critical_section_leave(long critical_section_id);
void font_cache_delete();

extern "C" void font_cache_new(void);
extern "C" void font_initialize_emergency(void);
extern "C" bool fonts_begin_loading(bool block);
extern "C" void fonts_close(void);
extern "C" void font_idle(void);
extern "C" void font_package_cache_new(void);
extern "C" void font_package_cache_flush(void);

struct s_font_package_cache_entry;

extern "C" void font_reload(void);
void tracking_data_initialize(void);
extern "C" unsigned char character_cache_locked_block_proc(long unused, unsigned long handle);
extern "C" unsigned char font_cache_pixel_block_is_locked(unsigned long handle);
extern "C" void character_cache_delete_block_proc(void *client_data, long character_data_index);
extern "C" void font_cache_flush(void);
extern "C" unsigned long font_character_hash_function(void *character_key);
extern "C" unsigned char font_character_compare_function(void *first_key, void *second_key);
extern "C" void font_package_do_work(unsigned char flag, s_font_package_cache_entry *channel);
extern "C" void font_cache_handle_exit(void);
extern "C" unsigned char font_package_make_ready(void *package);
void font_cache_idle();

// Data defined in tu/blamlibxbox/font_cache.cpp that other units use.

struct s_font_cache_globals;

extern s_font_cache_globals g_internal_font_cache_globals;

class c_font_cache_base;
class c_synchronized_long;
template<typename, typename, long> class c_flags;
enum e_character_data_index;
enum e_font_index;
struct s_font_character;
struct s_font_package_cache;
struct font_cache_swap_definition;

e_character_data_index character_data_allocate(c_font_cache_base *, e_font_index, s_font_character *, long, const void *);
void character_data_detach(c_font_cache_base *font_cache, e_character_data_index character_data_index);
extern "C" long font_cache_load_internal(void *, long, long, c_flags<long, unsigned long, 2>, void *, void *, void *);
extern c_synchronized_long g_font_cache_initialized;
extern s_font_package_cache g_font_package_cache;
extern "C" {
extern font_cache_swap_definition k_font_cache_metrics_swap_definition;
}

#endif // TEXT_FONT_CACHE_H
