#ifndef TAG_FILES_FILE_FLAGS_H
#define TAG_FILES_FILE_FLAGS_H

// how a file may be used
enum
{
    _permission_read_bit = 0,
    _permission_write_bit,
    _permission_write_append_bit,
    _permission_write_allow_read_bit
};

// more choices for file_open, after the four permissions
enum
{
    _file_open_silent_bit = 4,
    _file_open_temporary_bit,
    _file_open_delete_on_close_bit,
    _file_open_random_access_bit,
    _file_open_sequential_scan_bit
};

// how a file opened in the background is read and written
enum
{
    _file_flag_no_buffering_bit = 0,
    _file_flag_random_access_bit,
    _file_flag_sequential_scan_bit,
    _file_flag_overlapped_bit,
    _file_flag_allow_writes_bit
};

// which parts of a file's name are wanted
enum
{
    _name_directory_bit = 0,
    _name_parent_directory_bit,
    _name_filename_bit,
    _name_extension_bit,

    _name_full_mask = (1 << _name_directory_bit) | (1 << _name_filename_bit) | (1 << _name_extension_bit)
};

#endif // TAG_FILES_FILE_FLAGS_H
