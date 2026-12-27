#ifndef INTERFACE_CONTROLLER_STATE_FLAGS_H
#define INTERFACE_CONTROLLER_STATE_FLAGS_H

enum e_controller_state_flags
{
    _attached_bit = 0,
    _has_voice_bit,
    _temporary_bit,
    _storage_device_selection_performed_bit,
    _storage_device_always_show_device_selector_ui_bit,
    _online_communications_allowed_everyone_bit,
    _online_communications_allowed_friends_only_bit,
    _online_profile_viewing_allowed_everyone_bit,
    _online_profile_viewing_allowed_friends_only_bit,
    _online_content_purchase_allowed_bit,
    _online_presence_allowed_everyone_bit,
    _online_presence_allowed_friends_only_bit
};

#endif // INTERFACE_CONTROLLER_STATE_FLAGS_H
