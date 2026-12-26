// networkinglibxbox/simulation_game_items.obj: from the records 0x433b18 0x433b28 0x433b30 0x433b38 0x433ba8 0x433d68 0x433df8 0x433fa0 0x433fc0 0x433fc8 0x434038 0x4340d0 0x434108 0x434118 0x4342c0 0x43a758 0x43ae28 0x709f38 0x70c808
// @flags /TP /O2 /Oc
#include <string.h>
#include <ppcintrinsics.h>
#include "tag_files/string_ids.h"
#include "networking/simulation/simulation_entity_definition.h"
#include "networking/simulation/simulation_entity_database.h"
#include "networking/simulation/simulation_view_telemetry.h"
#include "objects/object_types.h"
#include "objects/object_placement.h"
#include "objects/objects.h"
#include "cache/cache_files.h"
#include "items/equipment.h"
#include "simulation/game_interface/simulation_game_object_data_types.h"
#include "simulation/game_interface/simulation_game_object_entity_definition.h"
#include "simulation/game_interface/simulation_game_items.h"
#include "simulation/simulation_priority.h"
#include "memory/data_types.h"
#include "game/game_time_inline.h"
#include "cseries/cseries.h"
#include "animations/animation_manager.h"
#include "memory/tls_data_arrays.h"
#include "memory/bitstream.h"
#include "game/player_types.h"
#include "memory/tls_globals.h"
#include "items/item_types.h"
#include "objects/object_datum.h"
#include "objects/object_header_access.h"
#include "memory/datum_index_inlines.h"
#include "simulation/game_interface/simulation_game_object_creation_inline.h"
#include "simulation/simulation_game_entity_definitions.h"
#include "simulation/simulation_entity_types.h"
#include "motor/state_change_flag_bits_types.h"

// @address 0x49770 ??_7c_simulation_item_entity_definition@@6B@
// @address 0x720138 ??__Eg_simulation_item_entity_definition@@YAXXZ
// @address 0x722a78 ??__Fg_simulation_item_entity_definition@@YAXXZ
// @address 0x7dbf20 g_simulation_item_entity_definition
c_simulation_item_entity_definition g_simulation_item_entity_definition;

// @address 0x231fc8 ?write_value_internal@c_bitstream@@QAAXKJ@Z
// @address 0x231ee0 ?write_bit_internal@c_bitstream@@AAAX_N@Z
// @address 0x232190 ?read_bit_internal@c_bitstream@@AAA_NXZ
// @address 0x2322b0 ?read_value_internal@c_bitstream@@AAAKJ@Z
// @address 0x45d9d8 ?entity_is_active@c_simulation_view_telemetry_provider@@QBA_NJ@Z
// @address 0x44a8c8 ?entity_type_name@c_simulation_item_entity_definition@@UAAPBDXZ
// @address 0x44a958 ?build_baseline_state_data@c_simulation_item_entity_definition@@UAA_NJPBXJPAX@Z
// @address 0x44af00 ?update_minimum_required_bits@c_simulation_item_entity_definition@@UAAJPBUs_simulation_entity@@PBUs_entity_update_data@@@Z
// @address 0x44af98 ?entity_update_encode@c_simulation_item_entity_definition@@UAA_N_NKPAKJPBXPBUs_simulation_view_telemetry_data@@PAVc_bitstream@@J0@Z
// @address 0x44afd0 ?entity_update_decode@c_simulation_item_entity_definition@@UAA_N_NPAKJPAXPAVc_bitstream@@0@Z
// @address 0x44a9c8 ?handle_object_update@c_simulation_item_entity_definition@@UAAKJKJPAX@Z
// @address 0x45da60 ?make_room_for_update@c_entity_update_encode_helper@@QAA_NPAVc_bitstream@@JJJK@Z
// @address 0x45dad0 ?write_component_header@c_entity_update_encode_helper@@QAA_NJPBD@Z
// @address 0x45db58 ?finish_component@c_entity_update_encode_helper@@QAAXXZ
// @address 0x421c18 ?object_build_baseline_state_data@c_simulation_object_entity_definition@@KA_NPBUs_simulation_object_creation_data@@PAUs_simulation_object_state_data@@@Z
// @address 0x4233d0 ?object_creation_decode@c_simulation_object_entity_definition@@KA_NPAUs_simulation_object_creation_data@@PAVc_bitstream@@_N@Z
// @address 0x423628 ?object_update_encode@c_simulation_object_entity_definition@@KA_N_NKPAKPBUs_simulation_view_telemetry_data@@PBUs_simulation_object_state_data@@PAVc_bitstream@@J00@Z
// @address 0x423c70 ?object_update_decode@c_simulation_object_entity_definition@@KA_N_NPAKPAUs_simulation_object_state_data@@PAVc_bitstream@@0@Z
// @address 0x4234c0 ?object_calculate_update_requirements@c_simulation_object_entity_definition@@KAXPBUs_simulation_entity@@PBUs_entity_update_data@@PAJ@Z



