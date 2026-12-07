#include "inverted_search.h"

// Initialize the hash table
void create_hash_table(hash_t *hash_table)
{
    // Check whether the hash table is valid
    if(hash_table == NULL)
    {
        return;
    }

    // Initialize all 26 indexes
    for(int i = 0; i < SIZE; i++)
    {
        hash_table[i].index = i;
        hash_table[i].link = NULL;
    }
}