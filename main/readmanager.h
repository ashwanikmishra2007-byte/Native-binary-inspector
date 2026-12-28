#pragma once

#include "datapath.h"
#include "iocp.h"
#include "iocp_worker.h"
#include "thread.h"
#include "windows.h"

typedef struct {
    Datapool*pool;
    IOCPinfo*info;
    ThreadPool*threadpool;
    IOCPWorkerContext**worker_context;
    Filecontext*context;
    bool accepting_requests;
    bool workers_started;
    LONG outstanding_requests;
} Readmanager;

Readmanager* read_manager_create(DWORD worker_count, DWORD concurrency);