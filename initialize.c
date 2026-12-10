#include <stdio.h>
#include "header.h"

void initialize_database(hash_t *ht)
{
    for(int i=0;i<HASH_SIZE;i++)
    {
        ht->array[i] = NULL;
    }
}