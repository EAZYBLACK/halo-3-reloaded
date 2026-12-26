// interfacelibxbox/gui_start_menu_hq_transfers.obj: from the records 0x4af9a0 0x4b81d8 0x4b81e0 0x4b8258 0x4b8360 0x4b83d0 0x4b8420 0x4b8470 0x4b8560 0x4b8600 0x4b89c8 0x4b8b48 0x4b8c18
#include "saved_games/saved_game_item_metadata.h"
// @flags /TP /O2 /Oc
#include "shell/shell.h"
#include "interface/gui_screens/start_menu/gui_start_menu_hq_transfers.h"
#include "interface/gui_screens/start_menu/start_menu_string_ids.h"
#include "saved_games/saved_game_files.h"
// @address 0x526c8 ??_7c_active_transfers_datasource@@6B@
// @address 0x4d0758 ?update_render_state@c_gui_start_menu_hq_transfers@@UAAXK@Z
#include "interface/gui_widget_tree.h"
#include "interface/gui_screen_widget_legacy.h"
// @address 0x49c4e0 ?initialize_datasource@c_gui_screen_widget@@UAAXXZ
#include "interface/gui_widget_types.h"
#include "game/map_variant.h"
#include "interface/user_interface_messages.h"
#include "networking/online/online_file_work_item_types.h"
// @address 0x4cffe8 ?get_column_names@c_active_transfers_datasource@@UAAXQAJPAJ@Z
// @address 0x4d0200 ?get_string_id_value@c_active_transfers_datasource@@UAA_NJJPAJ@Z
// @address 0x4d0160 ?get_qword_value@c_active_transfers_datasource@@UAA_NJJPA_K@Z
// @address 0x4d01b0 ?get_real_value@c_active_transfers_datasource@@UAA_NJJPAM@Z
// @address 0x4d00f0 ?get_integer_value@c_active_transfers_datasource@@UAA_NJJPAJ@Z
// @address 0x4a1760 ?update_render_state@c_gui_widget@@UAAXK@Z
// @address 0x4a3180 ?get_child_widget@c_gui_widget@@QAAPAV1@W4e_gui_widget_type@@J@Z
// @address 0x4a0b10 ?set_visible@c_gui_widget@@QAAX_N@Z
// @address 0x4a2408 ?set_full_animation_state@c_gui_widget@@QAAXPBUs_animation_transform@@_N@Z
// @address 0x4a3250 gui_widget_get_first_child_widget_by_type
// @address 0x4a33c8 gui_widget_get_next_list_item_widget
// @address 0x3cde30 online_file_manager_is_running
// @address 0x3d1b20 ?get_transfer_status@c_online_files_active_transfer_tracker@@QBA_NJPAUs_queued_work_item_status@@@Z
// @address 0x4a3438 gui_widget_set_use_alternate_ambient_state
// @address 0x4a9b38 gui_custom_bitmap_widget_set_map_image_from_metadata_datasource
// @address 0x5024a8 ?update@c_start_menu_pane_screen_widget@@UAAXK@Z
// @address 0x4d0390 ?update@c_gui_start_menu_hq_transfers@@UAAXK@Z
// @address 0x49a518 ??0c_load_screen_message@@QAA@JW4e_controller_index@@W4e_window_index@@J@Z
// @address 0x49d848 ?get_render_window@c_gui_screen_widget@@QAA?AW4e_window_index@@XZ
// @address 0x946a8 ?internal_critical_section_enter@@YAXJ@Z
// @address 0x947d0 ?internal_critical_section_leave@@YAXJ@Z
// @address 0x49c238 ?user_interface_free@@YAXPBX@Z
// @address 0x49b7d0 ?user_interface_get_percentage_string@@YA_NMPAV?$c_static_wchar_string@$0EAA@@@@Z
// @address 0x49c140 ?user_interface_malloc_tracked@@YAPAXIPBDJ@Z
#include <ppcintrinsics.h>
#include <math.h>
#include "interface/gui_data.h"
#include <stdlib.h>
#include "multithreading/synchronization.h"
#include "interface/gui_screens/scoreboard/gui_screen_scoreboard.h"
#include "interface/user_interface_memory.h"
#include "interface/user_interface_allocation.h"
#include "text/font_cache.h"
#include "interface/queued_work_item_status_state_types.h"
#include "interface/c_gui_widget.h"
#include "interface/c_gui_bitmap_widget.h"
#include "interface/gui_custom_bitmap_widget.h"
#include "interface/gui_screens/start_menu/panes/hq_service_record_file_share/gui_start_menu_hq_service_record_file_share.h"
#include "networking/online/online_files.h"
#include "interface/c_deletable.h"
#include "interface/user_interface_utilities.h"


class c_gui_list_widget;
template<long k_maximum_count> class c_static_wchar_string;



