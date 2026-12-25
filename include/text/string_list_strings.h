#ifndef TEXT_STRING_LIST_STRINGS_H
#define TEXT_STRING_LIST_STRINGS_H

template<long k_capacity> class c_static_wchar_string;
extern "C" void string_list_get_interface_string(long tag_index, long string, c_static_wchar_string<1024> *buffer);
extern "C" bool string_list_get_normal_string(long tag_index, long string, c_static_wchar_string<256> *buffer);

#endif // TEXT_STRING_LIST_STRINGS_H
