#include "items/weapon_part_index_types.h"
#include "game/game_simulation_types.h"
#include "simulation/game_interface/simulation_game_units_melee_types.h"
#if !defined(_XBOX) || defined(__clang__)
#include "networking/simulation_campaign_state.h"
#include "networking/campaign_gameplay.h"
#endif
#include "models/model_types.h"
#include "objects/object_definitions.h"
// networkinglibxbox/simulation_game_units.obj: from the records 0x42d380 0x42d550 0x42d568 0x42e600 0x42e608 0x42e618 0x42e628 0x42e630 0x42e640 0x42e650 0x42e658 0x42e668 0x42e678 0x42e680 0x42e690 0x42e6e0 0x42e6e8 0x42e6f8 0x42e748 0x42e750 0x42e760 0x42e778 0x42e788 0x42e798 0x42e7a0 0x42e7b0 0x42e7c0 0x42e7c8 0x42e7d8 0x42e7e8 0x42e7f0 0x42e800 0x42e810 0x42e818 0x42e828 0x42e860 0x42e868 0x42e878 0x42e888 0x42e890 0x42e8a0 0x42e8a8 0x42e8b8 0x42e8c8 0x42e8d8 0x42e908 0x42ea58 0x42eb88 0x42f238 0x42f2a8 0x42f440 0x42fad0 0x42fbe0 0x42fc68 0x42fc70 0x42fce0 0x42fd70 0x42fe78 0x42fee8 0x430040 0x430738 0x430fd0 0x4311b0 0x4311b8 0x4311c8 0x431228 0x4313d0 0x431430 0x431470 0x4314d0 0x431590 0x4315f0 0x431608 0x431648 0x431838 0x431868 0x4318c8 0x431950 0x431a30 0x431c10 0x431c18 0x431c48 0x431ca8 0x431de8 0x431fb0 0x431ff0 0x4322d0 0x4322d8 0x432338 0x4324e0 0x432678 0x432b28 0x432b88 0x432bd8 0x432c80 0x432f30 0x432f38 0x432f40 0x432fa0 0x433018 0x433090 0x433120 0x433180 0x4332a8 0x433308 0x433320 0x433360 0x433400 0x433420 0x433480 0x4334f8 0x4335a0 0x433880 0x4338e0 0x4338f8 0x433940 0x433a08 0x433a68 0x709f28 0x70c7f0
// @flags /TP /O2 /Oc
// @address 0x2c5618 ?compare_unit_vectors@c_bitstream@@SA_NPBTreal_vector3d@@0@Z
#include "simulation/simulation_queue_event_types.h"
#include "simulation/game_interface/simulation_game_units.h"
#include "simulation/game_interface/simulation_game_map_variant.h"
#include "simulation/simulation_game_entity_definitions.h"
#include "simulation/simulation_entity_types.h"
#include "networking/replication/replication_entity.h"
#include "networking/simulation/simulation_entity_definition.h"
#include "tag_files/tag_index.h"
#include "networking/simulation/simulation_entity_database.h"
#include "networking/simulation/simulation_view_telemetry.h"
#include "memory/data_types.h"
#include "memory/datum_index_inlines.h"
#include "memory/data.h"
#include "memory/datum_index.h"
#include "memory/tls_globals.h"
#include "math/real_math_types.h"
#include "game/game_time_types.h"
#include "game/game_time_inline.h"
#include "objects/object_types.h"
#include "game/player_types.h"
#include "cseries/cseries_wrapped.h"
#include "cseries/bit_operations.h"
#include "objects/object_datum.h"
#include "units/motor_enums.h"
#include "units/vehicle_types.h"
#include "units/unit_seat.h"
#include "units/unit_control.h"
#include "units/unit_types.h"
#include "objects/object_placement.h"
#include "ai/actors.h"
#include "motor/action_system.h"
#include "objects/objects.h"
#include "sound/game_sound.h"
#include "units/units.h"
#include "units/unit_inventory_inline.h"
#include "ai/squads.h"
#include "cache/cache_files.h"
#include "game/aim_assist.h"
#include "motor/motor_system.h"
#include "objects/damage_owner.h"
#include "objects/model_customization.h"
#include "simulation/game_interface/simulation_game_entities.h"
#include "simulation/game_interface/simulation_game_internal.h"
#include "simulation/game_interface/simulation_game_objects.h"
#include "simulation/simulation_encoding.h"
#include "simulation/simulation_gamestate_entities.h"
#include "game/player_control.h"
#include "interface/chud/chud.h"
#include "items/equipment.h"
#include "items/projectiles.h"
#include "items/weapons.h"
#include "game/game_engine_teleporters.h"
#include "memory/bitstream.h"
#include "game/players.h"
#include "game/player_access.h"
#include "simulation/simulation_priority.h"
#include "units/vehicles.h"
#include "motor/motor_animation.h"
#include "game/player_types.h"
#include "game/player_types.h"
#include "units/unit_seat.h"
#include "units/action_request.h"
#include "game/materials_definitions.h"
#include "networking/player_configuration_encoding_types.h"
#include "scenario/scenario.h"
#include "units/unit_definitions.h"
#include "math/real_math_functions.h"
#include "math/real_math.h"
#include "math/real_math_globals.h"
#include "physics/breakable_surfaces.h"
#include "game/game_engine_util.h"
#include "tag_files/tag_groups.h"
#include "simulation/game_interface/simulation_game_object_data_types.h"
#include "networking/network_game_definitions.h"
#include "interface/chud/chud_message_context_types.h"
#include "cseries/cseries.h"
#include "networking/replication/replication_event.h"
#include <stdlib.h>
#include <string.h>
#include <ppcintrinsics.h>
#include "objects/object_header.h"
#include "models/model_variant_types.h"
#include "motor/mover_action_state.h"
#include "game/materials.h"
#include "game/game_globals.h"
#include "game/game_globals_storage.h"
#include "game/material_constants.h"
#include "render/render_objects_globals.h"
#include "effects/effect_creation.h"
#include "units/vehicle_type_alien_fighter.h"
#include "units/vehicle_datum.h"
#include "game/player_iterator.h"
#include "items/weapon_definitions.h"
#include "game/player_mapping_types.h"
#include "interface/chud/chud_messaging.h"
#include <math.h>
#include "ai/actor_datum.h"
#include "ai/weapon_datum_types.h"
#include "game/game_types.h"
#include "units/unit_facing.h"
#include "units/unit_seat_flags.h"
#include "effects/effect_deterministic_types.h"
#include "simulation/game_interface/simulation_game_action.h"
union real_point3d;
class c_bitstream;
union real_rectangle3d;

// @address 0x4482c8 ?event_payload_decode@c_simulation_unit_board_vehicle_event_definition@@UAA_NJPAXPAVc_bitstream@@_N@Z
// @address 0x4484f8 ?minimum_required_bits@c_simulation_unit_throw_initiate_event_definition@@UAAJPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@@Z
// @address 0x448528 ?write_description_to_string@c_simulation_unit_throw_initiate_event_definition@@UAAXPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@MJPAD@Z
// @address 0x448588 ?event_payload_encode@c_simulation_unit_throw_initiate_event_definition@@UAAXJPBXPAVc_bitstream@@_N@Z
// @address 0x448610 ?event_payload_decode@c_simulation_unit_throw_initiate_event_definition@@UAA_NJPAXPAVc_bitstream@@_N@Z
// @address 0x4488d0 ?minimum_required_bits@c_simulation_unit_throw_release_event_definition@@UAAJPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@@Z
// @address 0x448900 ?write_description_to_string@c_simulation_unit_throw_release_event_definition@@UAAXPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@MJPAD@Z
// @address 0x449938 ?event_payload_encode@c_simulation_unit_melee_initiate_event_definition@@UAAXJPBXPAVc_bitstream@@_N@Z
// @address 0x449988 ?event_payload_decode@c_simulation_unit_melee_initiate_event_definition@@UAA_NJPAXPAVc_bitstream@@_N@Z
// @address 0x55a910 ?event_can_be_transmitted@c_simulation_unit_melee_initiate_event_definition@@UAA_NPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@@Z
// @address 0x55a910 ?can_add_to_recent_list@c_game_engine_base_variant@@UBA_NXZ
// @address 0x55a910 ?can_clear_change_request_desired@c_network_session_parameter_base@@MAA_NXZ
// @address 0x55a910 ?can_set_peer_no_longer_requires_update@c_network_session_parameter_base@@MAA_NJ@Z
// @address 0x55a910 ?parameter_data_ready_for_consumption@c_network_session_parameter_base@@MBA_NXZ
// @address 0x445360 ?event_type_name@c_simulation_unit_throw_initiate_event_definition@@UAAPBDXZ
// @address 0x4454d0 ?event_type_name@c_simulation_unit_melee_clang_event_definition@@UAAPBDXZ
// @address 0x4454c0 ?gather_requirements_data@c_simulation_unit_melee_clang_event_definition@@UAA?AUs_simulation_event_requirements@@PBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@@Z
// @address 0x4959c ??_7c_simulation_unit_melee_clang_event_definition@@6B@
// @address 0x496b4 ??_7c_simulation_unit_equipment_pickup_event_definition@@6B@



class c_bitstream;
struct s_simulation_unit_weapon_state_data {
    long weapon_definition_index;
    short multiplayer_weapon_identifier;
    short simulation_weapon_identifier;
    short rounds_loaded;
    short rounds_inventory;
    float age;
};
struct s_simulation_unit_state_data : s_simulation_object_state_data {
    short controlling_player_absolute_index;
    short controlling_simulation_actor_index;
    short controlling_simulation_actor_squad_index;
    short controlling_simulation_actor_fire_team_index;
    short controlling_simulation_actor_starting_location_index;
    long parent_vehicle_entity_index;
    short parent_seat_index;
    real_vector3d desired_aiming_vector;
    s_unit_weapon_set desired_weapon_set;
    s_simulation_unit_weapon_state_data weapons[4];
    unsigned char grenade_counts[4];
    bool active_camouflage_active;
    float active_camouflage_maximum;
    float active_camouflage;
    float active_camouflage_regrowth_rate;
    long parent_vehicle_gamestate_index;
    long equipment_definition_index;
    long equipment_pickup_time;
    signed char map_editor_helper_flags;
    bool tracked_target;
    bool locked_target;
    unsigned char control_context_identifier;
};
typedef char simulation_unit_state_size[(sizeof(s_simulation_unit_state_data) == 0x128) ? 1 : -1];
typedef char simulation_unit_state_weapons_offset[(offsetof(s_simulation_unit_state_data, weapons) == 0xc4) ? 1 : -1];
typedef char simulation_unit_state_grenades_offset[(offsetof(s_simulation_unit_state_data, grenade_counts) == 0x104) ? 1 : -1];

#include "simulation/game_interface/simulation_game_object_entity_definition.h"
#include "simulation/game_interface/simulation_game_object_creation_inline.h"
struct s_simulation_unit_exit_vehicle_event_data {
    long parent_seat_index;
    bool detach_on_exit;
};

struct s_simulation_unit_throw_initiate_event_data {
    short throw_type;
    long grenade_definition_index;
};
struct s_simulation_unit_melee_initiate_event_data {
    short player_melee_type;
    short melee_prediction_type;
};
struct s_simulation_unit_board_vehicle_event_data {
    long boarding_seat_index;
};
struct s_simulation_unit_enter_vehicle_event_data {
    long parent_seat_index;
};
struct s_simulation_vehicle_trick_event_data {
    long vehicle_trick_type;
};
struct s_simulation_unit_pickup_event_data {
    unsigned short pickup_type;
    long definition_index;
    short count;
};
struct s_simulation_unit_throw_release_event_data {
    short throw_type;
    long grenade_type;
    real_point3d aiming_origin;
    real_vector3d aiming_vector;
    bool target_valid;
    long target_gamestate_index;
    long target_entity_index;
    long target_model_index;
    real_vector3d target_lead_vector;
};
struct s_simulation_unit_equipment_use_event_data {
    long equipment_definition_index;
};
struct s_simulation_unit_creation_data : s_simulation_object_creation_data {
    s_player_appearance player_appearance;
    long variant_name;
    long team_index;
};
struct s_simulation_unit_creation_state : s_simulation_object_state_data {
    short player_absolute_index;
};
// @address 0x423c70 ?object_update_decode@c_simulation_object_entity_definition@@KA_N_NPAKPAUs_simulation_object_state_data@@PAVc_bitstream@@0@Z
// @address 0x424340 ?object_state_compare@c_simulation_object_entity_definition@@KA_NPAUs_simulation_object_state_data@@0@Z
// @address 0x445338 ?event_type@c_simulation_unit_enter_vehicle_event_definition@@UAA?AW4e_simulation_event_type@@XZ
// @address 0x445340 ?event_type_name@c_simulation_unit_enter_vehicle_event_definition@@UAAPBDXZ
// @address 0x415240 ?payload_size@c_simulation_unit_enter_vehicle_event_definition@@UAAJXZ
// @address 0x445360 ?event_type_name@c_simulation_unit_exit_vehicle_event_definition@@UAAPBDXZ
// @address 0x415190 ?payload_size@c_simulation_unit_exit_vehicle_event_definition@@UAAJXZ
// @address 0x445380 ?event_type_name@c_simulation_unit_board_vehicle_event_definition@@UAAPBDXZ
// @address 0x415240 ?payload_size@c_simulation_unit_board_vehicle_event_definition@@UAAJXZ
// @address 0x445400 ?event_type@c_simulation_unit_throw_release_event_definition@@UAA?AW4e_simulation_event_type@@XZ
// @address 0x414ef8 ?event_type@c_simulation_unit_melee_initiate_event_definition@@UAA?AW4e_simulation_event_type@@XZ
// @address 0x445488 ?event_type_name@c_simulation_unit_melee_initiate_event_definition@@UAAPBDXZ
// @address 0x4454b0 ?event_type_name@c_simulation_unit_melee_damage_event_definition@@UAAPBDXZ
// @address 0x4454a8 ?event_type@c_simulation_unit_melee_clang_event_definition@@UAA?AW4e_simulation_event_type@@XZ
// @address 0x1d10e0 ?event_type@c_simulation_vehicle_flip_event_definition@@UAA?AW4e_simulation_event_type@@XZ
// @address 0x4454f0 ?event_type_name@c_simulation_vehicle_flip_event_definition@@UAAPBDXZ
// @address 0x451648 ?event_type@c_simulation_vehicle_trick_event_definition@@UAA?AW4e_simulation_event_type@@XZ
// @address 0x4454d0 ?event_type_name@c_simulation_vehicle_trick_event_definition@@UAAPBDXZ
// @address 0x43fd28 ?event_type@c_simulation_unit_pickup_event_definition@@UAA?AW4e_simulation_event_type@@XZ
// @address 0x445558 ?event_type_name@c_simulation_unit_pickup_event_definition@@UAAPBDXZ
// @address 0x440528 ?event_type@c_simulation_unit_equipment_use_event_definition@@UAA?AW4e_simulation_event_type@@XZ
// @address 0x445590 ?event_type_name@c_simulation_unit_equipment_use_event_definition@@UAAPBDXZ
// @address 0x4480f0 ?event_payload_encode@c_simulation_unit_exit_vehicle_event_definition@@UAAXJPBXPAVc_bitstream@@_N@Z
// @address 0x4482b0 ?event_payload_encode@c_simulation_unit_board_vehicle_event_definition@@UAAXJPBXPAVc_bitstream@@_N@Z
// @address 0x448f88 ?payload_size@c_simulation_unit_throw_release_event_definition@@UAAJXZ
// @address 0x448f88 ?payload_size@c_simulation_unit_melee_damage_event_definition@@UAAJXZ
// @address 0x449f30 ?apply_game_event@c_simulation_vehicle_flip_event_definition@@UAA_NJPBJJPBX@Z
// @address 0x44a0b8 ?event_payload_encode@c_simulation_vehicle_trick_event_definition@@UAAXJPBXPAVc_bitstream@@_N@Z
// @address 0x44a0d0 ?event_payload_decode@c_simulation_vehicle_trick_event_definition@@UAA_NJPAXPAVc_bitstream@@_N@Z
// @address 0x44a1b0 ?minimum_required_bits@c_simulation_unit_pickup_event_definition@@UAAJPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@@Z
// @address 0x44a230 ?event_payload_encode@c_simulation_unit_pickup_event_definition@@UAAXJPBXPAVc_bitstream@@_N@Z


class c_bitstream;
class c_replication_outgoing_event;

namespace {
static __forceinline long player_appearance_required_bits() { return 60; }
}


struct cache_file_tag_instance;
// @address 0xfdec0 ?action_submit@@YA_NJPBUaction_request@@@Z
struct action_request;

// @address 0x444288 ?entity_creation_encode@c_simulation_map_variant_entity_definition@@UAAXJPBXPBUs_simulation_view_telemetry_data@@PAVc_bitstream@@_N@Z
void c_simulation_map_variant_entity_definition::entity_creation_encode(long creation_data_size, const void *creation_data,
    const s_simulation_view_telemetry_data *telemetry_data, c_bitstream *packet, bool encode_for_network)
{
    packet->write_integer("integer", *static_cast<const long *>(creation_data), 32);
}

// @address 0x4442a0 ?entity_creation_decode@c_simulation_map_variant_entity_definition@@UAA_NJPAXPAVc_bitstream@@_N@Z
bool c_simulation_map_variant_entity_definition::entity_creation_decode(long creation_data_size, void *creation_data,
    c_bitstream *packet, bool decode_for_network)
{
    *static_cast<long *>(creation_data) = packet->read_integer("integer", 32);
    return true;
}

// 0x42e600
e_simulation_event_type c_simulation_unit_enter_vehicle_event_definition::event_type()
{
    return _simulation_event_type_unit_enter_vehicle;
}

// 0x42e608
const char *c_simulation_unit_enter_vehicle_event_definition::event_type_name()
{
    return "unit_enter_vehicle";
}

// 0x42d380
bool c_simulation_unit_melee_initiate_event_definition::event_can_be_transmitted(
    const c_replication_outgoing_event *event, const s_simulation_view_telemetry_data *telemetry_data)
{
    return true;
}

// 0x42e680
const char *c_simulation_unit_throw_initiate_event_definition::event_type_name()
{
    return "unit_throw_initiate";
}

long c_simulation_unit_enter_vehicle_event_definition::payload_size()
{
    return sizeof(s_simulation_unit_enter_vehicle_event_data);
}

// 0x42e630
const char *c_simulation_unit_exit_vehicle_event_definition::event_type_name()
{
    return "unit_exit_vehicle";
}

// 0x42e650
long c_simulation_unit_exit_vehicle_event_definition::payload_size()
{
    return sizeof(s_simulation_unit_exit_vehicle_event_data);
}

// 0x42e658
const char *c_simulation_unit_board_vehicle_event_definition::event_type_name()
{
    return "unit_board_vehicle";
}

long c_simulation_unit_board_vehicle_event_definition::payload_size()
{
    return sizeof(s_simulation_unit_board_vehicle_event_data);
}

// 0x42e6e0
e_simulation_event_type c_simulation_unit_throw_release_event_definition::event_type()
{
    return _simulation_event_type_unit_throw_release;
}

// @address 0x445408 ?event_type_name@c_simulation_unit_throw_release_event_definition@@UAAPBDXZ
const char *c_simulation_unit_throw_release_event_definition::event_type_name()
{
    return "unit_throw_release";
}

// 0x42e748
e_simulation_event_type c_simulation_unit_melee_initiate_event_definition::event_type()
{
    return _simulation_event_type_unit_melee_initiate;
}

// 0x42e750
const char *c_simulation_unit_melee_initiate_event_definition::event_type_name()
{
    return "unit_melee_initiate";
}

// 0x42e778
const char *c_simulation_unit_melee_damage_event_definition::event_type_name()
{
    return "unit_melee_damage";
}

// 0x42e798
e_simulation_event_type c_simulation_unit_melee_clang_event_definition::event_type()
{
    return _simulation_event_type_unit_melee_clang;
}

// 0x42e7a0
const char * c_simulation_unit_melee_clang_event_definition::event_type_name()
{
    return "unit_melee_clang";
}

// @address 0x440988 ?payload_size@c_simulation_unit_melee_clang_event_definition@@UAAJXZ
long c_simulation_unit_melee_clang_event_definition::payload_size() { return 28; }
// @address 0x1c3400 ?number_of_entity_references@c_simulation_unit_melee_clang_event_definition@@UAAJXZ
long c_simulation_unit_melee_clang_event_definition::number_of_entity_references() { return 0; }
// @address 0x1c3400 ?reference_delays_entity_deletion@c_simulation_unit_melee_clang_event_definition@@UAA_NXZ
bool c_simulation_unit_melee_clang_event_definition::reference_delays_entity_deletion() { return false; }
// @address 0x55a910 ?event_can_be_transmitted@c_simulation_unit_melee_clang_event_definition@@UAA_NPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@@Z
bool c_simulation_unit_melee_clang_event_definition::event_can_be_transmitted(
    const c_replication_outgoing_event *, const s_simulation_view_telemetry_data *) { return true; }

s_simulation_event_requirements c_simulation_unit_melee_clang_event_definition::gather_requirements_data(
    const c_replication_outgoing_event *, const s_simulation_view_telemetry_data *)
{
    s_simulation_event_requirements requirements;
    requirements.reference_count = 0;
    requirements.reference_delays_entity_deletion = false;
    requirements.can_be_transmitted = true;
    requirements.minimum_required_bits = 67;
    return requirements;
}

// @address 0x233de8 ?prepare_event_data_for_gameworld@c_simulation_unit_melee_clang_event_definition@@UAAXJPAX@Z
void c_simulation_unit_melee_clang_event_definition::prepare_event_data_for_gameworld(long, void *) {}

// 0x42e7c0
e_simulation_event_type c_simulation_vehicle_flip_event_definition::event_type()
{
    return _simulation_event_type_vehicle_flip;
}

// 0x42e7c8
const char *c_simulation_vehicle_flip_event_definition::event_type_name()
{
    return "vehicle_flip";
}

// 0x42e7e8
e_simulation_event_type c_simulation_vehicle_trick_event_definition::event_type()
{
    return _simulation_event_type_vehicle_trick;
}

// 0x42e7f0
const char *c_simulation_vehicle_trick_event_definition::event_type_name()
{
    return "vehicle_trick";
}

// 0x42e810
e_simulation_event_type c_simulation_unit_pickup_event_definition::event_type()
{
    return _simulation_event_type_unit_pickup;
}

