// blamlibxbox/models.obj: from the records 0x10b140 0x262f60 0x262fc8 0x263118 0x2631c8 0x2635a8 0x263810 0x263870 0x2638d0 0x263af8
// @flags /TP /O2 /Oc
#include "tag_files/string_ids.h"
#include "math/matrix_math_types.h"
#include "memory/tls_globals.h"
#include "math/random_math.h"
#include "tag_files/tag_types.h"
#include "effects/effects.h"
#include "effects/effect_creation_data.h"
#include "models/models.h"
#include "models/model_variant_types.h"
#include "models/render_model_definitions.h"
#include "math/matrix_math.h"
#include "objects/object_header.h"
// @address 0x11b008 ?model_adjust_node_matrices_children_recursive@@YAXPBUrender_model_definition@@PBUreal_matrix4x3@@JJPAU2@@Z
// @address 0x2743b0 ?model_find_region_by_name@@YAJJJ@Z
// @address 0x274418 ?model_instance_group_choose_instances@@YAXPBUs_model_definition@@JPAK@Z
// @address 0x274568 ?model_instance_group_calculate_all_possible_instances@@YAXJJPAK@Z
// @address 0x274618 ?model_select_initial_permutation@@YAXJJPADPAUobject_region_information@@JPAUs_model_customization_region@@J@Z
// @address 0x2749f8 ?model_set_state_or_property_per_region@@YA_NJJJJJ_NJFPADPAUobject_region_information@@@Z
// @address 0x274c60 ?model_find_region_by_physics_region_index@@YAJJJ@Z
// @address 0x274cc0 ?model_find_node@@YAJJJ@Z
// @address 0x274d20 ?model_find_permutation_possibilities@@YAXPBUs_model_variant_region@@JJJ_NPAJJPAUs_model_permutation_possibility@@@Z
// @address 0x274f48 ?model_select_permutation_possibility@@YAJJPBUs_model_permutation_possibility@@@Z


#include "models/model_types.h"
#include "tag_files/tag_groups.h"
#include "math/random_math_range.h"
extern "C" {
}







void model_adjust_node_matrices_children_recursive(const render_model_definition *render_model, const real_matrix4x3 *adjustment_matrix,
    long root_node_index, long node_matrices_count, real_matrix4x3 *node_matrices)
{
    unsigned char stack[256];
    long depth = -1;
    const render_model_node *node = (const render_model_node *)render_model->nodes.address + root_node_index;
    long child_index = node->first_child_node_index;
    while (child_index != -1) {
        node = (const render_model_node *)render_model->nodes.address + child_index;
        matrix4x3_multiply(adjustment_matrix, &node_matrices[child_index], &node_matrices[child_index]);
        long next_index = node->next_sibling_node_index;
        if (next_index != -1) {
            if (node->first_child_node_index != -1)
                stack[++depth] = (unsigned char)node->first_child_node_index;
            child_index = next_index;
        } else {
            child_index = node->first_child_node_index;
            if (child_index == -1 && depth >= 0)
                child_index = stack[depth--];
        }
    }
}

long model_find_region_by_name(long model_index, long region_name)
{
    long result = -1;
    if (model_index != -1 && region_name != 0) {
        s_model_definition *model = TAG_GET('hlmt', s_model_definition, model_index);
        for (long region_index = 0; region_index < model->runtime_regions.count; region_index++) {
            s_model_region *region = (s_model_region *)tag_block_get_element_with_size(&model->runtime_regions, region_index, sizeof(s_model_region));
            if (region->name == region_name) {
                result = region_index;
                break;
            }
        }
    }
    return result;
}

