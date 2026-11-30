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

AcquisitionStatus find_range(Datapool *pool, const AcquisitionRequest *request, AcquisitionResult *result)
{
    if (pool == NULL ||
        request == NULL ||
        result == NULL ||
        request->identity == NULL ||
        request->requested_size == 0 ||
        !pool->initialized)
    {
        return ACQUISITION_INVALID_ARGUMENT;
    }

    if ((ULONGLONG)request->requested_size >
        UINT64_MAX - request->offset)
    {
        return ACQUISITION_INVALID_RANGE;
    }

    ULONGLONG current_offset = request->offset;
    size_t remaining_size = request->requested_size;

    
}
