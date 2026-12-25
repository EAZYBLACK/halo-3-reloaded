#ifndef OBJECTS_OBJECT_RENDER_THREAD_MESSAGE_H
#define OBJECTS_OBJECT_RENDER_THREAD_MESSAGE_H

struct s_object_render_thread_message
{
    long object_index;
    short message_type;
    short message_param;
};

#endif
