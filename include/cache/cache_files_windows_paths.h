#ifndef CACHE_CACHE_FILES_WINDOWS_PATHS_H
#define CACHE_CACHE_FILES_WINDOWS_PATHS_H

template<long k_maximum_count> class c_static_string;

extern "C" void canonicalize_map_path(const char *source, c_static_string<256> *out_destination);

extern "C" bool levels_path_is_dlc(const char *path);

#endif // CACHE_CACHE_FILES_WINDOWS_PATHS_H