// 0x42e818
const char *c_simulation_unit_pickup_event_definition::event_type_name()
{
    return "unit_pickup";
}

e_simulation_event_type c_simulation_unit_equipment_use_event_definition::event_type()
{
    return _simulation_event_type_unit_equipment_use;
}

// 0x42e868
const char *c_simulation_unit_equipment_use_event_definition::event_type_name()
{
    return "unit_equipment_use";
}

// @address 0x445578 ?event_type@c_simulation_unit_equipment_pickup_event_definition@@UAA?AW4e_simulation_event_type@@XZ
e_simulation_event_type c_simulation_unit_equipment_pickup_event_definition::event_type()
{
    return _simulation_event_type_unit_equipment_pickup;
}

// @address 0x445590 ?event_type_name@c_simulation_unit_equipment_pickup_event_definition@@UAAPBDXZ
const char *c_simulation_unit_equipment_pickup_event_definition::event_type_name()
{
    return "unit_equipment_pickup";
}

// @address 0x415268 ?payload_size@c_simulation_unit_equipment_pickup_event_definition@@UAAJXZ
long c_simulation_unit_equipment_pickup_event_definition::payload_size() { return 2; }
// @address 0x415268 ?number_of_entity_references@c_simulation_unit_equipment_pickup_event_definition@@UAAJXZ
long c_simulation_unit_equipment_pickup_event_definition::number_of_entity_references() { return 2; }
// @address 0x1c3400 ?reference_delays_entity_deletion@c_simulation_unit_equipment_pickup_event_definition@@UAA_NXZ
bool c_simulation_unit_equipment_pickup_event_definition::reference_delays_entity_deletion() { return false; }
// @address 0x55a910 ?event_can_be_transmitted@c_simulation_unit_equipment_pickup_event_definition@@UAA_NPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@@Z
bool c_simulation_unit_equipment_pickup_event_definition::event_can_be_transmitted(
    const c_replication_outgoing_event *, const s_simulation_view_telemetry_data *) { return true; }
// @address 0x1c3400 ?minimum_required_bits@c_simulation_unit_equipment_pickup_event_definition@@UAAJPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@@Z
long c_simulation_unit_equipment_pickup_event_definition::minimum_required_bits(
    const c_replication_outgoing_event *, const s_simulation_view_telemetry_data *) { return 0; }
// @address 0x450698 ?calculate_relevance@c_simulation_unit_equipment_pickup_event_definition@@UAAMPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@M@Z
float c_simulation_unit_equipment_pickup_event_definition::calculate_relevance(
    const c_replication_outgoing_event *event, const s_simulation_view_telemetry_data *telemetry_data, float zero_relevance_distance)
{
    return simulation_calculate_event_relevance(this, event, zero_relevance_distance, telemetry_data, 0);
}
// @address 0x4454e0 ?gather_requirements_data@c_simulation_unit_equipment_pickup_event_definition@@UAA?AUs_simulation_event_requirements@@PBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@@Z
s_simulation_event_requirements c_simulation_unit_equipment_pickup_event_definition::gather_requirements_data(
    const c_replication_outgoing_event *, const s_simulation_view_telemetry_data *)
{
    s_simulation_event_requirements requirements;
    requirements.reference_count = 2;
    requirements.reference_delays_entity_deletion = false;
    requirements.can_be_transmitted = true;
    requirements.minimum_required_bits = 0;
    return requirements;
}
// @address 0x233de8 ?event_payload_encode@c_simulation_unit_equipment_pickup_event_definition@@UAAXJPBXPAVc_bitstream@@_N@Z
void c_simulation_unit_equipment_pickup_event_definition::event_payload_encode(long, const void *, c_bitstream *, bool) {}
// @address 0x55a910 ?event_payload_decode@c_simulation_unit_equipment_pickup_event_definition@@UAA_NJPAXPAVc_bitstream@@_N@Z
bool c_simulation_unit_equipment_pickup_event_definition::event_payload_decode(long, void *, c_bitstream *, bool) { return true; }
// @address 0x233de8 ?prepare_event_data_for_gameworld@c_simulation_unit_equipment_pickup_event_definition@@UAAXJPAX@Z
void c_simulation_unit_equipment_pickup_event_definition::prepare_event_data_for_gameworld(long, void *) {}

// 0x42e8a0
// @address 0x450a60 ?entity_type@c_simulation_unit_entity_definition@@UAA?AW4e_simulation_entity_type@@XZ
e_simulation_entity_type c_simulation_unit_entity_definition::entity_type()
{
    return _simulation_entity_type_unit;
}

// 0x42e8a8
// @address 0x445590 ?entity_type_name@c_simulation_unit_entity_definition@@UAAPBDXZ
const char *c_simulation_unit_entity_definition::entity_type_name()
{
    return "unit";
}

// 0x42e8b8
// @address 0x4455a0 ?state_data_size@c_simulation_unit_entity_definition@@UAAJXZ
long c_simulation_unit_entity_definition::state_data_size()
{
    return sizeof(s_simulation_unit_state_data);
}

// @address 0x415870 ?update_flag_count@c_simulation_unit_entity_definition@@UAAJXZ
long c_simulation_unit_entity_definition::update_flag_count()
{
    return 32;
}

// @address 0x4455a8 ?initial_update_mask@c_simulation_unit_entity_definition@@UAAKXZ
unsigned long c_simulation_unit_entity_definition::initial_update_mask()
{
    return 0xB7FFDB3F;
}

// 0x42e908
// @address 0x4455e8 ?build_object_creation_data@c_simulation_unit_entity_definition@@UAAXJJPAX@Z
void c_simulation_unit_entity_definition::build_object_creation_data(long unit_index, long creation_data_size, void *creation_data)
{
    s_simulation_unit_creation_data *unit_creation = (s_simulation_unit_creation_data *)creation_data;
    unit_datum *unit = (unit_datum *)object_get_and_verify_type(unit_index, _object_mask_unit);
    memset(unit_creation, 0, sizeof(*unit_creation));
    object_build_creation_data(unit_index, unit_creation);
    player_appearance_initialize(&unit_creation->player_appearance);
    if (unit->unit.player_index != -1) {
        const player_datum *player = player_get(unit->unit.player_index);
        unit_creation->player_appearance = player->configuration.client.appearance;
    } else {
        const _object_definition *model = (const _object_definition *)tag_get('obje', unit->object.definition_index);
        if (unit->object.variant_index != -1 && model->model.index != -1) {
            const s_model_definition *render_model = (const s_model_definition *)tag_get('hlmt', model->model.index);
            const s_model_variant *variant = &((s_model_variant *)render_model->variants.address)[unit->object.variant_index];
            unit_creation->variant_name = variant->name;
        } else {
            unit_creation->variant_name = 0;
        }
    }
    unit_creation->team_index = unit->unit.team_index;
}

// 0x42ea58
// @address 0x445738 ?build_baseline_state_data@c_simulation_unit_entity_definition@@UAA_NJPBXJPAX@Z
bool c_simulation_unit_entity_definition::build_baseline_state_data(long creation_data_size, const void *creation_data, long baseline_state_data_size, void *baseline_state_data)
{
    s_simulation_unit_state_data *state = (s_simulation_unit_state_data *)baseline_state_data;
    bool result = false;
    memset(state, 0, sizeof(*state));
    if (object_build_baseline_state_data((const s_simulation_object_creation_data *)creation_data, (s_simulation_object_state_data *)baseline_state_data)) {
        state->controlling_player_absolute_index = -1;
        state->controlling_simulation_actor_index = -1;
        state->controlling_simulation_actor_squad_index = -1;
        state->controlling_simulation_actor_fire_team_index = -1;
        state->controlling_simulation_actor_starting_location_index = -1;
        state->parent_vehicle_entity_index = -1;
        state->parent_seat_index = -1;
        state->desired_aiming_vector = state->forward;
        state->desired_weapon_set.set_identifier = -1;
        state->desired_weapon_set.weapon_indices[0] = -1;
        state->desired_weapon_set.weapon_indices[1] = -1;
        for (unsigned int i = 0; i < 4; i++) {
            state->weapons[i].weapon_definition_index = -1;
            state->weapons[i].multiplayer_weapon_identifier = -1;
            state->weapons[i].simulation_weapon_identifier = 0;
        }
        int definition_index = ((const s_simulation_object_creation_data *)creation_data)->object_definition_index;
        if (definition_index != -1) {
            const unit_definition *definition = (const unit_definition *)tag_get('unit', definition_index);
            short t = definition->grenade_type;
            if (t >= 0 && t < k_unit_grenade_types_count) {
                short k = definition->grenade_count;
                if (k >= 0)
                    state->grenade_counts[t] = k;
            }
        }
        state->equipment_definition_index = -1;
        state->equipment_pickup_time = -1;
        state->active_camouflage_maximum = 1.0f;
        result = true;
    }
    return result;
}

// 0x42f238
// @address 0x445f18 ?prepare_state_data_for_gameworld@c_simulation_unit_entity_definition@@UAAXKJPAX@Z
void c_simulation_unit_entity_definition::prepare_state_data_for_gameworld(unsigned long update_mask, long state_data_size, void *state_data)
{
    s_simulation_unit_state_data *state = (s_simulation_unit_state_data *)state_data;
    unsigned long object_update_mask = update_mask & k_simulation_object_update_mask;
    if (object_update_mask) {
        if (object_update_mask & (1 << _simulation_object_update_parent_bit))
            state->parent_gamestate_index = simulation_entity_get_gamestate_index(state->parent_entity_index);
    }
    if (update_mask & FLAG(_simulation_unit_update_parent_vehicle_bit))
        state->parent_vehicle_gamestate_index = simulation_entity_get_gamestate_index(state->parent_vehicle_entity_index);
    else
        state->parent_vehicle_gamestate_index = -1;
}

// 0x42fbe0
// @address 0xb0318 ?action_executing@@YA_NJW4e_action@@@Z

static __forceinline unit_datum *simulation_unit_promote_datum(long object_index)
{
    return (unit_datum *)object_get(object_index);
}

static __forceinline void simulation_unit_promote_detach(long object_index)
{
    unit_datum *unit = simulation_unit_promote_datum(object_index);
    unit->unit.predicted_vehicle_index = -1;
    unit->unit.predicted_seat_index = -1;
    unit->unit.predicted_player_index = -1;
    unit->unit.predicted_simulation_actor_index = -1;
    unit->unit.predicted_simulation_actor_squad_index = -1;
    unit->unit.predicted_simulation_actor_fire_team_index = -1;
    unit->unit.predicted_simulation_actor_starting_location_index = -1;
}

// @address 0x4467b0 ?promote_object_to_authority@c_simulation_unit_entity_definition@@UAA_NJ@Z
bool c_simulation_unit_entity_definition::promote_object_to_authority(long unit_index)
{
    unit_datum *unit = simulation_unit_promote_datum(unit_index);
    if (unit->unit.simulation_actor_index != -1)
    {
        long actor_index = -1;
        long character_index = -1;
        long squad_index = unit->unit.predicted_simulation_actor_squad_index;
        ::squad_get_actor_character_definition_index((short)squad_index, (short)unit->unit.predicted_simulation_actor_fire_team_index,
            (short)unit->unit.predicted_simulation_actor_starting_location_index, (long *)(&character_index));
        if (character_index != -1)
            actor_index = ::actor_create(unit_index, character_index, squad_index, false);
        if (actor_index != -1)
            ::squad_set_actor_starting_location(actor_index, (short)unit->unit.predicted_simulation_actor_squad_index,
                (short)unit->unit.predicted_simulation_actor_fire_team_index, (short)unit->unit.predicted_simulation_actor_starting_location_index);
    }
    if (action_executing(unit_index, _action_melee_player))
    {
        s_action_state *control = (s_action_state *)object_header_block_get(unit, &unit->unit.action);
        if (control->player_melee_state != -1)
            control->player_melee_prediction = false;
    }
    simulation_unit_promote_detach(unit_index);
    return true;
}

// @address 0x4468c0 ?entity_can_be_created@c_simulation_unit_entity_definition@@UAA_NPBUs_simulation_entity@@PBUs_simulation_view_telemetry_data@@@Z
bool c_simulation_unit_entity_definition::entity_can_be_created(const s_simulation_entity *entity, const s_simulation_view_telemetry_data *telemetry_data)
{
 bool result=true;
 const s_simulation_object_creation_data *creation=(const s_simulation_object_creation_data *)entity->creation_data;
 const s_simulation_unit_state_data *state=(const s_simulation_unit_state_data *)entity->state_data;
 if(state->parent_vehicle_entity_index!=-1) {
  c_simulation_view_telemetry_provider *provider=telemetry_data->provider;
  if(!provider->entity_is_active(state->parent_vehicle_entity_index)) result=false;
 }
 result=result && object_can_be_created(creation,state,telemetry_data);
 return result;
}

// 0x42fc68
// @address 0x446948 ?creation_minimum_required_bits@c_simulation_unit_entity_definition@@UAAJPBUs_simulation_entity@@PBUs_simulation_view_telemetry_data@@@Z
long c_simulation_unit_entity_definition::creation_minimum_required_bits(const s_simulation_entity *entity, const s_simulation_view_telemetry_data *telemetry_data)
{
    return object_creation_required_bits() + player_appearance_required_bits() + 38;
}

// 0x42fc70
// @address 0x446950 ?write_creation_description_to_string@c_simulation_unit_entity_definition@@UAAXPBUs_simulation_entity@@PBUs_simulation_view_telemetry_data@@JPAD@Z
void c_simulation_unit_entity_definition::write_creation_description_to_string(
    const s_simulation_entity *entity, const s_simulation_view_telemetry_data *telemetry_data, long buffer_length, char *buffer)
{
    float relevance = 0.0f;
    simulation_calculate_entity_creation_priority(entity, telemetry_data, &relevance);
    csnzprintf(buffer, buffer_length, "unit creation: relevance=%5.3f", relevance);
}

// 0x42fe78
// @address 0x446b58 ?rotate_entity_indices@c_simulation_unit_entity_definition@@UAAXPBUs_simulation_entity@@@Z
void c_simulation_unit_entity_definition::rotate_entity_indices(const s_simulation_entity *entity)
{
    s_simulation_unit_state_data *state_data = (s_simulation_unit_state_data *)entity->state_data;
    int handle = state_data->parent_entity_index;
    if (handle != -1) {
        int salt = ((unsigned int)handle >> 28) + 1;
        salt %= 16;
        state_data->parent_entity_index = (salt << 28) | (handle & 0x3FF);
    }

    handle = state_data->parent_vehicle_entity_index;
    if (handle == -1)
        return;

    int salt = ((unsigned int)handle >> 28) + 1;
    salt %= 16;
    state_data->parent_vehicle_entity_index = (salt << 28) | (handle & 0x3FF);
}

// 0x42fee8
// @address 0x446bc8 ?update_minimum_required_bits@c_simulation_unit_entity_definition@@UAAJPBUs_simulation_entity@@PBUs_entity_update_data@@@Z
long c_simulation_unit_entity_definition::update_minimum_required_bits(const s_simulation_entity *entity, const s_entity_update_data *update_data)
{
    unsigned long update_mask = update_data->update_mask;
    long minimum_bits;
    object_calculate_update_requirements(entity, update_data, &minimum_bits);
    minimum_bits += 18;
    if ((update_mask & FLAG(_simulation_unit_update_control_bit)) != 0) {
        long bits = 58;
        minimum_bits = minimum_bits > bits ? bits : minimum_bits;
    }
    if ((update_mask & FLAG(_simulation_unit_update_parent_vehicle_bit)) != 0) {
        long bits = 53;
        minimum_bits = minimum_bits > bits ? bits : minimum_bits;
    }
    if ((update_mask & FLAG(_simulation_unit_update_desired_aiming_vector_bit)) != 0) {
        long bits = 51;
        minimum_bits = minimum_bits > bits ? bits : minimum_bits;
    }
    if ((update_mask & FLAG(_simulation_unit_update_desired_weapon_bit)) != 0) {
        long bits = 43;
        minimum_bits = minimum_bits > bits ? bits : minimum_bits;
    }
    if ((update_mask & 0x3c0000) != 0) {
        long bits = 50;
        bits += simulation_definition_table_index_bits();
        minimum_bits = minimum_bits > bits ? bits : minimum_bits;
    }
    if ((update_mask & 0x3c00000) != 0) {
        long bits = 58;
        minimum_bits = minimum_bits > bits ? bits : minimum_bits;
    }
    if ((update_mask & FLAG(_simulation_unit_update_grenade_counts_bit)) != 0) {
        long bits = 64;
        minimum_bits = minimum_bits > bits ? bits : minimum_bits;
    }
    if ((update_mask & FLAG(_simulation_unit_update_active_camouflage_bit)) != 0) {
        long bits = 39;
        minimum_bits = minimum_bits > bits ? bits : minimum_bits;
    }
    if ((update_mask & FLAG(_simulation_unit_update_equipment_bit)) != 0) {
        long bits = 47;
        minimum_bits = minimum_bits > bits ? bits : minimum_bits;
    }
    if ((update_mask & FLAG(_simulation_unit_update_hud_info_bit)) != 0) {
        long bits = 35;
        minimum_bits = minimum_bits > bits ? bits : minimum_bits;
    }
    if ((update_mask & FLAG(_simulation_unit_update_map_editor_flags_bit)) != 0) {
        long bits = 40;
        minimum_bits = minimum_bits > bits ? bits : minimum_bits;
    }
    if ((update_mask & FLAG(_simulation_unit_update_control_context_bit)) != 0) {
        long bits = 4;
        minimum_bits = minimum_bits > bits ? bits : minimum_bits;
    }
    return minimum_bits;
}

// 0x4311b8
// @address 0x450698 ?calculate_relevance@c_simulation_unit_melee_damage_event_definition@@UAAMPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@M@Z
float c_simulation_unit_melee_damage_event_definition::calculate_relevance(
    const c_replication_outgoing_event *event, const s_simulation_view_telemetry_data *telemetry_data, float zero_relevance_distance)
{
    return simulation_calculate_event_relevance(
        this, event, zero_relevance_distance, telemetry_data, 0);
}

// 0x4311c8
// @address 0x447e90 ?write_description_to_string@c_simulation_unit_enter_vehicle_event_definition@@UAAXPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@MJPAD@Z
void c_simulation_unit_enter_vehicle_event_definition::write_description_to_string(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data, float zero_relevance_distance, long buffer_length, char *buffer)
{
  csnzprintf(buffer, buffer_length, "unit enter vehicle: relevance=%5.3f", calculate_relevance(event, telemetry_data, zero_relevance_distance));
}

// 0x4313d0
// @address 0x448090 ?write_description_to_string@c_simulation_unit_exit_vehicle_event_definition@@UAAXPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@MJPAD@Z
void c_simulation_unit_exit_vehicle_event_definition::write_description_to_string(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data, float zero_relevance_distance, long buffer_length, char *buffer)
{
  csnzprintf(buffer, buffer_length, "unit exit vehicle: relevance=%5.3f", calculate_relevance(event, telemetry_data, zero_relevance_distance));
}

// 0x431430
void c_simulation_unit_exit_vehicle_event_definition::event_payload_encode(long payload_size, const void *payload, c_bitstream *packet, bool encode_for_network)
{
    const s_simulation_unit_exit_vehicle_event_data *event_data = (const s_simulation_unit_exit_vehicle_event_data *)payload;
    packet->write_integer("parent-seat-index", event_data->parent_seat_index, 6);
    packet->write_bool("detach-on-exit", event_data->detach_on_exit);
}

// 0x431470
// @address 0x448130 ?event_payload_decode@c_simulation_unit_exit_vehicle_event_definition@@UAA_NJPAXPAVc_bitstream@@_N@Z
bool c_simulation_unit_exit_vehicle_event_definition::event_payload_decode(long payload_size, void *payload, c_bitstream *packet, bool decode_for_network)
{
    s_simulation_unit_exit_vehicle_event_data *event_data = (s_simulation_unit_exit_vehicle_event_data *)payload;
    event_data->parent_seat_index = packet->read_integer("parent-seat-index", 6);
    event_data->detach_on_exit = packet->read_bool("detach-on-exit");
    return true;
}

// 0x431590
// @address 0x448250 ?write_description_to_string@c_simulation_unit_board_vehicle_event_definition@@UAAXPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@MJPAD@Z
void c_simulation_unit_board_vehicle_event_definition::write_description_to_string(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data, float zero_relevance_distance, long buffer_length, char *buffer)
{
  csnzprintf(buffer, buffer_length, "unit board vehicle: relevance=%5.3f", calculate_relevance(event, telemetry_data, zero_relevance_distance));
}

// 0x4315f0
void c_simulation_unit_board_vehicle_event_definition::event_payload_encode(long payload_size, const void *payload, c_bitstream *packet, bool encode_for_network)
{
    const s_simulation_unit_board_vehicle_event_data *event_data = (const s_simulation_unit_board_vehicle_event_data *)payload;
    packet->write_integer("boarding-seat-index", event_data->boarding_seat_index, 6);
}

// 0x431608
bool c_simulation_unit_board_vehicle_event_definition::event_payload_decode(long payload_size, void *payload, c_bitstream *packet, bool decode_for_network)
{
    s_simulation_unit_board_vehicle_event_data *event_data = (s_simulation_unit_board_vehicle_event_data *)payload;
    event_data->boarding_seat_index = packet->read_integer("boarding-seat-index", 6);
    return true;
}

// 0x431838
long c_simulation_unit_throw_initiate_event_definition::minimum_required_bits(
    const c_replication_outgoing_event *event, const s_simulation_view_telemetry_data *telemetry_data)
{
    const s_simulation_unit_throw_initiate_event_data *event_data = (const s_simulation_unit_throw_initiate_event_data *)event->get_payload_data();
    long minimum_bits = 1;
    switch (event_data->throw_type) {
    case _simulation_throw_type_grenade: minimum_bits += 2; break;
    case _simulation_throw_type_equipment: minimum_bits += simulation_definition_table_index_bits(); break;
    }
    return minimum_bits;
}

// 0x431868
void c_simulation_unit_throw_initiate_event_definition::write_description_to_string(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data, float zero_relevance_distance, long buffer_length, char *buffer)
{
    csnzprintf(buffer, buffer_length, "unit-throw-initiate: relevance=%5.3f", calculate_relevance(event, telemetry_data, zero_relevance_distance));
}

