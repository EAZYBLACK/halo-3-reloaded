#ifndef CACHE_CACHE_FILE_ESLIB_CODEC_H
#define CACHE_CACHE_FILE_ESLIB_CODEC_H

#include <stddef.h>
#include "cache/cache_file_decompressor.h"

// The deflate library that comes with the console kit (its class and member names are its own). The decoder runs on
// a fiber: whenever it needs more input or more room it switches back to the caller, and the next call resumes it.
struct BStateSwitcher
{
    __forceinline BStateSwitcher() : mInitFuncData(0), mStatus(0), mpFiber(0), mpPrimaryFiber(0) {}
    __forceinline ~BStateSwitcher() { deinit(); }

    int init(void (__stdcall *init_function)(void *), void *init_function_data, int, int, int, int);
    void deinit();
    __forceinline void switch_to_primary(int status);

    void *mInitFuncData;
    int mStatus;
    void *mpFiber;
    void *mpPrimaryFiber;
};

enum
{
    _inflate_status_more_input_or_room = 0,
    _inflate_status_done = 1,
    _inflate_status_bad_code_lengths = -1,
    _inflate_status_bad_block_type = -3,
    _inflate_status_bad_stored_block = -4,
    _inflate_status_bad_tables = -5,
    _inflate_status_output_full = -7,

    // BInflate::mFlags
    _inflate_use_fast_mem_cpy = 0x20,
    _inflate_buffered = 0x40,
    _inflate_eof = 0x80
};

struct BInflate
{
    __forceinline BInflate() {}
    __forceinline ~BInflate() { mSSD.deinit(); }

    // Runs the decoder until it has used the input, filled the output or finished. Both sizes come back as the
    // amounts used. Returns the status.
    __forceinline int decompress(const void *input, unsigned long *input_size, void *output, unsigned long *output_size,
        unsigned char end_of_input_flag, void *output_start);

    static void __stdcall inflate_main_func(void *inflate);
    void inflate_main();
    void inflate_block();
    void dynamic_block();
    void decompress_block();
    void decompress_block_buffered();
    void decompress_block_unbuffered();
    void raw_block_buffered();
    void raw_block_unbuffered();
    void flushDict();
    void build_huffman_decoder_tables_288(signed char *code_sizes, int *look_up, int *tree);
    void build_huffman_decoder_tables_32(signed char *code_sizes, int *look_up, int *tree);
    void build_huffman_decoder_tables_19(signed char *code_sizes, int *look_up, int *tree);
    long get_symbol(const int *look_up, const int *tree);
    unsigned long get_bits(int count);
    void refill_bits();
    int get_dword();
    int get_byte();
    void error(int status);
    __forceinline void return_status(int status);
    __forceinline void error_inline(int status);

    unsigned __int64 mBitBuf;
    int mBitBufLen;
    int mNumEOFPadBytes;
    signed char mCodeSize1[288];
    signed char mCodeSize2[32];
    signed char mCodeSize3[19];
    int mLookUp1[256];
    int mLookUp2[256];
    int mLookUp3[256];
    int mTree1[576];
    int mTree2[64];
    int mTree3[38];
    unsigned long *mPInBufBytes;
    unsigned long *mPOutBufBytes;
    const unsigned char *mpInBuf;
    int mInBufLeft;
    unsigned char *mpOutBufStart;
    unsigned char *mpOutBuf;
    int mOutBufLeft;
    BStateSwitcher mSSD;
    unsigned char mDict[0x8000];
    int mDictOfs;
    unsigned char mFlags;
};

// Unpacks deflated sections.
class c_eslib_cache_file_decompressor : public c_cache_file_decompressor
{
public:
    __forceinline c_eslib_cache_file_decompressor() : m_output_buffer(), m_buffer_left(), compression_result(_inflate_status_more_input_or_room) {}

    virtual bool begin(c_basic_buffer<void> output_buffer);
    virtual bool decompress_buffer(c_basic_buffer<void> input_buffer, c_basic_buffer<void> *out_decompressed_buffer);
    virtual bool finish(c_basic_buffer<void> *out_decompressed_buffer);

    c_basic_buffer<void> m_output_buffer;
    c_basic_buffer<void> m_buffer_left;
    BInflate m_inflate;
    int compression_result;
};

enum
{
#ifdef HALO3_64BIT
    k_eslib_cache_file_decompressor_storage_size = 0x9900,
#else
    k_eslib_cache_file_decompressor_storage_size = 0x9850,
#endif
    k_eslib_cache_file_decompressor_alignment_bits = 3
};

typedef c_single_instance_cache_file_decompressor_service<c_eslib_cache_file_decompressor,
    k_eslib_cache_file_decompressor_storage_size, k_eslib_cache_file_decompressor_alignment_bits>
    c_eslib_cache_file_decompressor_service_base;

class c_eslib_cache_file_decompressor_service : public c_eslib_cache_file_decompressor_service_base
{
public:
    virtual void initialize_decompressor(t_decompressor_storage *in_out_decompressor_storage);
};

typedef char inflate_look_up_offset[(offsetof(BInflate, mLookUp1) == 356) ? 1 : -1];
typedef char inflate_input_size_offset[(offsetof(BInflate, mPInBufBytes) == ((6140 + sizeof(void *) - 1) & ~(sizeof(void *) - 1))) ? 1 : -1];
typedef char inflate_state_switcher_offset[(sizeof(void *) != 4 || offsetof(BInflate, mSSD) == 0x1818) ? 1 : -1];
typedef char inflate_dictionary_offset[(sizeof(void *) != 4 || offsetof(BInflate, mDict) == 0x1828) ? 1 : -1];
typedef char inflate_size[(sizeof(void *) != 4 || sizeof(BInflate) == 0x9830) ? 1 : -1];
typedef char eslib_decompressor_inflate_offset[(sizeof(void *) != 4 || offsetof(c_eslib_cache_file_decompressor, m_inflate) == 0x18) ? 1 : -1];
typedef char eslib_decompressor_size[(sizeof(void *) != 4 || sizeof(c_eslib_cache_file_decompressor) == 0x9850) ? 1 : -1];
typedef char eslib_decompressor_fits_storage[
    (sizeof(c_eslib_cache_file_decompressor) <= k_eslib_cache_file_decompressor_storage_size) ? 1 : -1];
typedef char eslib_decompressor_service_instance_offset[
    (offsetof(c_eslib_cache_file_decompressor_service, m_decompressor_instance) == 8) ? 1 : -1];

#endif // CACHE_CACHE_FILE_ESLIB_CODEC_H
