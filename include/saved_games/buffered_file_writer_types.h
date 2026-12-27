#ifndef SAVED_GAMES_BUFFERED_FILE_WRITER_TYPES_H
#define SAVED_GAMES_BUFFERED_FILE_WRITER_TYPES_H

struct s_file_reference;

struct c_aligned_buffered_file_writer {
    s_file_reference *m_file;
    char *m_write_buffer;
    long m_write_buffer_size;
    long m_write_buffer_count;
};

#endif // SAVED_GAMES_BUFFERED_FILE_WRITER_TYPES_H