// 0x4318c8
void c_simulation_unit_throw_initiate_event_definition::event_payload_encode(long payload_size, const void *payload, c_bitstream *packet, bool encode_for_network)
{
    const s_simulation_unit_throw_initiate_event_data *event_data = (const s_simulation_unit_throw_initiate_event_data *)payload;
    packet->write_integer("unit-throw-type", event_data->throw_type, 1);
    switch (event_data->throw_type) {
    case _simulation_throw_type_grenade: packet->write_integer("grenade-type", event_data->grenade_definition_index, 2); break;
    case _simulation_throw_type_equipment: simulation_write_definition_index("equipment-definition-index", packet, event_data->grenade_definition_index); break;
    }
}

// 0x431950
bool c_simulation_unit_throw_initiate_event_definition::event_payload_decode(long payload_size, void *payload, c_bitstream *packet, bool decode_for_network)
{
    s_simulation_unit_throw_initiate_event_data *event_data = (s_simulation_unit_throw_initiate_event_data *)payload;
    bool result = true;
    event_data->throw_type = (short)packet->read_integer("unit-throw-type", 1);
    if (event_data->throw_type >= 0 && event_data->throw_type < k_simulation_throw_type_count) {
        switch (event_data->throw_type) {
        case _simulation_throw_type_grenade: event_data->grenade_definition_index = packet->read_integer("grenade-type", 2); break;
        case _simulation_throw_type_equipment: event_data->grenade_definition_index = simulation_read_definition_index("equipment-definition-index", packet); break;
        }
        if (event_data->throw_type == _simulation_throw_type_grenade)
            result = event_data->grenade_definition_index >= 0 && event_data->grenade_definition_index < k_unit_grenade_types_count;
        else
            result = tag_try_and_get_unsafe('item', event_data->grenade_definition_index) != 0;
    } else {
        result = false;
    }
    return result;
}

// 0x431c10
long c_simulation_unit_throw_release_event_definition::payload_size()
{
    return sizeof(s_simulation_unit_throw_release_event_data);
}

// 0x431c18
long c_simulation_unit_throw_release_event_definition::minimum_required_bits(
    const c_replication_outgoing_event *event, const s_simulation_view_telemetry_data *telemetry_data)
{
    const s_simulation_unit_throw_initiate_event_data *event_data = (const s_simulation_unit_throw_initiate_event_data *)event->get_payload_data();
    long minimum_bits = 68;
    switch (event_data->throw_type) {
    case _simulation_throw_type_grenade: minimum_bits += 2; break;
    case _simulation_throw_type_equipment: minimum_bits += simulation_definition_table_index_bits(); break;
    }
    return minimum_bits;
}

// 0x431c48
void c_simulation_unit_throw_release_event_definition::write_description_to_string(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data, float zero_relevance_distance, long buffer_length, char *buffer)
{
    csnzprintf(buffer, buffer_length, "unit-throw-release: relevance=%5.3f", calculate_relevance(event, telemetry_data, zero_relevance_distance));
}

// 0x431fb0
// @address 0x448c68 ?prepare_event_data_for_gameworld@c_simulation_unit_throw_release_event_definition@@UAAXJPAX@Z
void c_simulation_unit_throw_release_event_definition::prepare_event_data_for_gameworld(long payload_size, void *payload)
{
    s_simulation_unit_throw_release_event_data *grenade = (s_simulation_unit_throw_release_event_data *)payload;
    grenade->target_gamestate_index = -1;
    if (grenade->target_valid)
        grenade->target_gamestate_index = simulation_entity_get_gamestate_index(grenade->target_entity_index);
}

long c_simulation_unit_melee_damage_event_definition::payload_size()
{
    return sizeof(s_simulation_unit_melee_damage_event_data);
}

// 0x4322d8
// @address 0x448f98 ?write_description_to_string@c_simulation_unit_melee_damage_event_definition@@UAAXPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@MJPAD@Z
void c_simulation_unit_melee_damage_event_definition::write_description_to_string(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data, float zero_relevance_distance, long buffer_length, char *buffer)
{
  csnzprintf(buffer, buffer_length, "unit-melee-damage: relevance=%5.3f", calculate_relevance(event, telemetry_data, zero_relevance_distance));
}

// 0x432b28
// @address 0x4498d8 ?write_description_to_string@c_simulation_unit_melee_initiate_event_definition@@UAAXPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@MJPAD@Z
void c_simulation_unit_melee_initiate_event_definition::write_description_to_string(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data, float zero_relevance_distance, long buffer_length, char *buffer)
{
  csnzprintf(buffer, buffer_length, "unit-melee-initiate: relevance=%5.3f", calculate_relevance(event, telemetry_data, zero_relevance_distance));
}

// 0x432b88
void c_simulation_unit_melee_initiate_event_definition::event_payload_encode(long payload_size, const void *payload, c_bitstream *packet, bool encode_for_network)
{
    const s_simulation_unit_melee_initiate_event_data *event_data = (const s_simulation_unit_melee_initiate_event_data *)payload;
    packet->write_integer("melee-type", event_data->player_melee_type, 2);
    packet->write_integer("prediction-type", event_data->melee_prediction_type, 2);
}

// 0x432bd8
bool c_simulation_unit_melee_initiate_event_definition::event_payload_decode(long payload_size, void *payload, c_bitstream *packet, bool decode_for_network)
{
    s_simulation_unit_melee_initiate_event_data *event_data = (s_simulation_unit_melee_initiate_event_data *)payload;
    bool result = true;
    event_data->player_melee_type = (short)packet->read_integer("melee-type", 2);
    event_data->melee_prediction_type = (short)packet->read_integer("prediction-type", 2);
    result = result && event_data->player_melee_type > _unit_melee_player_type_none && event_data->player_melee_type < k_unit_melee_player_type_count;
    result = result && event_data->melee_prediction_type >= 0 && event_data->melee_prediction_type < k_unit_melee_prediction_type_count;
    return result;
}

union real_point3d;
union real_rectangle3d;


// @address 0x449ce0 ?minimum_required_bits@c_simulation_unit_melee_clang_event_definition@@UAAJPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@@Z
long c_simulation_unit_melee_clang_event_definition::minimum_required_bits(const c_replication_outgoing_event *, const s_simulation_view_telemetry_data *)
{
    return 67;
}

namespace {
}

// @address 0x449ce8 ?calculate_relevance@c_simulation_unit_melee_clang_event_definition@@UAAMPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@M@Z
float c_simulation_unit_melee_clang_event_definition::calculate_relevance(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data, float zero_relevance_distance)
{
    return simulation_calculate_position_relevance(&((const s_simulation_unit_melee_clang_event_data *)event)->position, zero_relevance_distance, telemetry_data);
}

// @address 0x449cf0 ?write_description_to_string@c_simulation_unit_melee_clang_event_definition@@UAAXPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@MJPAD@Z
void c_simulation_unit_melee_clang_event_definition::write_description_to_string(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data, float zero_relevance_distance, long buffer_length, char *buffer)
{
  csnzprintf(buffer, buffer_length, "unit-melee-clang: relevance=%5.3f", calculate_relevance(event, telemetry_data, zero_relevance_distance));
}

// 0x433120
// @address 0x449ed0 ?write_description_to_string@c_simulation_vehicle_flip_event_definition@@UAAXPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@MJPAD@Z
void c_simulation_vehicle_flip_event_definition::write_description_to_string(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data, float zero_relevance_distance, long buffer_length, char *buffer)
{
  csnzprintf(buffer, buffer_length, "vehicle-flip relevance=%5.3f", calculate_relevance(event, telemetry_data, zero_relevance_distance));
}

// 0x433180
bool c_simulation_vehicle_flip_event_definition::apply_game_event(long reference_gamestate_count, const long *gamestate_indices, long payload_size, const void *payload)
{
    bool result = false;
    long unit_index = simulation_gamestate_entity_get_object_index_type_safe(gamestate_indices[0], _object_mask_vehicle);
    long vehicle_index = simulation_gamestate_entity_get_object_index_type_safe(gamestate_indices[1], _object_mask_unit);
    if (unit_index != -1 && vehicle_index != -1) {
        object_datum *vehicle = (object_datum *)object_get(vehicle_index);
        object_datum *unit = (object_datum *)object_get(unit_index);
        if (!vehicle->m_damage_flags.test(_object_dead_bit) &&
            !unit->m_damage_flags.test(_object_dead_bit)) {
            if (distance_squared3d(&vehicle->bounding_sphere_center, &unit->bounding_sphere_center) <= 16.0f) {
                action_request request;
                memset(&request, 0, sizeof(request));
                request.vehicle_flip.flipper_unit_index = vehicle_index;
                request.type = _action_vehicle_flip;
                result = action_submit(unit_index, (const action_request *)&request);
            }
        }
    }
    return result;
}

// 0x4332a8
// @address 0x44a058 ?write_description_to_string@c_simulation_vehicle_trick_event_definition@@UAAXPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@MJPAD@Z
void c_simulation_vehicle_trick_event_definition::write_description_to_string(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data, float zero_relevance_distance, long buffer_length, char *buffer)
{
  csnzprintf(buffer, buffer_length, "vehicle-trick: relevance=%5.3f", calculate_relevance(event, telemetry_data, zero_relevance_distance));
}

// 0x433308
void c_simulation_vehicle_trick_event_definition::event_payload_encode(long payload_size, const void *payload, c_bitstream *packet, bool encode_for_network)
{
    const s_simulation_vehicle_trick_event_data *event_data = (const s_simulation_vehicle_trick_event_data *)payload;
    packet->write_integer("vehicle-trick-type", event_data->vehicle_trick_type, 2);
}

// 0x433320
bool c_simulation_vehicle_trick_event_definition::event_payload_decode(long payload_size, void *payload, c_bitstream *packet, bool decode_for_network)
{
    s_simulation_vehicle_trick_event_data *event_data = (s_simulation_vehicle_trick_event_data *)payload;
    event_data->vehicle_trick_type = packet->read_integer("vehicle-trick-type", 2);
    return true;
}

// 0x433400
long c_simulation_unit_pickup_event_definition::minimum_required_bits(
    const c_replication_outgoing_event *event, const s_simulation_view_telemetry_data *telemetry_data)
{
    const s_simulation_unit_pickup_event_data *event_data = (const s_simulation_unit_pickup_event_data *)event->get_payload_data();
    long minimum_bits = 3;
    minimum_bits += simulation_definition_table_index_bits();
    if (event_data->pickup_type == _simulation_unit_pickup_type_ammo)
        minimum_bits += 16;
    return minimum_bits;
}

// 0x433420
// @address 0x44a1d0 ?write_description_to_string@c_simulation_unit_pickup_event_definition@@UAAXPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@MJPAD@Z
void c_simulation_unit_pickup_event_definition::write_description_to_string(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data, float zero_relevance_distance, long buffer_length, char *buffer)
{
  csnzprintf(buffer, buffer_length, "unit-pickup : relevance=%5.3f", calculate_relevance(event, telemetry_data, zero_relevance_distance));
}

// 0x433480
void c_simulation_unit_pickup_event_definition::event_payload_encode(long payload_size, const void *payload, c_bitstream *packet, bool encode_for_network)
{
    const s_simulation_unit_pickup_event_data *event_data = (const s_simulation_unit_pickup_event_data *)payload;
    packet->write_integer("unit-pickup-type", (short)event_data->pickup_type, 3);
    simulation_write_definition_index("unit-pickup-definition-index", packet, event_data->definition_index);
    if (event_data->pickup_type == _simulation_unit_pickup_type_ammo)
        packet->write_raw_data("count", &event_data->count, 16);
}


static __forceinline void simulation_unit_read_raw_data(c_bitstream *stream, const char *debug_string, void *raw_data, long size_in_bits)
{
    unsigned char *data = (unsigned char *)raw_data;
    for (; size_in_bits >= 64; size_in_bits -= 64, data += 8)
        *(unsigned __int64 *)data = bitstream_read_accumulator_from_memory(stream, 64);
    if (size_in_bits > 0)
    {
        unsigned __int64 value = bitstream_read_accumulator_from_memory(stream, size_in_bits) << (64 - size_in_bits);
        for (unsigned long byte_count = (unsigned long)size_in_bits / 8; byte_count != 0; --byte_count)
        {
            *data++ = (unsigned char)(value >> 56);
            value <<= 8;
        }
        if (size_in_bits % 8)
            *data = (unsigned char)(value >> 56);
    }
}

// @address 0x44a2a8 ?event_payload_decode@c_simulation_unit_pickup_event_definition@@UAA_NJPAXPAVc_bitstream@@_N@Z
bool c_simulation_unit_pickup_event_definition::event_payload_decode(long payload_size, void *payload, c_bitstream *packet, bool decode_for_network)
{
    s_simulation_unit_pickup_event_data *event_data = (s_simulation_unit_pickup_event_data *)payload;
    event_data->pickup_type = (unsigned short)packet->read_integer("unit-pickup-type", 3);
    event_data->definition_index = simulation_read_definition_index("unit-pickup-definition-index", packet);
    if (event_data->pickup_type == _simulation_unit_pickup_type_ammo)
        simulation_unit_read_raw_data(packet, "count", &event_data->count, 16);
    return true;
}

// 0x433880
// @address 0x44a630 ?write_description_to_string@c_simulation_unit_equipment_use_event_definition@@UAAXPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@MJPAD@Z
void c_simulation_unit_equipment_use_event_definition::write_description_to_string(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data, float zero_relevance_distance, long buffer_length, char *buffer)
{
  csnzprintf(buffer, buffer_length, "unit-equipment-use : relevance=%5.3f", calculate_relevance(event, telemetry_data, zero_relevance_distance));
}

// 0x4338e0
// @address 0x44a690 ?event_payload_encode@c_simulation_unit_equipment_use_event_definition@@UAAXJPBXPAVc_bitstream@@_N@Z
void c_simulation_unit_equipment_use_event_definition::event_payload_encode(long payload_size, const void *payload, c_bitstream *packet, bool encode_for_network)
{
    const s_simulation_unit_equipment_use_event_data *event_data = (const s_simulation_unit_equipment_use_event_data *)payload;
    simulation_write_definition_index("equipment-definition-index", packet, event_data->equipment_definition_index);
}

// 0x4338f8
// @address 0x44a6a8 ?event_payload_decode@c_simulation_unit_equipment_use_event_definition@@UAA_NJPAXPAVc_bitstream@@_N@Z
bool c_simulation_unit_equipment_use_event_definition::event_payload_decode(long payload_size, void *payload, c_bitstream *packet, bool decode_for_network)
{
    s_simulation_unit_equipment_use_event_data *event_data = (s_simulation_unit_equipment_use_event_data *)payload;
    event_data->equipment_definition_index = simulation_read_definition_index("equipment-definition-index", packet);
    return true;
}

// @address 0x44a7b8 ?write_description_to_string@c_simulation_unit_equipment_pickup_event_definition@@UAAXPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@MJPAD@Z
void c_simulation_unit_equipment_pickup_event_definition::write_description_to_string(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data, float zero_relevance_distance, long buffer_length, char *buffer)
{
    csnzprintf(buffer, buffer_length, "unit-equipment-pickup : relevance=%5.3f", calculate_relevance(event, telemetry_data, zero_relevance_distance));
}

// @address 0x44a818 ?apply_game_event@c_simulation_unit_equipment_pickup_event_definition@@UAA_NJPBJJPBX@Z
bool c_simulation_unit_equipment_pickup_event_definition::apply_game_event(long reference_gamestate_count, const long *gamestate_indices, long payload_size, const void *payload)
{
    long unit_index = simulation_gamestate_entity_get_object_index_type_safe(gamestate_indices[0], _object_mask_unit);
    long equipment_index = simulation_gamestate_entity_get_object_index_type_safe(gamestate_indices[1], _object_mask_equipment);
    if (unit_index != -1 && equipment_index != -1 && unit_can_pickup_equipment(unit_index, equipment_index)) {
        action_request request;
        memset(&request, 0, sizeof(request));
        request.equipment_pickup.equipment_index = equipment_index;
        request.type = _action_equipment_pickup;
        action_submit(unit_index, (const action_request *)&request);
    }
    return false;
}


// @address 0x446a50 ?entity_creation_decode@c_simulation_unit_entity_definition@@UAA_NJPAXPAVc_bitstream@@_N@Z
bool c_simulation_unit_entity_definition::entity_creation_decode(long creation_data_size, void *creation_data, c_bitstream *packet, bool decode_for_network)
{
    s_simulation_unit_creation_data *data = (s_simulation_unit_creation_data *)creation_data;
    bool object_valid = object_creation_decode(data, packet, decode_for_network);
    bool appearance_valid = player_appearance_decode(packet, &data->player_appearance, _player_configuration_encoding_type_full);
    unsigned char *buffer = (unsigned char *)&data->variant_name;
    unsigned __int64 value = bitstream_read_accumulator_from_memory(packet, 32) << 32;
    unsigned long bytes = 4;
    do {
        *buffer++ = (unsigned char)(value >> 56);
        value <<= 8;
        bytes--;
    } while (bytes != 0);
    if (packet->read_bool("team-valid"))
        data->team_index = packet->read_integer("team", 5);
    else
        data->team_index = -1;
    bool result = !packet->overflowed();
    result = result && object_valid;
    result = result && appearance_valid;
    return result;
}



// @address 0x4469c0 ?entity_creation_encode@c_simulation_unit_entity_definition@@UAAXJPBXPBUs_simulation_view_telemetry_data@@PAVc_bitstream@@_N@Z
void c_simulation_unit_entity_definition::entity_creation_encode(long creation_data_size, const void *creation_data,
    const s_simulation_view_telemetry_data *telemetry_data, c_bitstream *packet, bool encode_for_network)
{
    const s_simulation_unit_creation_data *data = (const s_simulation_unit_creation_data *)creation_data;
    object_creation_encode(data, packet, encode_for_network);
    player_appearance_encode(packet, &data->player_appearance, _player_configuration_encoding_type_full);
    packet->write_raw_data("variant-name", &data->variant_name, 32);
    packet->write_bool("team-valid", data->team_index != -1);
    if (data->team_index != -1)
        packet->write_integer("team", data->team_index, 5);
}


namespace {
}

// @address 0x448190 ?apply_game_event@c_simulation_unit_exit_vehicle_event_definition@@UAA_NJPBJJPBX@Z
bool c_simulation_unit_exit_vehicle_event_definition::apply_game_event(long reference_gamestate_count, const long *gamestate_indices, long payload_size, const void *payload)
{
    const s_simulation_unit_exit_vehicle_event_data *event_data = (const s_simulation_unit_exit_vehicle_event_data *)payload;
    bool result = false;
    long unit_index = simulation_gamestate_entity_get_object_index_type_safe(gamestate_indices[0], _object_mask_unit);
    long vehicle_index = simulation_gamestate_entity_get_object_index_type_safe(gamestate_indices[1], _object_mask_unit);
    if (unit_index != -1 && vehicle_index != -1) {
        unit_datum *unit = (unit_datum *)object_get(unit_index);
        if (unit->object.parent_object_index != -1 && unit->object.parent_object_index == vehicle_index) {
            if (unit->unit.parent_seat_index != -1 && unit->unit.parent_seat_index == event_data->parent_seat_index) {
                action_submit(unit_index, (e_action)((event_data->detach_on_exit != 0) + _action_vehicle_exit));
                result = true;
            }
        }
    }
    return result;
}

// @address 0x448308 ?apply_game_event@c_simulation_unit_board_vehicle_event_definition@@UAA_NJPBJJPBX@Z
bool c_simulation_unit_board_vehicle_event_definition::apply_game_event(long reference_gamestate_count, const long *gamestate_indices, long payload_size, const void *payload)
{
    const s_simulation_unit_board_vehicle_event_data *event_data = (const s_simulation_unit_board_vehicle_event_data *)payload;
    bool result = false;
    long unit_index = simulation_gamestate_entity_get_object_index_type_safe(gamestate_indices[0], _object_mask_unit);
    if (unit_index != -1) {
        unit_datum *unit = (unit_datum *)object_get(unit_index);
        long vehicle_index = simulation_gamestate_entity_get_object_index_type_safe(gamestate_indices[1], _object_mask_vehicle);
        if (!unit->object.m_damage_flags.test(_object_dead_bit) && vehicle_index != -1) {
            if (event_data->boarding_seat_index != -1 && !action_executing(unit_index, _action_vehicle_board)) {
                unit_datum *vehicle = (unit_datum *)object_get(vehicle_index);
                unit_definition *vehicle_definition = (unit_definition *)tag_get('vehi', vehicle->object.definition_index);
                if (event_data->boarding_seat_index < vehicle_definition->seats.count()) {
                    unit_seat *seat = &vehicle_definition->seats[event_data->boarding_seat_index];
                    if ((bool)(_rotl(seat->flags, 32 - _unit_seat_boarding_bit) & 1) && seat->boarding_seat != -1) {
                        bool board = false;
                        if (unit->object.parent_object_index == -1) {
                            board = true;
                        } else if (unit->object.parent_object_index != vehicle_index || unit->unit.parent_seat_index != event_data->boarding_seat_index) {
                            action_submit(unit_index, _action_vehicle_exit_immediate);
                            board = true;
                        }
                        if (vehicle->object.m_damage_flags.test(_object_dead_bit))
                            board = false;
                        if (board) {
                            long occupant_index = ::unit_seat_get_occupant(vehicle_index, (short)event_data->boarding_seat_index);
                            if (occupant_index != -1 && occupant_index != unit_index)
                                action_submit(occupant_index, _action_vehicle_exit_immediate);
                            action_request request;
                            memset(&request, 0, sizeof(request));
                            request.type = _action_vehicle_enter;
                            request.vehicle_enter.vehicle_index = vehicle_index;
                            request.vehicle_enter.seat_index = (short)event_data->boarding_seat_index;
                            request.vehicle_enter.immediate = false;
                            request.vehicle_enter.force_entry = false;
                            action_submit(unit_index, (const action_request *)&request);
                        }
                        if (unit->object.parent_object_index == vehicle_index && unit->unit.parent_seat_index == event_data->boarding_seat_index) {
                            action_submit(unit_index, _action_vehicle_board);
                            result = true;
                        }
                    }
                }
            }
        }
    }
    return result;
}