const char *c_simulation_item_entity_definition::entity_type_name(void)
{
    return "item";
}

// 0x433b38
bool c_simulation_item_entity_definition::build_baseline_state_data(long creation_data_size, const void *creation_data, long baseline_state_data_size, void *baseline_state_data)
{
    bool result = false;
    s_simulation_item_state_data *state = (s_simulation_item_state_data *)baseline_state_data;
    memset(state, 0, sizeof(s_simulation_item_state_data));
    if (c_simulation_object_entity_definition::object_build_baseline_state_data(
            (const s_simulation_object_creation_data *)creation_data, (s_simulation_object_state_data *)state))
    {
        state->at_rest = false;
        state->equipment_deployed = false;
        state->equipment_activated = false;
        state->equipment_creator_absolute_player_index = -1;
        result = true;
    }
    return result;
}

bool c_simulation_object_entity_definition::object_entity_can_be_created(const s_simulation_entity *entity, const s_simulation_view_telemetry_data *telemetry)
{
    bool result = true;
    const s_simulation_object_state_data *state_data = (const s_simulation_object_state_data *)entity->state_data;
    long parent_entity_index = state_data->parent_entity_index;
    if (parent_entity_index != NONE)
    {
        c_simulation_view_telemetry_provider *provider = telemetry->provider;
        result = provider->entity_is_active(parent_entity_index);
    }
    return result;
}

long c_simulation_item_entity_definition::update_minimum_required_bits(const s_simulation_entity *entity, const s_entity_update_data *update_data)
{
    unsigned long update_mask = update_data->update_mask;
    long value;
    object_calculate_update_requirements(entity, update_data, &value);
    value += 4;
    if ((update_mask & FLAG(_simulation_item_update_at_rest_bit)) != 0 && value > 19)
        value = 19;
    if ((update_mask & FLAG(_simulation_item_equipment_deployed_bit)) != 0 && value > 19)
        value = 19;
    if ((update_mask & FLAG(_simulation_item_equipment_activated_bit)) != 0 && value > 19)
        value = 19;
    if ((update_mask & FLAG(_simulation_item_equipment_creator_bit)) != 0 && value > 23)
        value = 23;
    return value;
}


// 0x4340d0
bool c_simulation_item_entity_definition::entity_update_encode(bool initial_update, unsigned long update_mask,
    unsigned long *update_mask_written, long state_data_size, const void *state_data, const s_simulation_view_telemetry_data *telemetry_data,
    c_bitstream *packet, long must_leave_space_bits, bool encode_for_network)
{
    return this->item_update_encode(initial_update, update_mask, update_mask_written, telemetry_data,
        (const s_simulation_item_state_data *)state_data, packet, must_leave_space_bits, encode_for_network);
}

// 0x434108
bool c_simulation_item_entity_definition::entity_update_decode(
    bool initial_update, unsigned long *update_mask, long state_data_size, void *state_data, c_bitstream *packet, bool decode_for_network)
{
    return simulation_item_entity_definition_item_update_decode(this, initial_update, update_mask, state_data, packet, decode_for_network);
}

