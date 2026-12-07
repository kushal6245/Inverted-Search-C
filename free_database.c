#include "inverted_search.h"

// Free the complete database
void free_database(hash_t *hash_table)
{
    main_node_t *main_temp;
    main_node_t *main_next;

    sub_node_t *sub_temp;
    sub_node_t *sub_next;

    // Check whether the hash table is valid
    if(hash_table == NULL)
    {
        return;
    }

    // Traverse all hash table indexes
    for(int i = 0; i < SIZE; i++)
    {
        main_temp = hash_table[i].link;

        // Free all main nodes in the current index
        while(main_temp != NULL)
        {
            // Store the next main node
            main_next = main_temp->main_link;

            sub_temp = main_temp->sub_link;

            // Free all sub nodes belonging to this word
            while(sub_temp != NULL)
            {
                // Store the next sub node
                sub_next = sub_temp->sub_link;

                // Free the current sub node
                free(sub_temp);

                sub_temp = sub_next;
            }

            // Free the current main node
            free(main_temp);

            main_temp = main_next;
        }

        // Reset the current hash index
        hash_table[i].link = NULL;
    }
}