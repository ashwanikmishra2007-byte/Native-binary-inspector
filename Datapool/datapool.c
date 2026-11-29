#include "datapool.h"
#include <string.h>

Datapool *datapool_init()
{
    Datapool *pool = malloc(sizeof(Datapool));

    if (pool == NULL)
        return NULL;

    pool->total_memory = 0;
    pool->total_buffers = 0;
    pool->total_files = 0;

    pool->filenode = NULL;

    if (!InitializeCriticalSectionEx(&pool->lock, 0, 0)) /*This specifies the spin count.
A thread attempting to acquire a critical section may briefly spin (repeatedly check whether the lock is available) before waiting.
third argument This specifies initialization flags.
Zero means we use the default initialization behavior.*/
    {
        free(pool);
        return NULL;
    }
    pool->initialized = TRUE;

    return pool;
}

static BOOL same_file(const FileIdentity *a, const FileIdentity *b)
{
    return a->volume_serial_number == b->volume_serial_number &&
           memcmp(&a->file_id, &b->file_id, sizeof(FILE_ID_128)) == 0;
}

void buffer_find_neighbors(
    Buffernode *root,
    ULONGLONG offset,
    Buffernode **predecessor,
    Buffernode **successor)
{
    if (predecessor == NULL || successor == NULL)
        return;
    *predecessor = NULL;
    *successor = NULL;

    while (root != NULL)
    {
        if (root->offset < offset)
        {
            *predecessor = root;
            root = root->right;
        }
        else
        {
            *successor = root;
            root = root->left;
        }
    }
}

BOOL overlapcheck(Buffernode *root, ULONGLONG offset, ULONGLONG end)
{
    Buffernode *predecessor;
    Buffernode *successor;

    buffer_find_neighbors(root, offset, &predecessor, &successor);

    if (predecessor != NULL)
    {
        ULONGLONG predecessor_end =
            predecessor->offset + predecessor->entry->data_size;

        if (predecessor_end > offset)
            return TRUE;
    }

    if (successor != NULL && successor->offset < end)
        return TRUE;

    return FALSE;
}

Datapoolstatus datapool_add(Datapool *pool, const FileIdentity *identity, ULONGLONG offset, unsigned char *buffer, size_t data_size)
{
    if (data_size == 0)
        return DATAPOOL_INVALID_RANGE;

    if (pool == NULL || identity == NULL || buffer == NULL)
        return DATAPOOL_ERROR;

    if (!pool->initialized)
        return DATAPOOL_ERROR;

    if ((ULONGLONG)data_size > (~(ULONGLONG)0 - offset)) // This line is checking for unsigned integer overflow when calculating the ending offset of a buffer.
        return DATAPOOL_INVALID_RANGE;

    ULONGLONG end = offset + (ULONGLONG)data_size;

    Bufferentry *new_buffer = malloc(sizeof(Bufferentry));

    if (new_buffer == NULL)
        return DATAPOOL_OUT_OF_MEMORY;

    new_buffer->offset = offset;
    new_buffer->data_size = data_size;
    new_buffer->buffer = buffer;
    new_buffer->reference_count = 0;

    EnterCriticalSectionEx(&pool->lock);

    FileEntry *file = NULL;

    Fileavlnode *filenode = file_search(pool->filenode, identity);

    if (filenode != NULL)
    {
        file = filenode->entry;
    }

    if (file != NULL)
    {
        if (overlapcheck(file->buffers, offset, end))
        {
            LeaveCriticalSection(&pool->lock);
            free(new_buffer);
            return DATAPOOL_OVERLAP;
        }
    }

    if (file == NULL)
    {
        file = malloc(sizeof(FileEntry));

        if (file == NULL)
        {
            LeaveCriticalSection(&pool->lock);
            free(new_buffer);
            return DATAPOOL_OUT_OF_MEMORY;
        }

        file->identity = identity;
        file->buffer_count = 0;
        file->total_memory = 0;
        file->buffers = NULL;

        AVLstatus status = insertnode(&pool->filenode, file);
        if (status != AVL_SUCCESS)
        {
            free(file);
            LeaveCriticalSection(&pool->lock);
            free(new_buffer);

            if (status == AVL_OUT_OF_MEMORY)
                return DATAPOOL_OUT_OF_MEMORY;

            return DATAPOOL_ERROR;
        }
        pool->total_files++;
    }

    if (pool->total_memory > SIZE_MAX - data_size ||
        file->total_memory > SIZE_MAX - data_size ||
        pool->total_buffers == SIZE_MAX ||
        file->buffer_count == SIZE_MAX)
    {
        LeaveCriticalSection(&pool->lock);
        free(new_buffer);
        return DATAPOOL_INVALID_RANGE;
    }

    AVLstatus status = buffer_insert(&file->buffers, new_buffer);

    if (status != AVL_SUCCESS)
    {
        LeaveCriticalSection(&pool->lock);
        free(new_buffer);

        if (status == AVL_OUT_OF_MEMORY)
            return DATAPOOL_OUT_OF_MEMORY;

        if (status == AVL_DUPLICATE)
            return DATAPOOL_OVERLAP;

        return DATAPOOL_ERROR;
    }

    file->buffer_count++;
    file->total_memory += data_size;

    pool->total_buffers++;
    pool->total_memory += data_size;

    LeaveCriticalSection(&pool->lock);

    return DATAPOOL_SUCCESS;
}
