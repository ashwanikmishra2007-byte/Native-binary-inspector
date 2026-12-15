#ifndef THREAD_H
#define THREAD_H

#include <windows.h>

typedef unsigned (__stdcall *ThreadFunction)(void *);   //ThreadFunction is a function pointer type that describes the function a newly created thread is allowed to execute.

typedef struct
{
    HANDLE handle;   // Handle to the thread
    DWORD thread_id; // Thread ID
    bool valid;
} Thread;

typedef struct{
    Thread **workers;
    DWORD capacity;
    DWORD count;
} ThreadPool;

Thread *creatth(void);
Thread *threadstart(ThreadFunction function, void *argument);
bool threadjoin(Thread *worker);
bool threadclose(Thread *worker);
ThreadPool *create_threadpool(DWORD capacity);

bool start_threadpool(
    ThreadPool *pool,
    ThreadFunction function,
    void *argument
);

bool join_threadpool(ThreadPool *pool);

void destroy_threadpool(ThreadPool *pool);

#endif