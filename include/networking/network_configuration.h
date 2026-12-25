#ifndef NETWORKING_NETWORK_CONFIGURATION_H
#define NETWORKING_NETWORK_CONFIGURATION_H

// Functions defined in tu/networkinglibxbox/network_configuration.cpp.

struct s_network_configuration;
extern s_network_configuration g_network_configuration;

struct c_network_configuration_globals;
extern "C" c_network_configuration_globals g_network_configuration_globals;

void network_configuration_initialize_private(bool building_for_network_file_output);
extern "C" void network_configuration_update(void);

struct s_player_profile_summary;

extern "C" bool parse_xml_lobby_film_max_players(void *self, wchar_t *buffer, int buffer_length);
extern "C" bool parse_xml_lobby_forge_max_players(void *self, wchar_t *buffer, int buffer_length);
extern "C" bool parse_xml_lobby_coop_max_players(void *self, wchar_t *buffer, int buffer_length);
extern "C" int network_configuration_get_player_class(s_player_profile_summary *profile);

extern "C" long g_network_configuration_update_version;

#endif // NETWORKING_NETWORK_CONFIGURATION_H
