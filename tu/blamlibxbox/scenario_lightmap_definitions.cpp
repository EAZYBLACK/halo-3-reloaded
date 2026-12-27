// blamlibxbox/scenario_lightmap_definitions.obj: from the records 0x141348
// @compiler xdk6130
// @flags /TP /O2 /Oc
// @address 0x1513b8 ?scenario_lightmap_find_bsp@@YAPAUs_scenario_lightmap_bsp_data@@JJ@Z

/* Written from the binary's machine code */
#include "scenario/scenario_lightmap_definitions.h"
#include "tag_files/tag_types.h"
#include "tag_files/tag_groups.h"
#include "scenario/scenario_lightmap_types.h"
static __forceinline long scenario_lightmap_find_bsp_data_index(long scenario_lightmap_index, long bsp_reference_index)
{
    long result = -1;
    if (scenario_lightmap_index != -1) {
        const s_scenario_lightmap *definition = TAG_GET('sLdT', s_scenario_lightmap, scenario_lightmap_index);
        for (long i = 0; i < definition->lightmap_bsps.count; i++) {
            const s_scenario_lightmap_bsp_data *bsp = TAG_BLOCK_GET_ELEMENT(&definition->lightmap_bsps, i, s_scenario_lightmap_bsp_data);
            if (bsp->bsp_reference_index == bsp_reference_index) { result = i; break; }
        }
    }
    return result;
}

s_scenario_lightmap_bsp_data *scenario_lightmap_find_bsp(long scenario_lightmap_index, long bsp_reference_index)
{
    s_scenario_lightmap_bsp_data *result = 0;
    long index = scenario_lightmap_find_bsp_data_index(scenario_lightmap_index, bsp_reference_index);
    if (index != -1) {
        s_scenario_lightmap *definition = TAG_GET('sLdT', s_scenario_lightmap, scenario_lightmap_index);
        result = TAG_BLOCK_GET_ELEMENT(&definition->lightmap_bsps, index, s_scenario_lightmap_bsp_data);
    }
    return result;
}
