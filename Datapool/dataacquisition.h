#pragma once

#include "datapool.h"
#include <stdint.h>
#include "threadmutex.h"

typedef struct
{
    FileIdentity *identity;
    ULONGLONG offset;
    size_t requested_size;
} AcquisitionRequest;

typedef struct 
{
    Bufferentry *entry;
    size_t buffer_offset;
    size_t data_size;

    AcquiredSegment *next;
} AcquiredSegment;

typedef struct
{
    AcquiredSegment *segments;
    size_t segment_count;
    size_t total_size;
} AcquisitionResult;

typedef enum
{
    ACQUISITION_SUCCESS,
    ACQUISITION_PARTIAL,
    ACQUISITION_NOT_AVAILABLE,
    ACQUISITION_INVALID_ARGUMENT,
    ACQUISITION_OUT_OF_MEMORY,
    ACQUISITION_ERROR,
    ACQUISITION_INVALID_RANGE

} AcquisitionStatus;

AcquisitionStatus find_range(Datapool *pool, const AcquisitionRequest *request, AcquisitionResult *result);

AcquisitionStatus acquire_data(Datapool *pool,
                                FileIdentity *identity,
                                ULONGLONG offset,
                                size_t requested_size,
                                AcquisitionResult*result);

static void release_locked_segments(AcquiredSegment *segments);

AcquisitionStatus release_acquired_segments(Datapool *pool, AcquiredSegment *segments);
