#ifndef MODELS_MODEL_MATERIAL_H
#define MODELS_MODEL_MATERIAL_H

#include <stddef.h>
#include "cseries/cseries_types.h"
#include "game/materials.h"

// One element of the hlmt materials block: the damage section and global material type of a model material.
// Field sequence corroborated by TagTool Model.Material (Size 0x14; the trailing 2 bytes are compiler padding).
struct s_model_material {
    string_id name;
    short material_type;
    short damage_section_index;
    short runtime_collision_material_index;
    short runtime_damage_material_index;
    string_id global_material_name;
    c_global_material_type runtime_material_type;
};

typedef char damage_model_material_size[(sizeof(s_model_material) == 0x14) ? 1 : -1];
typedef char damage_model_material_section_offset[(offsetof(s_model_material, damage_section_index) == 6) ? 1 : -1];
typedef char damage_model_runtime_material_type_type_offset[(offsetof(s_model_material, runtime_material_type) == 0x10) ? 1 : -1];

#endif // MODELS_MODEL_MATERIAL_H
