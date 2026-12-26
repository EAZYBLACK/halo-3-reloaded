// objectslibxbox/unit_scripting.obj: from the records 0x2dd450 0x35a958 0x35a9c0 0x35aae8 0x35ac18 0x35ad08 0x35ae78 0x35af70 0x35b010 0x35b190 0x35b280 0x35b478 0x35b5e8 0x35b778 0x35b870 0x35bae0 0x35bbb0 0x35bc40
// @compiler xdk6130
// @flags /TP /O2 /Oc
#include "animations/mixing_board/mixing_board_slider_types.h"
#include "tag_files/tag_groups.h"
#include "memory/tls_globals.h"
#include "objects/object_header.h"
#include "memory/data_types.h"
#include "tag_files/tag_types.h"
#include "objects/object_iterator.h"
#include "objects/object_types.h"
#include "objects/object_datum.h"
#include "units/unit_types.h"
#include "units/unit_seat.h"
#include <ppcintrinsics.h>
#include "motor/action_system.h"
#include "objects/objects.h"
#include "units/units.h"
#include "ai/ai_vehicles.h"
#include "hs/hs_runtime.h"
#include "hs/object_lists.h"
#include "objects/damage.h"
#include "units/unit_scripting.h"
#include "units/action_request.h"
#include "units/unit_seat_source.h"
#include "objects/damage_response_types.h"
#include "simulation/game_interface/simulation_game_damage_operations.h"
#include "objects/object_list_header_types.h"
#include "objects/list_reference_types.h"
#include "hs/hs_function.h"
#include "hs/hs_runtime_data.h"
#include "hs/hs_unit_seats.h"
#include "units/vehicle_types.h"
#include "hs/hs_value_types.h"
#include "game/player_mapping_types.h"
#include "animations/mixing_board/mixing_board_definition.h"
#include "hs/hs_function_definition.h"
#include <string.h>
#include "animations/animation_manager.h"
#include "units/vehicle_definitions.h"
#include "units/unit_seat_helpers.h"
#include "memory/data.h"
#include "hs/object_list_inlines.h"

struct s_unit_scripting_request : action_request {
    __forceinline s_unit_scripting_request() { memset(this, 0, sizeof(*this)); }
};
// @address 0x2f2da0 unit_scripting_limit_lipsync_to_mouth_only_evaluate
// @address 0x370838 ?unit_scripting_set_maximum_vitality@@YAXJMM@Z
// @address 0x3708a0 ?units_scripting_set_maximum_vitality@@YAXJMM@Z
// @address 0x370be8 ?unit_scripting_impervious@@YAXJ_N@Z
// @address 0x370d58 ?unit_scripting_doesnt_drop_items@@YAXJ@Z
// @address 0x370e50 ?unit_scripting_limit_lipsync_to_mouth_only@@YAXJ_N@Z
// @address 0x370ef0 ?unit_scripting_start_user_animation_list@@YA_NJJJ_N@Z
// @address 0x371070 ?unit_scripting_vehicle_test_seat@@YA_NJJJ@Z
// @address 0x371160 ?unit_scripting_vehicle_test_seat_list@@YA_NJJJ@Z
// @address 0x371358 ?unit_scripting_enter_vehicle@@YAXJJJ@Z
// @address 0x3714c8 ?unit_scripting_exit_vehicle@@YAXJF@Z

// @address 0x371750 ?vehicle_scripting_load_magic@@YAFJJJ@Z
// @address 0x3719c0 ?unit_scripting_magic_melee_attack@@YAXXZ
// @address 0x371a90 ?unit_start_user_animation@@YA_NJJJ_N@Z
// @address 0x371b20 ?unit_start_user_animation_relative@@YA_NJJJ_NJ@Z



