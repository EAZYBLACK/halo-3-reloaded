#ifndef NETWORKING_ONLINE_ONLINE_URL_NAME_GLOBALS_H
#define NETWORKING_ONLINE_ONLINE_URL_NAME_GLOBALS_H

struct s_online_url_name_globals
{
    char current_hopper_directory[0x40];
    char current_user_override_hopper_directory[64];
    // TU2 (12070): "0".."4" (c_static_string<4> printed "%d" by network_initialize); the /gameapi/ URLs and
    // upload headers send one of them as "title"
    char title_strings[5][4];
};
typedef char online_url_name_globals_size[(sizeof(s_online_url_name_globals) == 0x94) ? 1 : -1];

extern "C" {
extern s_online_url_name_globals g_online_url_name_globals;
}

// TU2 (12070): byte after g_user_interface_is_alpha (0x8e6935), set by user_interface_initialize_for_new_map
// from a global datasource; guessed name. Defined in tu/interfacelibxbox/user_interface.cpp.
extern "C++" {
extern bool g_user_interface_is_alternate_title;

// TU2 (12070): the "title" value of the /gameapi/ URLs: "1", or "2" when the alternate title flag is set
static inline const char *online_url_get_title_string(void)
{
    return g_user_interface_is_alternate_title ? g_online_url_name_globals.title_strings[2] : g_online_url_name_globals.title_strings[1];
}

// The start of the message-of-the-day file names, which the alternate title has its own of
static inline const char *get_blue_disk_prefix(void)
{
    return g_user_interface_is_alternate_title ? "blue_" : "";
}
}

#endif // NETWORKING_ONLINE_ONLINE_URL_NAME_GLOBALS_H
