#ifndef CACHE_TAG_RESOURCE_PAGE_RESERVATION_TYPES_H
#define CACHE_TAG_RESOURCE_PAGE_RESERVATION_TYPES_H

enum e_tag_resource_page_reservation
{
    _tag_resource_page_unused = 0,
    _tag_resource_page_optional,
    _tag_resource_page_pending,
    _tag_resource_page_necessary,
    k_number_of_tag_resource_page_reservations,
    k_tag_resource_page_always_locked_priority = _tag_resource_page_pending
};

#endif
