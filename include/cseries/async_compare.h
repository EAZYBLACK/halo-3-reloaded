#ifndef CSERIES_ASYNC_COMPARE_H
#define CSERIES_ASYNC_COMPARE_H

#include "cseries/async_types.h"
struct s_async_task;
struct s_compare_tasks_data;
// match: 0x1fde58: __restrict is part of the decorated name (PIAU); without it callers reference PAU and miss the accepted definition
bool async_compare_tasks(s_compare_tasks_data *__restrict compare_tasks_data, e_async_completion (*callback_1)(s_async_task *),
    e_async_completion (*callback_2)(s_async_task *), e_async_priority async_priority_1, e_async_priority async_priority_2, const s_async_task *task_1,
    const s_async_task *task_2);

#endif // CSERIES_ASYNC_COMPARE_H
