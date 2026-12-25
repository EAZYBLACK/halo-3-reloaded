// interfacelibxbox/c_player_marketplace.obj: from the records 0x4a3fc0 0x4a42b8 0x70a708
// @flags /TP /O2 /Oc
#include "shell/shell.h"
#include "cseries/cseries.h"
#include "interface/user_interface_messages.h"
#include "interface/gui_screens/scoreboard/gui_screen_scoreboard.h"
#include "interface/user_interface_memory.h"
#include "cseries/async_xoverlapped.h"
#include "cseries/async_xoverlapped_types.h"
#include "interface/controller_types.h"
#include "interface/c_player_marketplace.h"
#include "networking/online/online_marketplace.h"
#include "interface/c_window_manager.h"
#include "networking/logic/storage/network_http_buffer_downloader.h"
#include "networking/logic/storage/network_http_buffer_url.h"
#include "networking/session/network_session_interface_types.h"
#include "cseries/language.h"
#include "cseries/language_types.h"
#include "networking/online/online_url_name_globals.h"
#include "interface/c_deletable.h"
#include "interface/c_gui_screen_widget.h"
#include "interface/user_interface_window_manager.h"
#include <new>
#include <string.h>
// @address 0xf84c08 g_network_session_interface_local_users
// @address 0x76b578 g_current_language
// @address 0x7e2694 c_player_marketplace::m_downloader
// @address 0x1ceb08 ?get_language_suffix@@YAPBDW4e_language@@_N@Z

// Both asset records carry the same XDK payload.
typedef char marketplace_asset_copy_layout[(sizeof(XMARKETPLACE_ASSET) == sizeof(s_marketplace_asset)
    && offsetof(XMARKETPLACE_ASSET, dwAssetID) == offsetof(s_marketplace_asset, asset_id)
    && offsetof(XMARKETPLACE_ASSET, dwQuantity) == offsetof(s_marketplace_asset, quantity)) ? 1 : -1];
c_online_marketplace_consume_asset_task c_player_marketplace::m_consume_asset_task;

// Other compilers only: the Xbox link takes this object's constant-initialized .data words and its initializer from the image.
#if !defined(_XBOX) || defined(__clang__)
c_http_stored_buffer_downloader<4096> c_player_marketplace::m_downloader;
#endif

// @address 0x4bb758 c_player_marketplace::start_subscription_get_details
bool c_player_marketplace::start_subscription_get_details(c_controller_interface *controller)
{
    s_network_http_buffer_url url;
    unsigned __int64 xuid = 0;

    m_subscription_info_valid = false;
    url.m_untracked_cache_lifetime_seconds = 600;
    m_subscription_info_checked = _task_state_pending;
    short user_index = controller->get_user_index();
    url.url_string[0] = 0;
    url.m_service_type = 0;
    url.cachable_type = 0;
    url.m_request_type = 0;
    if (user_index >= 0 && user_index < 4)
        xuid = g_network_session_interface_local_users[user_index].xuid;

    e_language language = get_current_language();
    // TU2 (12070): the URL also names the title ("title=%s").
    ((c_static_string<256> *)url.url_string)->print("/gameapi/UserGetBnetSubscription.ashx?title=%s&userId=%016I64X&locale=%s",
        online_url_get_title_id(), xuid, get_language_suffix(language, false));
    url.cachable_type = 0;
    url.m_request_type = 1;
    url.m_service_type = 2;
    m_downloader.reset();
    http_buffer_downloader_set_url(&m_downloader, &url);
    return true;
}

static __forceinline unsigned __int64 controller_get_live_xuid(c_controller_interface *controller)
{
    unsigned __int64 xuid = 0;
    short index = controller->get_user_index();
    if (index >= 0 && index < 4)
        xuid = g_network_session_interface_local_users[index].xuid;
    return xuid;
}

