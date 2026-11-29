#include "fileavl.h"

Fileavlnode *createfile(FileEntry *entry)
{
    if (entry == NULL || entry->identity == NULL)
    {
        return NULL;
    }

    Fileavlnode *node = malloc(sizeof(Fileavlnode));

    if (node == NULL)
    {
        return NULL;
    }

    node->identity = entry->identity;
    node->entry = entry;
    node->left = NULL;
    node->right = NULL;
    node->height = 1;
    return node;
}

int getheight(Fileavlnode *node)
{
    if (node == NULL)
    {
        return 0;
    }

    return node->height;
}

int getbf(Fileavlnode *node)
{
    if (node == NULL)
    {
        return 0;
    }
    return (getheight(node->left)) - (getheight(node->right));
}

int maxh(int a, int b)
{
    return a > b ? a : b;
}

int cmpnode(const FileIdentity *first, const FileIdentity *second)
{
    if (first->volume_serial_number <
        second->volume_serial_number)
        return -1;

    if (first->volume_serial_number >
        second->volume_serial_number)
        return 1;

    int result = memcmp(
        &first->file_id,
        &second->file_id,
        sizeof(FILE_ID_128));

    if (result < 0)
        return -1;

    if (result > 0)
        return 1;

    return 0;
}

Fileavlnode *rightrotate(Fileavlnode *filenode)
{
    Fileavlnode *y = filenode->left;
    Fileavlnode *n = y->right;

    y->right = filenode;
    filenode->left = n;

    filenode->height = maxh(
                           getheight(filenode->left),
                           getheight(filenode->right)) +
                       1;

    y->height = maxh(
                    getheight(y->left),
                    getheight(y->right)) +
                1;

    return y;
}

Fileavlnode *leftrotate(Fileavlnode *filenode)
{
    Fileavlnode *y = filenode->right;
    Fileavlnode *n = y->left;

    y->left = filenode;
    filenode->right = n;

    filenode->height = maxh(
                           getheight(filenode->left),
                           getheight(filenode->right)) +
                       1;

    y->height = maxh(
                    getheight(y->left),
                    getheight(y->right)) +
                1;

    return y;
}

static Fileavlnode *insert(Fileavlnode *filenode, FileEntry *entry, AVLstatus *status)
{
    if (entry == NULL || entry->identity == NULL)
    {
        *status = AVL_INVALID_ARGUMENT;
        return filenode;
    }

    if (filenode == NULL)
    {
        Fileavlnode *newnode = createfile(entry);

        if (newnode == NULL)
        {
            *status = AVL_OUT_OF_MEMORY;
            return NULL;
        }

        *status = AVL_SUCCESS;
        return newnode;
    }

    int cmp = cmpnode(entry->identity, filenode->identity);

    if (cmp < 0)
    {
        filenode->left = insert(filenode->left, entry, status);

        if (*status != AVL_SUCCESS)
            return filenode;
    }
    else if (cmp > 0)
    {
        filenode->right = insert(filenode->right, entry, status);

        if (*status != AVL_SUCCESS)
            return filenode;
    }
    else
    {
        *status = AVL_DUPLICATE;
        return filenode;
    }

    filenode->height = 1 + maxh(
                               getheight(filenode->left),
                               getheight(filenode->right));
    int bf = getbf(filenode);

    // LL case
    if (bf > 1 &&
        cmpnode(entry->identity, filenode->left->identity) < 0)
    {
        return rightrotate(filenode);
    }

    // RR case
    if (bf < -1 &&
        cmpnode(entry->identity, filenode->right->identity) > 0)
    {
        return leftrotate(filenode);
    }

    // LR case
    if (bf > 1 &&
        cmpnode(entry->identity, filenode->left->identity) > 0)
    {
        filenode->left = leftrotate(filenode->left);
        return rightrotate(filenode);
    }

    // RL case
    if (bf < -1 &&
        cmpnode(entry->identity, filenode->right->identity) < 0)
    {
        filenode->right = rightrotate(filenode->right);
        return leftrotate(filenode);
    }

    return filenode;
}

AVLstatus insertnode(Fileavlnode **root, FileEntry *entry)
{
    if (root == NULL || entry == NULL || entry->identity == NULL)
        return AVL_INVALID_ARGUMENT;

    AVLstatus status = AVL_SUCCESS;

    Fileavlnode *newroot = insert(*root, entry, &status);

    if (status == AVL_SUCCESS)
        *root = newroot;

    return status;
}

FileEntry *file_search(Fileavlnode *root, FileIdentity *identity)
{
    if (root == NULL || identity == NULL)
    {
        return NULL;
    }
    Fileavlnode *current = root;
    int cmp = cmpnode(root->identity, identity);

    if (cmp == 0)
    {
        return current->entry;
    }
    if (cmp > 0)
    {
        return file_search(current->left, identity);
    }
    return file_search(current->right, identity);
}