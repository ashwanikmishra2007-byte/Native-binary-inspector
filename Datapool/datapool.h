#ifndef DATAPOOL_H
#define DATAPOOL_H

#include <windows.h>
#include <stdlib.h>
#include "fileidentity.h"
#include "fileavl.h"
#include "bufferavl.h"

typedef struct Bufferentry Bufferentry;
typedef struct FileEntry FileEntry;

typedef struct
{
    FileIdentity *identity;
    ULONGLONG offset;
    size_t requested_size;
} AcquisitionRequest;

typedef struct
{
    Bufferentry *entry;
    size_t buffer_offset;
    size_t data_size;
    struct AcquiredSegment *next;
} AcquiredSegment;

typedef struct
{
    AcquiredSegment *segments;
    size_t segment_count;
    size_t total_size;
} AcquisitionResult;

typedef enum
{
    ACQUISITION_SUCCESS,
    ACQUISITION_PARTIAL,
    ACQUISITION_NOT_AVAILABLE,
    ACQUISITION_INVALID_ARGUMENT,
    ACQUISITION_OUT_OF_MEMORY,
    ACQUISITION_ERROR

} AcquisitionStatus;


typedef struct
{
    ULONGLONG offset;
    size_t data_size;
    unsigned char *buffer;
    LONG reference_count;
} Bufferentry;

typedef struct
{
    size_t total_memory;
    size_t total_buffers;
    size_t total_files;
    //FileEntry *files;
    Fileavlnode *filenode; 
    CRITICAL_SECTION lock; // Without synchronization, they could modify the same linked list simultaneously, corrupting its structure or accounting.

    // the critical section protects these operations.
    BOOL initialized;

} Datapool;

typedef struct
{
    FileIdentity *identity;
    size_t buffer_count;
    size_t total_memory;
    //Bufferentry *buffers;
    Buffernode*buffers;
} FileEntry;

typedef enum
{
    DATAPOOL_SUCCESS,
    DATAPOOL_NOT_AVAILABLE,
    DATAPOOL_INVALID_RANGE,
    DATAPOOL_OVERLAP,
    DATAPOOL_OUT_OF_MEMORY,
    DATAPOOL_ERROR,
    DATAPOOL_INVALID_ARGUMENT,
    DATAPOOL_NOT_FOUND,
    DATAPOOL_OFFSET_UNAVAILABLE,
    DATAPOOL_INVALID_VIEW
} Datapoolstatus;

Datapool *datapool_init();
Datapoolstatus datapool_add(Datapool *pool, const FileIdentity *identity, ULONGLONG offset, unsigned char *buffer, size_t data_size);
BOOL overlapcheck(Buffernode*root, ULONGLONG offset, ULONGLONG end);
void buffer_find_neighbours( Buffernode *root,
    ULONGLONG offset,
    Buffernode **predecessor,
    Buffernode **successor);

#endif