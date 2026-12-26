// blamlibxbox/physics_models.obj: from the records 0x2de920
// @flags /TP /O2 /Oc
#include "math/matrix_math_types.h"
#include "tag_files/tag_types.h"
#include "objects/object_datum.h"
#include "physics/physics_models.h"
#include "cache/cache_files.h"
#include "objects/object_header.h"
#include "tag_files/tag_groups.h"
#include "physics/physics_model_instance.h"
#include "objects/object_material_types.h"

bool physics_model_instance_new(s_physics_model_instance *instance,long object_index) {
 bool result=false;
 object_datum *object=object_get(object_index);
 s_object_material_definition *definition=(s_object_material_definition *)tag_get('obje',object->definition_index);
 if (definition->model.index!=-1) {
  s_model_definition *model=(s_model_definition *)tag_get('hlmt',definition->model.index);
  if (model->physics_model_index!=-1) {
   s_physics_model_definition *physics=(s_physics_model_definition *)tag_get('phmo',model->physics_model_index);
   long region_count,node_count;
   char *permutations;
   {
    object_datum *region_object=object_get(object_index);
    long size=region_object->region_information.size;
    char *base=(char *)region_object+region_object->region_information.offset;
    if ((bool)((region_object->flags>>_object_render_model_has_instances_bit)&1)) size-=16;
    region_count=size/10;
    permutations=base+region_count*8;
   }
   object_datum *node_object=object_get(object_index);
   node_count=node_object->node_matrices.size/(long)sizeof(real_matrix4x3);
   real_matrix4x3 *nodes=(real_matrix4x3 *)((char *)node_object+node_object->node_matrices.offset);
   instance->object_index=object_index;
   instance->havok_component_index=object->havok_component_index;
   object_get_world_matrix(object_index,&instance->object_matrix);
   instance->model_definition_index=definition->model.index;
   instance->physics_model_definition_index=model->physics_model_index;
   instance->model=model;
   instance->physics_model=physics;
   instance->region_permutation_indices=permutations;
   instance->matrices=nodes;
   result=true;
  }
 }
 return result;
}
