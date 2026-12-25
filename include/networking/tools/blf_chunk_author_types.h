#ifndef NETWORKING_TOOLS_BLF_CHUNK_AUTHOR_TYPES_H
#define NETWORKING_TOOLS_BLF_CHUNK_AUTHOR_TYPES_H

#include <string.h>
#include "networking/tools/blf_header_types.h"

#pragma pack(push, 4)
// Wire storage is also used by campaign files initialized explicitly in place.
struct s_blf_chunk_author_data
{
    s_blf_header header;
    char program_name[16];
    unsigned __int64 program_build_number;
    char program_build_string[28];
    char user[16];
};

struct s_blf_chunk_author : s_blf_chunk_author_data
{
    s_blf_chunk_author();
    __forceinline void initialize()
    {
        header.setup('athr', sizeof(*this), 3, 1);
        memset(program_name, 0, sizeof(program_name));
        program_build_number = 0;
        memset(program_build_string, 0, sizeof(program_build_string));
        memset(user, 0, sizeof(user));
    }
};
#pragma pack(pop)

typedef char blf_chunk_author_size[(sizeof(long) != 4 || sizeof(s_blf_chunk_author) == 0x50) ? 1 : -1];
typedef char blf_chunk_author_data_size[(sizeof(long) != 4 || sizeof(s_blf_chunk_author_data) == 0x50) ? 1 : -1];

#endif // NETWORKING_TOOLS_BLF_CHUNK_AUTHOR_TYPES_H
