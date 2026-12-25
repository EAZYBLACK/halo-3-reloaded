#pragma once

struct s_runtime_state_globals
{
    bool locked;
    bool fatal_error_recorded;
    void *base_address;
    long allocated_size;
    unsigned long size_checksum;
};

extern s_runtime_state_globals g_runtime_state_globals;
