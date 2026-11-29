#pragma once

#include<windows.h>
#include "fileidentity.h"
#include "datapool.h"

typedef struct{
    FileIdentity *identity;
    FileEntry *entry;
    Fileavlnode*left;
    Fileavlnode*right;
    int height;
} Fileavlnode;

typedef enum
{
    AVL_SUCCESS,
    AVL_DUPLICATE,
    AVL_OUT_OF_MEMORY,
    AVL_INVALID_ARGUMENT
} AVLstatus;

/*typedef struct{
    Fileavlnode*root;
    size_t count;
} Filetree;*/

Fileavlnode*createfile(FileEntry*entry);
int getheight (Fileavlnode*filenode);
int getbf(Fileavlnode*filenode);
Fileavlnode*leftrotate(Fileavlnode*filenode);
static Fileavlnode*insert(Fileavlnode*filenode, FileEntry*identity, AVLstatus*status);
AVLstatus insertnode(Fileavlnode **root, FileEntry*entry);
int cmpnode(const FileIdentity*first, const FileIdentity*second);
FileEntry*fileavl_search(Fileavlnode*root, FileIdentity*identity);

