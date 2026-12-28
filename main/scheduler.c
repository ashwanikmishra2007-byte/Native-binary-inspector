#include "scheduler.h"

RequestScheduler *scheduler_create(ULONGLONG file_size,DWORD chunk_size){
    if(chunk_size==0){
        return NULL;
    }

    RequestScheduler *scheduler = malloc(sizeof(RequestScheduler));

    if (scheduler == NULL)
        return NULL;

    scheduler->file_size=file_size;
    scheduler->chunk_size=chunk_size;
    scheduler->next_offset=0;
    scheduler->lock=create_mutex();

    if (scheduler->lock == NULL)
    {
        free(scheduler);
        return NULL;
    }

    return scheduler;
}

SchedulerStatus scheduler_get_next(RequestScheduler*scheduler, ULONGLONG*offset, DWORD*requested_bytes){
    if (scheduler == NULL ||
        offset == NULL ||
        requested_bytes == NULL ||
        scheduler->lock == NULL)
    {
        return SCHEDULER_ERROR;
    }

    if(!lockmutex(scheduler->lock)){
        return SCHEDULER_ERROR;
    }

    if (scheduler->next_offset >= scheduler->file_size)
    {
        unlockmutex(scheduler->lock);
        return SCHEDULER_EXHAUSTED;
    }

    ULONGLONG remaining = scheduler->file_size - scheduler->next_offset;
    DWORD bytes = remaining < scheduler->chunk_size
                      ? (DWORD)remaining
                      : scheduler->chunk_size;

    *offset = scheduler->next_offset;
    *requested_bytes = bytes;
    scheduler->next_offset += bytes;

    unlockmutex(scheduler->lock);
    return SCHEDULER_SUCCESS;
}

void scheduler_destroy(RequestScheduler*scheduler){
    if (scheduler == NULL)
        return;

    if (scheduler->lock != NULL)
        destroy(scheduler->lock);

    free(scheduler);
}