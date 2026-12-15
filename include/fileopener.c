#include <stdio.h>
#include "filereader.h"

Binstorage *open_filefirst(const wchar_t *path){
    Binstorage *store = create();
    if (store == NULL)
    {
        return NULL;
    }

    if(open_file(store,path)!=OPEN_SUCCESS){
        destroy(store);
        return NULL;
    }
    return store;
}