struct s_task;
#define SLOT(n) virtual void slot##n()=0;
class c_gui_list_item_widget;
class c_gui_screen_widget;
#include "interface/gui_screens/start_menu/gui_start_menu_hq_transfers_item_selected.h"
#undef SLOT
#include <new>
#include "interface/gui_widget.h"
#include "interface/c_gui_list_widget.h"
#include "interface/gui_screens/start_menu/start_menu_pane_screen_widget.h"
#include "interface/c_gui_screen_widget.h"
#include "interface/c_gui_list_item_widget.h"
#include "cache/critical_sections_types.h"



// 0x4af9a0
void c_load_transfers_item_selected_screen_message::apply_initial_state(c_gui_screen_widget *screen_widget) const
{
    c_gui_start_menu_hq_transfers_item_selected *screen = (c_gui_start_menu_hq_transfers_item_selected *)screen_widget;
    screen->setup(m_transfer_name, &m_item_status, m_item_is_first_in_queue);
}

// 0x4b81d8
long c_active_transfers_datasource::get_current_item_count_internal()
{
    return m_transfer_status_count;
}

class c_online_file_manager;



void c_active_transfers_datasource::update()
{
    const c_online_files_active_transfer_tracker *transfers = c_online_file_manager::get()->get_active_transfers();
    if (transfers) {
        m_transfer_status_count = 0;
        for (long index = 0; index < transfers->get_transfer_count(); ++index) {
            if (transfers->get_transfer_status(index, &m_transfer_status[m_transfer_status_count]))
                ++m_transfer_status_count;
        }
    }
}

void c_active_transfers_datasource::get_column_names(long *const column_names, long *column_count)
{
    *column_count = 0;
    column_names[*column_count] = _string_id_global__name;
    ++*column_count;
    column_names[*column_count] = _string_id_global__description;
    ++*column_count;
    column_names[*column_count] = _string_id_gui__progress;
    ++*column_count;
    column_names[*column_count] = _string_id_gui__status;
    ++*column_count;
    column_names[*column_count] = _string_id_gui__type;
    ++*column_count;
    column_names[*column_count] = _string_id_gui__author;
    ++*column_count;
    column_names[*column_count] = _string_id_gui__date;
    ++*column_count;
    column_names[*column_count] = _string_id_gui__length;
    ++*column_count;
    column_names[*column_count] = _string_id_gui__size;
    ++*column_count;
}


bool c_active_transfers_datasource::get_integer_value(long element_handle, long value_name, long *value)
{
    bool result = false;
    if (element_handle >= 0 && element_handle < m_transfer_status_count)
    {
        s_queued_work_item_status *transfer = &m_transfer_status[element_handle];
        if (transfer)
        {
            if (value_name == _string_id_gui__sort_order)
            {
                *value = transfer->priority;
                result = true;
            }
            if (!result)
                return saved_game_item_metadata_get_metadata_integer(
                    &transfer->description.metadata, value_name, value);
        }
    }
    return result;
}

bool c_active_transfers_datasource::get_qword_value(long element_handle, long value_name, unsigned __int64 *value)
{
    bool result = false;
    if (element_handle >= 0 && element_handle < m_transfer_status_count)
    {
        s_queued_work_item_status *transfer = &m_transfer_status[element_handle];
        if (transfer)
        {
            if (value_name == _string_id_gui__date)
            {
                *value = transfer->description.metadata.date;
                result = true;
            }
        }
    }
    return result;
}

bool c_active_transfers_datasource::get_real_value(long element_handle, long value_name, float *value)
{
    bool result = false;
    if (element_handle >= 0 && element_handle < m_transfer_status_count)
    {
        s_queued_work_item_status *transfer = &m_transfer_status[element_handle];
        if (transfer)
        {
            if (value_name == _string_id_gui__progress)
            {
                *value = transfer->progress_ratio;
                result = true;
            }
        }
    }
    return result;
}

bool c_active_transfers_datasource::get_string_id_value(long element_handle, long value_name, long *value)
{
    bool result = false;
    if (element_handle >= 0 && element_handle < m_transfer_status_count)
    {
        s_queued_work_item_status *transfer = &m_transfer_status[element_handle];
        if (transfer)
        {
            switch (value_name)
            {
            case _string_id_gui__status:
                *value = -1;
                switch (transfer->status_state)
                {
                case _queued_work_item_status_state_upload_queued: *value = _string_id_gui__upload_pending; break;
                case _queued_work_item_status_state_upload_compressing: *value = _string_id_gui__preparing_before_upload; break;
                case _queued_work_item_status_state_upload_compressed:
                case _queued_work_item_status_state_upload_uploading: *value = _string_id_gui__uploading; break;
                case _queued_work_item_status_state_download_queued: *value = _string_id_gui__download_pending; break;
                case _queued_work_item_status_state_download_downloading: *value = _string_id_gui__downloading; break;
                case _queued_work_item_status_state_download_downloaded:
                case _queued_work_item_status_state_download_decompressing: *value = _string_id_gui__preparing_after_download; break;
                }
                result = *value != -1;
                break;
            }
        }
    }
    return result;
}



