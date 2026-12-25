#ifndef INTERFACE_CONTROLLER_STATE_FLAGS_H
#define INTERFACE_CONTROLLER_STATE_FLAGS_H

enum e_controller_state_flags
{
    _attached_bit = 0,
    _has_voice_bit = 1,
    _temporary_bit = 2,
    _storage_device_selection_performed_bit = 3,
    _online_communications_allowed_everyone_bit = 5,
    _online_communications_allowed_friends_only_bit = 6,
    _online_profile_viewing_allowed_everyone_bit = 7,
    _online_profile_viewing_allowed_friends_only_bit = 8,
    _online_content_purchase_allowed_bit = 9,
    _online_presence_allowed_everyone_bit = 10,
    _online_presence_allowed_friends_only_bit = 11
};

#endif // INTERFACE_CONTROLLER_STATE_FLAGS_H