// @address 0x447ef0 ?apply_game_event@c_simulation_unit_enter_vehicle_event_definition@@UAA_NJPBJJPBX@Z
bool c_simulation_unit_enter_vehicle_event_definition::apply_game_event(long reference_gamestate_count, const long *gamestate_indices, long payload_size, const void *payload)
{
    const s_simulation_unit_enter_vehicle_event_data *event_data = (const s_simulation_unit_enter_vehicle_event_data *)payload;
    bool result = false;
    long unit_index = simulation_gamestate_entity_get_object_index_type_safe(gamestate_indices[0], _object_mask_unit);
    long parent_index = simulation_gamestate_entity_get_object_index_type_safe(gamestate_indices[1], _object_mask_unit);
    if (unit_index != -1 && parent_index != -1) {
        unit_datum *unit = (unit_datum *)object_get(unit_index);
        unit_datum *parent = (unit_datum *)object_get(parent_index);
        bool can_enter;
        long occupant_index;
        if (!unit->object.m_damage_flags.test(_object_dead_bit) &&
            unit->object.parent_object_index == -1 &&
            !parent->object.m_damage_flags.test(_object_dead_bit)) {
            unit_definition *parent_definition =
                (unit_definition *)tag_get('unit', parent->object.definition_index);
            if (event_data->parent_seat_index >= 0 &&
                event_data->parent_seat_index < parent_definition->seats.count() &&
                unit_can_enter_seat(unit_index, parent_index, (short)event_data->parent_seat_index, &occupant_index, &can_enter, 0)) {
                if (distance_squared3d(&unit->object.bounding_sphere_center, &parent->object.bounding_sphere_center) < 16.0f) {
                    action_request request;
                    memset(&request, 0, sizeof(request));
                    memset(&request, 0, sizeof(request));
                    request.type = _action_vehicle_enter;
                    request.vehicle_enter.vehicle_index = parent_index;
                    request.vehicle_enter.seat_index = (short)event_data->parent_seat_index;
                    result = action_submit(unit_index, (const action_request *)&request);
                }
            }
        }
    }
    return result;
}

namespace {
}

const float k_simulation_game_units_quantize_maximum = 1.0f;
const float k_simulation_game_units_quantize_minimum = 0.0f;
// @address 0x448ff8 ?event_payload_encode@c_simulation_unit_melee_damage_event_definition@@UAAXJPBXPAVc_bitstream@@_N@Z
void c_simulation_unit_melee_damage_event_definition::event_payload_encode(long payload_size, const void *payload, c_bitstream *packet, bool encode_for_network)
{
    const s_simulation_unit_melee_damage_event_data *event_data = (const s_simulation_unit_melee_damage_event_data *)payload;
    simulation_write_quantized_position(packet, &event_data->impact_point, 12, false, 0);
    packet->write_integer("direction", quantize_unit_vector3d(&event_data->impact_normal), 19);
    simulation_write_definition_index("damage-definition-index", packet, event_data->damage_definition_index);
    packet->write_bool("clang-damage-definition-exists", event_data->clang_damage_definition_index != -1);
    if (event_data->clang_damage_definition_index != -1)
        simulation_write_definition_index("clang-damage-definition-index", packet, event_data->clang_damage_definition_index);
    packet->write_bool("breakable-surface-exists", event_data->breakable_surface_index != -1);
    if (event_data->breakable_surface_index != -1) {
        packet->write_integer("breakable-surface-index", event_data->breakable_surface_index, 8);
        packet->write_integer("breakable-surface-set-index", event_data->breakable_surface_set_index, 11);
        packet->write_bool("instanced-geometry-instance-exists", event_data->instanced_geometry_instance_index != -1);
        if (event_data->instanced_geometry_instance_index != -1)
            packet->write_integer("instanced-geometry-instance-index", event_data->instanced_geometry_instance_index, 12);
        packet->write_integer("surface-index", event_data->surface_index, 17);
    }
    packet->write_integer("global-material-index", event_data->global_material_index + 1, 8);
    packet->write_integer("object-material-index", event_data->object_material_index + 1, 6);
    packet->write_integer("scale", quantize_real(event_data->scale, 0.0f, k_simulation_game_units_quantize_maximum, 8, false, false), 8);
    packet->m_potential_bit_position += 8;
    packet->write_integer("damage-reporting-info", event_data->damage_reporting_info, 8);
}

namespace {
static __forceinline long simulation_game_units_unit_get_weapon(const unit_datum *unit, signed char weapon_index)
{
    long weapon_object_index = -1;
    if (weapon_index != -1)
        weapon_object_index = unit->unit.weapon_object_indices[weapon_index];
    return weapon_object_index;
}
static __forceinline void simulation_game_units_unit_set_desired_grenade_type(long unit_index, short grenade_type)
{
    unit_datum *unit = (unit_datum *)object_get(unit_index);
    unit->unit.desired_grenade_index = (signed char)grenade_type;
    unit->unit.current_grenade_index = unit->unit.desired_grenade_index;
}
}

// @address 0x4486f0 ?apply_game_event@c_simulation_unit_throw_initiate_event_definition@@UAA_NJPBJJPBX@Z
bool c_simulation_unit_throw_initiate_event_definition::apply_game_event(long reference_gamestate_count, const long *gamestate_indices, long payload_size, const void *payload)
{
    const s_simulation_unit_throw_initiate_event_data *event_data = (const s_simulation_unit_throw_initiate_event_data *)payload;
    bool result = false;
    long unit_index = simulation_gamestate_entity_get_object_index_type_safe(gamestate_indices[0], _object_mask_biped);
    if (unit_index != -1) {
        unit_datum *unit = (unit_datum *)object_get(unit_index);
        if (!unit->object.m_damage_flags.test(_object_dead_bit)) {
            long current_weapon_index = simulation_game_units_unit_get_weapon(unit, unit->unit.current_weapon_index);
            long desired_weapon_index = simulation_game_units_unit_get_weapon(unit, unit->unit.secondary_weapon_index);
            if (current_weapon_index != -1)
                simulation_weapon_prepare_for_interruption(current_weapon_index, 1, false);
            if (desired_weapon_index != -1)
                simulation_weapon_prepare_for_interruption(desired_weapon_index, 1, false);
            action_request grenade_request;
            action_request throw_request;
            switch (event_data->throw_type) {
            case _simulation_throw_type_grenade: {
                memset(&grenade_request, 0, sizeof(grenade_request));
                simulation_game_units_unit_set_desired_grenade_type(unit_index, (short)event_data->grenade_definition_index);
                memset(&grenade_request, 0, sizeof(grenade_request));
                grenade_request.type = _action_grenade;
                grenade_request.grenade.network_predicted = true;
                action_submit(unit_index, (const action_request *)&grenade_request);
                result = true;
                break;
            }
            case _simulation_throw_type_equipment: {
                memset(&throw_request, 0, sizeof(throw_request));
                memset(&throw_request, 0, sizeof(throw_request));
                throw_request.type = _action_equipment;
                throw_request.equipment.spawner_object_definition_index = event_data->grenade_definition_index;
                throw_request.equipment.network_predicted = true;
                action_submit(unit_index, (const action_request *)&throw_request);
                result = true;
                break;
            }
            }
        }
    }
    return result;
}

// @address 0x448960 ?event_payload_encode@c_simulation_unit_throw_release_event_definition@@UAAXJPBXPAVc_bitstream@@_N@Z
void c_simulation_unit_throw_release_event_definition::event_payload_encode(long payload_size, const void *payload, c_bitstream *packet, bool encode_for_network)
{
    const s_simulation_unit_throw_release_event_data *event_data = (const s_simulation_unit_throw_release_event_data *)payload;
    packet->write_integer("unit-throw-type", event_data->throw_type, 1);
    switch (event_data->throw_type) {
    case _simulation_throw_type_grenade: packet->write_integer("grenade-type", event_data->grenade_type, 2); break;
    case _simulation_throw_type_equipment: simulation_write_definition_index("equipment-definition-index", packet, event_data->grenade_type); break;
    }
    simulation_write_quantized_position(packet, &event_data->aiming_origin, 16, false, 0);
    packet->write_integer("aiming-vector", quantize_unit_vector3d(&event_data->aiming_vector), 19);
    packet->write_bool("target-valid", event_data->target_valid);
    if (event_data->target_valid) {
        if (encode_for_network) {
            replication_entity_index_encode(packet, event_data->target_entity_index);
        } else {
            packet->write_integer("target-gamestate-index", event_data->target_gamestate_index, 32);
        }
        packet->write_bool("target-model-valid", event_data->target_model_index != -1);
        if (event_data->target_model_index != -1)
            packet->write_integer("model-target", event_data->target_model_index, 5);
        packet->write_vector("lead-vector", &event_data->target_lead_vector, 0.01f, 15.0f, 8);
    }
}

// @address 0x448ca8 ?apply_game_event@c_simulation_unit_throw_release_event_definition@@UAA_NJPBJJPBX@Z
bool c_simulation_unit_throw_release_event_definition::apply_game_event(long reference_gamestate_count, const long *gamestate_indices, long payload_size, const void *payload)
{
    const s_simulation_unit_throw_release_event_data *event_data = (const s_simulation_unit_throw_release_event_data *)payload;
    bool result = false;
    long unit_index = simulation_gamestate_entity_get_object_index_type_safe(gamestate_indices[0], _object_mask_biped);
    if (unit_index != -1) {
        unit_datum *unit = (unit_datum *)object_get(unit_index);
        bool can_throw = true;
        bool forced = false;
        if (unit->object.m_damage_flags.test(_object_dead_bit)) {
            if (unit->object.simulation_flags & (1 << _object_simulation_has_used_death_grenade_bit)) {
                can_throw = false;
            } else {
                forced = true;
                ((unit_datum *)object_get(unit_index))->object.simulation_flags |= (1 << _object_simulation_has_used_death_grenade_bit);
            }
        }
        if (can_throw) {
            union { real_vector3d aim_direction; real_point3d target_position; };
            bool aim_valid = false;
            if (event_data->target_valid && event_data->target_gamestate_index != -1) {
                long target_object_index = simulation_gamestate_entity_get_object_index(event_data->target_gamestate_index);
                if (target_object_index != -1) {
                    ::aim_assist_get_target_position(target_object_index, event_data->target_model_index, &target_position);
                    aim_direction.i = target_position.x + event_data->target_lead_vector.i - event_data->aiming_origin.x;
                    aim_direction.j = target_position.y + event_data->target_lead_vector.j - event_data->aiming_origin.y;
                    aim_direction.k = target_position.z + event_data->target_lead_vector.k - event_data->aiming_origin.z;
                    aim_valid = normalize3d(&aim_direction) > 0.0f;
                }
            }
            action_request grenade_request;
            action_request throw_request;
            switch (event_data->throw_type) {
            case _simulation_throw_type_grenade: {
                memset(&grenade_request, 0, sizeof(grenade_request));
                simulation_game_units_unit_set_desired_grenade_type(unit_index, (short)event_data->grenade_type);
                memset(&grenade_request, 0, sizeof(grenade_request));
                grenade_request.type = _action_grenade;
                grenade_request.grenade.network_throw_immediate = true;
                grenade_request.grenade.network_death_grenade = forced;
                grenade_request.grenade.network_aiming_origin = event_data->aiming_origin;
                grenade_request.grenade.network_aiming_vector = aim_valid ? aim_direction : event_data->aiming_vector;
                action_submit(unit_index, (const action_request *)&grenade_request);
                result = true;
                break;
            }
            case _simulation_throw_type_equipment: {
                memset(&throw_request, 0, sizeof(throw_request));
                memset(&throw_request, 0, sizeof(throw_request));
                throw_request.type = _action_equipment;
                throw_request.equipment.spawner_object_definition_index = event_data->grenade_type;
                throw_request.equipment.network_throw_immediate = true;
                throw_request.equipment.network_death_equipment = forced;
                throw_request.equipment.network_aiming_origin = event_data->aiming_origin;
                throw_request.equipment.network_aiming_vector = aim_valid ? aim_direction : event_data->aiming_vector;
                action_submit(unit_index, (const action_request *)&throw_request);
                result = true;
                break;
            }
            }
        }
    }
    return result;
}


// @address 0x4491a0 ?event_payload_decode@c_simulation_unit_melee_damage_event_definition@@UAA_NJPAXPAVc_bitstream@@_N@Z
bool c_simulation_unit_melee_damage_event_definition::event_payload_decode(long payload_size, void *payload, c_bitstream *packet, bool decode_for_network)
{
    s_simulation_unit_melee_damage_event_data *event_data = (s_simulation_unit_melee_damage_event_data *)payload;
    ::simulation_read_quantized_position(packet, &event_data->impact_point, 12, 0);
    long direction = packet->read_integer("direction", 19);
    bitstream_read_unit_vector(direction, &event_data->impact_normal);
    event_data->damage_definition_index = simulation_read_definition_index("damage-definition-index", packet);
    if (packet->read_bool("clang-damage-definition-exists"))
        event_data->clang_damage_definition_index = simulation_read_definition_index("clang-damage-definition-index", packet);
    else
        event_data->clang_damage_definition_index = -1;
    if (packet->read_bool("breakable-surface-exists")) {
        event_data->breakable_surface_index = (short)packet->read_integer("breakable-surface-index", 8);
        event_data->breakable_surface_set_index = (short)packet->read_integer("breakable-surface-set-index", 11);
        if (packet->read_bool("instanced-geometry-instance-exists"))
            event_data->instanced_geometry_instance_index = packet->read_integer("instanced-geometry-instance-index", 12);
        else
            event_data->instanced_geometry_instance_index = -1;
        event_data->surface_index = packet->read_integer("surface-index", 17);
    } else {
        event_data->breakable_surface_index = -1;
        event_data->breakable_surface_set_index = -1;
        event_data->instanced_geometry_instance_index = -1;
        event_data->surface_index = -1;
    }
    event_data->global_material_index = packet->read_integer("global-material-index", 8) - 1;
    event_data->object_material_index = packet->read_integer("object-material-index", 6) - 1;
    event_data->scale = dequantize_real(packet->read_integer("scale", 8), 0.0f, k_simulation_game_units_quantize_maximum, 8, false);
    event_data->damage_reporting_info = (unsigned char)packet->read_integer("damage-reporting-info", 8);
    return true;
}

class c_motor_task;

namespace {
static __forceinline void simulation_game_units_interrupt_action(long unit_index, long action)
{
    c_motor_task *task = motor_task_find_by_action(unit_index, (e_action)action);
    if (task)
        motor_system_interrupted(unit_index, task, true);
}
}

// @address 0x449a30 ?apply_game_event@c_simulation_unit_melee_initiate_event_definition@@UAA_NJPBJJPBX@Z
bool c_simulation_unit_melee_initiate_event_definition::apply_game_event(long reference_gamestate_count, const long *gamestate_indices, long payload_size, const void *payload)
{
    const s_simulation_unit_melee_initiate_event_data *event_data = (const s_simulation_unit_melee_initiate_event_data *)payload;
    long target_index = -1;
    long unit_index = simulation_gamestate_entity_get_object_index_type_safe(gamestate_indices[0], _object_mask_biped);
    if (gamestate_indices[1] != -1)
        target_index = simulation_gamestate_entity_get_object_index_type_safe(gamestate_indices[1], _object_mask_unit);
    if (unit_index != -1) {
        unit_datum *unit = (unit_datum *)object_get(unit_index);
        long melee_recovery_ticks = 0;
        long minimum_recovery_ticks = game_seconds_to_ticks_round(0.2f);
        if (unit->unit.player_index != -1)
            melee_recovery_ticks = player_get(unit->unit.player_index)->melee_suppression_timer;
        if (!unit->object.m_damage_flags.test(_object_dead_bit) && event_data->melee_prediction_type != _unit_melee_prediction_client) {
            bool predicted = false;
            if (game_globals->options.game_simulation == _game_simulation_distributed_client)
                predicted = true;
            if (predicted || melee_recovery_ticks < minimum_recovery_ticks) {
                action_request request;
                memset(&request, 0, sizeof(request));
                unit_datum *target_unit = (unit_datum *)object_get(unit_index);
                long current_weapon_index = simulation_game_units_unit_get_weapon(target_unit, target_unit->unit.current_weapon_index);
                long desired_weapon_index = simulation_game_units_unit_get_weapon(target_unit, target_unit->unit.secondary_weapon_index);
                if (current_weapon_index != -1)
                    simulation_weapon_prepare_for_interruption(current_weapon_index, 1, false);
                if (desired_weapon_index != -1)
                    simulation_weapon_prepare_for_interruption(desired_weapon_index, 1, false);
                simulation_game_units_interrupt_action(unit_index, _action_primary_weapon_primary_reload);
                simulation_game_units_interrupt_action(unit_index, _action_primary_weapon_secondary_reload);
                simulation_game_units_interrupt_action(unit_index, _action_secondary_weapon_primary_reload);
                simulation_game_units_interrupt_action(unit_index, _action_secondary_weapon_secondary_reload);
                memset(&request, 0, sizeof(request));
                request.type = _action_melee_player;
                request.melee_player.melee_player_type = event_data->player_melee_type;
                request.melee_player.melee_prediction_type = event_data->melee_prediction_type;
                request.melee_player.ignore_melee_suppression_timer = true;
                request.melee_player.target_unit_override = true;
                request.melee_player.target_unit_index = target_index;
                action_submit(unit_index, (const action_request *)&request);
            }
        }
    }
    return false;
}



// @address 0x449d50 ?event_payload_encode@c_simulation_unit_melee_clang_event_definition@@UAAXJPBXPAVc_bitstream@@_N@Z
void c_simulation_unit_melee_clang_event_definition::event_payload_encode(long payload_size, const void *payload, c_bitstream *packet, bool encode_for_network)
{
    const s_simulation_unit_melee_clang_event_data *event_data = (const s_simulation_unit_melee_clang_event_data *)payload;
    simulation_write_definition_index("clang-effect-index", packet, event_data->clang_effect_index);
    simulation_write_quantized_position(packet, &event_data->position, 12, false, 0);
    packet->write_integer("direction", quantize_unit_vector3d(&event_data->forward), 19);
}

// @address 0x449dc8 ?event_payload_decode@c_simulation_unit_melee_clang_event_definition@@UAA_NJPAXPAVc_bitstream@@_N@Z
bool c_simulation_unit_melee_clang_event_definition::event_payload_decode(long payload_size, void *payload, c_bitstream *packet, bool decode_for_network)
{
    s_simulation_unit_melee_clang_event_data *event_data = (s_simulation_unit_melee_clang_event_data *)payload;
    event_data->clang_effect_index = simulation_read_definition_index("clang-effect-index", packet);
    ::simulation_read_quantized_position(packet, &event_data->position, 12, 0);
    long direction = packet->read_integer("direction", 19);
    bitstream_read_unit_vector(direction, &event_data->forward);
    return true;
}

// @address 0x449e40 ?apply_game_event@c_simulation_unit_melee_clang_event_definition@@UAA_NJPBJJPBX@Z
bool c_simulation_unit_melee_clang_event_definition::apply_game_event(long reference_gamestate_count, const long *gamestate_indices, long payload_size, const void *payload)
{
    const s_simulation_unit_melee_clang_event_data *event_data = (const s_simulation_unit_melee_clang_event_data *)payload;
    bool result = false;
    long definition_index = event_data->clang_effect_index;
    if (tag_try_and_get_unsafe('effe', definition_index)) {
        effect_new_from_point_vector(definition_index, &event_data->position, &event_data->forward, global_up3d, _match_all_markers, _effect_deterministic, NULL, NULL);
        result = true;
    }
    return result;
}

// @address 0x44a110 ?apply_game_event@c_simulation_vehicle_trick_event_definition@@UAA_NJPBJJPBX@Z
bool c_simulation_vehicle_trick_event_definition::apply_game_event(long reference_gamestate_count, const long *gamestate_indices, long payload_size, const void *payload)
{
    const s_simulation_vehicle_trick_event_data *event_data = (const s_simulation_vehicle_trick_event_data *)payload;
    bool result = false;
    long vehicle_index = simulation_gamestate_entity_get_object_index_type_safe(gamestate_indices[0], _object_mask_vehicle);
    if (vehicle_index != -1) {
        if (event_data->vehicle_trick_type >= 0 && event_data->vehicle_trick_type < k_vehicle_trick_type_count) {
            if (vehicle_get_type(vehicle_index) == _vehicle_type_alien_fighter) {
                vehicle_datum *vehicle = (vehicle_datum *)object_get(vehicle_index);
                vehicle->vehicle.get_alien_fighter()->start_trick(vehicle_index, (e_vehicle_trick_type)event_data->vehicle_trick_type);
            }
            result = true;
        }
    }
    return result;
}


namespace {
static __forceinline void simulation_game_units_write_quantized_real(c_bitstream *packet, const char *debug_string, float value, float min_value,
    float max_value, long size_in_bits, bool exact_midpoint, bool exact_endpoints)
{
    packet->write_integer(debug_string, quantize_real(value, min_value, max_value, size_in_bits, exact_midpoint, exact_endpoints), size_in_bits);
    packet->m_potential_bit_position += size_in_bits;
}
static __forceinline void simulation_game_units_weapon_set_encode(c_bitstream *packet, const s_unit_weapon_set *weapon_set)
{
    packet->write_integer("desired-weapon-set-identifier", weapon_set->set_identifier + 1, 5);
    packet->write_integer("desired-primary-weapon", weapon_set->weapon_indices[0] + 1, 3);
    packet->write_integer("desired-secondary-weapon", weapon_set->weapon_indices[1] + 1, 3);
}
}


