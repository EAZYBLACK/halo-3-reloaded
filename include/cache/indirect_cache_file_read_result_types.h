#ifndef CACHE_INDIRECT_CACHE_FILE_READ_RESULT_TYPES_H
#define CACHE_INDIRECT_CACHE_FILE_READ_RESULT_TYPES_H

enum e_indirect_cache_file_read_result
{
    _indirect_cache_file_read_success = 0,
    _indirect_cache_file_read_location_invalid,
    _indirect_cache_file_read_io_failure,
    _indirect_cache_file_read_decompression_failure,
    _indirect_cache_file_read_checksum_mismatch_failure,
    _indirect_cache_file_read_failure_unknown,
    k_number_of_indirect_cache_file_read_results
};

#endif // CACHE_INDIRECT_CACHE_FILE_READ_RESULT_TYPES_H
