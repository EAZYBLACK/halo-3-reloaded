#ifndef CACHE_CACHE_FILES_H
#define CACHE_CACHE_FILES_H

#include "cache/cache_file_ancestor_list_types.h"

enum e_cache_file_section
{
    _cache_file_debug_section = 0,
    _cache_file_resource_section,
    _cache_file_tag_section,
    _cache_file_language_pack_section,
    k_number_of_cache_file_sections
};

// Functions defined in tu/blamlibxbox/cache_files.cpp.

struct s_cache_file_header;

void *tag_try_and_get_unsafe(unsigned long expected_group_tag, long tag_index);
bool cache_file_blocking_read(long section, long offset, long size, void *buffer);
bool cache_file_header_verify(const s_cache_file_header *game_state_header, const char *file_name, bool p2);
bool scenario_tags_load(const char *scenario_path);
extern "C" int cache_file_compare_digests(const unsigned char *a, unsigned int size, const unsigned char *b, unsigned char full);
extern "C" unsigned char cache_file_get_content_signature(unsigned long *out_signature_size, const void **out_signature);
extern "C" void scenario_tags_unload(void);
extern "C" float main_load_map_loading_progress(int scenario_type, short campaign_insertion_point_index, const char *map_name);
extern "C" int tag_group_get_ancestor_depth(int initial_group_tag, unsigned int ancestor_group_tag);

struct tag_iterator;

long tag_iterator_next(tag_iterator *iterator);

struct cache_file_tag_instance;
struct s_cache_file_globals;

extern "C" int tag_group_get_min_ancestor_depth(int initial_group_tag, s_cache_file_ancestor_list ancestors);

// Data defined in tu/blamlibxbox/cache_files.cpp that other units use.
extern const cache_file_tag_instance *global_tag_instances;
extern s_cache_file_globals g_cache_file_globals;
extern "C" const char *g_maps_directory;

inline const char *cache_files_map_directory()
{
    g_maps_directory = "d:\\maps\\";
    return g_maps_directory;
}

#endif // CACHE_CACHE_FILES_H
