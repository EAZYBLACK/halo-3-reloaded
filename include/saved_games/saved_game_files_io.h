#ifndef SAVED_GAMES_SAVED_GAME_FILES_IO_H
#define SAVED_GAMES_SAVED_GAME_FILES_IO_H

class c_synchronized_long;
struct c_aligned_buffered_file_writer;

extern "C" long saved_game_files_update_metadata(long controller_index, long content_item_index, const wchar_t *name,
    const wchar_t *description, c_synchronized_long *completion, c_synchronized_long *done);
extern "C" bool aligned_buffered_file_writer_write(c_aligned_buffered_file_writer *writer, const void *data, long size);

#endif // SAVED_GAMES_SAVED_GAME_FILES_IO_H
