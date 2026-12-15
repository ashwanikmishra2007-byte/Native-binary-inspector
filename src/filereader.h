
#ifndef FILEREADER_H
#define FILEREADER_H

#include <stddef.h>
#include <windows.h>
#include <readrequest.h>

typedef struct
{
    HANDLE file;             // The file handle returned by CreateFileW.
    unsigned long long size; // The size of the file in bytes, as returned by GetFileSizeEx.
    DWORD error_code;
} Binstorage;

typedef enum
{
    READ_SUCCESS,
    READ_EOF,
    READ_ERROR
} Resultstatus;

typedef enum
{
    OPEN_SUCCESS,
    OPEN_ERROR,
    OPEN_ALREADY_OPEN,
    OPEN_INVALID_ARGUMENT
} Openstatus;

Binstorage *create(void);

Openstatus open_file(Binstorage *store, const wchar_t *path);

Binstorage *read_file();

void destroy(Binstorage *store);

#endif