namespace {

static __forceinline long unit_scripting_list_iterator_new(long list_index, long *iterator)
{
    long result = -1;
    if (list_index != -1) {
        *iterator = datum_get<object_list_header_datum>(tls_object_list_header_data(), list_index)->first_reference_index;
        result = object_list_get_first(list_index, iterator);
    }
    return result;
}

}


namespace {

static __forceinline e_vehicle_type vehicle_definition_get_default_type(long vehicle_definition_index)
{
    const vehicle_definition *definition =
        (const vehicle_definition *)tag_get('vehi', vehicle_definition_index);
    e_vehicle_type result = _vehicle_type_none;
    for (long type_index = 0; type_index < 10; ++type_index)
    {
        if (definition->physics_types[type_index].count != 0)
        {
            result = (e_vehicle_type)type_index;
            break;
        }
    }
    return result;
}
}



namespace {
static __forceinline bool object_is_damage_locked(const unit_datum *object)
{
    return (object->object.damage_flags >> _object_dead_bit) & 1;
}
}



// 0x2dd450
extern "C" void unit_scripting_limit_lipsync_to_mouth_only_evaluate(short function_index, long thread_index, bool initialize)
{
    const hs_function_definition *definition = hs_function_table[function_index];
    hs_value *arguments = (hs_value *)hs_arguments_evaluate(thread_index, definition->formal_parameter_count, definition->formal_parameters, initialize);
    if (arguments) {
        unit_scripting_limit_lipsync_to_mouth_only(arguments[0].long_value, arguments[1].boolean_value);
        hs_return(thread_index, 0);
    }
}

void unit_scripting_set_maximum_vitality(long unit_index, float body_vitality, float shield_vitality)
{
    if (unit_index != -1) {
        unit_datum *object = (unit_datum *)object_get_and_verify_type(unit_index, ~0UL);
        if (!object_is_damage_locked(object))
            object_initialize_vitality(unit_index, &body_vitality, &shield_vitality);
    }
}




void units_scripting_set_maximum_vitality(long object_list_index, float body_vitality, float shield_vitality)
{
    long iterator;
    long reference;
    long object_index = unit_scripting_list_iterator_new(object_list_index, &iterator);
    if (object_index != -1) {
        float shield = shield_vitality;
        float body = body_vitality;
        reference = iterator;
        do {
            if (object_index != -1) {
                unit_datum *object = (unit_datum *)object_get_and_verify_type(object_index, ~0UL);
                if (!object_is_damage_locked(object))
                    object_initialize_vitality(object_index, &body, &shield);
            }
            object_index = object_list_get_next(object_list_index, &reference);
        } while (object_index != -1);
    }
}


// @address 0x370af8 units_scripting_set_current_vitality
extern "C" void units_scripting_set_current_vitality(long object_list_index, float body_vitality, float shield_vitality)
{
    long iterator;
    long reference;
    long object_index = unit_scripting_list_iterator_new(object_list_index, &iterator);
    if (object_index != -1) {
        reference = iterator;
        do {
            unit_scripting_set_current_vitality(object_index, body_vitality, shield_vitality);
            object_index = object_list_get_next(object_list_index, &reference);
        } while (object_index != -1);
    }
}

void unit_scripting_doesnt_drop_items(long object_list_index)
{
    long iterator;
    long reference;
    long object_index = unit_scripting_list_iterator_new(object_list_index, &iterator);
    if (object_index != -1) {
        reference = iterator;
        do {
            unit_datum *object = (unit_datum *)object_try_and_get_and_verify_type(object_index, _object_mask_unit);
            if (object)
                object->unit.unit_flags |= FLAG(_unit_doesnt_drop_items_bit);
            object_index = object_list_get_next(object_list_index, &reference);
        } while (object_index != -1);
    }
}

