#ifndef CACHE_CACHE_FILE_DECOMPRESSOR_H
#define CACHE_CACHE_FILE_DECOMPRESSOR_H

#include "memory/basic_buffer.h"
#include "memory/opaque_data.h"

struct s_tag_persistent_identifier;

// Unpacks one section of a map file: begin names where the result goes, decompress_buffer is called for each
// piece read from the file, and finish reports whether the section was complete.
class c_cache_file_decompressor
{
public:
    virtual bool begin(c_basic_buffer<void> output_buffer) = 0;
    virtual bool decompress_buffer(c_basic_buffer<void> input_buffer, c_basic_buffer<void> *out_decompressed_buffer) = 0;
    virtual bool finish(c_basic_buffer<void> *out_decompressed_buffer) = 0;
};

// Hands out decompressors for one packing method.
class c_cache_file_decompressor_service
{
public:
    virtual bool decompressor_available() = 0;
    virtual c_cache_file_decompressor *create_decompressor() = 0;
    virtual c_cache_file_decompressor *begin_decompression(c_basic_buffer<void> output_buffer) = 0;
    virtual void dispose_decompressor(c_cache_file_decompressor *decompressor) = 0;
};

// A service with a single decompressor, so one section can be unpacked at a time.
template <typename t_decompressor, long k_size, long k_alignment_bits>
class c_single_instance_cache_file_decompressor_service : public c_cache_file_decompressor_service
{
public:
    typedef c_typed_opaque_data<t_decompressor, k_size, k_alignment_bits> t_decompressor_storage;

    virtual bool decompressor_available()
    {
        return !m_decompressor_instance.alive();
    }
    virtual c_cache_file_decompressor *create_decompressor()
    {
        initialize_decompressor(&m_decompressor_instance);
        return m_decompressor_instance.get();
    }
    virtual c_cache_file_decompressor *begin_decompression(c_basic_buffer<void> output_buffer)
    {
        initialize_decompressor(&m_decompressor_instance);
        m_decompressor_instance.get()->begin(output_buffer);
        return m_decompressor_instance.get();
    }
    virtual void dispose_decompressor(c_cache_file_decompressor *)
    {
        m_decompressor_instance.destruct();
    }
    virtual void initialize_decompressor(t_decompressor_storage *decompressor_instance) = 0;

    __declspec(align(8)) t_decompressor_storage m_decompressor_instance;
};

// Finds the service for the packing method a map file names.
class c_cache_file_decompressor_registry
{
public:
    virtual c_cache_file_decompressor_service *find_decompressor_service(const s_tag_persistent_identifier *decompressor_identifier) = 0;
};

// The packing methods built into the game (k_runtime_decompressor_table).
class c_cache_file_runtime_decompressor_registry : public c_cache_file_decompressor_registry
{
public:
    virtual c_cache_file_decompressor_service *find_decompressor_service(const s_tag_persistent_identifier *decompressor_identifier);
};

struct s_cache_file_runtime_decompressor_table_entry
{
    const s_tag_persistent_identifier *identifier;
    c_cache_file_decompressor_service *(*get_decompressor_service_proc)(void);
};

extern "C" { extern const s_cache_file_runtime_decompressor_table_entry k_runtime_decompressor_table[2]; }
extern "C" c_cache_file_decompressor_service *get_xor_cache_file_runtime_decompressor_service(void);
extern "C" c_cache_file_decompressor_service *get_eslib_cache_file_runtime_decompressor_service(void);

#endif // CACHE_CACHE_FILE_DECOMPRESSOR_H
