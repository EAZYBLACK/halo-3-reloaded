#ifndef NETWORKING_LOGIC_STORAGE_NETWORK_STORAGE_BITMAP_LOAD_TASK_TYPES_H
#define NETWORKING_LOGIC_STORAGE_NETWORK_STORAGE_BITMAP_LOAD_TASK_TYPES_H

class c_synchronized_long;

struct s_load_image_from_buffer_task
{
    const void *buffer;
    unsigned long buffer_length;
    long storage_item_index;
    long desired_aspect_ratio;
    c_synchronized_long *success;
};

#endif // NETWORKING_LOGIC_STORAGE_NETWORK_STORAGE_BITMAP_LOAD_TASK_TYPES_H
