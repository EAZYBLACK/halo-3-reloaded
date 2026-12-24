#pragma once

struct s_runtime_state_globals
{
    bool locked;
    void *base_address;
    long allocated_size;
    unsigned long size_checksum;
};

extern s_runtime_state_globals g_runtime_state_globals;