void model_instance_group_choose_instances(const s_model_definition *model, long instance_group_index, unsigned long *instance_bitfield)
{
    const c_model_instance_group *group = (const c_model_instance_group *)tag_block_get_element_with_size(
        &model->instance_groups, instance_group_index, sizeof(c_model_instance_group));
    float random = _real_random_range(get_local_random_seed_address(), 0.0f, group->total_probability);
    bool choose_all = group->choice == _choose_all_members;
    for (long member_index = 0; member_index < group->member_list.count; ++member_index) {
        const c_model_instance_group_member *member = (const c_model_instance_group_member *)tag_block_get_element_with_size(
            &group->member_list, member_index, sizeof(c_model_instance_group_member));
        if (choose_all || random < member->probability) {
            if (member->subgroup_block_index != -1) {
                unsigned long subgroup_instances[2] = {0, 0};
                model_instance_group_choose_instances(model, member->subgroup_block_index, subgroup_instances);
                instance_bitfield[0] |= subgroup_instances[0];
                instance_bitfield[1] |= subgroup_instances[1];
            }
            for (long word = 0; word < 2; ++word)
                instance_bitfield[word] |= member->instance_placement_mask[word];
            if (!choose_all)
                break;
        } else {
            random -= member->probability;
        }
    }
}

void model_instance_group_calculate_all_possible_instances(long model_index, long instance_group_index, unsigned long *instance_bitfield)
{
    s_model_definition *model = TAG_GET('hlmt', s_model_definition, model_index);
    c_model_instance_group *group = (c_model_instance_group *)tag_block_get_element_with_size(&model->instance_groups, instance_group_index, sizeof(c_model_instance_group));
    for (long member_index = 0; member_index < group->member_list.count; ++member_index) {
        c_model_instance_group_member *member = (c_model_instance_group_member *)tag_block_get_element_with_size(
            &group->member_list, member_index, sizeof(c_model_instance_group_member));
        if (member->subgroup_block_index != -1)
            model_instance_group_calculate_all_possible_instances(model_index, member->subgroup_block_index, instance_bitfield);
        for (long word = 0; word < 2; ++word)
            instance_bitfield[word] |= member->instance_placement_mask[word];
    }
}

struct s_model_variant_region;

static __forceinline long models_find_variant_region_by_region_index(long model_index, long variant_index, long region_index)
{
    long result = -1;
    if (model_index != -1 && variant_index != -1 && region_index != -1) {
        s_model_definition *model = TAG_GET('hlmt', s_model_definition, model_index);
        s_model_variant *variant = (s_model_variant *)tag_block_get_element_with_size(&model->variants, variant_index, sizeof(s_model_variant));
        result = variant->runtime_variant_region_indices[region_index];
    }
    return result;
}
static __forceinline void models_initialize_permutation_possibility(long permutation_index, s_model_permutation_possibility *possibility)
{
    possibility->region_permutation_index = permutation_index;
    possibility->variant_permutation_index = -1;
    possibility->state = _model_state_default;
    possibility->state_property_flags = 0;
    possibility->looping_effect_definition_index = -1;
    possibility->looping_effect_marker_name = 0;
    possibility->probability = 1.0f;
}

