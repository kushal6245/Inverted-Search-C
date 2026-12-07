#include "inverted_search.h"

// Check whether a file is already present in the database
static int is_file_present(hash_t *hash_table, char *file_name)
{
    main_node_t *main_temp;
    sub_node_t *sub_temp;

    // Traverse all hash table indexes
    for(int i = 0; i < SIZE; i++)
    {
        main_temp = hash_table[i].link;

        // Traverse all words
        while(main_temp != NULL)
        {
            sub_temp = main_temp->sub_link;

            // Check all filenames associated with this word
            while(sub_temp != NULL)
            {
                if(strcmp(sub_temp->file_name, file_name) == 0)
                {
                    return SUCCESS;
                }

                sub_temp = sub_temp->sub_link;
            }

            main_temp = main_temp->main_link;
        }
    }

    return DATA_NOT_FOUND;
}

// Insert a word with its existing count
static int insert_word_count(hash_t *hash_table, char *word,
                             char *file_name, int count)
{
    int index;

    main_node_t *main_temp;
    main_node_t *main_prev = NULL;
    main_node_t *new_main;

    sub_node_t *sub_temp;
    sub_node_t *new_sub;

    // Validate the inputs
    if(hash_table == NULL || word == NULL || file_name == NULL ||
       count <= 0)
    {
        return FAILURE;
    }

    // Find the hash index
    index = get_index(word);

    if(index == FAILURE)
    {
        return FAILURE;
    }

    // Find the word in sorted order
    main_temp = hash_table[index].link;

    while(main_temp != NULL && strcmp(main_temp->word, word) < 0)
    {
        main_prev = main_temp;
        main_temp = main_temp->main_link;
    }

    // Check whether the word already exists
    if(main_temp != NULL && strcmp(main_temp->word, word) == 0)
    {
        // Search for the filename
        sub_temp = main_temp->sub_link;

        while(sub_temp != NULL)
        {
            if(strcmp(sub_temp->file_name, file_name) == 0)
            {
                // Add the existing word count
                if(count > 2147483647 - sub_temp->word_count)
                {
                    return FAILURE;
                }

                sub_temp->word_count += count;
                return SUCCESS;
            }

            sub_temp = sub_temp->sub_link;
        }

        // Create a new sub node
        new_sub = malloc(sizeof(sub_node_t));

        if(new_sub == NULL)
        {
            return FAILURE;
        }

        strcpy(new_sub->file_name, file_name);
        new_sub->word_count = count;
        new_sub->sub_link = NULL;

        // Insert the new filename at the end
        sub_temp = main_temp->sub_link;

        if(sub_temp == NULL)
        {
            main_temp->sub_link = new_sub;
        }
        else
        {
            while(sub_temp->sub_link != NULL)
            {
                sub_temp = sub_temp->sub_link;
            }

            sub_temp->sub_link = new_sub;
        }

        main_temp->file_count++;

        return SUCCESS;
    }

    // Create a new main node
    new_main = malloc(sizeof(main_node_t));

    if(new_main == NULL)
    {
        return FAILURE;
    }

    // Create its first sub node
    new_sub = malloc(sizeof(sub_node_t));

    if(new_sub == NULL)
    {
        free(new_main);
        return FAILURE;
    }

    // Store the word
    strcpy(new_main->word, word);
    new_main->file_count = 1;
    new_main->sub_link = new_sub;

    // Store the filename and count
    strcpy(new_sub->file_name, file_name);
    new_sub->word_count = count;
    new_sub->sub_link = NULL;

    // Insert the main node in sorted order
    new_main->main_link = main_temp;

    if(main_prev == NULL)
    {
        hash_table[index].link = new_main;
    }
    else
    {
        main_prev->main_link = new_main;
    }

    return SUCCESS;
}

// Copy one database into another
static int copy_database(hash_t *source, hash_t *destination)
{
    main_node_t *main_temp;
    sub_node_t *sub_temp;

    // Traverse all hash indexes
    for(int i = 0; i < SIZE; i++)
    {
        main_temp = source[i].link;

        while(main_temp != NULL)
        {
            sub_temp = main_temp->sub_link;

            while(sub_temp != NULL)
            {
                // Copy the word and its original count
                if(insert_word_count(destination,
                                     main_temp->word,
                                     sub_temp->file_name,
                                     sub_temp->word_count) != SUCCESS)
                {
                    return FAILURE;
                }

                sub_temp = sub_temp->sub_link;
            }

            main_temp = main_temp->main_link;
        }
    }

    return SUCCESS;
}

// Update the existing database using a new file
int update_database(hash_t *hash_table, char *file_name)
{
    hash_t temp_table[SIZE];

    FILE *fptr;

    // Validate the inputs
    if(hash_table == NULL || file_name == NULL || file_name[0] == '\0')
    {
        return FAILURE;
    }

    // Check filename length
    if(strlen(file_name) >= FILE_NAME_SIZE)
    {
        return FAILURE;
    }

    // Check whether the file exists
    fptr = fopen(file_name, "r");

    if(fptr == NULL)
    {
        printf("Unable to open file: %s\n", file_name);
        return FILE_NOT_FOUND;
    }

    fclose(fptr);

    // Check whether the file is already indexed
    if(is_file_present(hash_table, file_name) == SUCCESS)
    {
        printf("File is already present in the database!\n");
        return FAILURE;
    }

    // Initialize the temporary database
    create_hash_table(temp_table);

    // Copy the existing database
    if(copy_database(hash_table, temp_table) != SUCCESS)
    {
        free_database(temp_table);
        return FAILURE;
    }

    // Read the new file into the temporary database
    printf("Updating database using: %s\n", file_name);

    if(read_datafile(file_name, temp_table) != SUCCESS)
    {
        free_database(temp_table);
        printf("Database update failed!\n");
        return FAILURE;
    }

    // Free the old database
    free_database(hash_table);

    // Transfer the updated database
    for(int i = 0; i < SIZE; i++)
    {
        hash_table[i].link = temp_table[i].link;
        temp_table[i].link = NULL;
    }

    printf("\nDatabase updated successfully!\n");

    return SUCCESS;
}