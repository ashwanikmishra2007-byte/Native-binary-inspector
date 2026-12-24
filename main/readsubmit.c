#include "readsumit.h"
#include <windows.h>

ReadSubmitStatus submit_read_request(
    Binstorage *store,
    Readrequest *request)
{
    if (store == NULL ||
        request == NULL ||
        store->file == INVALID_HANDLE_VALUE)
    {
        return READ_SUBMIT_INVALID_ARGUMENT;
    }

    if (request->status != REQUEST_CREATED)
    {
        return READ_SUBMIT_INVALID_STATE;
    }

    request->status=REQUEST_PENDING;

    BOOL result=ReadFile(
        store->file,  //File handle
        request->buffer,  //Destination buffer
        request->requested_bytes,  //Number of bytes to read
        NULL,  //This parameter normally receives the number of bytes actually read.
        &request->overlapped   //
    );

    if(result)
    {
        return READ_SUBMIT_ACCEPTED;
    }

    DWORD error=GetLastError();

     if (error == ERROR_IO_PENDING)
    {
        return READ_SUBMIT_PENDING;
    }

    request->error_code = error;
    request->status = REQUEST_ERROR;

    return READ_SUBMIT_FAILED;

}