void unit_scripting_impervious(long object_list_index, bool impervious)
{
    long iterator;
    long reference;
    long object_index = unit_scripting_list_iterator_new(object_list_index, &iterator);
    if (object_index != -1) {
        reference = iterator;
        do {
            s_object_header *header = (s_object_header *)inl_datum_try_and_get(tls_object_header_data(), object_index);
            if (header && ((1U << header->object_type) & _object_mask_unit) != 0) {
                unit_datum *object = (unit_datum *)header->datum;
                if (object) {
                    if (impervious)
                        object->unit.unit_flags |= FLAG(_unit_impervious_bit);
                    else
                        object->unit.unit_flags &= ~FLAG(_unit_impervious_bit);
                }
            }
            object_index = object_list_get_next(object_list_index, &reference);
        } while (object_index != -1);
    }
}

void unit_scripting_limit_lipsync_to_mouth_only(long unit_index, bool limit)
{
    if (unit_index == -1)
        return;
    object_datum *object = (object_datum *)object_get_and_verify_type(unit_index, NONE);
    c_animation_manager *block = (c_animation_manager *)((char *)object + object->animation.offset);
    c_mixing_board_definition *layout = 0;
    if (block->m_mixing_board_definition_index <= 2)
        layout = &g_mixing_board_definition_list[block->m_mixing_board_definition_index];
    if (layout) {
        if (layout->m_component_data[_mixing_board_facial_animation_channel].count > 0) {
            unsigned char *data = (unsigned char *)block + layout->m_component_data[_mixing_board_facial_animation_channel].offset + 0xb0;
            if (data) {
                if (limit)
                    data[0x5b] |= 8;
                else
                    data[0x5b] &= ~8;
            }
        }
    }
}

bool unit_scripting_start_user_animation_list(long object_list_index, long animation_graph_index, long animation_name_id, bool interpolate)
{
    bool result = true;
    long iterator;
    long reference;
    long object_index = unit_scripting_list_iterator_new(object_list_index, &iterator);
    if (object_index != -1) {
        reference = iterator;
        do {
            s_object_header *header = (s_object_header *)inl_datum_try_and_get(tls_object_header_data(), object_index);
            void *object = 0;
            if (header && ((1U << header->object_type) & _object_mask_unit) != 0)
                object = header->datum;
            if (object)
                result = result && unit_start_user_animation(object_index, animation_graph_index, animation_name_id, interpolate);
            object_index = object_list_get_next(object_list_index, &reference);
        } while (object_index != -1);
    }
    return result;
}

bool unit_scripting_vehicle_test_seat(long unit_index, long seat_name_id, long child_index)
{
 bool result = false;
 if (unit_index != -1 && child_index != -1) {
  void *vehicle = object_try_and_get_and_verify_type(unit_index,_object_mask_unit);
  unit_datum *unit = (unit_datum *)object_get_and_verify_type(child_index,_object_mask_unit);
  if (vehicle) {
   unit_seat_source seats[64];
   short seat_count = 0;
   seat_count = unit_get_all_seats(unit_index,seats,64);
   for (long seat_index = 0; seat_index < seat_count; ++seat_index) {
    const unit_seat *seat = seats[seat_index].seat;
    if ((seat_name_id == _string_id_empty_string || seat_name_id == -1 || seat_name_id == seat->label) &&
     unit->object.parent_object_index == seats[seat_index].unit_index &&
     unit->unit.parent_seat_index == seats[seat_index].seat_index) {
     result = true;
     break;
    }
   }
  }
 }
 return result;
}


namespace {


static __forceinline long unit_scripting_player_unit_index_from_user_index(long user_index)
{
    long result = -1;
    if (user_index != -1)
        result = tls_player_mapping_globals()->input_user_unit_mapping[user_index];
    return result;
}
}

