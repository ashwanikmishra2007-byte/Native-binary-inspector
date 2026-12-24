#include "readmanager.h"

Readmanager *read_manager_create(DWORD worker_count, DWORD concurrency)
{
    Readmanager *manager = malloc(sizeof(Readmanager));

    if (manager == NULL){
        return NULL;
    }
    
    manager->pool=datapool_int();

    if(manager->pool==NULL){
        goto cleanup;
    }

    manager->info=iocp_int(concurrency);

    if(manager->info==NULL){
        goto cleanup;
    }

    manager->threadpool=create_threadpool(worker_count);

    if(manager->threadpool==NULL){
        goto cleanup;
    }
}