#ifndef TAG_FILES_FILES_H
#define TAG_FILES_FILES_H

#include "tag_files/file_flags.h"

// Functions defined in tu/blamlibxbox/files.cpp.

struct s_file_reference;

s_file_reference *file_reference_create_from_path(s_file_reference *reference, const char *path, bool is_directory);
s_file_reference *file_reference_set_name(s_file_reference *reference, const char *name);
char *file_reference_get_name(const s_file_reference *reference, unsigned long parts, char *out_name, long name_length);
bool file_create_parent_directories_if_not_present(const s_file_reference *reference);
extern "C" void autosave_queue_initialize(void);

extern "C" {
extern const char k_saved_game_autosave_directory[];
}

#endif // TAG_FILES_FILES_H