bool unit_scripting_vehicle_test_seat_list(long parent_unit_index, long seat_name_id, long object_list_index)
{
    bool result = false;
    if (parent_unit_index != -1) {
        unit_seat_source seats[64];
        short seat_count = unit_get_all_seats(parent_unit_index, seats, 64);
        for (long seat_index = 0; seat_index < seat_count; ++seat_index) {
            long local_index = seats[seat_index].seat_index;
            long object_index = seats[seat_index].unit_index;
            const unit_seat *seat = seats[seat_index].seat;
            if (seat_name_id == _string_id_empty_string || seat_name_id == -1 || seat_name_id == seat->label) {
                c_object_iterator<unit_datum> iterator;
                bool found = false;
                iterator.begin(_object_mask_unit, 0);
                while (iterator.next()) {
                    if (iterator.get_datum()->object.parent_object_index == object_index && iterator.get_datum()->unit.parent_seat_index == local_index) {
                        found = true;
                        break;
                    }
                }
                if (found) {
                    long list_cursor;
                    long list_object = unit_scripting_list_iterator_new(object_list_index, &list_cursor);
                    while (list_object != -1 && iterator.get_index() != list_object)
                        list_object = object_list_get_next(object_list_index, &list_cursor);
                    if (iterator.get_index() == list_object)
                        result = true;
                }
            }
        }
    }
    return result;
}

void unit_scripting_enter_vehicle(long unit_index, long parent_unit_index, long seat_name_id)
{
    if (unit_index == -1 || parent_unit_index == -1 || seat_name_id == _string_id_empty_string)
        return;
    unit_datum *unit = (unit_datum *)object_get_and_verify_type(unit_index, ~0UL);
    if (object_is_damage_locked(unit))
        return;
    if (unit->object.parent_object_index != -1 && (unsigned short)unit->unit.parent_seat_index != 0xffff)
        action_submit(unit_index, _action_vehicle_exit_immediate);
    if (unit->object.parent_object_index != -1)
        return;
    unit_seat_source seats[64];
    short seat_count = unit_get_all_seats(parent_unit_index, seats, 64);
    for (long seat_index = 0; seat_index < seat_count; ++seat_index) {
        const unit_seat *seat = seats[seat_index].seat;
        unsigned short seat_local = seats[seat_index].seat_index;
        long seat_object = seats[seat_index].unit_index;
        if (seat_name_id == seat->label &&
            ::unit_seat_get_occupant(seat_object, seat_local) == -1 &&
            ::unit_has_seat_animation(unit_index, seat_object, seat_local)) {
            action_request request;
            memset(&request, 0, sizeof(request));
            request.type = _action_vehicle_enter;
            request.vehicle_enter.vehicle_index = seat_object;
            request.vehicle_enter.seat_index = seat_local;
            request.vehicle_enter.immediate = false;
            request.vehicle_enter.force_entry = true;
            action_submit(unit_index, &request);
            return;
        }
    }
}

void unit_scripting_exit_vehicle(long unit_index, short exit_type)
{
    if (unit_index == -1)
        return;
    unit_datum *unit = (unit_datum *)object_get_and_verify_type(unit_index, ~0UL);
    if (unit->object.parent_object_index == -1 || (unsigned short)unit->unit.parent_seat_index == 0xffff)
        return;
    if (exit_type == 0) {
        s_unit_scripting_request request;
        request.type = _action_vehicle_exit;
        request.vehicle_exit.detach = true;
        action_submit(unit_index, (const action_request *)&request);
        return;
    }
    if (exit_type == 1) {
        s_unit_scripting_request request;
        request.type = _action_vehicle_ejection;
        request.vehicle_ejection.kill = false;
        action_submit(unit_index, (const action_request *)&request);
        return;
    }
    if (exit_type == 2) {
        s_unit_scripting_request request;
        request.type = _action_vehicle_ejection;
        request.vehicle_ejection.kill = true;
        action_submit(unit_index, (const action_request *)&request);
        return;
    }
    if (exit_type == 3) {
        s_unit_scripting_request request;
        request.type = _action_vehicle_exit;
        request.vehicle_exit.detach = true;
        request.vehicle_exit.exit_to_standing = true;
        action_submit(unit_index, (const action_request *)&request);
    }
}

