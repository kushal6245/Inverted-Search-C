#include "inverted_search.h"

// Insert a word into the database
int insert_word(hash_t *hash_table, char *word, char *file_name)
{
    int index;

    main_node_t *main_temp;
    main_node_t *main_prev;
    main_node_t *new_main;

    sub_node_t *sub_temp;
    sub_node_t *sub_prev;
    sub_node_t *new_sub;

    // Check whether the inputs are valid
    if(hash_table == NULL || word == NULL || file_name == NULL)
    {
        return FAILURE;
    }

    // Check whether the word and filename are valid
    if(word[0] == '\0' || file_name[0] == '\0' ||
       strlen(word) >= WORD_SIZE ||
       strlen(file_name) >= FILE_NAME_SIZE)
    {
        return FAILURE;
    }

    // Convert the word into lowercase and check its characters
    for(int i = 0; word[i] != '\0'; i++)
    {
        if(!isalpha((unsigned char)word[i]))
        {
            return FAILURE;
        }

        word[i] = tolower((unsigned char)word[i]);
    }

    // Find the hash index
    index = get_index(word);

    if(index == FAILURE)
    {
        return FAILURE;
    }

    // Search for the word in sorted order
    main_temp = hash_table[index].link;
    main_prev = NULL;

    while(main_temp != NULL && strcmp(main_temp->word, word) < 0)
    {
        main_prev = main_temp;
        main_temp = main_temp->main_link;
    }

    // Check whether the word already exists
    if(main_temp != NULL && strcmp(main_temp->word, word) == 0)
    {
        // Search for the filename in the sub linked list
        sub_temp = main_temp->sub_link;
        sub_prev = NULL;

        while(sub_temp != NULL)
        {
            // If the filename already exists, increase its count
            if(strcmp(sub_temp->file_name, file_name) == 0)
            {
                sub_temp->word_count++;
                return SUCCESS;
            }

            sub_prev = sub_temp;
            sub_temp = sub_temp->sub_link;
        }

        // Create a new sub node for the new filename
        new_sub = malloc(sizeof(sub_node_t));

        if(new_sub == NULL)
        {
            return FAILURE;
        }

        // Store the filename and initialize its count
        strcpy(new_sub->file_name, file_name);
        new_sub->word_count = 1;
        new_sub->sub_link = NULL;

        // Insert the new sub node at the end
        if(sub_prev == NULL)
        {
            main_temp->sub_link = new_sub;
        }
        else
        {
            sub_prev->sub_link = new_sub;
        }

        // Increase the number of files containing this word
        main_temp->file_count++;

        return SUCCESS;
    }

    // Create a new main node
    new_main = malloc(sizeof(main_node_t));

    if(new_main == NULL)
    {
        return FAILURE;
    }

    // Create the first sub node
    new_sub = malloc(sizeof(sub_node_t));

    if(new_sub == NULL)
    {
        free(new_main);
        return FAILURE;
    }

    // Store the word
    strcpy(new_main->word, word);

    // Initialize file count
    new_main->file_count = 1;

    // Connect the sub node
    new_main->sub_link = new_sub;

    // Store filename and its count
    strcpy(new_sub->file_name, file_name);
    new_sub->word_count = 1;
    new_sub->sub_link = NULL;

    // Initialize the main node link
    new_main->main_link = main_temp;

    // Insert the main node at the correct position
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