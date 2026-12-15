#include <stdio.h>
#include <windows.h>
#include <process.h>

#define ITERATIONS 1000

int counter=0;

unsigned int __stdcall increment (void*argument){
    for(int i=0; i<ITERATIONS; i++){
        counter++;
    }
    return 0;
}

int main(){
    unsigned int id1, id2;

    uintptr_t handle1 = _beginthreadex(
        NULL, 0, increment, NULL, 0, &id1
    );

    uintptr_t handle2 = _beginthreadex(
        NULL, 0, increment, NULL, 0, &id2
    );

    if(handle1==0 || handle2==0){
        printf("Thread creation failed\n");
        return 1;
    }

    WaitForSingleObject((HANDLE)handle1, INFINITE);
    WaitForSingleObject((HANDLE)handle2, INFINITE);

    CloseHandle((HANDLE)handle1);
    CloseHandle((HANDLE)handle2);

    printf("Expected: %d\n", ITERATIONS * 2);
    printf("Actual:   %d\n", counter);

    return 0;
}

