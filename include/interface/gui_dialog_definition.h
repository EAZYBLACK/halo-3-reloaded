#ifndef INTERFACE_GUI_DIALOG_DEFINITION_H
#define INTERFACE_GUI_DIALOG_DEFINITION_H
struct s_gui_dialog_description
{
    long dialog_name;
    short flags;
    long title_string;
    long message_string;
    long choices[4];
    long button_key_string;
    short default_item;
    short b_button_action;
};
typedef char gui_dialog_definition_size[(sizeof(s_gui_dialog_description) == 40) ? 1 : -1];
#endif