long unit_scripting_object_get_turret(long object_index, short turret_index)
{
    long result = -1;
    if (object_index != -1)
    {
        object_datum *object =
            (object_datum *)object_get_and_verify_type(object_index, _object_mask_all);
        short current_turret_index = 0;
        object_index = object->first_child_object_index;
        while (object_index != -1)
        {
            object = (object_datum *)object_get_and_verify_type(object_index, _object_mask_all);
            if (((1 << object->object_identifier.get_type()) & (1 << _object_type_vehicle)) != 0 &&
                vehicle_definition_get_default_type(object->definition_index) == _vehicle_type_turret)
            {
                if (turret_index == current_turret_index)
                {
                    result = object_index;
                    break;
                }
                else
                    ++current_turret_index;
            }
            object_index = object->next_object_index;
        }
    }
    return result;
}

static __forceinline long unit_scripting_magic_list_get_first(long list_index, long *iterator)
{
    long result = -1;
    if (list_index != -1) {
        *iterator = datum_get<object_list_header_datum>(tls_object_list_header_data(), list_index)->first_reference_index;
        result = object_list_get_first(list_index, iterator);
    }
    return result;
}

static __forceinline long unit_scripting_magic_list_get_next(long *iterator)
{
    long result;
    s_data_array *array = tls_list_object_reference_data();
    if (*iterator != -1) {
        s_list_reference *reference = (s_list_reference *)(array->data + (unsigned short)*iterator * array->size);
        long next_index = reference->next_index;
        if (next_index != -1)
            __dcbt(0, array->data + (unsigned short)next_index * array->size);
        result = reference->value;
        *iterator = next_index;
    } else {
        result = -1;
    }
    return result;
}