void model_select_initial_permutation(long model_index, long variant_index, char *region_permutation_indices,
    object_region_information *region_information, long disabled_regions, s_model_customization_region *model_customization_overrides,
    long model_customization_override_count)
{
    s_model_definition *model = TAG_GET('hlmt', s_model_definition, model_index);
    long region_index;
    for (region_index = 0; region_index < model->runtime_regions.count; ++region_index) {
        region_permutation_indices[region_index] = -1;
        region_information[region_index].variant_permutation_index = -1;
        region_information[region_index].region_state = _model_state_default;
        region_information[region_index].region_state_properties = 0;
        region_information[region_index].looping_effect_index = -1;
    }
    for (region_index = 0; region_index < model->runtime_regions.count; ++region_index) {
        s_model_region *region = (s_model_region *)tag_block_get_element_with_size(&model->runtime_regions, region_index, sizeof(s_model_region));
        long possibility_count = 0;
        s_model_permutation_possibility possibilities[32];
        if (variant_index != -1) {
            s_model_variant *variant = (s_model_variant *)tag_block_get_element_with_size(&model->variants, variant_index, sizeof(s_model_variant));
            long variant_region_index = models_find_variant_region_by_region_index(model_index, variant_index, region_index);
            if (variant_region_index != -1) {
                const s_model_variant_region *variant_region = (const s_model_variant_region *)tag_block_get_element_with_size(
                    &variant->regions, variant_region_index, sizeof(s_model_variant_region));
                model_find_permutation_possibilities(variant_region, -1, _model_state_default, 0, true, &possibility_count, 32, possibilities);
            }
        }
        if (possibility_count == 0) {
            for (long permutation_index = 0; permutation_index < region->permutations.count; ++permutation_index) {
                s_model_permutation *permutation = (s_model_permutation *)tag_block_get_element_with_size(
                    &region->permutations, permutation_index, sizeof(s_model_permutation));
                if ((permutation->flags & FLAG(_model_permutation_cannot_be_chosen_randomly_bit)) == 0) {
                    models_initialize_permutation_possibility(permutation_index, &possibilities[possibility_count]);
                    ++possibility_count;
                }
            }
            if (possibility_count == 0 && region->permutations.count > 0) {
                models_initialize_permutation_possibility(0, &possibilities[possibility_count]);
                ++possibility_count;
            }
        }
        if ((disabled_regions & (1 << region_index)) == 0) {
            long chosen_possibility_index = -1;
            for (long customization_index = 0; customization_index < model_customization_override_count; ++customization_index) {
                if (region->name == model_customization_overrides[customization_index].region) {
                    for (long possibility_index = 0; possibility_index < possibility_count; ++possibility_index) {
                        long permutation_index = possibilities[possibility_index].region_permutation_index;
                        if (permutation_index != -1) {
                            s_model_permutation *permutation = (s_model_permutation *)tag_block_get_element_with_size(
                                &region->permutations, permutation_index, sizeof(s_model_permutation));
                            if (permutation->name == model_customization_overrides[customization_index].permutation) {
                                chosen_possibility_index = possibility_index;
                                break;
                            }
                        }
                    }
                    break;
                }
            }
            if (chosen_possibility_index == -1)
                chosen_possibility_index = model_select_permutation_possibility(possibility_count, possibilities);
            if (chosen_possibility_index != -1) {
                s_model_permutation_possibility *chosen_possibility = &possibilities[chosen_possibility_index];
                region_permutation_indices[region_index] = (char)chosen_possibility->region_permutation_index;
                region_information[region_index].variant_permutation_index = (char)chosen_possibility->variant_permutation_index;
                region_information[region_index].region_state_properties = (unsigned char)chosen_possibility->state_property_flags;
                region_information[region_index].region_state = (signed char)chosen_possibility->state;
            }
        }
    }
}

struct s_effect_creation_data;

