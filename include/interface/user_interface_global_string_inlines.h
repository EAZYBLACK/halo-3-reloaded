#ifndef INTERFACE_USER_INTERFACE_GLOBAL_STRING_INLINES_H
#define INTERFACE_USER_INTERFACE_GLOBAL_STRING_INLINES_H

#include "interface/user_interface.h"
#include "interface/user_interface_shared_globals.h"

#if !defined(_XBOX) || defined(__clang__)
extern "C" bool string_list_get_interface_string(int controller, int string, wchar_t *buffer);
#else
// Xbox codegen uses the full result register.
extern "C" int string_list_get_interface_string(int controller, int id, wchar_t *buffer);
#endif

static __forceinline int user_interface_global_string_get_unchecked(int id, wchar_t *buffer)
{
    int result = 0;
    const s_user_interface_shared_globals *shared;
    buffer[0] = 0;
    shared = ::user_interface_shared_tag_globals_try_and_get();
    if (shared && shared->ui_string_list.index != -1)
        result = string_list_get_interface_string(shared->ui_string_list.index, id, buffer);
    return result;
}

#endif // INTERFACE_USER_INTERFACE_GLOBAL_STRING_INLINES_H