short vehicle_scripting_load_magic(long parent_object_index, long hs_unit_seat_designator, long object_list_index)
{
    short count = 0;
    if (parent_object_index != -1) {
        unit_datum *vehicle = (unit_datum *)object_get_and_verify_type(parent_object_index, ~0UL);
        if (!object_is_damage_locked(vehicle)) {
            unit_seat_source sources[64];
            long source_count = ::hs_get_unit_seats(
                parent_object_index, hs_unit_seat_designator, _vehicle_seat_desire_any, _unit_seat_empty, sources, 64);
            if (source_count > 0) {
                long iterator;
                for (long unit_index = unit_scripting_magic_list_get_first(object_list_index, &iterator);
                     unit_index != -1;
                     unit_index = unit_scripting_magic_list_get_next(&iterator)) {
                    unit_datum *unit = (unit_datum *)object_get_and_verify_type(unit_index, ~0UL);
                    if (((1 << unit->object.object_type) & _object_mask_unit) != 0) {
                        for (long i = 0; i < source_count; i++) {
                            unit_seat_source *source = &sources[i];
                            long source_vehicle = source->unit_index;
                            if (source_vehicle != -1) {
                                short source_seat = source->seat_index;
                                if (::unit_has_seat_animation(unit_index, source_vehicle, source_seat)) {
                                    if (unit->object.parent_object_index != -1)
                                        action_submit(unit_index, _action_vehicle_exit_immediate);
                                    action_request request;
                                    memset(&request, 0, sizeof(request));
                                    request.type = _action_vehicle_enter;
                                    request.vehicle_enter.vehicle_index = source_vehicle;
                                    request.vehicle_enter.seat_index = source_seat;
                                    request.vehicle_enter.immediate = false;
                                    request.vehicle_enter.force_entry = true;
                                    if (action_submit(unit_index, &request)) {
                                        long actor = unit->unit.actor_index;
                                        if (actor != -1) {
                                            long target_vehicle = source->unit_index;
                                            long root = ai_get_root_vehicle(target_vehicle);
                                            ::actor_attach_to_vehicle(actor, root, true);
                                            actor_attach_to_seat(actor, target_vehicle, source->seat_index, 0.0f, true);
                                        }
                                        source->unit_index = -1;
                                        count++;
                                        break;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return count;
}

void unit_scripting_magic_melee_attack()
{
    long user_index = -1;
    for (long index = 0; index < 4; ++index) {
        if (tls_player_mapping_globals()->input_user_player_mapping[index] != -1) {
            user_index = index;
            break;
        }
    }
    long unit_index = unit_scripting_player_unit_index_from_user_index(user_index);
    if (unit_index != -1) {
        s_unit_scripting_request request;
        memset(&request, 0, sizeof(request));
        request.type = _action_melee_ai;
        request.melee_ai.melee_direction = _unit_melee_direction_front;
        action_submit(unit_index, (const action_request *)&request);
    }
}

bool unit_start_user_animation(long unit_index, long animation_graph_index, long animation_name_id, bool interpolate)
{
    if (unit_index != -1) {
        s_unit_scripting_request request;
        request.type = _action_custom_animation;
        request.custom_animation.animation_graph_index = animation_graph_index;
        request.custom_animation.animation_name_id = animation_name_id;
        request.custom_animation.interpolate = interpolate;
        request.custom_animation.relative_object_index = -1;
        request.custom_animation.enable_looping = false;
        request.custom_animation.alignment_and_position_valid = false;
        request.custom_animation.hold_last_frame = false;
        request.custom_animation.animate_to_death = false;
        return action_submit(unit_index, (const action_request *)&request);
    } else {
        return false;
    }
}

bool unit_start_user_animation_relative(long unit_index, long animation_graph_index, long animation_name_id, bool interpolate, long relative_object_index)
{
    if (unit_index != -1) {
        s_unit_scripting_request request;
        request.type = _action_custom_animation;
        request.custom_animation.animation_graph_index = animation_graph_index;
        request.custom_animation.animation_name_id = animation_name_id;
        request.custom_animation.interpolate = interpolate;
        request.custom_animation.relative_object_index = relative_object_index;
        request.custom_animation.enable_looping = false;
        request.custom_animation.alignment_and_position_valid = false;
        request.custom_animation.hold_last_frame = false;
        request.custom_animation.animate_to_death = false;
        return action_submit(unit_index, (const action_request *)&request);
    } else {
        return false;
    }
}
// @address 0x3709c8 ?unit_scripting_set_current_vitality@@YAXJMM@Z
void unit_scripting_set_current_vitality(long unit_index, float body_vitality, float shield_vitality)
{
    if (unit_index != -1)
    {
        unit_datum *unit = (unit_datum *)object_get_and_verify_type(unit_index, ~0UL);
        if (!object_is_damage_locked(unit))
        {
            const s_damage_owner *owner = damage_owner_unknown();
            float zero = 0.0f;
            float one = 1.0f;
            float shield_fraction;
            float body_fraction;
            if (!(unit->object.maximum_shield_vitality > zero))
                shield_fraction = zero;
            else if (!(shield_vitality < unit->object.maximum_shield_vitality))
                shield_fraction = one;
            else
                shield_fraction = shield_vitality / unit->object.maximum_shield_vitality;

            if (!(unit->object.maximum_body_vitality > zero))
                body_fraction = zero;
            else if (!(body_vitality < unit->object.maximum_body_vitality))
                body_fraction = one;
            else
                body_fraction = body_vitality / unit->object.maximum_body_vitality;

            object_deplete_shield(unit_index, shield_fraction <= zero, owner);
            float old_body_vitality = unit->object.body_vitality;
            unit->object.shield_vitality = shield_fraction;
            if (old_body_vitality > zero && !(body_fraction > zero))
            {
                s_damage_response_data response;
                memset(&response, 0, sizeof(response));
                object_deplete_body_internal(unit_index, 0, owner, &response, true, 0);
            }
            unit->object.body_vitality = body_fraction;
        }
    }
}