bool model_set_state_or_property_per_region(long object_index, long model_index, long variant_index, long specified_region_index,
    long model_state, bool force_new_state, long property_flag_index, short region_property_flag_value_bit_vector, char *region_permutation_indices,
    object_region_information *region_information)
{
    s_model_definition *model = TAG_GET('hlmt', s_model_definition, model_index);
    bool result = false;
    for (long region_index = 0; region_index < model->runtime_regions.count; region_index++) {
        object_region_information *region = &region_information[region_index];
        long state = model_state == -1 ? region->region_state : model_state;
        long properties = region->region_state_properties;
        if (property_flag_index != -1) {
            if (region_property_flag_value_bit_vector & (1 << region_index)) properties |= 1 << property_flag_index;
            else properties &= ~(1 << property_flag_index);
        }
        if ((state >= region->region_state || force_new_state) && ((unsigned char)region_permutation_indices[region_index] != 255 || force_new_state) &&
            (specified_region_index == -1 || specified_region_index == region_index))
        {
            long variant_region_index = models_find_variant_region_by_region_index(model_index, variant_index, region_index);
            long possibility_count = 0;
            s_model_permutation_possibility possibilities[32];
            if (variant_region_index != -1) {
                s_model_variant *variant = (s_model_variant *)tag_block_get_element_with_size(&model->variants, variant_index, sizeof(s_model_variant));
                const s_model_variant_region *variant_region = (const s_model_variant_region *)tag_block_get_element_with_size(
                    &variant->regions, variant_region_index, sizeof(s_model_variant_region));
                model_find_permutation_possibilities(
                    variant_region, (signed char)region->variant_permutation_index, state, properties, false, &possibility_count, 32, possibilities);
            }
            long possibility_index = model_select_permutation_possibility(possibility_count, possibilities);
            if (possibility_index != -1) {
                const s_model_permutation_possibility *possibility = &possibilities[possibility_index];
                region_permutation_indices[region_index] = (char)possibility->region_permutation_index;
                region->variant_permutation_index = (char)possibility->variant_permutation_index;
                if (region->region_state != possibility->state) {
                    if (region->looping_effect_index != -1) effect_stop(region->looping_effect_index, true);
                    if (possibility->looping_effect_definition_index != -1) {
                        s_effect_creation_data creation;
                        creation.flags = 0;
                        effect_creation_data_initialize(&creation);
                        creation.definition_index = possibility->looping_effect_definition_index;
                        creation.object_index = object_index;
                        creation.scale_a_function_reference = _string_id_global__one;
                        creation.scale_b_function_reference = _string_id_global__one;
                        creation.input_marker_name = possibility->looping_effect_marker_name;
                        creation.flags = (FLAG(_effect_creation_create_attached_bit) | FLAG(_effect_creation_create_looping_bit));
                        region->looping_effect_index = effect_new_from_creation_data(&creation);
                    }
                }
                region->region_state = (signed char)possibility->state;
                region->region_state_properties = (unsigned char)possibility->state_property_flags;
                result = true;
            }
        }
    }
    return result;
}

long model_find_region_by_physics_region_index(long model_index, long physics_model_region_index)
{
    s_model_definition *model = TAG_GET('hlmt', s_model_definition, model_index);
    long result = -1;
    for (long region_index = 0; region_index < model->runtime_regions.count; region_index++) {
        s_model_region *region = (s_model_region *)tag_block_get_element_with_size(&model->runtime_regions, region_index, sizeof(s_model_region));
        if (region->physics_region_index == physics_model_region_index) {
            result = region_index;
            break;
        }
    }
    return result;
}

long model_find_node(long model_index, long name)
{
    long result = -1;
    if (model_index != -1) {
        s_model_definition *model = TAG_GET('hlmt', s_model_definition, model_index);
        for (long node_index = 0; node_index < model->runtime_nodes.count; node_index++) {
            s_model_node *node = (s_model_node *)tag_block_get_element_with_size(&model->runtime_nodes, node_index, sizeof(s_model_node));
            if (node->name == name) {
                result = node_index;
                break;
            }
        }
    }
    return result;
}