bool c_active_transfers_datasource::get_text_value(long element_handle, long value_name, c_static_wchar_string<1024> *buffer)
{
    bool result = false;
    if (element_handle >= 0 && element_handle < m_transfer_status_count)
    {
        s_queued_work_item_status *transfer = &m_transfer_status[element_handle];
        if (transfer)
        {
            if (value_name == _string_id_gui__progress)
            {
                if (transfer->progress_ratio > 0.0f)
                    result = user_interface_get_percentage_string(transfer->progress_ratio, buffer);
                else
                    result = false;
            }
            if (!result)
                result = transfer->description.metadata.get_metadata_text(value_name, buffer);
        }
    }
    return result;
}

void c_gui_start_menu_hq_transfers::update_render_state(unsigned long current_milliseconds)
{
    c_gui_widget::update_render_state(current_milliseconds);
    c_gui_widget *list_widget = get_child_widget(_gui_list, _string_id_gui__sidebar);
    if (list_widget == 0)
        return;
    c_gui_data *data = ((c_gui_list_widget *)list_widget)->get_data();
    if (data == 0)
        return;
    for (c_gui_widget *item = gui_widget_get_first_child_widget_by_type(list_widget, _gui_list_item); item != 0; item = gui_widget_get_next_list_item_widget(item, true)) {
        float scale = 0.0f;
        if (data->get_real_value(item->get_element_handle(), _string_id_gui__progress, &scale)) {
            c_gui_widget *animated = item->get_child_widget(_gui_bitmap, _string_id_gui__progress);
            item->set_child_visible(_gui_bitmap, _string_id_gui__progress_border, scale > 0.0f);
            if (animated != 0) {
                s_animation_transform state = animated->m_animated_state;
                state.scale.i = state.scale.i * scale;
                animated->set_full_animation_state(&state, false);
                animated->set_visible(scale > 0.0f);
            }
        }
    }
}
// @address 0x4d08d8 ?initialize_datasource@c_gui_start_menu_hq_transfers@@UAAXXZ
void c_gui_start_menu_hq_transfers::initialize_datasource()
{
    c_gui_screen_widget::initialize_datasource();
    void *memory = user_interface_malloc_tracked(sizeof(c_active_transfers_datasource), 0, 0);
    if (memory != 0) {
        c_active_transfers_datasource *task = new (memory) c_active_transfers_datasource();
        if (task->initialize(_string_id_gui__transfers)) {
            add_datasource(task);
            return;
        }
        task->~c_active_transfers_datasource();
        user_interface_free(task);
    }
}


// @address 0x4cac88 ?create_bitmap_widget@c_gui_start_menu_hq_transfers@@UAAPAVc_gui_bitmap_widget@@PBUs_runtime_bitmap_widget_definition@@@Z
c_gui_bitmap_widget *c_gui_start_menu_hq_transfers::create_bitmap_widget(const s_runtime_bitmap_widget_definition *definition)
{
    if (definition->widget_identifier == _string_id_global__map)
        return new(0, 0, _ui_allocation_marker_dummy) c_gui_custom_bitmap_widget();
    return new(0, 0, _ui_allocation_marker_dummy) c_gui_bitmap_widget();
}
// @address 0x51dc4 ??_7c_load_transfers_item_selected_screen_message@@6B@

static __forceinline bool gui_start_menu_hq_transfers_is_in_progress(long state)
{
    return state == _queued_work_item_status_state_upload_queued || state == _queued_work_item_status_state_upload_compressing || state == _queued_work_item_status_state_upload_compressed || state == _queued_work_item_status_state_upload_uploading;
}
static __forceinline void gui_start_menu_hq_transfers_set_child_flag(c_gui_widget *w, e_gui_widget_type type, long name, bool value)
{
    c_gui_widget *child = w->get_child_widget(type, name);
    if (child != 0)
        gui_widget_set_use_alternate_ambient_state(child, value);
}

