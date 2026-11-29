#ifndef BUFFERAVL_H
#define BUFFERAVL_H

#include <windows.h>
#include "datapool.h"

typedef struct {
    ULONGLONG offset;
    Bufferentry* entry;
    Buffernode*left;
    Buffernode*right;
    int height;
} Buffernode;

typedef enum
{
    AVL_SUCCESS,
    AVL_DUPLICATE,
    AVL_OUT_OF_MEMORY,
    AVL_INVALID_ARGUMENT
} AVLstatus;

Buffernode*create(Bufferentry*entry);
int getheight(Buffernode*node);
int getbf(Buffernode*node);
Buffernode*leftrotate(Buffernode*node);
Buffernode*rightrotate(Buffernode*node);
static Buffernode*insert(Buffernode*node, Bufferentry*entry, AVLstatus*status);
AVLstatus buffer_insert(Buffernode**root, ULONGLONG offset);
Bufferentry*buffer_search(Buffernode*node, Bufferentry*entry);
Buffernode *buffer_predecessor(Buffernode *root, ULONGLONG offset);
Buffernode *buffer_successor(Buffernode *root, ULONGLONG offset);
#endif