void model_find_permutation_possibilities(const s_model_variant_region *variant_region, long required_variant_permutation_index, long model_state, long state_property_flags,
    // match: 0x274d20: keeps *possibility_count in a register across the possibilities stores instead of an lwz reload before each store
    bool allow_random_selection, long *__restrict possibility_count_parameter, long maximum_possibility_count,
    s_model_permutation_possibility *possibilities)
{
    // match: 0x274d20: folds the count guard into cmpwi against 32 instead of a cmpw against the loaded parameter
    __assume(maximum_possibility_count == 32);
    long *possibility_count = possibility_count_parameter;
    long passes = 1;
    while (passes-- != 0) {
        for (long variant_index = 0; variant_index < variant_region->permutations.count; variant_index++) {
            if (required_variant_permutation_index == -1 || required_variant_permutation_index == variant_index) {
                const s_model_variant_permutation *permutation = (const s_model_variant_permutation *)tag_block_get_element_with_size(
                    &variant_region->permutations, variant_index, sizeof(s_model_variant_permutation));
                bool found = false;
                long permutation_index = -1;
                long effect = -1;
                long flags = 0;
                long selected_type = model_state;
                unsigned char selected_property = (unsigned char)state_property_flags;
                if (allow_random_selection && permutation->states.count > 0) {
                    float random_value = _real_random(tls_random_seed(), __FILE__, __FUNCTION__, __LINE__);
                    float accumulated_weight = 0.0f;
                    for (long state_index = 0; state_index < permutation->states.count; state_index++) {
                        const s_model_variant_state *state = (const s_model_variant_state *)tag_block_get_element_with_size(
                            &permutation->states, state_index, sizeof(s_model_variant_state));
                        if (state->initial_probability + accumulated_weight > random_value) {
                            permutation_index = state->runtime_permutation_index;
                            effect = state->looping_effect.index;
                            flags = state->looping_effect_marker_name;
                            selected_type = state->state;
                            selected_property = state->state_property_flags;
                            found = true;
                            break;
                        }
                        accumulated_weight += state->initial_probability;
                    }
                    if (!found) {
                        permutation_index = permutation->runtime_permutation_index;
                        found = true;
                    }
                } else if (model_state == _model_state_default && state_property_flags == 0) {
                    permutation_index = permutation->runtime_permutation_index;
                    found = true;
                } else {
                    for (long state_index = 0; state_index < permutation->states.count; state_index++) {
                        const s_model_variant_state *state = (const s_model_variant_state *)tag_block_get_element_with_size(
                            &permutation->states, state_index, sizeof(s_model_variant_state));
                        if (state->state == model_state && state->state_property_flags == state_property_flags) {
                            permutation_index = state->runtime_permutation_index;
                            effect = state->looping_effect.index;
                            flags = state->looping_effect_marker_name;
                            found = true;
                            break;
                        }
                    }
                }
                if (found && *possibility_count < maximum_possibility_count) {
                    possibilities[*possibility_count].region_permutation_index = permutation_index;
                    possibilities[*possibility_count].variant_permutation_index = variant_index;
                    possibilities[*possibility_count].state = selected_type;
                    possibilities[*possibility_count].state_property_flags = selected_property;
                    possibilities[*possibility_count].looping_effect_definition_index = effect;
                    possibilities[*possibility_count].looping_effect_marker_name = flags;
                    possibilities[*possibility_count].probability = permutation->probability;
                    ++*possibility_count;
                }
            }
        }
        if (*possibility_count == 0 && state_property_flags != 0) {
            ++passes;
            state_property_flags = 0;
        }
    }
}

long model_select_permutation_possibility(long possibility_count, const s_model_permutation_possibility *possibilities)
{
    // match: 0x274f48: shifts load temporaries so both weight sums keep the total in the first fadds operand.
    __assume(possibilities != 0);
    long result = -1;
    if (possibility_count == 0) {
        result = -1;
    } else if (possibility_count == 1) {
        result = 0;
    } else if (possibility_count > 1) {
        // match: 0x274f48: same temporary shift for the remainder loop of the total weight sum.
        __assume(possibility_count > 1);
        float total_weight = 0.0f;
        long index;
        for (index = 0; index < possibility_count; index++)
            total_weight += possibilities[index].probability;
        float random_weight = _real_random_range(tls_random_seed(), 0.0f, total_weight);
        float cumulative_weight = 0.0f;
        for (index = 0; index < possibility_count; index++) {
            cumulative_weight += possibilities[index].probability;
            if (random_weight <= cumulative_weight || index == possibility_count - 1) {
                result = index;
                break;
            }
        }
    }
    return result;
}
