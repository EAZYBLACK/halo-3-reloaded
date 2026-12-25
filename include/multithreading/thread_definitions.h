#ifndef MULTITHREADING_THREAD_DEFINITIONS_H
#define MULTITHREADING_THREAD_DEFINITIONS_H

struct s_thread_definition {
    const char *name;
    long processor_index;
    long stack_size;
    long default_priority;
    unsigned long (*start_routine)(void *parameter);
    void *user_parameter;
};

extern "C" const s_thread_definition k_thread_default_definitions[];

#endif