// @address 0x446d20 ?entity_update_encode@c_simulation_unit_entity_definition@@UAA_N_NKPAKJPBXPBUs_simulation_view_telemetry_data@@PAVc_bitstream@@J0@Z
bool c_simulation_unit_entity_definition::entity_update_encode(bool initial_update, unsigned long update_mask,
    unsigned long *update_mask_written, long state_data_size, const void *state_data, const s_simulation_view_telemetry_data *telemetry_data,
    c_bitstream *packet, long must_leave_space_bits, bool encode_for_network)
{
    const s_simulation_unit_state_data *state = (const s_simulation_unit_state_data *)state_data;
    bool result = false;
    if (object_update_encode(initial_update, update_mask & 0x3fff, update_mask_written, telemetry_data,
            (const s_simulation_object_state_data *)state, packet, must_leave_space_bits + 18, ensure_object_position_update_quantization_inside_bsp(), encode_for_network))
    {
        c_entity_update_encode_helper helper;
        if (helper.make_room_for_update(packet, must_leave_space_bits, 14, 18, update_mask & 0xffffc000)) {
            if (helper.write_component_header(14, "control-exists")) {
                packet->write_bool("controlling-player-exists", state->controlling_player_absolute_index != -1);
                if (state->controlling_player_absolute_index != -1)
                    packet->write_integer("controlling-player-index", state->controlling_player_absolute_index, 4);
                packet->write_bool("controlling-actor-exists", state->controlling_simulation_actor_index != -1);
                if (state->controlling_simulation_actor_index != -1)
                    packet->write_integer("controlling-actor-index", state->controlling_simulation_actor_index, 4);
                packet->write_bool("controlling-actor-squad-index-exists", state->controlling_simulation_actor_squad_index != -1);
                if (state->controlling_simulation_actor_squad_index != -1)
                    packet->write_integer("controlling-actor-squad-index", state->controlling_simulation_actor_squad_index, 9);
                packet->write_bool("controlling-actor-fire-team-index-exists", state->controlling_simulation_actor_fire_team_index != -1);
                if (state->controlling_simulation_actor_fire_team_index != -1)
                    packet->write_integer("controlling-actor-fire-team-index", state->controlling_simulation_actor_fire_team_index, 5);
                packet->write_bool("controlling-actor-starting-location-index-exists", state->controlling_simulation_actor_starting_location_index != -1);
                if (state->controlling_simulation_actor_starting_location_index != -1)
                    packet->write_integer("controlling-actor-starting-location-index", state->controlling_simulation_actor_starting_location_index, 5);
            }
            helper.finish_component();
            if (helper.write_component_header(15, "parent-vehicle-exists")) {
                if (encode_for_network) {
                    long parent_vehicle_entity_index = state->parent_vehicle_entity_index;
                    bool parent_vehicle_active = true;
                    if (parent_vehicle_entity_index != -1 && telemetry_data)
                        parent_vehicle_active = telemetry_data->provider->entity_is_active(parent_vehicle_entity_index);
                    if (parent_vehicle_active) {
                        packet->write_bool("parent-vehicle-exists", parent_vehicle_entity_index != -1);
                        if (state->parent_vehicle_entity_index != -1) {
                            replication_entity_index_encode(packet, state->parent_vehicle_entity_index);
                            packet->write_integer("parent-seat", state->parent_seat_index, 6);
                        }
                    } else {
                        helper.skip_component();
                    }
                } else {
                    packet->write_bool("parent-gamestate-exists", state->parent_vehicle_gamestate_index != -1);
                    if (state->parent_vehicle_gamestate_index != -1) {
                        packet->write_integer("parent-gamestate-index", state->parent_vehicle_gamestate_index, 32);
                        packet->write_integer("parent-seat", state->parent_seat_index, 6);
                    }
                }
            }
            helper.finish_component();
            if (helper.write_component_header(16, "desired-aiming-vector-exists"))
                packet->write_integer("desired-aiming-vector", quantize_unit_vector3d(&state->desired_aiming_vector), 19);
            helper.finish_component();
            if (helper.write_component_header(17, "desired-weapon-set-exists"))
                simulation_game_units_weapon_set_encode(packet, &state->desired_weapon_set);
            helper.finish_component();
            for (long weapon_index = 0; weapon_index < 4; weapon_index++) {
                if (helper.write_component_header(18 + weapon_index, "weapon-type-exists")) {
                    const s_simulation_unit_weapon_state_data *weapon = &state->weapons[weapon_index];
                    simulation_write_definition_index("weapon-definition-index", packet, weapon->weapon_definition_index);
                    packet->write_integer("multiplayer-weapon-identifier", weapon->multiplayer_weapon_identifier + 1, 4);
                    packet->write_integer("simulation-weapon-identifier", weapon->simulation_weapon_identifier, 12);
                    simulation_game_units_weapon_set_encode(packet, &state->desired_weapon_set);
                }
                helper.finish_component();
                if (helper.write_component_header(22 + weapon_index, "weapon-state-exists")) {
                    const s_simulation_unit_weapon_state_data *weapon = &state->weapons[weapon_index];
                    packet->write_integer("rounds-loaded", weapon->rounds_loaded, 8);
                    packet->write_integer("rounds-inventory", weapon->rounds_inventory, 11);
                    simulation_game_units_write_quantized_real(packet, "age", weapon->age, k_simulation_game_units_quantize_minimum,
                        k_simulation_game_units_quantize_maximum, 7, true, false);
                }
                helper.finish_component();
            }
            if (helper.write_component_header(26, "grenade-counts-exists"))
                packet->write_raw_data("grenade-counts", state->grenade_counts, 32);
            helper.finish_component();
            if (helper.write_component_header(27, "active-camo-exists")) {
                packet->write_bool("active-camo-active", state->active_camouflage_active);
                simulation_game_units_write_quantized_real(packet, "active-camo-maximum", state->active_camouflage_maximum,
                    k_simulation_game_units_quantize_minimum, k_simulation_game_units_quantize_maximum, 6, true, false);
                simulation_game_units_write_quantized_real(packet, "active-camo", state->active_camouflage,
                    k_simulation_game_units_quantize_minimum, k_simulation_game_units_quantize_maximum, 6, true, false);
                simulation_game_units_write_quantized_real(packet, "active-camo-regrowth", state->active_camouflage_regrowth_rate,
                    k_simulation_game_units_quantize_minimum, k_simulation_game_units_quantize_maximum, 6, true, false);
            }
            helper.finish_component();
            if (helper.write_component_header(28, "equipment-exists"))
                simulation_write_definition_index("equipment-definition-index", packet, state->equipment_definition_index);
            helper.finish_component();
            if (helper.write_component_header(29, "hud-info-exists")) {
                packet->write_bool("tracked-target", state->tracked_target);
                packet->write_bool("locked-target", state->locked_target);
            }
            helper.finish_component();
            if (helper.write_component_header(30, "map-editor-flags-exist"))
                packet->write_integer("map-editor-flags", state->map_editor_helper_flags, 8);
            helper.finish_component();
            if (helper.write_component_header(31, "control-context-identifier-exists"))
                packet->write_integer("control-context-identifier", state->control_context_identifier, 4);
            helper.finish_component();
            helper.finish_update(update_mask_written);
            result = true;
        }
    }
    return result;
}




// @address 0x447418 ?entity_update_decode@c_simulation_unit_entity_definition@@UAA_N_NPAKJPAXPAVc_bitstream@@0@Z
bool c_simulation_unit_entity_definition::entity_update_decode(
    bool initial_update, unsigned long *update_mask, long state_data_size, void *state_data, c_bitstream *packet, bool decode_for_network)
{
    s_simulation_unit_state_data *state = (s_simulation_unit_state_data *)state_data;
    bool valid = true;
    valid = object_update_decode(initial_update, update_mask, (s_simulation_object_state_data *)state, packet, decode_for_network) && valid;
    if (packet->read_bool("control-exists")) {
        if (packet->read_bool("controlling-player-exists")) {
            state->controlling_player_absolute_index = (short)packet->read_integer("controlling-player-index", 4);
            valid = valid && state->controlling_player_absolute_index >= 0 && state->controlling_player_absolute_index <= 16;
        } else {
            state->controlling_player_absolute_index = -1;
        }
        if (packet->read_bool("controlling-actor-exists")) {
            state->controlling_simulation_actor_index = (short)packet->read_integer("controlling-actor-index", 4);
            valid = valid && state->controlling_simulation_actor_index >= 0 && state->controlling_simulation_actor_index <= 16;
        } else {
            state->controlling_simulation_actor_index = -1;
        }
        if (packet->read_bool("controlling-actor-squad-index-exists")) {
            state->controlling_simulation_actor_squad_index = (short)packet->read_integer("controlling-actor-squad-index", 9);
            valid = valid && state->controlling_simulation_actor_squad_index >= 0 && state->controlling_simulation_actor_squad_index < 335;
        } else {
            state->controlling_simulation_actor_squad_index = -1;
        }
        if (packet->read_bool("controlling-actor-fire-team-index-exists")) {
            state->controlling_simulation_actor_fire_team_index = (short)packet->read_integer("controlling-actor-fire-team-index", 5);
            valid = valid && state->controlling_simulation_actor_fire_team_index != -1;
        } else {
            state->controlling_simulation_actor_fire_team_index = -1;
        }
        if (packet->read_bool("controlling-actor-starting-location-index-exists")) {
            state->controlling_simulation_actor_starting_location_index = (short)packet->read_integer("controlling-actor-starting-location-index", 5);
            valid = valid && state->controlling_simulation_actor_starting_location_index != -1;
        } else {
            state->controlling_simulation_actor_starting_location_index = -1;
        }
        valid = valid && (state->controlling_player_absolute_index == -1 || state->controlling_simulation_actor_index == -1);
        *update_mask |= FLAG(_simulation_unit_update_control_bit);
    }
    if (packet->read_bool("parent-vehicle-exists")) {
        if (packet->read_bool("parent-vehicle-exists")) {
            if (decode_for_network)
                replication_entity_index_decode(packet, &state->parent_vehicle_entity_index);
            else
                state->parent_vehicle_gamestate_index = packet->read_integer("parent-gamestate-index", 32);
            state->parent_seat_index = (short)packet->read_integer("parent-seat", 6);
        } else {
            state->parent_vehicle_gamestate_index = -1;
            state->parent_vehicle_entity_index = -1;
            state->parent_seat_index = -1;
        }
        *update_mask |= FLAG(_simulation_unit_update_parent_vehicle_bit);
        if ((decode_for_network && state->parent_vehicle_entity_index == -1) || (!decode_for_network && state->parent_vehicle_gamestate_index == -1))
            valid = valid && state->parent_seat_index == -1;
        else
            valid = valid && state->parent_seat_index >= 0 && state->parent_seat_index < 64;
    }
    if (packet->read_bool("desired-aiming-vector-exists")) {
        long desired_aiming_vector = packet->read_integer("desired-aiming-vector", 19);
        bitstream_read_unit_vector(desired_aiming_vector, &state->desired_aiming_vector);
        *update_mask |= FLAG(_simulation_unit_update_desired_aiming_vector_bit);
        valid = valid && ::valid_real_normal3d(&state->desired_aiming_vector);
    }
    if (packet->read_bool("desired-weapon-set-exists")) {
        state->desired_weapon_set.set_identifier = (short)(packet->read_integer("desired-weapon-set-identifier", 5) - 1);
        state->desired_weapon_set.weapon_indices[0] = (signed char)(packet->read_integer("desired-primary-weapon", 3) - 1);
        state->desired_weapon_set.weapon_indices[1] = (signed char)(packet->read_integer("desired-secondary-weapon", 3) - 1);
        *update_mask |= FLAG(_simulation_unit_update_desired_weapon_bit);
        if (state->desired_weapon_set.weapon_indices[0] != -1 &&
            state->desired_weapon_set.weapon_indices[0] == state->desired_weapon_set.weapon_indices[1])
            valid = false;
    }
    for (long weapon_index = 0; weapon_index < 4; weapon_index++) {
        s_simulation_unit_weapon_state_data *weapon = &state->weapons[weapon_index];
        if (packet->read_bool("weapon-type-exists")) {
            weapon->weapon_definition_index = simulation_read_definition_index("weapon-definition-index", packet);
            weapon->multiplayer_weapon_identifier = (short)(packet->read_integer("multiplayer-weapon-identifier", 4) - 1);
            weapon->simulation_weapon_identifier = (short)packet->read_integer("simulation-weapon-identifier", 12);
            *update_mask |= 1 << (18 + weapon_index);
            bool weapon_valid = valid && (weapon->weapon_definition_index == -1 || weapon->weapon_definition_index != -1);
            valid = weapon_valid &
                (weapon->multiplayer_weapon_identifier == -1 ||
                    (weapon->multiplayer_weapon_identifier >= 0 && weapon->multiplayer_weapon_identifier < 9));
            state->desired_weapon_set.set_identifier = (short)(packet->read_integer("desired-weapon-set-identifier", 5) - 1);
            state->desired_weapon_set.weapon_indices[0] = (signed char)(packet->read_integer("desired-primary-weapon", 3) - 1);
            state->desired_weapon_set.weapon_indices[1] = (signed char)(packet->read_integer("desired-secondary-weapon", 3) - 1);
            if (state->desired_weapon_set.weapon_indices[0] != -1 &&
                state->desired_weapon_set.weapon_indices[0] == state->desired_weapon_set.weapon_indices[1])
                valid = false;
        }
        if (packet->read_bool("weapon-state-exists")) {
            weapon->rounds_loaded = (short)packet->read_integer("rounds-loaded", 8);
            weapon->rounds_inventory = (short)packet->read_integer("rounds-inventory", 11);
            weapon->age = dequantize_real(packet->read_integer("age", 7), k_simulation_game_units_quantize_minimum,
                k_simulation_game_units_quantize_maximum, 7, true);
            *update_mask |= 1 << (22 + weapon_index);
        }
    }
    if (packet->read_bool("grenade-counts-exists")) {
        simulation_unit_read_raw_data(packet, "grenade-counts", state->grenade_counts, 32);
        *update_mask |= 1 << _simulation_unit_update_grenade_counts_bit;
        valid = valid && state->grenade_counts[_unit_grenade_human_fragmentation] < 128;
        valid = valid && state->grenade_counts[_unit_grenade_covenant_plasma] < 128;
        valid = valid && state->grenade_counts[_unit_grenade_brute_claymore] < 128;
        valid = valid && state->grenade_counts[_unit_grenade_firebomb] < 128;
    }
    if (packet->read_bool("active-camo-exists")) {
        state->active_camouflage_active = packet->read_bool("active-camo-active");
        state->active_camouflage_maximum = dequantize_real(packet->read_integer("active-camo-maximum", 6),
            k_simulation_game_units_quantize_minimum, k_simulation_game_units_quantize_maximum, 6, true);
        state->active_camouflage = dequantize_real(packet->read_integer("active-camo", 6),
            k_simulation_game_units_quantize_minimum, k_simulation_game_units_quantize_maximum, 6, true);
        state->active_camouflage_regrowth_rate = dequantize_real(packet->read_integer("active-camo-regrowth", 6), k_simulation_game_units_quantize_minimum,
            k_simulation_game_units_quantize_maximum, 6, true);
        *update_mask |= 1 << _simulation_unit_update_active_camouflage_bit;
    }
    if (packet->read_bool("equipment-exists")) {
        state->equipment_definition_index = simulation_read_definition_index("equipment-definition-index", packet);
        *update_mask |= 1 << _simulation_unit_update_equipment_bit;
    }
    if (packet->read_bool("hud-info-exists")) {
        state->tracked_target = packet->read_bool("tracked-target");
        state->locked_target = packet->read_bool("locked-target");
        *update_mask |= 1 << _simulation_unit_update_hud_info_bit;
    }
    if (packet->read_bool("map-editor-flags-exist")) {
        state->map_editor_helper_flags = (signed char)packet->read_integer("map-editor-flags", 8);
        *update_mask |= 1 << _simulation_unit_update_map_editor_flags_bit;
    }
    if (packet->read_bool("control-context-identifier-exists")) {
        state->control_context_identifier = (unsigned char)packet->read_integer("control-context-identifier", 4);
        *update_mask |= 1 << _simulation_unit_update_control_context_bit;
    }
    return valid && !packet->overflowed();
}

// @address 0x447cb0 ?entity_state_lossy_compare@c_simulation_unit_entity_definition@@UAA_NPAX0J@Z
bool c_simulation_unit_entity_definition::entity_state_lossy_compare(void *state_data_a, void *state_data_b, long state_data_size)
{
    s_simulation_unit_state_data *first_state = (s_simulation_unit_state_data *)state_data_a;
    s_simulation_unit_state_data *second_state = (s_simulation_unit_state_data *)state_data_b;
    bool result = c_simulation_object_entity_definition::object_state_compare((s_simulation_object_state_data *)state_data_a, (s_simulation_object_state_data *)state_data_b)
        && c_bitstream::compare_unit_vectors(&first_state->desired_aiming_vector, &second_state->desired_aiming_vector);
    second_state->desired_aiming_vector = *global_zero_vector3d;
    first_state->desired_aiming_vector = second_state->desired_aiming_vector;
    for (long weapon_index = 0; weapon_index < 4; weapon_index++) {
        result = result &&
            c_bitstream::compare_quantized_reals(first_state->weapons[weapon_index].age, second_state->weapons[weapon_index].age,
                k_simulation_game_units_quantize_minimum, k_simulation_game_units_quantize_maximum, 7, true, false);
        second_state->weapons[weapon_index].age = 0.0f;
        first_state->weapons[weapon_index].age = 0.0f;
    }
    result = result &&
        c_bitstream::compare_quantized_reals(first_state->active_camouflage_maximum, second_state->active_camouflage_maximum,
            k_simulation_game_units_quantize_minimum, k_simulation_game_units_quantize_maximum, 6, true, false);
    second_state->active_camouflage_maximum = 0.0f;
    first_state->active_camouflage_maximum = 0.0f;
    result = result &&
        c_bitstream::compare_quantized_reals(first_state->active_camouflage, second_state->active_camouflage,
            k_simulation_game_units_quantize_minimum, k_simulation_game_units_quantize_maximum, 6, true, false);
    second_state->active_camouflage = 0.0f;
    first_state->active_camouflage = 0.0f;
    result = result &&
        c_bitstream::compare_quantized_reals(first_state->active_camouflage_regrowth_rate, second_state->active_camouflage_regrowth_rate,
            k_simulation_game_units_quantize_minimum, k_simulation_game_units_quantize_maximum, 6, true, false);
    second_state->active_camouflage_regrowth_rate = 0.0f;
    first_state->active_camouflage_regrowth_rate = 0.0f;
    return result;
}

static __forceinline void simulation_game_units_item_message(c_player_output_user_iterator *iterator, long definition_index)
{
    long user_index = iterator->m_output_user_index; if (tls_player_mapping_globals()->active_output_user_count < 2 && user_index >= 0 && user_index < 4) {
        const struct weapon_definition *definition =
            (const struct weapon_definition *)tag_get('weap', definition_index);
        chud_messaging_post(iterator->m_output_user_index, definition->item.picked_up_message, _chud_message_context_self);
    }
}

// @address 0x44a350 ?apply_game_event@c_simulation_unit_pickup_event_definition@@UAA_NJPBJJPBX@Z
bool c_simulation_unit_pickup_event_definition::apply_game_event(long reference_gamestate_count, const long *gamestate_indices, long payload_size,
    const void *payload)
{
    const s_simulation_unit_pickup_event_data *event = static_cast<const s_simulation_unit_pickup_event_data *>(payload);
    long unit_index = simulation_gamestate_entity_get_object_index_type_safe(gamestate_indices[0], _object_mask_unit);
    if (unit_index != -1) {
        unit_datum *unit = (unit_datum *)object_get(unit_index);
        long player = unit->unit.player_index;
        if (player != -1) {
            c_player_output_user_iterator iterator = {player, -1};
            if ((short)event->pickup_type == _simulation_unit_teleporter_blocked || (event->definition_index != -1 && tag_try_and_get_unsafe('item', event->definition_index))) {
                switch ((short)event->pickup_type) {
                case _simulation_unit_pickup_type_weapon:
                    while (iterator.next()) simulation_game_units_item_message(&iterator, event->definition_index);
                    break;
                case _simulation_unit_pickup_type_grenade:
                    while (iterator.next()) chud_picked_up_grenade(iterator.m_output_user_index, event->definition_index);
                    equipment_definition_handle_pickup(unit->unit.player_index, event->definition_index);
                    break;
                case _simulation_unit_pickup_type_ammo: {
                    const struct weapon_definition *definition =
                        (const struct weapon_definition *)tag_get('weap', event->definition_index);
                    if ((1 << definition->item.object.type) & _object_mask_weapon) {
                        if (definition->pickup_sound != -1 && player_get_first_output_user(player) != -1)
                            unspatialized_impulse_sound_new(definition->pickup_sound, 1.0f);
                    } else equipment_definition_handle_pickup(player, event->definition_index);
                    while (iterator.next()) chud_picked_up_ammunition(iterator.m_output_user_index, event->definition_index, event->count);
                    break;
                }
                case _simulation_unit_pickup_type_powerup:
                    while (iterator.next()) simulation_game_units_item_message(&iterator, event->definition_index);
                    equipment_definition_handle_pickup(unit->unit.player_index, event->definition_index);
                    break;
                case _simulation_unit_teleporter_blocked:
                    display_teleporter_blocked_message(player);
                    break;
                }
            }
        }
    }
    return false;
}

// @address 0x448aa0 ?event_payload_decode@c_simulation_unit_throw_release_event_definition@@UAA_NJPAXPAVc_bitstream@@_N@Z
bool c_simulation_unit_throw_release_event_definition::event_payload_decode(long payload_size, void *payload, c_bitstream *packet, bool decode_for_network)
{
    s_simulation_unit_throw_release_event_data *event_data = (s_simulation_unit_throw_release_event_data *)payload;
    bool success = true;
    event_data->throw_type = (short)packet->read_integer("unit-throw-type", 1);
    if (event_data->throw_type >= 0 && event_data->throw_type < k_simulation_throw_type_count) {
        switch (event_data->throw_type) {
        case _simulation_throw_type_grenade: event_data->grenade_type = packet->read_integer("grenade-type", 2); break;
        case _simulation_throw_type_equipment: event_data->grenade_type = simulation_read_definition_index("equipment-definition-index", packet); break;
        }
        ::simulation_read_quantized_position(packet, &event_data->aiming_origin, 16, 0);
        long aiming_quantization = (long)packet->read_integer("aiming-vector", 19);
        bitstream_read_unit_vector(aiming_quantization, &event_data->aiming_vector);
        event_data->target_valid = packet->read_bool("target-valid");
        if (event_data->target_valid) {
            if (decode_for_network) {
                replication_entity_index_decode(packet, &event_data->target_entity_index);
            } else {
                event_data->target_gamestate_index = (long)packet->read_integer("target-gamestate-index", 32);
            }
            if (packet->read_bool("target-model-valid")) {
                event_data->target_model_index = (long)packet->read_integer("model-target", 5);
            } else {
                event_data->target_model_index = -1;
            }
            packet->read_vector("lead-vector", &event_data->target_lead_vector, 0.01f, 15.0f, 8);
        } else {
            event_data->target_entity_index = -1;
            event_data->target_gamestate_index = -1;
            event_data->target_model_index = -1;
        }
        if (event_data->throw_type == _simulation_throw_type_grenade)
            success = event_data->grenade_type >= 0 && event_data->grenade_type < k_unit_grenade_types_count;
        else
            success = tag_try_and_get_unsafe('item', event_data->grenade_type) != 0;
    }
    return success;
}
typedef char simulation_unit_actor_datum_offset[(offsetof(unit_datum, unit.simulation_actor_index) == 0x170) ? 1 : -1];
typedef char simulation_unit_map_editor_offset[(offsetof(unit_datum, unit.map_editor_helper_flags) == 0x368) ? 1 : -1];
typedef char simulation_unit_context_offset[(offsetof(unit_datum, unit.control_context) == 0x208) ? 1 : -1];
typedef char simulation_unit_camo_level_offset[(offsetof(unit_datum, unit.active_camouflage_regrowth) == 0x364) ? 1 : -1];