void c_gui_start_menu_hq_transfers::update(unsigned long current_milliseconds)
{
    c_start_menu_pane_screen_widget::update(current_milliseconds);
    c_gui_widget *screen = this;
    c_gui_widget *list = screen->get_child_widget(_gui_list, _string_id_gui__sidebar);
    c_gui_data *data;
    if (list != 0)
        data = ((c_gui_list_widget *)list)->get_data();
    else
        data = 0;
    const c_online_files_active_transfer_tracker *transfers = c_online_file_manager::get()->get_active_transfers();
    screen->set_child_visible(_gui_group, _string_id_gui__empty, transfers->get_transfer_count() == 0);
    screen->set_child_visible(_gui_text, _string_id_gui__empty, transfers->get_transfer_count() == 0);
    screen->set_child_visible(_gui_group, _string_id_global__pause,
        transfers->get_transfer_count() > 0 && online_file_manager_is_running(((char *)&g_online_file_manager)) == 0);
    screen->set_child_visible(_gui_text, _string_id_global__pause,
        transfers->get_transfer_count() > 0 && online_file_manager_is_running(((char *)&g_online_file_manager)) == 0);
    screen->set_child_visible(_gui_group, _string_id_gui__failed,
        transfers->get_transfer_count() > 0 && online_file_manager_is_running(((char *)&g_online_file_manager)) != 0
        && !c_online_file_manager::get()->m_failed_last_attempt);
    screen->set_child_visible(_gui_text, _string_id_gui__failed,
        transfers->get_transfer_count() > 0 && online_file_manager_is_running(((char *)&g_online_file_manager)) != 0
        && !c_online_file_manager::get()->m_failed_last_attempt);
    if (list != 0 && data != 0) {
        c_gui_widget *selected_group = screen->get_child_widget(_gui_group, _string_id_gui__file_info_block);
        for (c_gui_widget *item = gui_widget_get_first_child_widget_by_type(list, _gui_list_item); item != 0; item = gui_widget_get_next_list_item_widget(item, true)) {
            c_gui_custom_bitmap_widget *progress_bitmap = (c_gui_custom_bitmap_widget *)item->get_child_widget(
                _gui_bitmap, _string_id_global__map);
            s_queued_work_item_status status;
            bool valid = transfers->get_transfer_status(item->get_element_handle(), &status);
            item->set_child_visible(_gui_bitmap, _string_id_gui__transfers, valid);
            long frame = valid && gui_start_menu_hq_transfers_is_in_progress(status.status_state);
            c_gui_bitmap_widget *icon = (c_gui_bitmap_widget *)item->get_child_widget(
                _gui_bitmap, _string_id_gui__transfers);
            if (icon != 0)
                icon->set_sprite_frame(frame);
            gui_start_menu_hq_transfers_set_child_flag(item, _gui_bitmap, _string_id_gui__transfers, valid && status.status_state != _queued_work_item_status_state_upload_queued && status.status_state != _queued_work_item_status_state_download_queued);
            if (progress_bitmap != 0)
                gui_custom_bitmap_widget_set_map_image_from_metadata_datasource(progress_bitmap, data, item->get_element_handle(), 1);
        }
        if (selected_group != 0) {
            c_gui_custom_bitmap_widget *selected_bitmap = (c_gui_custom_bitmap_widget *)selected_group->get_child_widget(
                _gui_bitmap, _string_id_global__map);
            if (selected_bitmap != 0)
                gui_custom_bitmap_widget_set_map_image_from_metadata_datasource(
                    selected_bitmap, data, ((c_gui_list_widget *)list)->get_focused_element_handle(), 1);
        }
    }
}

namespace {
static __forceinline const char *get_transfer_name(const c_online_files_active_transfer_tracker *transfers, long transfer_index)
{
    internal_critical_section_enter(k_crit_section_online_files);
    const char *name = transfers->m_active_transfers[transfer_index].base_filename;
    if (transfer_index >= 0)
        internal_critical_section_leave(k_crit_section_online_files);
    return name;
}
}

bool c_gui_start_menu_hq_transfers::handle_list_item_chosen(const c_controller_input_message *input, long list_name,
                                                         c_gui_list_item_widget *list_item_widget, c_gui_data *datasource)
{
    bool handled = false;
    if (list_name == _string_id_gui__sidebar) {
        long transfer_index = list_item_widget->get_element_handle();
        const c_online_files_active_transfer_tracker *transfers = c_online_file_manager::get()->get_active_transfers();
        s_queued_work_item_status status;
        if (transfer_index >= 0 && transfer_index < transfers->get_transfer_count() &&
            transfers->get_transfer_status(transfer_index, &status)) {
            void *storage = user_interface_malloc_tracked(sizeof(c_load_transfers_item_selected_screen_message), 0, 0);
            c_load_transfers_item_selected_screen_message *message = storage ? new (storage) c_load_transfers_item_selected_screen_message(
                input->get_controller(), get_render_window(), get_name(),
                get_transfer_name(transfers, transfer_index), &status, transfer_index == 0) : 0;
            if (message) {
                message->set_parent_screen_index(get_screen_index());
                ::user_interface_messaging_post(message);
            }
        }
        handled = true;
    }
    if (!handled)
        handled = false;
    return handled;
}