// TU2 (12070): the consume URLs moved out of transition_state and name the title.
// @address 0x4bbda8 c_player_marketplace::start_asset_consume_pre_updating_website
bool c_player_marketplace::start_asset_consume_pre_updating_website(c_controller_interface *controller)
{
    s_network_http_buffer_url url;
    long asset_id = m_asset_to_consume.asset_id;
    url.url_string[0] = 0;
    url.m_service_type = 0;
    url.cachable_type = 0;
    url.m_untracked_cache_lifetime_seconds = 600;
    url.m_request_type = 0;
    ((c_static_string<256> *)url.url_string)->print("/gameapi/UserBeginConsume.ashx?title=%s&userId=%016I64X&consumableId=%08X",
        online_url_get_title_id(), controller_get_live_xuid(controller), asset_id);
    url.cachable_type = 0;
    url.m_service_type = 2;
    url.m_request_type = 1;
    m_downloader.reset();
    http_buffer_downloader_set_url(&m_downloader, &url);
    return true;
}

// @address 0x4bbe88 c_player_marketplace::start_asset_consume_post_updating_website
bool c_player_marketplace::start_asset_consume_post_updating_website(c_controller_interface *controller)
{
    s_network_http_buffer_url url;
    long asset_id = m_asset_to_consume.asset_id;
    url.url_string[0] = 0;
    url.m_service_type = 0;
    url.cachable_type = 0;
    url.m_untracked_cache_lifetime_seconds = 600;
    url.m_request_type = 0;
    ((c_static_string<256> *)url.url_string)->print("/gameapi/UserCompleteConsume.ashx?title=%s&userId=%016I64X&consumableId=%08X",
        online_url_get_title_id(), controller_get_live_xuid(controller), asset_id);
    url.cachable_type = 0;
    url.m_service_type = 2;
    url.m_request_type = 1;
    m_downloader.reset();
    http_buffer_downloader_set_url(&m_downloader, &url);
    return true;
}

// @address 0x4bb560 c_player_marketplace::transition_state
void c_player_marketplace::transition_state(c_controller_interface *controller, long old_state, long new_state)
{
    bool success = false;
    switch (new_state)
    {
    case _marketplace_state_none:
        if (m_progress_dialog_start_time != -1)
        {
            success = true;
            c_gui_screen_widget *screen = g_window_manager.get_screen_by_name(_console_window, 0x100b3);
            if (screen)
                screen->transition_out_with_transition_type(0, _screen_transition_normal);
            m_progress_dialog_start_time = -1;
        }
        else
            success = true;
        break;
    case _marketplace_state_assets_enumerate:
        m_asset_to_consume_valid = false;
        m_consumable_assets_checked = _task_state_pending;
        m_enumerate_assets_task.m_enumeration_handle = (void *)-1;
        m_enumerate_assets_task.m_result_count = 0;
        m_enumerate_assets_task.m_controller_index = controller->get_controller_index();
        success = overlapped_task_start_internal(&m_enumerate_assets_task,
            "..\\interface\\c_player_marketplace.cpp" /* __FILE__ */, 0x1be);
        break;
    case _marketplace_state_asset_consume_pre_updating_website:
        {
            success = start_asset_consume_pre_updating_website(controller);
            if (!success)
                break;
            void *memory = ::user_interface_malloc_tracked(sizeof(c_load_in_progress_screen_message), (char const *)(0), 0);
            c_load_in_progress_screen_message *message = memory
                ? new (memory) c_load_in_progress_screen_message(m_controller_index, _console_window, 0x100ef, 0x100f0) : 0;
            if (message)
            {
                ::user_interface_messaging_post(message);
                m_progress_dialog_start_time = GetTickCount();
            }
        }
        break;
    case _marketplace_state_asset_consume:
        m_consume_asset_task.m_controller_index = controller->get_controller_index();
        memcpy(&m_consume_asset_task.m_asset, &m_asset_to_consume, sizeof(m_asset_to_consume));
        success = overlapped_task_start_internal(&m_consume_asset_task, "..\\interface\\c_player_marketplace.cpp" /* __FILE__ */, 0x233);
        break;
    case _marketplace_state_asset_consume_post_updating_website:
        success = start_asset_consume_post_updating_website(controller);
        break;
    case _marketplace_state_subscription_get_details:
        success = start_subscription_get_details(controller);
        break;
    }
    m_state = success ? new_state : _marketplace_state_none;
}



// @tu0-address 0x315ba30 g_player_marketplace
extern "C" {
c_player_marketplace g_player_marketplace[4];
}

