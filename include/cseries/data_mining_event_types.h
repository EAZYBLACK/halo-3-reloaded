#ifndef CSERIES_DATA_MINING_EVENT_TYPES_H
#define CSERIES_DATA_MINING_EVENT_TYPES_H

#include "cseries/datamine_parameter_types.h"

enum e_datamine_parameter_type
{
    _datamine_parameter_type_long = 0,
    _datamine_parameter_type_int64,
    _datamine_parameter_type_float,
    _datamine_parameter_type_string
};

class c_datamine
{
public:
    c_datamine(long priority, const char *event_name, long category_count, ...);
    ~c_datamine();
    s_datamine_parameter *fill_and_get_parameter(const char *name, long type, long parameter_bytes);
    void add_long(const char *name, long value);
    void add_wchar_string(const char *name, const wchar_t *value);

    long m_priority;
    long m_category_count;
    char *format;
    char *m_external_game_info;
    void *m_event_buffer;
    char *position;
};

typedef char datamine_size[(sizeof(void *) != 4 || sizeof(c_datamine) == 0x18) ? 1 : -1];

// Storage used by the players event-initialization adapter.
struct s_event
{
    long level;
    long category_count;
    void *data[4];
};
typedef char data_mining_event_size[(sizeof(s_event) == sizeof(c_datamine)) ? 1 : -1];

#endif // CSERIES_DATA_MINING_EVENT_TYPES_H
