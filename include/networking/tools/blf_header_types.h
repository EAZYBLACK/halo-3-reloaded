#ifndef NETWORKING_TOOLS_BLF_HEADER_TYPES_H
#define NETWORKING_TOOLS_BLF_HEADER_TYPES_H

#pragma pack(push, 1)
struct s_blf_header
{
    long chunk_type;
    long chunk_size;
    short version_major;
    short version_minor;

    __forceinline void setup(long type, long size, long major, long minor)
    {
        chunk_type = type;
        chunk_size = size;
        version_major = (short)major;
        version_minor = (short)minor;
    }
};
#pragma pack(pop)

typedef char blf_header_size[(sizeof(long) != 4 || sizeof(s_blf_header) == 0x0c) ? 1 : -1];

#endif // NETWORKING_TOOLS_BLF_HEADER_TYPES_H
