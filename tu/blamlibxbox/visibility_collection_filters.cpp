// blamlibxbox/visibility_collection_filters.obj: from the records 0x57f340
// @flags /TP /O2 /Oc
// @address 0x595430 ?postprocess_filter_unlight_non_visible_items@c_visibility_collection@@SAXXZ
#include "visibility/visible_items_types.h"
#include "visibility/visible_items.h"

#include "visibility/visibility_collection.h"
#include "cseries/cseries.h"

void c_visibility_collection::postprocess_filter_unlight_non_visible_items()
{
    s_visible_items &items = c_visible_items::get_global_items();
    long root_start = c_visible_items::get_root_objects_starting_index();
    long root_count = items.root_objects.get_count();
    long camera_root_start = 0;
    long camera_root_count = c_visible_items::get_camera_root_objects_count();
    for (long root_index = root_start; root_index < root_count; root_index++)
    {
        bool found = false;
        bool camera_flag = false;
        s_visible_object_hierarchy &root = items.root_objects[root_index];
        if (root.visibility_object_index_count > 0)
        {
            s_visible_object_render_visibility &visibility = items.objects[root.first_visibility_object_index];
            for (long camera_index = camera_root_start; camera_index < camera_root_count && found == 0; camera_index++)
            {
                s_visible_object_hierarchy &camera_root = items.root_objects[camera_index];
                if (camera_root.visibility_object_index_count > 0)
                {
                    for (long object_index = camera_root.first_visibility_object_index;
                        object_index < camera_root.first_visibility_object_index + camera_root.visibility_object_index_count && found == 0; object_index++)
                    {
                        s_visible_object_render_visibility &camera_visibility = items.objects[object_index];
                        found |= camera_visibility.object_index - visibility.object_index == 0;
                        camera_flag = (camera_root.flags & FLAG(_visible_item_lit_bit)) != 0;
                    }
                }
            }
        }
        if (found == 0)
            root.flags &= ~FLAG(_visibility_object_visible_bit);
        else if (camera_flag)
            root.flags |= FLAG(_visibility_object_visible_bit);
        else
            root.flags &= ~FLAG(_visibility_object_visible_bit);
    }
    long camera_instance_start = 0;
    long camera_instance_count = c_visible_items::get_camera_instances_count();
    long instance_start = c_visible_items::get_instances_starting_index();
    long instance_count = items.instances.get_count();
    for (long instance_index = instance_start; instance_index < instance_count; instance_index++)
    {
        bool found = false;
        s_visible_instances &instance = items.instances[instance_index];
        for (long camera_index = camera_instance_start; camera_index < camera_instance_count && found == 0; camera_index++)
        {
            s_visible_instances &camera_instance = items.instances[camera_index];
            found |= camera_instance.structure_bsp_instance_index - instance.structure_bsp_instance_index == 0;
        }
        if (found == 0)
            instance.flags &= ~FLAG(_visible_item_lit_bit);
    }
}
