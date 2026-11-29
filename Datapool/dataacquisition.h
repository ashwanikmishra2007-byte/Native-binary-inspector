#pragma once

#include "datapool.h"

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
    struct AcquiredSegment *next;
} AcquiredSegment;

typedef struct
{
    AcquiredSegment *segments;
    size_t segment_count;
    size_t total_size;
} AcquisitionResult;

