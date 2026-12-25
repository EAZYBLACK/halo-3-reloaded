#ifndef NETWORKING_TOOLS_NETWORK_BLF_H
#define NETWORKING_TOOLS_NETWORK_BLF_H

#include "cseries/byte_swapping.h"
#include "networking/tools/blf_authentication_types.h"

// Title-server chunk payloads stay in big-endian order in the download cache.
static __forceinline unsigned long network_blf_payload_unsigned_long(unsigned long value)
{
#if defined(_XBOX) && !defined(__clang__)
	return value;
#elif defined(__clang__) || defined(__GNUC__)
	return __builtin_bswap32(value);
#else
	return byte_swap_long(value);
#endif
}

static __forceinline long network_blf_payload_long(long value)
{
#if defined(_XBOX) && !defined(__clang__)
	return value;
#else
	return (int)network_blf_payload_unsigned_long((unsigned long)value);
#endif
}

// Functions defined in tu/networkinglibxbox/network_blf.cpp that other units call.

bool network_blf_verify_start_of_file(const char *buffer, long buffer_count, bool *out_must_byte_swap, long *out_chunk_size);
bool network_blf_read_for_known_chunk(const char *buffer, long buffer_count, bool must_byte_swap, long desired_chunk_type,
	short desired_version_major, long *out_chunk_size, const char **found_chunk_data, long *out_found_chunk_data_size,
	short *out_version_minor, bool *out_eof_found);
bool network_blf_find_chunk(const char *buffer, long buffer_count, bool must_byte_swap, long desired_chunk_type,
	short desired_version_major, long *out_chunk_size, const char **found_chunk_data, long *out_found_chunk_data_size,
	short *out_version_minor, bool *out_eof_found);
bool network_blf_verify_end_of_file( const char *buffer, long buffer_count, bool must_byte_swap, const char *eof_chunk_buffer,
	e_blf_file_authentication_type expected_authentication_type);
void *network_blf_buffer_reader_find_chunk(const char *buffer, unsigned long buffer_count, long desired_chunk_type, short desired_version_major,
	e_blf_file_authentication_type authentication_type, unsigned long *out_data_length);

#endif // NETWORKING_TOOLS_NETWORK_BLF_H
