#include "inverted_search.h"

// Check whether the hash table is empty
static int is_hash_table_empty(hash_t *hash_table)
{
    // Check all hash table indexes
    for(int i = 0; i < SIZE; i++)
    {
        if(hash_table[i].link != NULL)
        {
            return FAILURE;
        }
    }

    return SUCCESS;
}

// Create database using all input files
int create_database(hash_t *hash_table, file_node_t *file_head)
{
    hash_t temp_table[SIZE];
    file_node_t *file_temp;

    // Validate the inputs
    if(hash_table == NULL || file_head == NULL)
    {
        return FAILURE;
    }

    // Make sure the main database is empty
    if(is_hash_table_empty(hash_table) != SUCCESS)
    {
        printf("Database is not empty!\n");
        return FAILURE;
    }

    // Initialize the temporary hash table
    create_hash_table(temp_table);

    // Start from the first filename
    file_temp = file_head;

    // Read all input files
    while(file_temp != NULL)
    {
        printf("Indexing file: %s\n", file_temp->file_name);

        // Read the current file into the temporary database
        if(read_datafile(file_temp->file_name, temp_table) != SUCCESS)
        {
            printf("Failed to index file: %s\n", file_temp->file_name);

            // Free the temporary database
            free_database(temp_table);

            return FAILURE;
        }

        // Move to the next filename
        file_temp = file_temp->link;
    }

    // Transfer the completed database to the main hash table
    for(int i = 0; i < SIZE; i++)
    {
        hash_table[i].link = temp_table[i].link;

        // Remove ownership from the temporary table
        temp_table[i].link = NULL;
    }

    printf("\nDatabase created successfully!\n");

    return SUCCESS;
}