static __forceinline long simulation_game_units_inventory_get_weapon(unit_datum *unit, short inventory_index)
{
    long weapon_index = -1;
    if (inventory_index != -1)
        weapon_index = unit->unit.weapon_object_indices[inventory_index];
    return weapon_index;
}


// @address 0x445868 ?handle_object_update@c_simulation_unit_entity_definition@@UAAKJKJPAX@Z
unsigned long c_simulation_unit_entity_definition::handle_object_update(
    long unit_index, unsigned long update_mask, long state_data_size, void *state_data_raw)
{
    s_simulation_unit_state_data *state = (s_simulation_unit_state_data *)state_data_raw;
    unit_datum *object = (unit_datum *)object_get_and_verify_type(unit_index, _object_mask_unit);
    unsigned long result = 0;
    unsigned long object_update_mask = update_mask & 0x3fff;
    result |= c_simulation_object_entity_definition::object_handle_update(unit_index, object_update_mask, (s_simulation_object_state_data *)state);
    if (TEST_BIT(update_mask, _simulation_unit_update_control_bit))
    {
        short player_absolute_index = -1;
        short simulation_actor_index = (short)object->unit.simulation_actor_index;
        short actor_squad_index = -1;
        short actor_starting_location_index = -1;
        short actor_fire_team_index = -1;
        if (object->unit.player_index != -1)
            player_absolute_index = (short)(object->unit.player_index & 0xffff);
        if (object->unit.actor_index != -1)
        {
            actor_datum *actor = datum_get<actor_datum>(actor_data, object->unit.actor_index);
            actor_squad_index = (short)actor->squad_index;
            actor_fire_team_index = actor->fire_team_index;
            actor_starting_location_index = actor->starting_location_index;
        }
        // a unit controlled by both a player and an actor keeps its current control values
        if ((player_absolute_index == -1 || simulation_actor_index == -1) &&
            (state->controlling_player_absolute_index != player_absolute_index || state->controlling_simulation_actor_index != simulation_actor_index ||
            state->controlling_simulation_actor_squad_index != actor_squad_index || state->controlling_simulation_actor_starting_location_index != actor_starting_location_index))
        {
            state->controlling_player_absolute_index = player_absolute_index;
            state->controlling_simulation_actor_index = simulation_actor_index;
            state->controlling_simulation_actor_squad_index = actor_squad_index;
            state->controlling_simulation_actor_fire_team_index = actor_fire_team_index;
            state->controlling_simulation_actor_starting_location_index = actor_starting_location_index;
            SET_BIT(result, _simulation_unit_update_control_bit, true);
        }
    }
    if (TEST_BIT(update_mask, _simulation_unit_update_parent_vehicle_bit))
    {
        long parent_entity_index = -1;
        short parent_seat_index = -1;
        if (object->object.parent_object_index != -1 && (unsigned short)object->unit.parent_seat_index != 0xffff)
        {
            parent_entity_index = simulation_object_get_authoritative_entity_internal(object->object.parent_object_index, false);
            if (parent_entity_index != -1)
                parent_seat_index = object->unit.parent_seat_index;
        }
        if (state->parent_vehicle_entity_index != parent_entity_index || state->parent_seat_index != parent_seat_index)
        {
            state->parent_vehicle_entity_index = parent_entity_index;
            state->parent_seat_index = parent_seat_index;
            SET_BIT(result, _simulation_unit_update_parent_vehicle_bit, true);
        }
    }
    if (TEST_BIT(update_mask, _simulation_unit_update_desired_aiming_vector_bit))
    {
        if (fabs(state->desired_aiming_vector.i - object->unit.desired_aiming_vector.i) >= 0.0001f ||
            fabs(state->desired_aiming_vector.j - object->unit.desired_aiming_vector.j) >= 0.0001f ||
            fabs(state->desired_aiming_vector.k - object->unit.desired_aiming_vector.k) >= 0.0001f)
        {
            state->desired_aiming_vector = object->unit.desired_aiming_vector;
            SET_BIT(result, _simulation_unit_update_desired_aiming_vector_bit, true);
        }
    }
    if (TEST_BIT(update_mask, _simulation_unit_update_desired_weapon_bit))
    {
        if (memcmp(&state->desired_weapon_set, &object->unit.desired_weapon_set, sizeof(s_unit_weapon_set)) != 0)
        {
            // match: 0x445868: use the aligned word view to retain the single-word copy.
            memcpy(&state->desired_weapon_set, &object->unit.desired_weapon_set_storage, sizeof(s_unit_weapon_set));
            SET_BIT(result, _simulation_unit_update_desired_weapon_bit, true);
        }
    }
    for (long weapon_index = 0; weapon_index < NUMBEROF(state->weapons); weapon_index++)
    {
        if (TEST_BIT(update_mask, weapon_index + 18) || TEST_BIT(update_mask, weapon_index + 22))
        {
            long weapon_object_index = unit_inventory_try_get_weapon(unit_index, (short)weapon_index);
            long definition_index = -1;
            short multiplayer_identifier = -1;
            short rounds_loaded = 0;
            long rounds_inventory = 0;
            long rounds_total = 0;
            float age = 0.0f;
            if (weapon_object_index != -1)
            {
                weapon_datum *weapon_object = (weapon_datum *)object_get_and_verify_type(weapon_object_index, _object_mask_weapon);
                const weapon_definition *weapon_definition =
                    (const ::weapon_definition *)tag_get('weap', weapon_object->definition_index);
                definition_index = weapon_object->definition_index;
                multiplayer_identifier = weapon_object->multiplayer_weapon_identifier;
                rounds_loaded = weapon_object->simulation_weapon_identifier;
                age = weapon_object->age;
                if (weapon_definition->magazines.count() > 0)
                {
                    weapon_magazine *magazine = &weapon_object->magazines[_weapon_magazine_primary];
                    rounds_inventory = magazine->rounds_loaded;
                    rounds_total = magazine->rounds_inventory;
                }
            }
            if (TEST_BIT(update_mask, weapon_index + 18))
            {
                if (state->weapons[weapon_index].weapon_definition_index != definition_index ||
                    state->weapons[weapon_index].multiplayer_weapon_identifier != multiplayer_identifier ||
                    state->weapons[weapon_index].simulation_weapon_identifier != rounds_loaded ||
                    memcmp(&state->desired_weapon_set, &object->unit.desired_weapon_set, sizeof(s_unit_weapon_set)) != 0)
                {
                    state->weapons[weapon_index].weapon_definition_index = definition_index;
                    state->weapons[weapon_index].multiplayer_weapon_identifier = multiplayer_identifier;
                    state->weapons[weapon_index].simulation_weapon_identifier = rounds_loaded;
                    memcpy(&state->desired_weapon_set, &object->unit.desired_weapon_set_storage, sizeof(s_unit_weapon_set));
                    SET_BIT(result, weapon_index + 18, true);
                }
            }
            if (TEST_BIT(update_mask, weapon_index + 22))
            {
                if (state->weapons[weapon_index].rounds_loaded != rounds_inventory ||
                    state->weapons[weapon_index].rounds_inventory != rounds_total || state->weapons[weapon_index].age != age)
                {
                    state->weapons[weapon_index].rounds_loaded = (short)rounds_inventory;
                    state->weapons[weapon_index].rounds_inventory = (short)rounds_total;
                    state->weapons[weapon_index].age = age;
                    SET_BIT(result, weapon_index + 22, true);
                }
            }
        }
    }
    if (TEST_BIT(update_mask, _simulation_unit_update_grenade_counts_bit))
    {
        memcpy(state->grenade_counts, &object->unit.grenade_counts, sizeof(state->grenade_counts));
        SET_BIT(result, _simulation_unit_update_grenade_counts_bit, true);
    }
    if (TEST_BIT(update_mask, _simulation_unit_update_active_camouflage_bit))
    {
        bool active_changed = false;
        bool maximum_changed = false;
        bool active_camouflage_changed = false;
        bool regrowth_rate_changed = false;
        float maximum = PIN(object->unit.active_camouflage_maximum, 0.0f, 1.0f);
        float active_camouflage = PIN(object->unit.active_camouflage, 0.0f, 1.0f);
        float regrowth_rate = PIN(object->unit.active_camouflage_regrowth, 0.0f, 1.0f);
        if (state->active_camouflage_active != object->unit.m_unit_flags.test(_unit_active_camouflaged_bit))
        {
            state->active_camouflage_active = object->unit.m_unit_flags.test(_unit_active_camouflaged_bit);
            active_changed = true;
        }
        if (state->active_camouflage_maximum != maximum)
        {
            state->active_camouflage_maximum = maximum;
            maximum_changed = true;
        }
        if (state->active_camouflage != active_camouflage)
        {
            state->active_camouflage = active_camouflage;
            active_camouflage_changed = true;
        }
        if (state->active_camouflage_regrowth_rate != regrowth_rate)
        {
            state->active_camouflage_regrowth_rate = regrowth_rate;
            regrowth_rate_changed = true;
        }
        if (active_changed || maximum_changed || active_camouflage_changed || regrowth_rate_changed)
            SET_BIT(result, _simulation_unit_update_active_camouflage_bit, true);
    }
    if (TEST_BIT(update_mask, _simulation_unit_update_equipment_bit))
    {
        long equipment_definition_index = -1;
        long equipment_index = -1;
        if (object->unit.equipment_object_index != -1)
        {
            equipment_definition_index =
                ((unit_datum *)object_get_and_verify_type(object->unit.equipment_object_index, _object_mask_all))
                    ->object.definition_index;
            equipment_index = object->unit.equipment_pickup_time;
        }
        if (state->equipment_definition_index != equipment_definition_index || state->equipment_pickup_time != equipment_index)
        {
            state->equipment_definition_index = equipment_definition_index;
            state->equipment_pickup_time = equipment_index;
            SET_BIT(result, _simulation_unit_update_equipment_bit, true);
        }
    }
    if (TEST_BIT(update_mask, _simulation_unit_update_hud_info_bit))
    {
        bool hud_a = false;
        bool hud_b = false;
        if (object->unit.player_index != -1)
        {
            player_datum *player = player_get(object->unit.player_index);
            hud_a = TEST_BIT(player->flags, _player_is_tracked_target_bit);
            hud_b = TEST_BIT(player->flags, _player_is_locked_target_bit);
        }
        if (state->tracked_target != hud_a || state->locked_target != hud_b)
        {
            state->tracked_target = hud_a;
            state->locked_target = hud_b;
            SET_BIT(result, _simulation_unit_update_hud_info_bit, true);
        }
    }
    if (TEST_BIT(update_mask, _simulation_unit_update_map_editor_flags_bit))
    {
        if (state->map_editor_helper_flags != object->unit.map_editor_helper_flags.get_unsafe())
        {
            state->map_editor_helper_flags = object->unit.map_editor_helper_flags.get_unsafe();
            SET_BIT(result, _simulation_unit_update_map_editor_flags_bit, true);
        }
    }
    if (TEST_BIT(update_mask, _simulation_unit_update_control_context_bit))
    {
        if (state->control_context_identifier != object->unit.control_context.get_unsafe())
        {
            state->control_context_identifier = object->unit.control_context.get_unsafe();
            SET_BIT(result, _simulation_unit_update_control_context_bit, true);
        }
    }
    return result;
}


namespace {
static __forceinline long simulation_game_units_first_bsp_index(unsigned long mask)
{
    unsigned long first_bit = mask & -mask;
    return 31 - _CountLeadingZeros(first_bit);
}
static __forceinline s_global_material_definition *simulation_game_units_melee_get_material(short material_index)
{
    s_global_material_definition *result = 0;
    if (material_index != -1 && material_index >= 0 && material_index < global_game_globals->material_count)
        result = &((s_global_material_definition *)global_game_globals->global_materials.address)[material_index];
    return result;
}
}

// @address 0x449338 ?apply_game_event@c_simulation_unit_melee_damage_event_definition@@UAA_NJPBJJPBX@Z
bool c_simulation_unit_melee_damage_event_definition::apply_game_event(long reference_gamestate_count, const long *gamestate_indices, long payload_size, const void *payload)
{
    const s_simulation_unit_melee_damage_event_data *event_data = (const s_simulation_unit_melee_damage_event_data *)payload;
    bool result = false;
    long target_index = -1;
    short material_index = -1;
    long unit_index = simulation_gamestate_entity_get_object_index_type_safe(gamestate_indices[0], _object_mask_biped);
    if (gamestate_indices[1] != -1)
        target_index = simulation_gamestate_entity_get_object_index(gamestate_indices[1]);
    long bsp_index = simulation_game_units_first_bsp_index(g_active_structure_bsp_mask);
    long breakable_surface_a = event_data->breakable_surface_set_index;
    long variant_index = event_data->instanced_geometry_instance_index;
    long set_index = event_data->surface_index;
    long breakable_surface_b = event_data->breakable_surface_index;
    if (breakable_surface_b != -1 && breakable_surface_valid(bsp_index, variant_index, breakable_surface_a, breakable_surface_b, set_index) == 0) {
        breakable_surface_b = -1;
        breakable_surface_a = -1;
        variant_index = -1;
        set_index = -1;
        bsp_index = -1;
    }
    unsigned char reporting_info = event_data->damage_reporting_info;
    if ((unsigned long)(reporting_info & ~3) >= 244)
        reporting_info = reporting_info & 3;
    short event_material = event_data->global_material_index;
    if (event_material != -1) {
        if (event_material >= 0 && event_material < global_game_globals->material_count)
            material_index = event_material;
    } else {
        material_index = -1;
    }
    s_global_material_definition *checked_material = simulation_game_units_melee_get_material(material_index);
    if (checked_material == 0)
        material_index = k_global_material_type_invalid.m_index;
    if (unit_index != -1) {
        unit_datum *target;
        if (target_index != -1)
            target = (unit_datum *)object_get(target_index);
        else
            target = 0;
        unit_datum *unit = (unit_datum *)object_get(unit_index);
        s_action_state *action = (s_action_state *)object_header_block_get(unit, &unit->unit.action);
        if (!unit->object.m_damage_flags.test(_object_dead_bit)) {
            long damage_definition_index = event_data->damage_definition_index;
            if (damage_definition_index == -1 || tag_try_and_get_unsafe('jpt!', damage_definition_index) != 0) {
                long clang_damage_definition_index = event_data->clang_damage_definition_index;
                if (clang_damage_definition_index == -1 || tag_try_and_get_unsafe('jpt!', clang_damage_definition_index) != 0) {
                    do {
                    if (target_index != -1) {
                        float reach = target->object.bounding_sphere_radius + 2.0f;
                        real_vector3d vector;
                        vector_from_points3d(&unit->object.bounding_sphere_center, &target->object.bounding_sphere_center, &vector);
                        // c2 sorts this sum by scalarized field id, which follows first direct reference: keep i, k, j
                        if (vector.i * vector.i + vector.k * vector.k + vector.j * vector.j > reach * reach)
                            break;
                    }
                    {
                        if (!action_executing(unit_index, _action_melee_player) || action->player_melee_resolved == 0) {
                            if (action->last_player_melee_resolved_time == -1
                                || game_time_globals->time - action->last_player_melee_resolved_time >= game_seconds_to_ticks_round(0.3f)) {
                                // TU2: from determinism version 2 on, a silent melee within half a second of the last one
                                // only lands if the player's melee recovery is under 0.2 seconds
                                bool melee_allowed = true;
                                if (game_globals->options.determinism_version > 1
                                    && !action_executing(unit_index, _action_melee_player)
                                    && action->player_melee_resolved
                                    && action->last_player_melee_resolved_time != -1
                                    && game_time_globals->time - action->last_player_melee_resolved_time < game_seconds_to_ticks_round(0.5f)) {
                                    long minimum_recovery_ticks = game_seconds_to_ticks_round(0.2f);
                                    long melee_recovery_ticks = 0;
                                    if (unit->unit.player_index != -1)
                                        melee_recovery_ticks = player_get(unit->unit.player_index)->melee_suppression_timer;
                                    if (melee_recovery_ticks >= minimum_recovery_ticks)
                                        melee_allowed = false;
                                }
                                if (melee_allowed) {
                                s_unit_player_melee_damage_target damage_target;
                                damage_target.global_material_type.m_index = -1;
                                memset(&damage_target, 0, sizeof(damage_target));
                                bool valid_a = false;
                                bool valid_b = false;
                                damage_target.structure_bsp_index = -1;
                                damage_target.object_index = -1;
                                damage_target.breakable_surface_set_index = -1;
                                damage_target.breakable_surface_index = -1;
                                damage_target.instanced_geometry_instance_index = -1;
                                damage_target.surface_index = -1;
                                damage_target.object_material_index = -1;
                                memset(&damage_target, 0, sizeof(damage_target));
                                s_damage_owner owner;
                                if (unit->unit.player_index == -1 && unit->unit.last_player_index != -1) {
                                    owner.set(unit_index, unit->unit.last_player_index, unit->unit.team_index);
                                } else {
                                    damage_compute_damage_owner_from_object_index(unit_index, &owner);
                                }
                                damage_target.scale = event_data->scale;
                                damage_target.structure_bsp_index = bsp_index;
                                damage_target.object_index = target_index;
                                damage_target.impact_point = event_data->impact_point;
                                damage_target.breakable_surface_index = (short)breakable_surface_b;
                                damage_target.breakable_surface_set_index = (short)breakable_surface_a;
                                damage_target.instanced_geometry_instance_index = variant_index;
                                damage_target.surface_index = set_index;
                                damage_target.global_material_type.m_index = material_index;
                                damage_target.damage_reporting_info = (unsigned char)reporting_info;
                                damage_target.object_material_index = event_data->object_material_index;
                                damage_target.impact_normal = event_data->impact_normal;
                                unit_determine_melee_contest(unit_index, damage_definition_index, clang_damage_definition_index,
                                    &owner, &damage_target, &valid_a, &valid_b);
                                s_global_material_definition *material = simulation_game_units_melee_get_material(material_index);

                                long effect_index;
                                if (valid_b)
                                    effect_index = event_data->clang_damage_definition_index;
                                else
                                    effect_index = event_data->damage_definition_index;
                                if (material != 0 && effect_index != -1)
                                {
                                    c_global_material_type material_type;
                                    material_type.m_index = material_index;
                                    unit_cause_melee_damage_response(unit_index, effect_index, -1, target_index, material_type, 0, 0);
                                }
                                unit_resolve_melee_attack(unit_index, event_data->damage_definition_index,
                                    event_data->clang_damage_definition_index, &owner, &damage_target, valid_a, valid_b);
                                } // melee_allowed
                            }
                        }
                    }
                    } while (0);
                }
            }
        }
        unit_set_melee_attack_resolved(unit_index);
    }
    return result;
}

static __forceinline const s_datum_header *simulation_game_units_player_try_and_get_absolute(const s_data_array *players, long absolute_index)
{
    if (absolute_index != -1) {
        if (absolute_index >= 0 && absolute_index < players->count) {
            s_datum_header *player = (s_datum_header *)(players->data + absolute_index * players->size);
            if (player->identifier != 0)
                return player;
        }
    }
    return 0;
}

static __forceinline long simulation_game_units_player_index_from_absolute_index(long absolute_index)
{
    long index = -1;
    if (absolute_index != -1 && simulation_game_units_player_try_and_get_absolute(player_data, absolute_index))
        index = datum_absolute_index_to_index(player_data, absolute_index);
    return index;
}

// @address 0x445f88 ?create_object@c_simulation_unit_entity_definition@@UAAJJPBXPAKJ0@Z
long c_simulation_unit_entity_definition::create_object(long creation_data_size, const void *creation_data, unsigned long *update_mask,
    long initial_state_data_size, const void *initial_state_data)
{
    const s_simulation_unit_creation_data *creation = (const s_simulation_unit_creation_data *)creation_data;
    const s_simulation_unit_creation_state *state = (const s_simulation_unit_creation_state *)initial_state_data;
    object_placement_data placement;
    long object_index = -1;
    if (creation->object_definition_index != -1 && tag_try_and_get_unsafe('bipd', creation->object_definition_index)) {
        object_placement_data_new(&placement, creation->object_definition_index, -1, 0);
        object_setup_placement_data(creation, state, update_mask, &placement);
        long player_index = simulation_game_units_player_index_from_absolute_index(state->player_absolute_index);
        real_rgb_color change_colors[4];
        bool use_change_colors;
        game_engine_get_change_colors(player_index, &creation->player_appearance, (e_game_team)creation->team_index, change_colors, &use_change_colors);
        if (use_change_colors) {
            placement.change_color_override_mask |= 15;
            memcpy(placement.change_color_overrides, change_colors, sizeof(change_colors));
        }
        model_customization_get_overrides_for_placement(&creation->player_appearance, &placement);
        placement.variant_name = creation->variant_name;
        object_index = object_create_object(creation, state, update_mask, &placement);
        if (object_index != -1) {
            unit_delete_all_weapons(object_index);
            unit_datum *unit = (unit_datum *)object_get_and_verify_type(object_index, _object_mask_unit);
            if (unit->unit.player_index == -1)
                unit->unit.team_index = (e_game_team)creation->team_index;
        }
    }
    return object_index;
}

