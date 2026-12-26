#ifndef TEXT_FONT_GROUP_H
#define TEXT_FONT_GROUP_H

#include "cseries/async_types.h"
#include "text/font_id_types.h"

enum e_font_character_pack_mode
{
    _font_character_pack_rle_0 = 0,
    _font_character_pack_rle_1,
    _font_character_pack_single,
    _font_character_pack_double
};

// Functions defined in tu/blamlibxbox/font_group.cpp.

long font_unpack_character_pixels(long source_packed_size, const void *source_packed, long maximum_destination_pixel_count, unsigned short *destination_pixels);
void cache_files_copy_fonts();

struct s_font_loading_state;

extern "C" void fonts_select_language(void);
extern "C" void font_block_until_load_completes(s_font_loading_state *loading_state);
extern "C" void font_load(s_font_loading_state *loading_state, long font_index, const char *filename, bool blocking);

struct s_file_last_modification_date;

bool get_font_modification_date(struct s_file_last_modification_date * file_last_modification_date);

struct s_async_task;

extern "C" e_async_completion font_load_callback(s_async_task *in_task);

enum e_language;

extern "C" void get_font_master_filename(e_language language, char *buffer, unsigned int length);
#endif // TEXT_FONT_GROUP_H
