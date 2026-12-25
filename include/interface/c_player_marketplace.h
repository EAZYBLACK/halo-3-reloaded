#ifndef INTERFACE_C_PLAYER_MARKETPLACE_H
#define INTERFACE_C_PLAYER_MARKETPLACE_H

#include <stddef.h>
#include "cseries/cseries.h"
#include "shell/shell.h"
#include "memory/static_arrays.h"
#include "networking/logic/storage/network_http_buffer_downloader.h"
#include "saved_games/marketplace_asset_types.h"

struct c_controller_interface;
class c_online_marketplace_enumerate_assets_task;
class c_online_marketplace_consume_asset_task;
class c_online_marketplace_purchase_task;

// One per controller: asks Bungie.net whether the player subscribes to Bungie Pro, and uses up an asset
// bought in the store, telling the website before and after.
class c_player_marketplace
{
public:
    enum e_marketplace_state
    {
        _marketplace_state_none = 0,
        _marketplace_state_assets_enumerate,
        _marketplace_state_asset_consume_pre_updating_website,
        _marketplace_state_asset_consume,
        _marketplace_state_asset_consume_post_updating_website,
        _marketplace_state_subscription_get_details,
        k_marketplace_state_count
    };
    enum e_task_state
    {
        _task_state_none = 0,
        _task_state_pending,
        _task_state_complete
    };
    enum e_subscription_status
    {
        _subscription_status_none = 0,
        _subscription_status_never_subscribed,
        _subscription_status_subscribed,
        _subscription_status_subscribed_renew,
        _subscription_status_expired
    };
    enum e_message_type
    {
        _message_type_headquarters_button = 0,
        _message_type_headquarters_message,
        _message_type_file_share_button,
        _message_type_file_share_message,
        _message_type_file_share_help,
        _message_type_just_subscribed_message,
        _message_type_currently_subscribed_message,
        _message_type_over_quota_message,
        k_message_type_count
    };

    __forceinline c_player_marketplace()
        : m_controller_index(k_no_controller),
          m_needs_refresh(false),
          m_state(_marketplace_state_none),
          m_subscription_details_cookie(0),
          m_subscription_info_checked(_task_state_none),
          m_subscription_info_valid(false),
          m_subscription_status(_subscription_status_none),
          m_consumable_assets_checked(_task_state_none),
          m_asset_to_consume_valid(false),
          m_progress_dialog_start_time(-1)
    {
    }

    void update();
    bool show_purchase_ui(unsigned __int64 offer_id);

private:
    long update_states(c_controller_interface *controller, long state);
    void transition_state(c_controller_interface *controller, long old_state, long new_state);
    bool start_subscription_get_details(c_controller_interface *controller);
    long update_subscription_get_details(c_controller_interface *controller, bool signed_in, long state);
    long update_assets_enumerate(c_controller_interface *controller, bool signed_in, long state);
    bool start_asset_consume_pre_updating_website(c_controller_interface *controller);
    __forceinline long update_asset_consume_pre_updating_website(long state);
    __forceinline long update_asset_consume(long state);
    bool start_asset_consume_post_updating_website(c_controller_interface *controller);
    __forceinline long update_asset_consume_post_updating_website(long state);

public:
    static long x_active_count; // how many controllers have a request running
    static c_http_stored_buffer_downloader<4096> m_downloader;
    static c_online_marketplace_enumerate_assets_task m_enumerate_assets_task;
    static c_online_marketplace_consume_asset_task m_consume_asset_task;
    static c_online_marketplace_purchase_task m_purchase_task;

    e_controller_index m_controller_index;
    // Set after a purchase or when the subscription hash changes: once both checks are complete they start over.
    bool m_needs_refresh;
    long m_state;
    long m_subscription_details_cookie; // counts the answers received, so a screen can tell that one is new
    long m_subscription_info_checked;
    bool m_subscription_info_valid;
    long m_subscription_status;
    unsigned __int64 m_subscription_next_offer_id;
    c_static_wchar_string<256> m_subscription_message[k_message_type_count];
    unsigned __int64 m_subscription_expiration_time;
    long m_subscription_hash;
    long m_consumable_assets_checked;
    bool m_asset_to_consume_valid;
    s_marketplace_asset m_asset_to_consume;
    long m_progress_dialog_start_time;
    long m_purchase_result; // nothing reads or writes it
    bool m_purchase_attempted_this_session;
};

typedef char player_marketplace_size[(sizeof(c_player_marketplace) == 0x1050) ? 1 : -1];
typedef char player_marketplace_state_offset[(offsetof(c_player_marketplace, m_state) == 8) ? 1 : -1];
typedef char player_marketplace_offer_offset[(offsetof(c_player_marketplace, m_subscription_next_offer_id) == 0x20) ? 1 : -1];
typedef char player_marketplace_assets_checked_offset[(offsetof(c_player_marketplace, m_consumable_assets_checked) == 0x1034) ? 1 : -1];
typedef char player_marketplace_asset_valid_offset[(offsetof(c_player_marketplace, m_asset_to_consume_valid) == 0x1038) ? 1 : -1];
typedef char player_marketplace_asset_offset[(offsetof(c_player_marketplace, m_asset_to_consume) == 0x103c) ? 1 : -1];
typedef char player_marketplace_dialog_time_offset[(offsetof(c_player_marketplace, m_progress_dialog_start_time) == 0x1044) ? 1 : -1];
typedef char player_marketplace_purchase_attempted_offset[(offsetof(c_player_marketplace, m_purchase_attempted_this_session) == 0x104c) ? 1 : -1];

extern "C" c_player_marketplace g_player_marketplace[4];

#endif // INTERFACE_C_PLAYER_MARKETPLACE_H
