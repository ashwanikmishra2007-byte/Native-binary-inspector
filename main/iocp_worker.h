#pragma once

#include <windows.h>
#include <stdio.h>
#include "iocp.h"
#include "datapool.h"
#include "filereader.h"

typedef struct
{
    IOCPinfo *iocp;
    Datapool *pool;

} IOCPWorkerContext;

typedef struct{
    Binstorage*storage;
    FileIdentity identity;
} Filecontext;

unsigned __stdcall iocp_worker(void *argument);