// @address 0x44aff0 ?item_update_encode@c_simulation_item_entity_definition@@IAA_N_NKPAKPBUs_simulation_view_telemetry_data@@PBUs_simulation_item_state_data@@PAVc_bitstream@@J0@Z
bool c_simulation_item_entity_definition::item_update_encode(bool initial_update, unsigned long update_mask, unsigned long *update_mask_written,
    const s_simulation_view_telemetry_data *telemetry_data, const s_simulation_item_state_data *item_state_data, c_bitstream *packet,
    long must_leave_space_bits, bool encode_for_network)
{
    bool result = false;
    const s_simulation_item_state_data *state = (const s_simulation_item_state_data *)item_state_data;
    if (c_simulation_object_entity_definition::object_update_encode(initial_update, update_mask & 0x3fff, update_mask_written, telemetry_data,
            (const s_simulation_object_state_data *)state, packet, must_leave_space_bits + 4,
            ensure_object_position_update_quantization_inside_bsp(), encode_for_network))
    {
        c_entity_update_encode_helper helper;
        if (helper.make_room_for_update(packet, must_leave_space_bits, 14, 4,
            update_mask & (FLAG(_simulation_item_update_at_rest_bit) | FLAG(_simulation_item_equipment_deployed_bit) |
            FLAG(_simulation_item_equipment_activated_bit) | FLAG(_simulation_item_equipment_creator_bit))))
        {
            if (helper.write_component_header(14, "at-rest-exists"))
                packet->write_bool("at-rest", state->at_rest);
            helper.finish_component();
            if (helper.write_component_header(15, "equipment-deployed-exists"))
                packet->write_bool("equipment-deployed", state->equipment_deployed);
            helper.finish_component();
            if (helper.write_component_header(16, "equipment-activated-exists"))
                packet->write_bool("equipment-activated", state->equipment_activated);
            helper.finish_component();
            if (helper.write_component_header(17, "equipment-creator-exists"))
                packet->write_integer("equipment-creator", state->equipment_creator_absolute_player_index + 1, 5);
            helper.finish_component();
            helper.finish_update(update_mask_written);
            result = true;
        }
    }
    return result;
}

// @address 0x44b198 simulation_item_entity_definition_item_update_decode
bool simulation_item_entity_definition_item_update_decode(c_simulation_item_entity_definition *entity_definition, bool initial_update,
    unsigned long *update_mask, void *item_state_data, c_bitstream *packet, bool decode_for_network)
{
    (void)entity_definition;
    s_simulation_item_state_data *state = (s_simulation_item_state_data *)item_state_data;
    bool valid = true;
    bool object_valid = c_simulation_object_entity_definition::object_update_decode(
        initial_update, update_mask, (s_simulation_object_state_data *)state, packet, decode_for_network);
    if (packet->read_bool("at-rest-exists"))
    {
        state->at_rest = packet->read_bool("at-rest");
        *update_mask |= FLAG(_simulation_item_update_at_rest_bit);
    }
    if (packet->read_bool("equipment-deployed-exists"))
    {
        state->equipment_deployed = packet->read_bool("equipment-deployed");
        *update_mask |= FLAG(_simulation_item_equipment_deployed_bit);
    }
    if (packet->read_bool("equipment-activated-exists"))
    {
        state->equipment_activated = packet->read_bool("equipment-activated");
        *update_mask |= FLAG(_simulation_item_equipment_activated_bit);
    }
    if (packet->read_bool("equipment-creator-exists"))
    {
        state->equipment_creator_absolute_player_index = packet->read_integer("equipment-creator", 5) - 1;
        *update_mask |= FLAG(_simulation_item_equipment_creator_bit);
        if (state->equipment_creator_absolute_player_index != -1
            && (state->equipment_creator_absolute_player_index < 0 || state->equipment_creator_absolute_player_index >= 16))
            valid = false;
    }
    bool decoded = valid && object_valid;
    bool result = decoded && !packet->overflowed();
    return result;
}

// 0x43a758
void c_simulation_object_entity_definition::object_entity_build_creation_data(long object_index, long creation_data_size, void *creation_data)
{
    s_simulation_object_creation_data *creation = (s_simulation_object_creation_data *)creation_data;
    memset(creation, 0, sizeof(s_simulation_object_creation_data));
    object_build_creation_data(object_index, creation);
}


