#ifndef CACHE_ASYNC_IO_FILE_TYPES_H
#define CACHE_ASYNC_IO_FILE_TYPES_H

struct s_async_io_file {
    void *handle;
    unsigned int outstanding_io_count;
    int io_offset;
};

#endif // CACHE_ASYNC_IO_FILE_TYPES_H
