#ifndef CACHE_CACHE_FILE_BULK_READER_CALLBACKS_H
#define CACHE_CACHE_FILE_BULK_READER_CALLBACKS_H

template<typename T> class c_basic_buffer;
extern "C" bool tag_resource_cache_new_copy_resource_data(void *owner, long external_resource_handle, long lod, long p3, long used_size, c_basic_buffer<void> output_buffer);

#endif // CACHE_CACHE_FILE_BULK_READER_CALLBACKS_H