// @address 0x44ae08 ?write_creation_description_to_string@c_simulation_item_entity_definition@@UAAXPBUs_simulation_entity@@PBUs_simulation_view_telemetry_data@@JPAD@Z
void c_simulation_item_entity_definition::write_creation_description_to_string(
    const s_simulation_entity *entity, const s_simulation_view_telemetry_data *telemetry_data, long buffer_length, char *buffer)
{
    float relevance;

    relevance = 0.0f;
    simulation_calculate_entity_creation_priority(entity, telemetry_data, &relevance);
    csnzprintf(buffer, buffer_length, "item creation: relevance=%5.3f", relevance);
}

unsigned long c_simulation_item_entity_definition::handle_object_update(long item_index, unsigned long update_mask, long state_data_size, void *state_data)
{
    object_datum *object;
    unsigned char at_rest;
    float active_fraction;
    long equipment_index;
    unsigned long result;
    unsigned char is_special;
    unsigned char is_active;
    unsigned char active;
    short inventory_index;
    object = object_get(item_index);
    result = c_simulation_object_entity_definition::object_handle_update(item_index, update_mask & 0x3fff, (s_simulation_object_state_data *)state_data);
    s_simulation_item_state_data *state = (s_simulation_item_state_data *)state_data;
    if ((update_mask & FLAG(_simulation_item_update_at_rest_bit)) != 0) {
        at_rest = (unsigned char)((object->physics_flags >> _object_at_rest_bit) & 1);
        if (at_rest != state->at_rest_byte) {
            result |= FLAG(_simulation_item_update_at_rest_bit);
            state->at_rest_byte = at_rest;
        }
    }
    if ((update_mask & FLAG(_simulation_item_equipment_deployed_bit)) != 0) {
        is_special = 0;
        if (((1 << object->object_type) & _object_mask_equipment) != 0) {
            if ((unsigned short)object_get(item_index)->animation.offset != 0xffff)
                is_special = ((c_animation_manager *)((char *)object + object->animation.offset))->get_state_name() - _string_id_global__deploy == 0;
        }
        if (is_special != state->equipment_deployed_byte) {
            result |= FLAG(_simulation_item_equipment_deployed_bit);
            state->equipment_deployed_byte = is_special;
        }
    }
    if ((update_mask & FLAG(_simulation_item_equipment_activated_bit)) != 0) {
        is_active = 0;
        if (((1 << object->object_type) & _object_mask_equipment) != 0) {
            active_fraction = equipment_active_fraction(item_index);
            active = active_fraction > 0.0f ? 1 : 0;
            is_active = active;
        }
        if (is_active != state->equipment_activated_byte) {
            result |= FLAG(_simulation_item_equipment_activated_bit);
            state->equipment_activated_byte = is_active;
        }
    }
    if ((update_mask & FLAG(_simulation_item_equipment_creator_bit)) != 0) {
        inventory_index = -1;
        if (((1 << object->object_type) & _object_mask_equipment) != 0) {
            equipment_index = ((equipment_datum *)object)->creator_damage_owner.damage_owner_player_index;
            if (equipment_index != -1)
                inventory_index = (short)equipment_index;
        }
        if (inventory_index != state->equipment_creator_absolute_player_index) {
            state->equipment_creator_absolute_player_index = inventory_index;
            return result | FLAG(_simulation_item_equipment_creator_bit);
        }
    }
    return result;
}

