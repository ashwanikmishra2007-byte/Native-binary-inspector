#include "readmanager.h"

Readmanager *read_manager_create(DWORD worker_count, DWORD concurrency)
{
    Readmanager *manager = malloc(sizeof(Readmanager));

    if (manager == NULL)
    {
        return NULL;
    }

    manager->pool = datapool_init();

    if (manager->pool == NULL)
    {
        goto cleanup;
    }

    manager->info = iocp_int(concurrency);

    if (manager->info == NULL)
    {
        goto cleanup;
    }

    manager->threadpool = create_threadpool(worker_count);

    if (manager->threadpool == NULL)
    {
        goto cleanup;
    }
    manager->worker_context = malloc(sizeof(IOCPWorkerContext*));

    if (manager->worker_context == NULL)
    {
        goto cleanup;
    }
    for(DWORD i=0; i<worker_count; i++){
        manager->worker_context[i]=malloc(sizeof(IOCPWorkerContext));
        if(manager->worker_context==NULL){
            goto cleanup;
        }
        manager->worker_context[i]->iocp=manager->info;
        manager->worker_context[i]->pool=manager->pool;
    }
    
}