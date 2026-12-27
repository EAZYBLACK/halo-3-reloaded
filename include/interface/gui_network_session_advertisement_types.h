#ifndef INTERFACE_GUI_NETWORK_SESSION_ADVERTISEMENT_TYPES_H
#define INTERFACE_GUI_NETWORK_SESSION_ADVERTISEMENT_TYPES_H

enum e_gui_network_session_advertisement_mode
{
    _network_advertise_xbox_live_public = 0,
    _network_advertise_xbox_live_friends_only = 1,
    _network_advertise_xbox_live_invite_only = 2,
    _network_advertise_system_link = 3,
    _network_advertise_nothing = 4,
    k_network_session_advertisement_mode_count = 5
};

#endif // INTERFACE_GUI_NETWORK_SESSION_ADVERTISEMENT_TYPES_H
