#pragma once

#include "threadmutex.h"
#include "windows.h"
#include <stdlib.h>

typedef struct {
    ULONGLONG file_size;
    ULONGLONG next_offset;
    DWORD chunk_size;
    Threadmutex*lock;
} RequestScheduler;

typedef enum
{
    SCHEDULER_SUCCESS,
    SCHEDULER_EXHAUSTED,
    SCHEDULER_ERROR
} SchedulerStatus;

RequestScheduler*sheduler_create(ULONGLONG file_size, DWORD chunk_size);

SchedulerStatus scheduler_get_next(
    RequestScheduler *scheduler,
    ULONGLONG *offset,
    DWORD *requested_bytes
);

void scheduler_destroy(RequestScheduler *scheduler);