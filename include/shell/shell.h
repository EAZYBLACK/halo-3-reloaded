#ifndef SHELL_SHELL_H
#define SHELL_SHELL_H

struct s_compatible_build {
    int build_number;
    const char *build_string;
};

struct shell_name_table {
    s_compatible_build entries[4];   // TU2 (12070): 4; TU0 (11855): 1
};

extern "C" {
extern shell_name_table k_compatible_builds;
}

#include "shell/shell_types.h"

extern "C" bool g_shell_application_paused;

#endif // SHELL_SHELL_H