// @address 0x44ac58 ?apply_object_update@c_simulation_item_entity_definition@@UAAXJKJPBX@Z
void c_simulation_item_entity_definition::apply_object_update(long item_index, unsigned long update_mask, long state_data_size,
    const void *state_data)
{
    (void)state_data_size;
    object_datum *object;
    const s_simulation_item_state_data *state = static_cast<const s_simulation_item_state_data *>(state_data);
    if ((update_mask & 0x3fff) != 0)
        object_apply_update(item_index, update_mask & 0x3fff, static_cast<const s_simulation_object_state_data *>(state_data));
    if ((update_mask & FLAG(_simulation_item_update_at_rest_bit)) != 0)
        object_set_at_rest(item_index, state->at_rest);
    s_object_header *header = object_header_get(item_index);
    if (((1 << header->object_type) & _object_mask_equipment) != 0) {
        object = (object_datum *)header->datum;
        if ((update_mask & FLAG(_simulation_item_equipment_deployed_bit)) != 0 && state->equipment_deployed) {
            unsigned short manager_offset = (unsigned short)header->datum->animation.offset;
            if (manager_offset != 0xffff) {
                c_animation_manager *manager = (c_animation_manager *)((char *)object + (short)manager_offset);
                manager->set_goal(_string_id_global__current, _string_id_global__current, _string_id_global__current, _string_id_global__deploy, FLAG(_allow_default_state) | FLAG(_ignore_weapon), k_animation_playback_once_flags);
            }
        }
        if ((update_mask & FLAG(_simulation_item_equipment_activated_bit)) != 0 && state->equipment_activated)
            ((equipment_datum *)object)->last_use_time = game_time_get();
        if ((update_mask & FLAG(_simulation_item_equipment_creator_bit)) != 0) {
            long player_index = state->equipment_creator_absolute_player_index;
            s_damage_owner owner = k_damage_owner_unknown;
            if (player_index != -1) {
                s_data_array *players = tls_player_data();
                if (player_index >= 0 && player_index < players->count) {
                    player_datum *entry = (player_datum *)(players->data + players->size * player_index);
                    if (entry->identifier != 0) {
                    long team = entry->configuration.host.team_index;
                    memset(&owner, 0, sizeof(owner));
                    owner.damage_owner_team_index = (char)team;
                    owner.damage_owner_player_index = datum_absolute_index_to_index(tls_player_data(), player_index);
                    owner.damage_owner_object_index = entry->unit_index;
                    }
                }
            }
            ((equipment_datum *)object)->creator_damage_owner = owner;
        }
    }
}
// @address 0x44abc8 ?create_object@c_simulation_item_entity_definition@@UAAJJPBXPAKJ0@Z
long c_simulation_item_entity_definition::create_object(
    long creation_data_size, void const *creation_data, unsigned long *update_mask, long initial_state_data_size, void const *initial_state_data)
{
    (void)creation_data_size;
    (void)initial_state_data_size;
    const s_simulation_object_creation_data *creation = (const s_simulation_object_creation_data *)creation_data;
    long result = -1;
    object_placement_data placement;
    if (creation->object_definition_index != -1 && tag_try_and_get_unsafe(0x6974656d, creation->object_definition_index) != 0)
    {
        c_simulation_object_entity_definition::object_setup_placement_data((s_simulation_object_creation_data const *)creation_data,
            (s_simulation_object_state_data const *)initial_state_data, (unsigned long *)(update_mask), (object_placement_data *)&placement);
        result = this->object_create_object(
            (s_simulation_object_creation_data const *)creation_data, (s_simulation_object_state_data const *)initial_state_data,
            (unsigned long *)(update_mask), &placement);
    }
    return result;
}



// @address 0x476a90 ?entity_type@c_simulation_item_entity_definition@@UAA?AW4e_simulation_entity_type@@XZ
e_simulation_entity_type c_simulation_item_entity_definition::entity_type()
{
    return _simulation_entity_type_item;
}

// @address 0x44a8d8 ?state_data_size@c_simulation_item_entity_definition@@UAAJXZ
long c_simulation_item_entity_definition::state_data_size()
{
    return sizeof(s_simulation_item_state_data);
}

// @address 0x414ef8 ?creation_data_size@c_simulation_item_entity_definition@@UAAJXZ
long c_simulation_item_entity_definition::creation_data_size()
{
    return sizeof(s_simulation_object_creation_data);
}

// @address 0x451660 ?update_flag_count@c_simulation_item_entity_definition@@UAAJXZ
long c_simulation_item_entity_definition::update_flag_count()
{
    return 18;
}

// @address 0x55a910 ?entity_type_is_gameworld_object@c_simulation_item_entity_definition@@UAA_NXZ
bool c_simulation_item_entity_definition::entity_type_is_gameworld_object()
{
    return true;
}

// @address 0x44f048 ?entity_can_be_created@c_simulation_item_entity_definition@@UAA_NPBUs_simulation_entity@@PBUs_simulation_view_telemetry_data@@@Z
bool c_simulation_item_entity_definition::entity_can_be_created(const s_simulation_entity *entity,
    const s_simulation_view_telemetry_data *telemetry_data)
{
    return object_entity_can_be_created(entity, telemetry_data);
}

