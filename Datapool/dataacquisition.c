#include "datapool.h"
#include "dataacquisition.h"

AcquisitionStatus acquire_data(Datapool *pool, FileIdentity *identity, ULONGLONG offset, size_t requested_size, AcquisitionResult *result)
{

    AcquisitionRequest request = {
        .identity = identity,
        .offset = offset,
        .requested_size = requested_size};

    *result = (AcquisitionResult){0};
    return find_range(pool, &request, result);
}

static void release_locked_segments(AcquiredSegment *segments)
{
    AcquiredSegment *current = segments;

    while (current != NULL)
    {
        AcquiredSegment *next = current->next;

        if (current->entry != NULL)
        {
            current->entry->reference_count--;
        }

        free(current);
        current = next;
    }
}

static AcquisitionStatus release_acquired_segments(Datapool *pool, AcquiredSegment *segments)
{
    if (pool == NULL ||
        pool->lock == NULL ||
        !pool->lock->initialise)
    {
        return ACQUISITION_INVALID_ARGUMENT;
    }

    if (!lockmutex(pool->lock))
    {
        return ACQUISITION_ERROR;
    }

    release_segments_locked(segments);

    unlockmutex(pool->lock);

    return ACQUISITION_SUCCESS;
}

AcquisitionStatus find_range(Datapool *pool, const AcquisitionRequest *request, AcquisitionResult *result)
{
    if (pool == NULL ||
        request == NULL ||
        result == NULL ||
        request->identity == NULL ||
        request->requested_size == 0 ||
        pool->lock == NULL ||
        !pool->lock->initialise)
    {
        return ACQUISITION_INVALID_ARGUMENT;
    }

    if ((ULONGLONG)request->requested_size >
        UINT64_MAX - request->offset)
    {
        return ACQUISITION_INVALID_RANGE;
    }

    if (!lockmutex(pool->lock))
    {
        return ACQUISITION_ERROR;
    }

    ULONGLONG current_offset = request->offset;
    size_t remaining_size = request->requested_size;

    FileEntry *file = find_file(pool->filenode, request->identity);

    if (file == NULL)
    {
        unlockmutex(pool->lock);
        return ACQUISITION_NOT_AVAILABLE;
    }

    AcquiredSegment *tail = NULL;
    result->segments = NULL;

    while (remaining_size > 0)
    {
        Buffernode *node = buffer_predecessor(file->buffers, current_offset);

        if (node == NULL)
        {
            goto rollback_unavailable;
        }

        Bufferentry *entry = node->entry;

        if (current_offset < entry->offset)
        {
            goto rollback_unavailable;
        }

        size_t buffer_offset = (size_t)(current_offset - entry->offset); // Calculate the offset within the buffer entry based on the current offset and the entry's starting offset.

        if (buffer_offset >= entry->data_size)
        {
            goto rollback_unavailable;
        }

        AcquiredSegment *segment = malloc(sizeof(*segment));

        if (segment == NULL)
        {
            goto rollback_memory;
        }

        segment->entry = entry;
        segment->buffer_offset = buffer_offset;
        segment->next = NULL;
        entry->reference_count++; // Increment the reference count for the buffer entry to indicate that it is being used.
        // Add the segment to the result

        if (result->segments == NULL)
        {
            result->segments = segment;
            tail = segment;
        }
        else
        {
            tail->next = segment;
            tail = segment;
        }

        size_t available_size = entry->data_size - buffer_offset;
        size_t segment_size = (available_size < remaining_size) ? available_size : remaining_size;
        segment->data_size = segment_size;
        current_offset += segment_size;
        remaining_size -= segment_size;
        result->segment_count++;
        result->total_size += segment_size;
    }

    unlockmutex(pool->lock);
    return ACQUISITION_SUCCESS;

    rollback_unavailable:
    release_segments_locked(result->segments);
    *result = (AcquisitionResult){0};

    unlockmutex(pool->lock);
    return ACQUISITION_NOT_AVAILABLE;

    rollback_memory:

    release_segments_locked(result->segments);
    *result = (AcquisitionResult){0};

    unlockmutex(pool->lock);
    return ACQUISITION_OUT_OF_MEMORY;
}
