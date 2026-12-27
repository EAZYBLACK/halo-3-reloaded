// networkinglibxbox/network_message_type_collection.obj: from the records 0x3eeb48 0x3eebb8 0x3eec58
// @compiler xdk6130
// @flags /TP /O2 /Oc
// @address 0x407850 ?encode_message@c_network_message_type_collection@@QBAXPAVc_bitstream@@W4e_network_message_type@@JPBX@Z
// @address 0x4078c0 ?decode_message@c_network_message_type_collection@@QBA_NPAVc_bitstream@@PAW4e_network_message_type@@PAJPAX@Z
// @address 0x407960 ?decode_message_header@c_network_message_type_collection@@QBA_NPAVc_bitstream@@PAW4e_network_message_type@@PAJ@Z
#include "cseries/cseries.h"
#include "cseries/crt_xdk.h"
#include "memory/bitstream.h"
#include "networking/messages/network_message_type_collection.h"
#include "math/real_math_types.h"


__forceinline void c_network_message_type_collection::encode_message_header(c_bitstream *packet, e_network_message_type message_type, long message_storage_size) const
{
    packet->write_integer("type", message_type, 8);
    packet->write_integer("size", message_storage_size, 16);
}
void c_network_message_type_collection::encode_message(c_bitstream *packet, e_network_message_type message_type, long message_storage_size, const void *message_storage) const
{
    const s_message_type *definition = &m_message_types[message_type];
    encode_message_header(packet, message_type, message_storage_size);
    if (!(definition->flags & 2))
        definition->encode_function(packet, message_storage_size, message_storage);
}
bool c_network_message_type_collection::decode_message(
    // match: 0x4078c0: __restrict reuses *size from r30 for memset/decode args (one lwz) instead of two lwz reloads + r28/r29 swap
    c_bitstream *packet, e_network_message_type *message_type, long *__restrict message_storage_size, void *message_storage) const
{
    bool result = false;
    if (decode_message_header(packet, message_type, message_storage_size))
    {
        const s_message_type *type_definition = &m_message_types[*message_type];
        result = true;
        if (!(type_definition->flags & 2))
        {
            memset(message_storage, 0, *message_storage_size);
            result = type_definition->decode_function(packet, *message_storage_size, message_storage);
        }
    }
    return result;
}
// match: 0x407960: __restrict delays the *size store past the error_occurred loads (lwz 8/18h, slwi) instead of right after the second read
bool c_network_message_type_collection::decode_message_header(c_bitstream *packet, e_network_message_type *message_type, long *__restrict message_storage_size) const
{
    bool result = false;
    *message_type = (e_network_message_type)packet->read_integer("type", 8);
    *message_storage_size = packet->read_integer("size", 16);
    if (!packet->error_occurred() && *message_type >= 0 && *message_type < k_network_message_type_count)
    {
        const s_message_type *definition = &m_message_types[*message_type];
        if (definition->initialized && *message_storage_size >= definition->message_size && *message_storage_size <= definition->message_size_maximum)
            result = !packet->error_occurred();
    }
    return result;
}
