// blamlibxbox/files.obj: from the records 0x1aec40 0x1aecc0 0x1aed20 0x1aee60 0x228248
// @flags /TP /O2 /Oc
// @address 0x1bec20 ?file_reference_create_from_path@@YAPAUs_file_reference@@PAU1@PBD_N@Z
// @address 0x1beca0 ?file_reference_set_name@@YAPAUs_file_reference@@PAU1@PBD@Z
// @address 0x1bed00 ?file_reference_get_name@@YAPADPBUs_file_reference@@KPADJ@Z
// @address 0x1bee40 ?file_create_parent_directories_if_not_present@@YA_NPBUs_file_reference@@@Z
// @address 0x238df8 autosave_queue_initialize
#include <string.h>
#include "tag_files/files.h"
#include "tag_files/files_windows.h"

// @address 0x5a4760 memset

#include "tag_files/file_reference.h"
#include "interface/gui_pregame_selection_transfer_storage.h"
#include "cseries/cseries.h"

extern "C" {
char g_pregame_selection_file_transfer_storage[800];
}

// @address 0x3ecb4 k_saved_game_autosave_directory
// @rdata 0x8203ecb4..0x8203ecc8
extern "C" {
const char k_saved_game_autosave_directory[20] = "cache1:\\autosave";
}
// @rdata-end

s_file_reference *file_reference_create_from_path(s_file_reference *reference, const char *path, bool is_directory)
{
    memset(reference, 0, sizeof(*reference));
    reference->signature = 0x66696c6f;
    reference->location = -1;
    reference->handle = (void *)-1;
    if (is_directory) {
        file_path_add_name(reference->path, 0x100, path);
        return reference;
    }
    file_reference_set_name(reference, path);
    return reference;
}

s_file_reference *file_reference_set_name(s_file_reference *reference, const char *name)
{
    unsigned short *flags = &reference->flags;
    if ((*flags & 1) != 0) {
        file_path_remove_name(reference->path);
    }
    file_path_add_name(reference->path, 0x100, name);
    *flags |= 1;
    return reference;
}

char *file_reference_get_name(const s_file_reference *reference, unsigned long parts, char *out_name, long name_length)
{
    struct { char *root; char *drive; char *extension; char *directory; } p;
    char path[256] = {0};
    file_location_get_full_path(reference->location, reference->path, path, 256);
    file_path_split(path, &p.drive, &p.directory, &p.root, &p.extension, reference->flags & FLAG(_has_filename_bit));
    out_name[0] = 0;
    if (parts & FLAG(_name_directory_bit))
        file_path_add_name(out_name, 256, p.drive);
    if (parts & FLAG(_name_parent_directory_bit))
        file_path_add_name(out_name, 256, p.directory);
    if (parts & FLAG(_name_filename_bit))
        file_path_add_name(out_name, 256, p.root);
    if ((parts & FLAG(_name_extension_bit)) && *p.extension) {
        int length = strlen(out_name);
        char *extension = p.extension;
        char *end = out_name + length;
        if (end != out_name) {
            *end++ = '.';
            *end = 0;
            length++;
        }
        int remaining = 256 - length;
        strncpy(end, extension, remaining);
        end[remaining - 1] = 0;
    }
    return out_name;
}

bool file_create_parent_directories_if_not_present(const s_file_reference *reference)
{
    char directory_path[256];
    char full_path[256];
    s_file_reference directory_reference;
    bool success = true;
    file_reference_get_name(reference, FLAG(_name_directory_bit), full_path, sizeof(full_path));
    char *component_start = full_path;
    for (;;)
    {
        bool is_network_root = false;
        char *component_end = component_start;
        while (*component_end == '\\')
            ++component_end;
        if (component_end == component_start + 2
            && component_end[-2] == '\\' && component_end[-1] == '\\')
            is_network_root = true;
        while (*component_end && *component_end != '\\')
            ++component_end;
        while (*component_end == '\\')
            ++component_end;
        if (component_end == component_start)
            break;
        component_start = component_end;
        if (is_network_root)
            continue;
        int directory_length = component_end - full_path;
        unsigned int copy_length = directory_length + 1;
        strncpy(directory_path, full_path, copy_length);
        directory_path[copy_length - 1] = 0;
        if (directory_path[directory_length - 1] != '\\')
        {
            directory_path[directory_length] = '\\';
            directory_path[directory_length + 1] = 0;
        }
        file_reference_create_from_path(&directory_reference, directory_path, true);
        if (!file_exists(&directory_reference))
        {
            success = file_create(&directory_reference);
            if (!success)
                break;
        }
    }
    return success;
}

// 0x228248
void autosave_queue_initialize(void)
{
    s_file_reference reference;

    file_create_parent_directories_if_not_present(file_reference_create_from_path(&reference, k_saved_game_autosave_directory, true));
    g_pregame_selection_file_transfer_storage[0] = false;
}

