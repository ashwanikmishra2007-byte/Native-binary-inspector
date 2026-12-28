#include "iocp.h"
#include "filereader.h"
#include "readrequest.h"
#include "iocp_worker.h"

unsigned _stdcall iocp_worker(void *argument)
{

    IOCPWorkerContext *context = (IOCPWorkerContext *)argument;

    if (context == NULL ||
        context->iocp == NULL ||
        context->pool == NULL)
    {
        return 1;
    }

    IOCPinfo *iocp = context->iocp;
    Datapool *pool = context->pool;

    IOCPCompletion completion;

    while (true)
    {
        IOCPCompletionstatus status =
            iocp_get_completion(
                &completion,
                context->iocp,
                INFINITE);

        if (status == IOCP_COMPLETION_WAIT_FAILED)
        {
            return 1;
        }

        if (completion.overlapped == NULL)
        {
            if (completion.completion_key == 0)
            {
                break;
            }
            continue;
        }

        // Recover the original Readrequest.
        Readrequest *request =
            (Readrequest *)completion.overlapped;

        // Retrieve the file context.
        Filecontext *file_context =
            (Filecontext *)completion.completion_key;
        
        if(file_context==NULL){
            continue;
        }

        if(status==IOCP_COMPLETION_IO_FAILED){
            request->status=REQUEST_ERROR;
            request->error_code=completion.error_code;
            continue;
        }

        request->status = REQUEST_COMPLETED;
        request->bytes_read = completion.bytes_transferred;
    }
    return 0;
}