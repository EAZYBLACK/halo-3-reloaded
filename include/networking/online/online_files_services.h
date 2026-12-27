#ifndef NETWORKING_ONLINE_ONLINE_FILES_SERVICES_H
#define NETWORKING_ONLINE_ONLINE_FILES_SERVICES_H

extern "C++" {
class c_content_catalogue;
struct c_minidump_secure_writer_helper;
struct s_file_reference;
enum e_game_content_type;

extern "C" void XeCryptBnQw_SwapDwQwLeBe(void *output, const void *input, long count);
extern "C" int XeCryptBnQwNeRsaPubCrypt(void *output, const void *input, const void *key);
extern "C" const char *get_current_language_suffix(bool);
template<long k_capacity> class c_static_string;
extern "C" void get_system_ip_addresses(
    c_static_string<16> *insecure_address_string, c_static_string<128> *secure_address);
extern "C" long content_catalogue_content_item_try_and_get_from_file_reference(const c_content_catalogue *catalogue, const s_file_reference *file);
extern "C" void user_interface_networking_notify_file_transfer_event(void *metadata, long alert_string);
extern "C" void wchar_string_to_utf8_string(const unsigned short *, unsigned char *, int, int);
extern "C" void content_catalogue_trim_whitespace(unsigned short *string);
extern "C" bool saved_game_files_create_saved_game_file_reference(long, e_game_content_type, const wchar_t *, const char *, s_file_reference *, long *);
extern "C" void content_catalogue_content_item_delete(c_content_catalogue *, long, bool);
extern "C" int XNetRandom(unsigned char *, unsigned int);
}

#endif // NETWORKING_ONLINE_ONLINE_FILES_SERVICES_H
