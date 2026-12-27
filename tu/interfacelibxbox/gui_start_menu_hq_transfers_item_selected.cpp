// interfacelibxbox/gui_start_menu_hq_transfers_item_selected.obj: from the records 0x4b8d60 0x4b8d68 0x4b8dc8 0x4b8e08 0x4b8ef0 0x4b8f48
// @flags /TP /O2 /Oc
#include "interface/gui_widget.h"
#include "interface/gui_data.h"
#include "interface/gui_screens/start_menu/gui_start_menu_hq_transfers.h"
// @address 0x52800 ??_7c_gui_transfers_selected_item_datasource@@6B@
// @address 0x4d0af8 ?get_column_names@c_gui_transfers_selected_item_datasource@@UAAXQAJPAJ@Z
// @address 0x4d0b18 ?initialize@c_gui_transfers_selected_item_datasource@@UAA_NJ@Z
// @address 0x4d0cf8 ?handle_list_item_chosen@c_gui_start_menu_hq_transfers_item_selected@@UAA_NPBVc_controller_input_message@@JPAVc_gui_list_item_widget@@PAVc_gui_data@@@Z
#include <ppcintrinsics.h>
#include <math.h>
#include <stdlib.h>
#include "interface/user_interface_memory.h"
#include "networking/online/online_files.h"
#include "interface/gui_screens/start_menu/gui_start_menu_hq_transfers_item_selected.h"
#include "interface/gui_screen_widget_legacy.h"
#include "cseries/crt_xdk.h"
#include "interface/c_gui_text_widget.h"
#include "interface/user_interface_messages.h"
#include "interface/c_gui_list_item_widget.h"
#include "tag_files/string_ids.h"

// @address 0x4d0af0 ?get_current_item_count_internal@c_gui_transfers_selected_item_datasource@@MAAJXZ
long c_gui_transfers_selected_item_datasource::get_current_item_count_internal()
{
    return item_count;
}

bool c_gui_transfers_selected_item_datasource::initialize(long name)
{
    m_name = name;
    item_count = 0;
    m_items[0] = _string_id_gui__cancel_transfer;
    long count = item_count;
    unsigned char has_secondary_item = this->item_is_first_in_queue;
    count++;
    item_count = count;
    if (has_secondary_item != 0)
        return true;
    m_items[count] = _string_id_gui__transfer_now;
    item_count++;
    return true;
}

void c_gui_transfers_selected_item_datasource::get_column_names(long *const column_names, long *column_count)
{
    *column_count = 0;
    column_names[*column_count] = _string_id_global__name;
    (*column_count)++;
}

// @address 0x4d0b78 ?get_string_id_value@c_gui_transfers_selected_item_datasource@@UAA_NJJPAJ@Z
bool c_gui_transfers_selected_item_datasource::get_string_id_value(long element_handle, long value_name, long *out_value)
{
    bool result = false;
    if (element_handle >= 0 && element_handle < item_count && value_name == _string_id_global__name) {
        *out_value = m_items[element_handle];
        result = true;
    }
    return result;
}

// @address 0x4d0bb8 ?initialize_datasource@c_gui_start_menu_hq_transfers_item_selected@@UAAXXZ
void c_gui_start_menu_hq_transfers_item_selected::initialize_datasource()
{
    gui_screen_widget_initialize_datasource(this);
    c_gui_transfers_selected_item_datasource *task = (c_gui_transfers_selected_item_datasource *)
        ::user_interface_malloc_tracked(sizeof(c_gui_transfers_selected_item_datasource), 0, 0);
    if (task) {
        new (task) c_gui_transfers_selected_item_datasource(filename, &m_item_status, m_item_is_first_in_queue);
        if (task->initialize(_string_id_gui__item)) {
            m_datasource[m_datasource_count] = task;
            m_datasource_count++;
            return;
        }
        task->~c_gui_transfers_selected_item_datasource();
        ::user_interface_free((void const *)(task));
    }
}

// @address 0x4d0ca0 ?update@c_gui_start_menu_hq_transfers_item_selected@@UAAXK@Z
void c_gui_start_menu_hq_transfers_item_selected::update(unsigned long current_milliseconds)

{
  gui_screen_widget_update(this, current_milliseconds);
  c_gui_text_widget *child_text_widget = static_cast<c_gui_text_widget *>(get_child_widget(_gui_text, _string_id_global__title));
  if (child_text_widget != 0)
      child_text_widget->set_text(m_item_status.description.metadata.display_name);

}

bool c_gui_start_menu_hq_transfers_item_selected::handle_list_item_chosen(
    const c_controller_input_message *message, long list_name, c_gui_list_item_widget *list_item_widget, c_gui_data *datasource)
{
    bool handled=false;
    if(list_name==_string_id_gui__item) {
        long chosen;
        if(datasource->get_string_id_value(list_item_widget->get_element_handle(),_string_id_global__name,&chosen)) {
            switch(chosen) {
            case _string_id_gui__cancel_transfer:
                online_file_manager_cancel_transfer(&g_online_file_manager, filename);
                transition_out_with_transition_type(_transition_out_normal, _screen_transition_type_normal);
                break;
            case _string_id_gui__transfer_now:
                g_online_file_manager.bump_transfer_priority(filename);
                transition_out_with_transition_type(_transition_out_normal, _screen_transition_type_normal);
                break;
            }
        }
        handled=true;
    }
    if(!handled) handled=false;
    return handled;
}
