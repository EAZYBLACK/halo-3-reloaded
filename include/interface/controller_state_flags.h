#ifndef INTERFACE_CONTROLLER_STATE_FLAGS_H
#define INTERFACE_CONTROLLER_STATE_FLAGS_H

enum e_controller_state_flags
{
    _controller_state_attached = 0,
    _controller_state_has_voice_bit = 1,
    _controller_state_temporary_bit = 2,
    _controller_state_storage_device_selected = 3,
    _controller_state_online_communications_allowed_everyone_bit = 5,
    _controller_state_online_communications_allowed_friends_only_bit = 6,
    _controller_state_online_profile_viewing_allowed_everyone_bit = 7,
    _controller_state_online_profile_viewing_allowed_friends_only_bit = 8,
    _controller_state_online_content_purchase_allowed_bit = 9,
    _controller_state_online_presence_allowed_everyone_bit = 10,
    _controller_state_online_presence_allowed_friends_only_bit = 11
};

#endif // INTERFACE_CONTROLLER_STATE_FLAGS_H