// @address 0x44ae00 ?creation_minimum_required_bits@c_simulation_item_entity_definition@@UAAJPBUs_simulation_entity@@PBUs_simulation_view_telemetry_data@@@Z
long c_simulation_item_entity_definition::creation_minimum_required_bits(const s_simulation_entity *entity,
    const s_simulation_view_telemetry_data *telemetry_data)
{
    return 110;
}

// @address 0x44ae78 ?entity_creation_encode@c_simulation_item_entity_definition@@UAAXJPBXPBUs_simulation_view_telemetry_data@@PAVc_bitstream@@_N@Z
void c_simulation_item_entity_definition::entity_creation_encode(long creation_data_size, const void *creation_data,
    const s_simulation_view_telemetry_data *telemetry_data, c_bitstream *packet, bool encode_for_network)
{
    object_creation_encode((const s_simulation_object_creation_data *)creation_data, packet, encode_for_network);
}

// @address 0x44ae88 ?entity_creation_decode@c_simulation_item_entity_definition@@UAA_NJPAXPAVc_bitstream@@_N@Z
bool c_simulation_item_entity_definition::entity_creation_decode(long creation_data_size, void *creation_data, c_bitstream *packet,
    bool decode_for_network)
{
    return object_entity_creation_decode(creation_data_size, creation_data, packet, decode_for_network);
}

// @address 0x44afe0 ?entity_state_lossy_compare@c_simulation_item_entity_definition@@UAA_NPAX0J@Z
bool c_simulation_item_entity_definition::entity_state_lossy_compare(void *state_data_a, void *state_data_b, long state_data_size)
{
    return object_state_compare((s_simulation_object_state_data *)state_data_a, (s_simulation_object_state_data *)state_data_b);
}

// @address 0x55a910 ?entity_creation_lossy_compare@c_simulation_item_entity_definition@@UAA_NPAX0J@Z
bool c_simulation_item_entity_definition::entity_creation_lossy_compare(void *creation_data_a, void *creation_data_b, long creation_data_size)
{
    return true;
}

// @address 0x44f1a8 ?rotate_entity_indices@c_simulation_item_entity_definition@@UAAXPBUs_simulation_entity@@@Z
void c_simulation_item_entity_definition::rotate_entity_indices(const s_simulation_entity *entity)
{
    object_entity_rotate_indices(entity);
}

// @address 0x233de8 ?prepare_creation_data_for_gameworld@c_simulation_item_entity_definition@@UAAXJPAX@Z
void c_simulation_item_entity_definition::prepare_creation_data_for_gameworld(long creation_data_size, void *creation_data)
{
}

// @address 0x44ab88 ?prepare_state_data_for_gameworld@c_simulation_item_entity_definition@@UAAXKJPAX@Z
void c_simulation_item_entity_definition::prepare_state_data_for_gameworld(unsigned long update_mask, long state_data_size, void *state_data)
{
    object_entity_prepare_state_data(update_mask, state_data_size, state_data);
}

// @address 0x44a8f0 ?build_object_creation_data@c_simulation_item_entity_definition@@UAAXJJPAX@Z
void c_simulation_item_entity_definition::build_object_creation_data(long item_index, long creation_data_size, void *creation_data)
{
    object_entity_build_creation_data(item_index, creation_data_size, creation_data);
}

// @address 0x55a910 ?object_required_to_join_game@c_simulation_item_entity_definition@@UAA_NJ@Z
bool c_simulation_item_entity_definition::object_required_to_join_game(long item_index)
{
    return true;
}

// @address 0x1c3400 ?handle_delete_object@c_simulation_item_entity_definition@@UAA_NJ@Z
bool c_simulation_item_entity_definition::handle_delete_object(long item_index)
{
    return false;
}

// @address 0x55a910 ?promote_object_to_authority@c_simulation_item_entity_definition@@UAA_NJ@Z
bool c_simulation_item_entity_definition::promote_object_to_authority(long item_index)
{
    return true;
}

// @address 0x55a910 ?ensure_object_position_update_quantization_inside_bsp@c_simulation_item_entity_definition@@UAA_NXZ
bool c_simulation_item_entity_definition::ensure_object_position_update_quantization_inside_bsp()
{
    return true;
}
