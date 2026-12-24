#pragma once

#include "filereader.h"
#include "readrequest.h"

typedef enum
{
    READ_SUBMIT_ACCEPTED,
    READ_SUBMIT_PENDING,
    READ_SUBMIT_INVALID_ARGUMENT,
    READ_SUBMIT_INVALID_STATE,
    READ_SUBMIT_FAILED

} ReadSubmitStatus;

ReadSubmitStatus submit_read_request(
    Binstorage *store,
    Readrequest *request
);