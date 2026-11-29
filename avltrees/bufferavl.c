#include "bufferavl.h"

Buffernode *create(Bufferentry *entry)
{
    if (entry == NULL || entry->offset < 0)
    {
        return NULL;
    }

    Buffernode *node = malloc(sizeof(Buffernode));

    if (node == NULL)
        return NULL;

    node->offset = entry->offset;
    node->left = NULL;
    node->right = NULL;
    node->entry = entry;
    node->height = 1;
    return node;
}

int getheight(Buffernode *node)
{
    if (node == NULL)
    {
        return 0;
    }

    return node->height;
}

int getbf(Buffernode *node)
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

Buffernode *leftrotate(Buffernode *node)
{
    Buffernode *y = node->right;
    Buffernode *n = y->left;

    y->left = node;
    node->right = n;

    node->height = maxh(getheight(node->left), getheight(node->right)) + 1;
    y->height = maxh(getheight(y->left), getheight(y->right)) + 1;
    return y;
}

Buffernode *rightrotate(Buffernode *node)
{
    Buffernode *y = node->left;
    Buffernode *n = y->right;

    y->right = node;
    node->left = n;
    node->height = maxh(getheight(node->left), getheight(node->right)) + 1;
    y->height = maxh(getheight(y->left), getheight(y->right)) + 1;
    return y;
}

int cmpoffset(Bufferentry *first, Bufferentry *second)
{
    if (first->offset < second->offset)
    {
        return -1;
    }
    else if (first->offset > second->offset)
    {
        return 1;
    }
    return 0;
}

Buffernode *insert(Buffernode *node, Bufferentry *entry, AVLstatus *status)
{
    if (status == NULL)
        return node;

    if (entry == NULL)
    {
        *status = AVL_INVALID_ARGUMENT;
        return node;
    }

    if (node == NULL)
    {
        Buffernode *newnode = create(entry);

        if (newnode == NULL)
        {
            *status = AVL_OUT_OF_MEMORY;
            return NULL;
        }

        *status = AVL_SUCCESS;
        return newnode;
    }

    int cmp = cmpoffset(node->entry, entry);

    if (cmp < 0)
    {
        node->right = insert(node->right, entry, status);
    }
    else if (cmp > 0)
    {
        node->left = insert(node->left, entry, status);
    }
    else
    {
        *status = AVL_DUPLICATE;
        return node;
    }

    if (*status != AVL_SUCCESS)
        return node;

    node->height = 1 + maxh(getheight(node->left), getheight(node->right));

    int bf = getbf(node);

    // LL
    if (bf > 1 && cmpoffset(entry, node->left->entry) < 0)
        return rightrotate(node);

    // RR
    if (bf < -1 && cmpoffset(entry, node->right->entry) > 0)
        return leftrotate(node);

    // LR
    if (bf > 1 && cmpoffset(entry, node->left->entry) > 0)
    {
        node->left = leftrotate(node->left);
        return rightrotate(node);
    }

    // RL
    if (bf < -1 && cmpoffset(entry, node->right->entry) < 0)
    {
        node->right = rightrotate(node->right);
        return leftrotate(node);
    }

    return node;
}

AVLstatus buffer_insert(Buffernode **root, Bufferentry*entry)
{
    if (root == NULL)
        return AVL_INVALID_ARGUMENT;

    AVLstatus status = AVL_SUCCESS;

    Fileavlnode *newroot = insert(*root, entry, &status);

    if (status == AVL_SUCCESS)
        *root = newroot;

    return status;
}

Bufferentry*buffer_search(Buffernode*node, ULONGLONG offset){
    if(node==NULL){
        return NULL;
    }

    if(node->entry->offset<offset){
        return buffer_search(node->right, offset);
    }
    if(node->entry->offset==offset){
        return node->entry;
    }
    return buffer_search(node->left, offset);
}

Buffernode *buffer_predecessor(Buffernode *root, ULONGLONG offset)
{
    if (root == NULL)
        return NULL;

    if (root->offset >= offset)
        return buffer_predecessor(root->left, offset);

    Buffernode *candidate = buffer_predecessor(root->right, offset);

    if (candidate != NULL)
        return candidate;

    return root;
}

Buffernode *buffer_successor(Buffernode*root, ULONGLONG offset){
    if(root==NULL){
        return NULL;
    }
    if(root->offset<=offset){
        return buffer_successor(root->right, offset);
    }
    Buffernode*candidate=buffer_successor(root->left, offset);
    if(candidate!=NULL){
        return candidate;
    }
    return root;
}