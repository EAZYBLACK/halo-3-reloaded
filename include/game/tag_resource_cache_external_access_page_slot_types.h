#ifndef GAME_TAG_RESOURCE_CACHE_EXTERNAL_ACCESS_PAGE_SLOT_TYPES_H
#define GAME_TAG_RESOURCE_CACHE_EXTERNAL_ACCESS_PAGE_SLOT_TYPES_H

struct s_tag_resource_cache_external_access_page_slot {
    unsigned short m_identifier;
    unsigned short m_first_resource_handle_index;
    unsigned short m_used_resource_handle_count;
    unsigned short m_resource_handle_count;
};

#endif // GAME_TAG_RESOURCE_CACHE_EXTERNAL_ACCESS_PAGE_SLOT_TYPES_H
