#ifndef CACHE_CACHE_FILE_BUILTIN_DECOMPRESSORS_H
#define CACHE_CACHE_FILE_BUILTIN_DECOMPRESSORS_H

#include <stddef.h>
#include "cseries/cseries.h"
#include "cache/cache_file_decompressor.h"
#include "cache/cache_file_resource_span_table.h"
#include "memory/basic_buffer.h"

// A section stored as it is: the pieces are copied one after another.
class c_cache_file_uncompressed_decompressor : public c_cache_file_decompressor
{
public:
    __forceinline c_cache_file_uncompressed_decompressor() : m_bytes_processed(0), m_output_buffer() {}

    virtual bool begin(c_basic_buffer<void> output_buffer);
    virtual bool decompress_buffer(c_basic_buffer<void> input_buffer, c_basic_buffer<void> *out_decompressed_buffer);
    virtual bool finish(c_basic_buffer<void> *out_decompressed_buffer);

    int m_bytes_processed;
    c_basic_buffer<void> m_output_buffer;
};
STATIC_ASSERT_ABI32(sizeof(c_cache_file_uncompressed_decompressor) == 0x10, uncompressed_decompressor_size);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_uncompressed_decompressor, m_bytes_processed) == 4, uncompressed_decompressor_position_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_uncompressed_decompressor, m_output_buffer) == 8, uncompressed_decompressor_buffer_offset);

// Copies only the parts a streaming sublocation table lists, packed together in the output.
class c_cache_file_streamed_sublocation_decompressor : public c_cache_file_decompressor
{
public:
    __forceinline c_cache_file_streamed_sublocation_decompressor(const s_cache_file_resource_streaming_sublocation_table *sublocation_table) :
        m_output_buffer(c_basic_buffer<void>::_uninitialized)
    {
        m_sublocation_table = sublocation_table;
        memset(&m_output_buffer, 0, sizeof(m_output_buffer));
        m_bytes_processed = 0;
        if (m_sublocation_table->stream_locations.count() == 0) {
            m_sublocation_byte_end = 0;
        } else {
            const s_tag_resource_streaming_sublocation *end = m_sublocation_table->stream_locations.begin() + m_sublocation_table->stream_locations.count();
            m_sublocation_byte_end = end[-1].end();
        }
    }

    virtual bool begin(c_basic_buffer<void> output_buffer) { m_output_buffer = output_buffer; return true; }
    virtual bool decompress_buffer(c_basic_buffer<void> input_buffer, c_basic_buffer<void> *out_decompressed_buffer);
    virtual bool finish(c_basic_buffer<void> *out_decompressed_buffer);

    const s_cache_file_resource_streaming_sublocation_table *m_sublocation_table;
    c_basic_buffer<void> m_output_buffer;
    long m_bytes_processed;
    long m_sublocation_byte_end;
};
STATIC_ASSERT_ABI32(sizeof(c_cache_file_streamed_sublocation_decompressor) == 0x18, streamed_sublocation_decompressor_size);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_streamed_sublocation_decompressor, m_output_buffer) == 8, streamed_sublocation_decompressor_buffer_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_streamed_sublocation_decompressor, m_bytes_processed) == 0x10, streamed_sublocation_decompressor_position_offset);

#endif // CACHE_CACHE_FILE_BUILTIN_DECOMPRESSORS_H