static __forceinline long simulation_game_units_current_equipment(const unit_datum *unit)
{
    // match: 0x44a6f0: volatile read keeps the lwz r3,640(r5) reload after tag_try_and_get_unsafe (plain read is CSEd, -24B)
    const volatile long &equipment_object_index = unit->unit.equipment_object_index;
    return equipment_object_index;
}
static __forceinline void simulation_game_units_use_current_equipment(long unit_index, const unit_datum *unit)
{
    long equipment_index = simulation_game_units_current_equipment(unit);
    if (equipment_index != -1)
        equipment_activate(equipment_index, unit_index, 1);
}
// @address 0x44a6f0 ?apply_game_event@c_simulation_unit_equipment_use_event_definition@@UAA_NJPBJJPBX@Z
bool c_simulation_unit_equipment_use_event_definition::apply_game_event(long reference_gamestate_count, const long *gamestate_indices, long payload_size, const void *payload)
{
    const s_simulation_unit_equipment_use_event_data *event_data = (const s_simulation_unit_equipment_use_event_data *)payload;
    long unit_index = simulation_gamestate_entity_get_object_index_type_safe(gamestate_indices[0], _object_mask_unit);
    if (unit_index != -1)
    {
        const unit_datum *unit = (const unit_datum *)object_get_and_verify_type(unit_index, _object_mask_unit);
        long equipment_index = unit->unit.equipment_object_index;
        if (equipment_index != -1)
        {
            long equipment_definition_index = event_data->equipment_definition_index;
            if (equipment_definition_index != -1)
            {
                const unit_datum *equipment = (const unit_datum *)object_get_and_verify_type(
                    equipment_index, _object_mask_all);
                if (equipment->object.definition_index == equipment_definition_index && tag_try_and_get_unsafe('eqip', equipment_definition_index))
                    simulation_game_units_use_current_equipment(unit_index, unit);
            }
        }
    }
    return false;
}

struct s_unit_weapon_set;

static inline void simulation_game_units_set_desired_weapon_set(long unit_index, const s_unit_weapon_set *weapon_set)
{
    unit_datum *unit = (unit_datum *)object_get_and_verify_type(unit_index, _object_mask_unit);
    unit->unit.desired_weapon_set = *weapon_set;
    unit->unit.weapon_set_identifier = unit->unit.desired_weapon_set.set_identifier;
}

static inline void simulation_game_units_set_weapon_state(long unit_index, long weapon_index, long rounds_loaded, long rounds_inventory, float age)
{
    unit_datum *unit = (unit_datum *)object_get(unit_index);
    if (unit_index != -1)
    {
        unit->unit.predicted_weapon_state[weapon_index].rounds_loaded = (short)rounds_loaded;
        unit->unit.predicted_weapon_state[weapon_index].rounds_inventory = (short)rounds_inventory;
        unit->unit.predicted_weapon_state[weapon_index].age = age;
        unit_apply_predicted_weapon_state(unit_index, weapon_index);
    }
}

static __forceinline void simulation_game_units_input_user_from_unit(long unit_index, long *input_user_index)
{
    unit_datum *unit = (unit_datum *)object_get_and_verify_type(unit_index, _object_mask_unit);
    if (unit->unit.player_index != -1)
        *input_user_index = tls_player_mapping_globals()->player_input_user_mapping[datum_index_to_absolute_index(unit->unit.player_index)];
}

static inline void simulation_game_units_set_predicted_controller(
    long unit_index, long player_index, long control_a, long control_b, long control_c, long control_d)
{
    unit_datum *unit = (unit_datum *)object_get_and_verify_type(unit_index, _object_mask_unit);
    unit->unit.predicted_player_index = player_index;
    unit->unit.predicted_simulation_actor_index = control_a;
    unit->unit.predicted_simulation_actor_squad_index = control_b;
    unit->unit.predicted_simulation_actor_fire_team_index = control_c;
    unit->unit.predicted_simulation_actor_starting_location_index = control_d;
    if (player_index != -1)
    {
        long previous_unit_index = player_get(player_index)->unit_index;
        if (previous_unit_index != -1 && previous_unit_index != unit_index)
            unit_update_predicted_controller(previous_unit_index);
    }
    unit_update_predicted_controller(unit_index);
}

static inline long simulation_game_units_apply_player_index_convert(const short *absolute_index)
{
    return datum_absolute_index_to_index(player_data, *absolute_index);
}

static __forceinline long simulation_game_units_apply_player_index_from_absolute(s_data_array *players, const short *absolute_index)
{
    long player_index = -1;
    if (simulation_game_units_player_try_and_get_absolute(players, *absolute_index))
        player_index = simulation_game_units_apply_player_index_convert(absolute_index);
    return player_index;
}

// @address 0x446120 ?apply_object_update@c_simulation_unit_entity_definition@@UAAXJKJPBX@Z
void c_simulation_unit_entity_definition::apply_object_update(long unit_index, unsigned long update_mask, long state_data_size, const void *state_data_raw)
{
    const s_simulation_unit_state_data *state = (const s_simulation_unit_state_data *)state_data_raw;
    unsigned long object_update_mask = update_mask & 0x3fff;
#if !defined(_XBOX) || defined(__clang__)
    unsigned long exit_motion = 0;
    if (TEST_BIT(update_mask, _simulation_unit_update_parent_vehicle_bit) && simulation_campaign_state_is_client()) {
        const unit_datum *unit = (const unit_datum *)object_get(unit_index);
        if (unit->unit.player_index == -1 && unit->unit.predicted_player_index == -1 &&
            unit->unit.last_player_index == -1)
            exit_motion = campaign_gameplay::exit_motion(update_mask, state->parent_vehicle_gamestate_index == -1,
                unit->object.parent_object_index != -1 && unit->unit.parent_seat_index != -1);
        object_update_mask &= ~exit_motion;
    }
#endif
    if (object_update_mask != 0)
        object_apply_update(unit_index, object_update_mask, (const s_simulation_object_state_data *)state_data_raw);
    if (TEST_BIT(update_mask, _simulation_unit_update_parent_vehicle_bit))
    {
        long vehicle_object_index = -1;
        short seat_index = state->parent_seat_index;
        if (state->parent_vehicle_gamestate_index != -1)
            vehicle_object_index = simulation_gamestate_entity_get_object_index(state->parent_vehicle_gamestate_index);
        if (vehicle_object_index != -1)
        {
            object_datum *parent = (object_datum *)object_get(vehicle_object_index);
            if (((1 << parent->type) & _object_mask_unit) != 0)
            {
                const unit_definition *definition =
                    (const unit_definition *)tag_get('unit', parent->definition_index);
                if (!(seat_index >= 0 && seat_index < definition->seats.count()))
                {
                    vehicle_object_index = -1;
                    seat_index = -1;
                }
            }
            else
            {
                vehicle_object_index = -1;
                seat_index = -1;
            }
        }
        else if (seat_index != -1)
        {
            seat_index = -1;
        }
        unit_datum *object = (unit_datum *)object_get(unit_index);
        object->unit.predicted_vehicle_index = vehicle_object_index;
        object->unit.predicted_seat_index = seat_index;
        unit_update_predicted_vehicle(unit_index);
#if !defined(_XBOX) || defined(__clang__)
        // An animated exit can still be attached. In that case the motion
        // observer requests current state on detach rather than replaying an old pose.
        if (exit_motion && object->object.parent_object_index == -1)
            object_apply_update(unit_index, exit_motion, state);
#endif
    }
    if (TEST_BIT(update_mask, _simulation_unit_update_desired_aiming_vector_bit))
    {
        unit_set_aiming_vectors(unit_index, &state->desired_aiming_vector, &state->desired_aiming_vector);
    }
    if (TEST_BIT(update_mask, _simulation_unit_update_desired_weapon_bit))
    {
        simulation_game_units_set_desired_weapon_set(unit_index, (const s_unit_weapon_set *)&state->desired_weapon_set);
    }
    for (unsigned long weapon_index = 0; weapon_index < 4; weapon_index++)
    {
        const s_simulation_unit_weapon_state_data *weapon = &state->weapons[weapon_index];
        if (TEST_BIT(update_mask, weapon_index + 18))
        {
            if (weapon->weapon_definition_index == -1 || tag_try_and_get_unsafe('weap', weapon->weapon_definition_index) != 0)
                unit_set_weapon_type(unit_index, weapon_index, weapon->weapon_definition_index, weapon->multiplayer_weapon_identifier, weapon->simulation_weapon_identifier,
                    (const s_unit_weapon_set *)&state->desired_weapon_set);
        }
        if (TEST_BIT(update_mask, weapon_index + 22))
        {
            simulation_game_units_set_weapon_state(unit_index, weapon_index, weapon->rounds_loaded, weapon->rounds_inventory, weapon->age);
        }
    }
    if (TEST_BIT(update_mask, _simulation_unit_update_grenade_counts_bit))
    {
        unit_datum *object = (unit_datum *)object_get(unit_index);
        object->unit.grenade_counts[_unit_grenade_human_fragmentation] = state->grenade_counts[_unit_grenade_human_fragmentation];
        object->unit.grenade_counts[_unit_grenade_covenant_plasma] = state->grenade_counts[_unit_grenade_covenant_plasma];
        object->unit.grenade_counts[_unit_grenade_brute_claymore] = state->grenade_counts[_unit_grenade_brute_claymore];
        object->unit.grenade_counts[_unit_grenade_firebomb] = state->grenade_counts[_unit_grenade_firebomb];
    }
    if (TEST_BIT(update_mask, _simulation_unit_update_active_camouflage_bit))
    {
        unit_datum *object = (unit_datum *)object_get(unit_index);
        object->unit.active_camouflage_maximum = state->active_camouflage_maximum;
        object->unit.active_camouflage = state->active_camouflage;
        if (state->active_camouflage_active)
            unit_active_camouflage_enable(unit_index, 4.0f, false);
        else
            unit_active_camouflage_disable(unit_index, 4.0f);
        object->unit.active_camouflage_regrowth = state->active_camouflage_regrowth_rate;
    }
    if (TEST_BIT(update_mask, _simulation_unit_update_equipment_bit))
    {
        unit_datum *object = (unit_datum *)object_get(unit_index);
        if (object->unit.equipment_object_index != -1)
            unit_delete_current_equipment(unit_index);
        long equipment_definition_index = state->equipment_definition_index;
        if (equipment_definition_index != -1)
        {
            object_placement_data placement;
            object_placement_data_new(&placement, equipment_definition_index, unit_index, 0);
            long equipment_index = object_new(&placement);
            if (equipment_index != -1)
                unit_add_equipment_to_inventory(unit_index, equipment_index);
        }
    }
    if (TEST_BIT(update_mask, _simulation_unit_update_hud_info_bit))
    {
        unit_datum *object = (unit_datum *)object_get(unit_index);
        long player_index = object->unit.player_index;
        if (player_index != -1)
        {
            player_datum *player = player_get(player_index);
            if (state->tracked_target)
                player->flags |= FLAG(_player_is_tracked_target_bit);
            else
                player->flags &= ~FLAG(_player_is_tracked_target_bit);
            if (state->locked_target)
                player->flags |= FLAG(_player_is_locked_target_bit);
            else
                player->flags &= ~FLAG(_player_is_locked_target_bit);
        }
    }
    if (TEST_BIT(update_mask, _simulation_unit_update_map_editor_flags_bit))
    {
        c_flags<e_unit_map_editor_helper_flags, unsigned char, 1> map_editor_flags;
        map_editor_flags.set_unsafe(state->map_editor_helper_flags);
        unit_datum *object = (unit_datum *)object_get_and_verify_type(unit_index, _object_mask_unit);
        bool flags_valid = true;
        flags_valid = flags_valid && map_editor_flags.valid();
        if (flags_valid)
        {
            if (object->unit.map_editor_helper_flags.test(_unit_map_editor_detached_from_world) != map_editor_flags.test(_unit_map_editor_detached_from_world))
            {
                long parent_index = unit_index;
                if (parent_index != -1)
                {
                    long ancestor_index;
                    do
                    {
                        ancestor_index = parent_index;
                        parent_index = ((unit_datum *)object_get(parent_index))->object.parent_object_index;
                    } while (parent_index != -1);
                    if (ancestor_index != unit_index)
                        object_detach(unit_index);
                }
                if (!map_editor_flags.test(_unit_map_editor_detached_from_world))
                {
                    object_activate(unit_index);
                    object_set_hidden(unit_index, false);
                    if (!(bool)((((object_datum *)object)->physics_flags >> _object_connected_to_physics_bit) & 1))
                        object_reconnect_to_physics(unit_index);
                }
                else
                {
                    object_deactivate(unit_index, false);
                    object_set_hidden(unit_index, true);
                    if ((bool)((((object_datum *)object)->physics_flags >> _object_connected_to_physics_bit) & 1))
                        object_disconnect_from_physics(unit_index);
                }
            }
            object->unit.map_editor_helper_flags = map_editor_flags;
        }
    }
    if (TEST_BIT(update_mask, _simulation_unit_update_control_context_bit))
    {
        unit_datum *object = (unit_datum *)object_get(unit_index);
        object->unit.control_context.m_storage = state->control_context_identifier;
        if (object->unit.player_index != -1)
        {
            long input_user_index;
            simulation_game_units_input_user_from_unit(unit_index, &input_user_index);
            player_control_input_set_unit_index(input_user_index, -1);
            player_control_input_set_unit_index(input_user_index, unit_index);
        }
    }
    if (TEST_BIT(update_mask, _simulation_unit_update_control_bit))
    {
        long control_unit_index = simulation_game_units_apply_player_index_from_absolute(player_data, &state->controlling_player_absolute_index);
        simulation_game_units_set_predicted_controller(unit_index, control_unit_index, state->controlling_simulation_actor_index, state->controlling_simulation_actor_squad_index,
            state->controlling_simulation_actor_fire_team_index, state->controlling_simulation_actor_starting_location_index);
    }
}

// @address 0x49380 ??_7c_simulation_unit_entity_definition@@6B@
// @address 0x720128 ??__Eg_simulation_unit_entity_definition@@YAXXZ
// @address 0x722a60 ??__Fg_simulation_unit_entity_definition@@YAXXZ
// @address 0x7dbee8 g_simulation_unit_entity_definition
c_simulation_unit_entity_definition g_simulation_unit_entity_definition;

extern "C" {
// @address 0x49414 ??_7c_simulation_unit_enter_vehicle_event_definition@@6B@
// @address 0x7dbeec g_simulation_unit_enter_vehicle_event_definition
c_simulation_unit_enter_vehicle_event_definition g_simulation_unit_enter_vehicle_event_definition;
// @address 0x4944c ??_7c_simulation_unit_exit_vehicle_event_definition@@6B@
// @address 0x7dbef0 g_simulation_unit_exit_vehicle_event_definition
c_simulation_unit_exit_vehicle_event_definition g_simulation_unit_exit_vehicle_event_definition;
// @address 0x49484 ??_7c_simulation_unit_board_vehicle_event_definition@@6B@
// @address 0x7dbef4 g_simulation_unit_board_vehicle_event_definition
c_simulation_unit_board_vehicle_event_definition g_simulation_unit_board_vehicle_event_definition;
// @address 0x494bc ??_7c_simulation_unit_throw_initiate_event_definition@@6B@
// @address 0x7dbef8 g_simulation_unit_throw_initiate_event_definition
c_simulation_unit_throw_initiate_event_definition g_simulation_unit_throw_initiate_event_definition;
// @address 0x494f4 ??_7c_simulation_unit_throw_release_event_definition@@6B@
// @address 0x7dbefc g_simulation_unit_throw_release_event_definition
c_simulation_unit_throw_release_event_definition g_simulation_unit_throw_release_event_definition;
// @address 0x4952c ??_7c_simulation_unit_melee_initiate_event_definition@@6B@
// @address 0x7dbf00 g_simulation_unit_melee_initiate_event_definition
c_simulation_unit_melee_initiate_event_definition g_simulation_unit_melee_initiate_event_definition;
// @address 0x49564 ??_7c_simulation_unit_melee_damage_event_definition@@6B@
// @address 0x7dbf04 g_simulation_unit_melee_damage_event_definition
c_simulation_unit_melee_damage_event_definition g_simulation_unit_melee_damage_event_definition;
// @address 0x7dbf08 g_simulation_unit_melee_clang_event_definition
c_simulation_unit_melee_clang_event_definition g_simulation_unit_melee_clang_event_definition;
// @address 0x495d4 ??_7c_simulation_vehicle_flip_event_definition@@6B@
// @address 0x7dbf0c g_simulation_vehicle_flip_event_definition
c_simulation_vehicle_flip_event_definition g_simulation_vehicle_flip_event_definition;
// @address 0x4960c ??_7c_simulation_vehicle_trick_event_definition@@6B@
// @address 0x7dbf10 g_simulation_vehicle_trick_event_definition
c_simulation_vehicle_trick_event_definition g_simulation_vehicle_trick_event_definition;
// @address 0x49644 ??_7c_simulation_unit_pickup_event_definition@@6B@
// @address 0x7dbf14 g_simulation_unit_pickup_event_definition
c_simulation_unit_pickup_event_definition g_simulation_unit_pickup_event_definition;
// @address 0x4967c ??_7c_simulation_unit_equipment_use_event_definition@@6B@
// @address 0x7dbf18 g_simulation_unit_equipment_use_event_definition
c_simulation_unit_equipment_use_event_definition g_simulation_unit_equipment_use_event_definition;
// @address 0x7dbf1c g_simulation_unit_equipment_pickup_event_definition
c_simulation_unit_equipment_pickup_event_definition g_simulation_unit_equipment_pickup_event_definition;
}

typedef char simulation_unit_creation_size[(sizeof(s_simulation_unit_creation_data) == 56) ? 1 : -1];

// @address 0x4400e0 ?creation_data_size@c_simulation_unit_entity_definition@@UAAJXZ
long c_simulation_unit_entity_definition::creation_data_size()
{
    return 56;
}

// @address 0x55a910 ?entity_type_is_gameworld_object@c_simulation_unit_entity_definition@@UAA_NXZ
bool c_simulation_unit_entity_definition::entity_type_is_gameworld_object()
{
    return true;
}

// @address 0x55a910 ?entity_creation_lossy_compare@c_simulation_unit_entity_definition@@UAA_NPAX0J@Z
bool c_simulation_unit_entity_definition::entity_creation_lossy_compare(void *creation_data_a, void *creation_data_b, long creation_data_size)
{
    return true;
}

// @address 0x233de8 ?prepare_creation_data_for_gameworld@c_simulation_unit_entity_definition@@UAAXJPAX@Z
void c_simulation_unit_entity_definition::prepare_creation_data_for_gameworld(long creation_data_size, void *creation_data)
{
}

// @address 0x4455b8 ?object_required_to_join_game@c_simulation_unit_entity_definition@@UAA_NJ@Z
bool c_simulation_unit_entity_definition::object_required_to_join_game(long unit_index)
{
    object_datum *object = (object_datum *)object_get(unit_index);
    return !object->m_damage_flags.test(_object_dead_bit);
}

// @address 0x1c3400 ?handle_delete_object@c_simulation_unit_entity_definition@@UAA_NJ@Z
bool c_simulation_unit_entity_definition::handle_delete_object(long unit_index)
{
    return false;
}

// @address 0x1c3400 ?ensure_object_position_update_quantization_inside_bsp@c_simulation_unit_entity_definition@@UAA_NXZ
bool c_simulation_unit_entity_definition::ensure_object_position_update_quantization_inside_bsp()
{
    return false;
}

// @address 0x415268 ?number_of_entity_references@c_simulation_unit_enter_vehicle_event_definition@@UAAJXZ
long c_simulation_unit_enter_vehicle_event_definition::number_of_entity_references()
{
    return 2;
}

// @address 0x1c3400 ?reference_delays_entity_deletion@c_simulation_unit_enter_vehicle_event_definition@@UAA_NXZ
bool c_simulation_unit_enter_vehicle_event_definition::reference_delays_entity_deletion()
{
    return false;
}

// @address 0x55a910 ?event_can_be_transmitted@c_simulation_unit_enter_vehicle_event_definition@@UAA_NPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@@Z
bool c_simulation_unit_enter_vehicle_event_definition::event_can_be_transmitted(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data)
{
    return true;
}

// @address 0x43e0a8 ?minimum_required_bits@c_simulation_unit_enter_vehicle_event_definition@@UAAJPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@@Z
long c_simulation_unit_enter_vehicle_event_definition::minimum_required_bits(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data)
{
    return 6;
}

// @address 0x450698 ?calculate_relevance@c_simulation_unit_enter_vehicle_event_definition@@UAAMPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@M@Z
float c_simulation_unit_enter_vehicle_event_definition::calculate_relevance(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data, float zero_relevance_distance)
{
    return simulation_calculate_event_relevance(this, event, zero_relevance_distance, telemetry_data, 0);
}

// @address 0x445350 ?gather_requirements_data@c_simulation_unit_enter_vehicle_event_definition@@UAA?AUs_simulation_event_requirements@@PBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@@Z
s_simulation_event_requirements c_simulation_unit_enter_vehicle_event_definition::gather_requirements_data(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data)
{
    s_simulation_event_requirements requirements;
    requirements.reference_count = 2;
    requirements.reference_delays_entity_deletion = false;
    requirements.can_be_transmitted = true;
    requirements.minimum_required_bits = 6;
    return requirements;
}

// @address 0x4482b0 ?event_payload_encode@c_simulation_unit_enter_vehicle_event_definition@@UAAXJPBXPAVc_bitstream@@_N@Z
void c_simulation_unit_enter_vehicle_event_definition::event_payload_encode(long payload_size, const void *payload,
    c_bitstream *packet, bool encode_for_network)
{
    const s_simulation_unit_enter_vehicle_event_data *event_data = (const s_simulation_unit_enter_vehicle_event_data *)payload;
    packet->write_integer("parent-seat-index", event_data->parent_seat_index, 6);
}

// @address 0x4482c8 ?event_payload_decode@c_simulation_unit_enter_vehicle_event_definition@@UAA_NJPAXPAVc_bitstream@@_N@Z
bool c_simulation_unit_enter_vehicle_event_definition::event_payload_decode(long payload_size, void *payload,
    c_bitstream *packet, bool decode_for_network)
{
    s_simulation_unit_enter_vehicle_event_data *event_data = (s_simulation_unit_enter_vehicle_event_data *)payload;
    event_data->parent_seat_index = packet->read_integer("parent-seat-index", 6);
    return true;
}

// @address 0x233de8 ?prepare_event_data_for_gameworld@c_simulation_unit_enter_vehicle_event_definition@@UAAXJPAX@Z
void c_simulation_unit_enter_vehicle_event_definition::prepare_event_data_for_gameworld(long payload_size, void *payload)
{
}

// @address 0x414d60 ?event_type@c_simulation_unit_exit_vehicle_event_definition@@UAA?AW4e_simulation_event_type@@XZ
e_simulation_event_type c_simulation_unit_exit_vehicle_event_definition::event_type()
{
    return _simulation_event_type_unit_exit_vehicle;
}

