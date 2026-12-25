#ifndef NETWORKING_SESSION_NETWORK_SESSION_PARAMETERS_FILM_H
#define NETWORKING_SESSION_NETWORK_SESSION_PARAMETERS_FILM_H

// Functions defined in tu/networkinglibxbox/network_session_parameters_film.cpp.

class c_bitstream;
struct s_saved_film_description;

extern "C" bool saved_film_decode_function(c_bitstream *packet, s_saved_film_description *record);
extern "C" void saved_film_encode_function(c_bitstream *packet, const s_saved_film_description *record);

#endif // NETWORKING_SESSION_NETWORK_SESSION_PARAMETERS_FILM_H
