// networkinglibxbox/network_session_parameters_film.obj: from the records 0x4446e0 0x4448a8
// @compiler xdk6130
// @flags /TP /O2 /Oc
// @address 0x231518 ?read_string_wchar@c_bitstream@@QAAXPBDPAGJ@Z
// @address 0x231fc8 ?write_value_internal@c_bitstream@@QAAXKJ@Z
#include "memory/bitstream.h"
#include "networking/session/network_session_parameters_film.h"

struct s_session_parameters_film_record
{
    long category;
    long campaign_id;
    long map_id;
    long difficulty;
    char film_path[256];
    char table[0x100];
    long controller_index;
    long length_seconds;
};

#include "memory/bitstream_wide_strings.h"

// @address 0x45b688 saved_film_decode_function
extern "C" bool saved_film_decode_function(c_bitstream *packet, s_session_parameters_film_record *record)
{
    record->category = packet->read_integer("category", 4);
    record->campaign_id = packet->read_integer("campaign-id", 32);
    record->map_id = packet->read_integer("map-id", 32);
    record->difficulty = packet->read_integer("difficulty", 2);
    packet->read_string("film-path", record->film_path, 256);
    packet->read_string_wchar("film-name", (unsigned short *)record->table, 128);
    record->controller_index = packet->read_integer("controller-index", 3) - 1;
    record->length_seconds = packet->read_integer("length-seconds", 32);
    bool success = true;
    success = success && !packet->error_occurred();
    return success;
}

// @address 0x45b4c0 saved_film_encode
extern "C" void saved_film_encode(c_bitstream *packet, const s_session_parameters_film_record *record)
{
    packet->write_integer("category", record->category, 4);
    packet->write_integer("campaign-id", record->campaign_id, 32);
    packet->write_integer("map-id", record->map_id, 32);
    packet->write_integer("difficulty", record->difficulty, 2);
    packet->write_string("film-path", record->film_path, 256);
    packet->write_string_wchar("film-name", (const unsigned short *)record->table, 128);
    packet->write_integer("controller-index", record->controller_index + 1, 3);
    packet->write_integer("length-seconds", record->length_seconds, 32);
}