// @address 0x415268 ?number_of_entity_references@c_simulation_unit_exit_vehicle_event_definition@@UAAJXZ
long c_simulation_unit_exit_vehicle_event_definition::number_of_entity_references()
{
    return 2;
}

// @address 0x1c3400 ?reference_delays_entity_deletion@c_simulation_unit_exit_vehicle_event_definition@@UAA_NXZ
bool c_simulation_unit_exit_vehicle_event_definition::reference_delays_entity_deletion()
{
    return false;
}

// @address 0x55a910 ?event_can_be_transmitted@c_simulation_unit_exit_vehicle_event_definition@@UAA_NPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@@Z
bool c_simulation_unit_exit_vehicle_event_definition::event_can_be_transmitted(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data)
{
    return true;
}

// @address 0x43dbb0 ?minimum_required_bits@c_simulation_unit_exit_vehicle_event_definition@@UAAJPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@@Z
long c_simulation_unit_exit_vehicle_event_definition::minimum_required_bits(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data)
{
    return 7;
}

// @address 0x450698 ?calculate_relevance@c_simulation_unit_exit_vehicle_event_definition@@UAAMPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@M@Z
float c_simulation_unit_exit_vehicle_event_definition::calculate_relevance(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data, float zero_relevance_distance)
{
    return simulation_calculate_event_relevance(this, event, zero_relevance_distance, telemetry_data, 0);
}

// @address 0x445370 ?gather_requirements_data@c_simulation_unit_exit_vehicle_event_definition@@UAA?AUs_simulation_event_requirements@@PBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@@Z
s_simulation_event_requirements c_simulation_unit_exit_vehicle_event_definition::gather_requirements_data(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data)
{
    s_simulation_event_requirements requirements;
    requirements.reference_count = 2;
    requirements.reference_delays_entity_deletion = false;
    requirements.can_be_transmitted = true;
    requirements.minimum_required_bits = 7;
    return requirements;
}

// @address 0x233de8 ?prepare_event_data_for_gameworld@c_simulation_unit_exit_vehicle_event_definition@@UAAXJPAX@Z
void c_simulation_unit_exit_vehicle_event_definition::prepare_event_data_for_gameworld(long payload_size, void *payload)
{
}

// @address 0x415190 ?event_type@c_simulation_unit_board_vehicle_event_definition@@UAA?AW4e_simulation_event_type@@XZ
e_simulation_event_type c_simulation_unit_board_vehicle_event_definition::event_type()
{
    return _simulation_event_type_unit_board_vehicle;
}

// @address 0x415268 ?number_of_entity_references@c_simulation_unit_board_vehicle_event_definition@@UAAJXZ
long c_simulation_unit_board_vehicle_event_definition::number_of_entity_references()
{
    return 2;
}

// @address 0x1c3400 ?reference_delays_entity_deletion@c_simulation_unit_board_vehicle_event_definition@@UAA_NXZ
bool c_simulation_unit_board_vehicle_event_definition::reference_delays_entity_deletion()
{
    return false;
}

// @address 0x55a910 ?event_can_be_transmitted@c_simulation_unit_board_vehicle_event_definition@@UAA_NPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@@Z
bool c_simulation_unit_board_vehicle_event_definition::event_can_be_transmitted(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data)
{
    return true;
}

// @address 0x415870 ?minimum_required_bits@c_simulation_unit_board_vehicle_event_definition@@UAAJPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@@Z
long c_simulation_unit_board_vehicle_event_definition::minimum_required_bits(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data)
{
    return 32;
}

// @address 0x450698 ?calculate_relevance@c_simulation_unit_board_vehicle_event_definition@@UAAMPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@M@Z
float c_simulation_unit_board_vehicle_event_definition::calculate_relevance(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data, float zero_relevance_distance)
{
    return simulation_calculate_event_relevance(this, event, zero_relevance_distance, telemetry_data, 0);
}

// @address 0x445390 ?gather_requirements_data@c_simulation_unit_board_vehicle_event_definition@@UAA?AUs_simulation_event_requirements@@PBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@@Z
s_simulation_event_requirements c_simulation_unit_board_vehicle_event_definition::gather_requirements_data(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data)
{
    s_simulation_event_requirements requirements;
    requirements.reference_count = 2;
    requirements.reference_delays_entity_deletion = false;
    requirements.can_be_transmitted = true;
    requirements.minimum_required_bits = 32;
    return requirements;
}

// @address 0x233de8 ?prepare_event_data_for_gameworld@c_simulation_unit_board_vehicle_event_definition@@UAAXJPAX@Z
void c_simulation_unit_board_vehicle_event_definition::prepare_event_data_for_gameworld(long payload_size, void *payload)
{
}

// @address 0x476a90 ?event_type@c_simulation_unit_throw_initiate_event_definition@@UAA?AW4e_simulation_event_type@@XZ
e_simulation_event_type c_simulation_unit_throw_initiate_event_definition::event_type()
{
    return _simulation_event_type_unit_throw_initiate;
}

// @address 0x415190 ?payload_size@c_simulation_unit_throw_initiate_event_definition@@UAAJXZ
long c_simulation_unit_throw_initiate_event_definition::payload_size()
{
    return sizeof(s_simulation_unit_throw_initiate_event_data);
}

// @address 0x55a910 ?number_of_entity_references@c_simulation_unit_throw_initiate_event_definition@@UAAJXZ
long c_simulation_unit_throw_initiate_event_definition::number_of_entity_references()
{
    return 1;
}

// @address 0x1c3400 ?reference_delays_entity_deletion@c_simulation_unit_throw_initiate_event_definition@@UAA_NXZ
bool c_simulation_unit_throw_initiate_event_definition::reference_delays_entity_deletion()
{
    return false;
}

// @address 0x55a910 ?event_can_be_transmitted@c_simulation_unit_throw_initiate_event_definition@@UAA_NPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@@Z
bool c_simulation_unit_throw_initiate_event_definition::event_can_be_transmitted(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data)
{
    return true;
}

// @address 0x450698 ?calculate_relevance@c_simulation_unit_throw_initiate_event_definition@@UAAMPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@M@Z
float c_simulation_unit_throw_initiate_event_definition::calculate_relevance(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data, float zero_relevance_distance)
{
    return simulation_calculate_event_relevance(this, event, zero_relevance_distance, telemetry_data, 0);
}

// @address 0x4453b0 ?gather_requirements_data@c_simulation_unit_throw_initiate_event_definition@@UAA?AUs_simulation_event_requirements@@PBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@@Z
s_simulation_event_requirements c_simulation_unit_throw_initiate_event_definition::gather_requirements_data(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data)
{
    s_simulation_event_requirements requirements;
    requirements.reference_count = 1;
    requirements.reference_delays_entity_deletion = false;
    requirements.can_be_transmitted = true;
    requirements.minimum_required_bits = c_simulation_unit_throw_initiate_event_definition::minimum_required_bits(event, telemetry_data);
    return requirements;
}

// @address 0x233de8 ?prepare_event_data_for_gameworld@c_simulation_unit_throw_initiate_event_definition@@UAAXJPAX@Z
void c_simulation_unit_throw_initiate_event_definition::prepare_event_data_for_gameworld(long payload_size, void *payload)
{
}

// @address 0x55a910 ?number_of_entity_references@c_simulation_unit_throw_release_event_definition@@UAAJXZ
long c_simulation_unit_throw_release_event_definition::number_of_entity_references()
{
    return 1;
}

// @address 0x1c3400 ?reference_delays_entity_deletion@c_simulation_unit_throw_release_event_definition@@UAA_NXZ
bool c_simulation_unit_throw_release_event_definition::reference_delays_entity_deletion()
{
    return false;
}

// @address 0x55a910 ?event_can_be_transmitted@c_simulation_unit_throw_release_event_definition@@UAA_NPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@@Z
bool c_simulation_unit_throw_release_event_definition::event_can_be_transmitted(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data)
{
    return true;
}

// @address 0x450698 ?calculate_relevance@c_simulation_unit_throw_release_event_definition@@UAAMPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@M@Z
float c_simulation_unit_throw_release_event_definition::calculate_relevance(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data, float zero_relevance_distance)
{
    return simulation_calculate_event_relevance(this, event, zero_relevance_distance, telemetry_data, 0);
}

// @address 0x445418 ?gather_requirements_data@c_simulation_unit_throw_release_event_definition@@UAA?AUs_simulation_event_requirements@@PBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@@Z
s_simulation_event_requirements c_simulation_unit_throw_release_event_definition::gather_requirements_data(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data)
{
    s_simulation_event_requirements requirements;
    requirements.reference_count = 1;
    requirements.reference_delays_entity_deletion = false;
    requirements.can_be_transmitted = true;
    requirements.minimum_required_bits = c_simulation_unit_throw_release_event_definition::minimum_required_bits(event, telemetry_data);
    return requirements;
}

// @address 0x415240 ?payload_size@c_simulation_unit_melee_initiate_event_definition@@UAAJXZ
long c_simulation_unit_melee_initiate_event_definition::payload_size()
{
    return sizeof(s_simulation_unit_melee_initiate_event_data);
}

// @address 0x415268 ?number_of_entity_references@c_simulation_unit_melee_initiate_event_definition@@UAAJXZ
long c_simulation_unit_melee_initiate_event_definition::number_of_entity_references()
{
    return 2;
}

// @address 0x1c3400 ?reference_delays_entity_deletion@c_simulation_unit_melee_initiate_event_definition@@UAA_NXZ
bool c_simulation_unit_melee_initiate_event_definition::reference_delays_entity_deletion()
{
    return false;
}

// @address 0x415240 ?minimum_required_bits@c_simulation_unit_melee_initiate_event_definition@@UAAJPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@@Z
long c_simulation_unit_melee_initiate_event_definition::minimum_required_bits(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data)
{
    return 4;
}

// @address 0x450698 ?calculate_relevance@c_simulation_unit_melee_initiate_event_definition@@UAAMPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@M@Z
float c_simulation_unit_melee_initiate_event_definition::calculate_relevance(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data, float zero_relevance_distance)
{
    return simulation_calculate_event_relevance(this, event, zero_relevance_distance, telemetry_data, 0);
}

// @address 0x445478 ?gather_requirements_data@c_simulation_unit_melee_initiate_event_definition@@UAA?AUs_simulation_event_requirements@@PBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@@Z
s_simulation_event_requirements c_simulation_unit_melee_initiate_event_definition::gather_requirements_data(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data)
{
    s_simulation_event_requirements requirements;
    requirements.reference_count = 2;
    requirements.reference_delays_entity_deletion = false;
    requirements.can_be_transmitted = true;
    requirements.minimum_required_bits = 4;
    return requirements;
}

// @address 0x233de8 ?prepare_event_data_for_gameworld@c_simulation_unit_melee_initiate_event_definition@@UAAXJPAX@Z
void c_simulation_unit_melee_initiate_event_definition::prepare_event_data_for_gameworld(long payload_size, void *payload)
{
}

// @address 0x411e90 ?event_type@c_simulation_unit_melee_damage_event_definition@@UAA?AW4e_simulation_event_type@@XZ
e_simulation_event_type c_simulation_unit_melee_damage_event_definition::event_type()
{
    return _simulation_event_type_unit_melee_damage;
}

// @address 0x415268 ?number_of_entity_references@c_simulation_unit_melee_damage_event_definition@@UAAJXZ
long c_simulation_unit_melee_damage_event_definition::number_of_entity_references()
{
    return 2;
}

// @address 0x1c3400 ?reference_delays_entity_deletion@c_simulation_unit_melee_damage_event_definition@@UAA_NXZ
bool c_simulation_unit_melee_damage_event_definition::reference_delays_entity_deletion()
{
    return false;
}

// @address 0x55a910 ?event_can_be_transmitted@c_simulation_unit_melee_damage_event_definition@@UAA_NPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@@Z
bool c_simulation_unit_melee_damage_event_definition::event_can_be_transmitted(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data)
{
    return true;
}

// @address 0x448f90 ?minimum_required_bits@c_simulation_unit_melee_damage_event_definition@@UAAJPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@@Z
long c_simulation_unit_melee_damage_event_definition::minimum_required_bits(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data)
{
    return 99;
}

// @address 0x445498 ?gather_requirements_data@c_simulation_unit_melee_damage_event_definition@@UAA?AUs_simulation_event_requirements@@PBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@@Z
s_simulation_event_requirements c_simulation_unit_melee_damage_event_definition::gather_requirements_data(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data)
{
    s_simulation_event_requirements requirements;
    requirements.reference_count = 2;
    requirements.reference_delays_entity_deletion = false;
    requirements.can_be_transmitted = true;
    requirements.minimum_required_bits = 99;
    return requirements;
}

// @address 0x233de8 ?prepare_event_data_for_gameworld@c_simulation_unit_melee_damage_event_definition@@UAAXJPAX@Z
void c_simulation_unit_melee_damage_event_definition::prepare_event_data_for_gameworld(long payload_size, void *payload)
{
}

// @address 0x1c3400 ?payload_size@c_simulation_vehicle_flip_event_definition@@UAAJXZ
long c_simulation_vehicle_flip_event_definition::payload_size()
{
    return 0;
}

// @address 0x415268 ?number_of_entity_references@c_simulation_vehicle_flip_event_definition@@UAAJXZ
long c_simulation_vehicle_flip_event_definition::number_of_entity_references()
{
    return 2;
}

// @address 0x1c3400 ?reference_delays_entity_deletion@c_simulation_vehicle_flip_event_definition@@UAA_NXZ
bool c_simulation_vehicle_flip_event_definition::reference_delays_entity_deletion()
{
    return false;
}

// @address 0x55a910 ?event_can_be_transmitted@c_simulation_vehicle_flip_event_definition@@UAA_NPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@@Z
bool c_simulation_vehicle_flip_event_definition::event_can_be_transmitted(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data)
{
    return true;
}

// @address 0x1c3400 ?minimum_required_bits@c_simulation_vehicle_flip_event_definition@@UAAJPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@@Z
long c_simulation_vehicle_flip_event_definition::minimum_required_bits(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data)
{
    return 0;
}

// @address 0x450698 ?calculate_relevance@c_simulation_vehicle_flip_event_definition@@UAAMPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@M@Z
float c_simulation_vehicle_flip_event_definition::calculate_relevance(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data, float zero_relevance_distance)
{
    return simulation_calculate_event_relevance(this, event, zero_relevance_distance, telemetry_data, 0);
}

// @address 0x4454e0 ?gather_requirements_data@c_simulation_vehicle_flip_event_definition@@UAA?AUs_simulation_event_requirements@@PBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@@Z
s_simulation_event_requirements c_simulation_vehicle_flip_event_definition::gather_requirements_data(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data)
{
    s_simulation_event_requirements requirements;
    requirements.reference_count = 2;
    requirements.reference_delays_entity_deletion = false;
    requirements.can_be_transmitted = true;
    requirements.minimum_required_bits = 0;
    return requirements;
}

// @address 0x233de8 ?event_payload_encode@c_simulation_vehicle_flip_event_definition@@UAAXJPBXPAVc_bitstream@@_N@Z
void c_simulation_vehicle_flip_event_definition::event_payload_encode(long payload_size, const void *payload, c_bitstream *packet, bool encode_for_network)
{
}

// @address 0x55a910 ?event_payload_decode@c_simulation_vehicle_flip_event_definition@@UAA_NJPAXPAVc_bitstream@@_N@Z
bool c_simulation_vehicle_flip_event_definition::event_payload_decode(long payload_size, void *payload, c_bitstream *packet, bool decode_for_network)
{
    return true;
}

// @address 0x233de8 ?prepare_event_data_for_gameworld@c_simulation_vehicle_flip_event_definition@@UAAXJPAX@Z
void c_simulation_vehicle_flip_event_definition::prepare_event_data_for_gameworld(long payload_size, void *payload)
{
}

// @address 0x415240 ?payload_size@c_simulation_vehicle_trick_event_definition@@UAAJXZ
long c_simulation_vehicle_trick_event_definition::payload_size()
{
    return sizeof(s_simulation_vehicle_trick_event_data);
}

// @address 0x55a910 ?number_of_entity_references@c_simulation_vehicle_trick_event_definition@@UAAJXZ
long c_simulation_vehicle_trick_event_definition::number_of_entity_references()
{
    return 1;
}

// @address 0x1c3400 ?reference_delays_entity_deletion@c_simulation_vehicle_trick_event_definition@@UAA_NXZ
bool c_simulation_vehicle_trick_event_definition::reference_delays_entity_deletion()
{
    return false;
}

// @address 0x55a910 ?event_can_be_transmitted@c_simulation_vehicle_trick_event_definition@@UAA_NPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@@Z
bool c_simulation_vehicle_trick_event_definition::event_can_be_transmitted(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data)
{
    return true;
}

// @address 0x1c3400 ?minimum_required_bits@c_simulation_vehicle_trick_event_definition@@UAAJPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@@Z
long c_simulation_vehicle_trick_event_definition::minimum_required_bits(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data)
{
    return 0;
}

// @address 0x450698 ?calculate_relevance@c_simulation_vehicle_trick_event_definition@@UAAMPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@M@Z
float c_simulation_vehicle_trick_event_definition::calculate_relevance(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data, float zero_relevance_distance)
{
    return simulation_calculate_event_relevance(this, event, zero_relevance_distance, telemetry_data, 0);
}

// @address 0x445500 ?gather_requirements_data@c_simulation_vehicle_trick_event_definition@@UAA?AUs_simulation_event_requirements@@PBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@@Z
s_simulation_event_requirements c_simulation_vehicle_trick_event_definition::gather_requirements_data(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data)
{
    s_simulation_event_requirements requirements;
    requirements.reference_count = 1;
    requirements.reference_delays_entity_deletion = false;
    requirements.can_be_transmitted = true;
    requirements.minimum_required_bits = 0;
    return requirements;
}

// @address 0x233de8 ?prepare_event_data_for_gameworld@c_simulation_vehicle_trick_event_definition@@UAAXJPAX@Z
void c_simulation_vehicle_trick_event_definition::prepare_event_data_for_gameworld(long payload_size, void *payload)
{
}

// @address 0x414d60 ?payload_size@c_simulation_unit_pickup_event_definition@@UAAJXZ
long c_simulation_unit_pickup_event_definition::payload_size()
{
    return sizeof(s_simulation_unit_pickup_event_data);
}

// @address 0x55a910 ?number_of_entity_references@c_simulation_unit_pickup_event_definition@@UAAJXZ
long c_simulation_unit_pickup_event_definition::number_of_entity_references()
{
    return 1;
}

// @address 0x1c3400 ?reference_delays_entity_deletion@c_simulation_unit_pickup_event_definition@@UAA_NXZ
bool c_simulation_unit_pickup_event_definition::reference_delays_entity_deletion()
{
    return false;
}

// @address 0x55a910 ?event_can_be_transmitted@c_simulation_unit_pickup_event_definition@@UAA_NPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@@Z
bool c_simulation_unit_pickup_event_definition::event_can_be_transmitted(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data)
{
    return true;
}

// @address 0x450698 ?calculate_relevance@c_simulation_unit_pickup_event_definition@@UAAMPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@M@Z
float c_simulation_unit_pickup_event_definition::calculate_relevance(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data, float zero_relevance_distance)
{
    return simulation_calculate_event_relevance(this, event, zero_relevance_distance, telemetry_data, 0);
}

// @address 0x445520 ?gather_requirements_data@c_simulation_unit_pickup_event_definition@@UAA?AUs_simulation_event_requirements@@PBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@@Z
s_simulation_event_requirements c_simulation_unit_pickup_event_definition::gather_requirements_data(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data)
{
    s_simulation_event_requirements requirements;
    requirements.reference_count = 1;
    requirements.reference_delays_entity_deletion = false;
    requirements.can_be_transmitted = true;
    requirements.minimum_required_bits = c_simulation_unit_pickup_event_definition::minimum_required_bits(event, telemetry_data);
    return requirements;
}

// @address 0x233de8 ?prepare_event_data_for_gameworld@c_simulation_unit_pickup_event_definition@@UAAXJPAX@Z
void c_simulation_unit_pickup_event_definition::prepare_event_data_for_gameworld(long payload_size, void *payload)
{
}

// @address 0x415240 ?payload_size@c_simulation_unit_equipment_use_event_definition@@UAAJXZ
long c_simulation_unit_equipment_use_event_definition::payload_size()
{
    return sizeof(s_simulation_unit_equipment_use_event_data);
}

// @address 0x55a910 ?number_of_entity_references@c_simulation_unit_equipment_use_event_definition@@UAAJXZ
long c_simulation_unit_equipment_use_event_definition::number_of_entity_references()
{
    return 1;
}

// @address 0x1c3400 ?reference_delays_entity_deletion@c_simulation_unit_equipment_use_event_definition@@UAA_NXZ
bool c_simulation_unit_equipment_use_event_definition::reference_delays_entity_deletion()
{
    return false;
}

// @address 0x55a910 ?event_can_be_transmitted@c_simulation_unit_equipment_use_event_definition@@UAA_NPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@@Z
bool c_simulation_unit_equipment_use_event_definition::event_can_be_transmitted(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data)
{
    return true;
}

// @address 0x415870 ?minimum_required_bits@c_simulation_unit_equipment_use_event_definition@@UAAJPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@@Z
long c_simulation_unit_equipment_use_event_definition::minimum_required_bits(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data)
{
    return 32;
}

// @address 0x450698 ?calculate_relevance@c_simulation_unit_equipment_use_event_definition@@UAAMPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@M@Z
float c_simulation_unit_equipment_use_event_definition::calculate_relevance(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data, float zero_relevance_distance)
{
    return simulation_calculate_event_relevance(this, event, zero_relevance_distance, telemetry_data, 0);
}

// @address 0x445568 ?gather_requirements_data@c_simulation_unit_equipment_use_event_definition@@UAA?AUs_simulation_event_requirements@@PBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@@Z
s_simulation_event_requirements c_simulation_unit_equipment_use_event_definition::gather_requirements_data(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data)
{
    s_simulation_event_requirements requirements;
    requirements.reference_count = 1;
    requirements.reference_delays_entity_deletion = false;
    requirements.can_be_transmitted = true;
    requirements.minimum_required_bits = 32;
    return requirements;
}

// @address 0x233de8 ?prepare_event_data_for_gameworld@c_simulation_unit_equipment_use_event_definition@@UAAXJPAX@Z
void c_simulation_unit_equipment_use_event_definition::prepare_event_data_for_gameworld(long payload_size, void *payload)
{
}
