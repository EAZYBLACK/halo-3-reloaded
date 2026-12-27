#ifndef SAVED_GAMES_CONTENT_CATALOGUE_H
#define SAVED_GAMES_CONTENT_CATALOGUE_H

#include "shell/shell.h"

// Functions defined in tu/blamlibxbox/content_catalogue.cpp.


struct c_content_catalogue_flags {
    unsigned long value;
    __forceinline bool test(long bit) const { return (value & (1UL << bit)) != 0; }
    __forceinline void set(long bit, bool enabled) {
        if (enabled) value |= 1UL << bit; else value &= ~(1UL << bit);
    }
};
class c_content_catalogue;
struct s_file_reference;
struct s_saved_game_item_metadata;

extern "C" void content_catalogue_initialize_for_new_map();
extern "C" void content_catalogue_storage_devices_changed();
extern "C" int content_catalogue_next_content_item_index(c_content_catalogue *catalogue, int content_item_index);
extern "C" void content_catalogue_close_all_dlc(bool allow_exceptions);
extern "C" void content_catalogue_trim_whitespace(unsigned short *string);
#include "saved_games/content_catalogue_lookup.h"
extern "C" void content_catalogue_content_item_delete(c_content_catalogue *catalogue, long content_item_index, bool immediate);
extern "C" bool content_catalogue_content_item_get_display_name(const c_content_catalogue *catalogue, long content_item_index, wchar_t *display_name, long maximum_characters);
extern "C" bool content_catalogue_content_item_is_corrupt(const c_content_catalogue *catalogue, long content_item_index);
extern "C" bool content_catalogue_content_item_is_new(const c_content_catalogue *catalogue, long content_item_index);
extern "C" bool content_catalogue_content_item_get_saved_game_metadata(const c_content_catalogue *catalogue, long content_item_index,
    s_saved_game_item_metadata *out_metadata);
extern "C" unsigned char content_catalogue_content_item_retrieve_saved_game_metadata_internal(c_content_catalogue *catalogue, int content_item_index);

extern "C" void content_catalogue_dispose(void);
extern "C" int content_catalogue_content_item_name_unique(c_content_catalogue *catalogue, const wchar_t *display_name, long game_content_type);
extern "C" long content_catalogue_get_free_slots_for_content(c_content_catalogue *catalogue, long game_content_type, long post_error);
extern "C" void content_catalogue_initialize(c_content_catalogue *catalogue, long controller_index);
extern "C" void content_catalogue_close_all_dlc_packages(c_content_catalogue *catalogue, int *campaign_exceptions, int *map_exceptions, long exception_count);
#include "saved_games/content_catalogue_device_selection.h"
extern "C" bool content_catalogue_verify_name_or_show_error(c_content_catalogue *catalogue, e_controller_index controller_index,
    const wchar_t *display_name, long game_content_type);

struct s_content_item;

extern "C" void content_catalogue_block_until_finished(c_content_catalogue *catalogue, const s_content_item *blocking_item, bool wait_for_enumeration_task, bool wait_for_content_item_task);
extern "C" s_content_item *content_catalogue_content_item_try_and_get_absolute(const c_content_catalogue *catalogue, long absolute_index);

enum e_game_content_type;
#include "saved_games/content_catalogue_close.h"
extern "C" bool content_catalogue_has_storage_device(const c_content_catalogue *catalogue);
extern "C" bool content_catalogue_has_pending_tasks(const c_content_catalogue *catalogue);

const char *content_catalogue_build_new_saved_game_file_type_container_name(e_game_content_type content_type, char *buffer, long buffer_length);

#endif // SAVED_GAMES_CONTENT_CATALOGUE_H
