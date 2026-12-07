#include "inverted_search.h"
#include "colors.h"
#include <limits.h>

// Read the newline after a header or data record
static int consume_newline(FILE *fptr)
{
    int ch = fgetc(fptr);

    if(ch == '\n')
        return SUCCESS;

    if(ch == '\r')
    {
        ch = fgetc(fptr);

        if(ch == '\n')
            return SUCCESS;
    }

    return FAILURE;
}

// Check whether the hash table is empty
static int is_hash_table_empty(hash_t *hash_table)
{
    for(int i = 0; i < SIZE; i++)
    {
        if(hash_table[i].link != NULL)
            return FAILURE;
    }

    return SUCCESS;
}

// Insert a word with its original count
static int insert_loaded_word(hash_t *hash_table,
                              char *word,
                              char *file_name,
                              int word_count)
{
    int index = get_index(word);

    if(index < 0 || word_count <= 0)
        return FAILURE;

    main_node_t *main_temp = hash_table[index].link;
    main_node_t *prev = NULL;

    // Find the word in sorted order
    while(main_temp != NULL &&
          strcmp(main_temp->word, word) < 0)
    {
        prev = main_temp;
        main_temp = main_temp->main_link;
    }

    // Reject duplicate word-file entries
    if(main_temp != NULL &&
       strcmp(main_temp->word, word) == 0)
    {
        sub_node_t *sub_temp = main_temp->sub_link;

        while(sub_temp != NULL)
        {
            if(strcmp(sub_temp->file_name, file_name) == 0)
                return FAILURE;

            sub_temp = sub_temp->sub_link;
        }
    }

    // Create a new sub node
    sub_node_t *new_sub = malloc(sizeof(sub_node_t));

    if(new_sub == NULL)
        return FAILURE;

    strcpy(new_sub->file_name, file_name);
    new_sub->word_count = word_count;
    new_sub->sub_link = NULL;

    // Word already exists
    if(main_temp != NULL &&
       strcmp(main_temp->word, word) == 0)
    {
        sub_node_t *sub_temp = main_temp->sub_link;

        if(sub_temp == NULL)
            main_temp->sub_link = new_sub;
        else
        {
            while(sub_temp->sub_link != NULL)
                sub_temp = sub_temp->sub_link;

            sub_temp->sub_link = new_sub;
        }

        main_temp->file_count++;
        return SUCCESS;
    }

    // Create a new main node
    main_node_t *new_main = malloc(sizeof(main_node_t));

    if(new_main == NULL)
    {
        free(new_sub);
        return FAILURE;
    }

    strcpy(new_main->word, word);
    new_main->file_count = 1;
    new_main->sub_link = new_sub;
    new_main->main_link = main_temp;

    // Insert at the correct position
    if(prev == NULL)
        hash_table[index].link = new_main;
    else
        prev->main_link = new_main;

    return SUCCESS;
}

// Load the complete database from a file
int load_database(hash_t *hash_table, char *database_file)
{
    FILE *fptr;
    hash_t temp_table[SIZE];

    size_t word_length;
    size_t file_length;

    int file_count;
    int word_count;
    int result;

    char word[WORD_SIZE];
    char file_name[FILE_NAME_SIZE];

    if(hash_table == NULL || database_file == NULL ||
       database_file[0] == '\0')
        return FAILURE;

    // Load only into an empty database
    if(is_hash_table_empty(hash_table) != SUCCESS)
        return FAILURE;

    fptr = fopen(database_file, "r");

    if(fptr == NULL)
    {
        printf(RED "Unable to open database file.\n" RESET);
        return FILE_NOT_FOUND;
    }

    // Initialize temporary hash table
    create_hash_table(temp_table);

    while(1)
    {
        // Read word length and number of files
        result = fscanf(fptr, "%zu %d", &word_length, &file_count);

        if(result == EOF)
            break;

        if(result != 2 ||
           word_length == 0 ||
           word_length >= WORD_SIZE ||
           file_count <= 0)
        {
            goto load_error;
        }

        if(consume_newline(fptr) != SUCCESS)
            goto load_error;

        // Read the actual word
        if(fread(word, 1, word_length, fptr) != word_length)
            goto load_error;

        word[word_length] = '\0';

        if(consume_newline(fptr) != SUCCESS)
            goto load_error;

        // Validate and convert word to lowercase
        for(size_t i = 0; i < word_length; i++)
        {
            if(!isalpha((unsigned char)word[i]))
                goto load_error;

            word[i] = (char)tolower((unsigned char)word[i]);
        }

        // Read filenames and their occurrence counts
        for(int i = 0; i < file_count; i++)
        {
            result = fscanf(fptr, "%zu %d",
                            &file_length, &word_count);

            if(result != 2 ||
               file_length == 0 ||
               file_length >= FILE_NAME_SIZE ||
               word_count <= 0)
            {
                goto load_error;
            }

            if(consume_newline(fptr) != SUCCESS)
                goto load_error;

            if(fread(file_name, 1, file_length, fptr)
               != file_length)
            {
                goto load_error;
            }

            file_name[file_length] = '\0';

            if(consume_newline(fptr) != SUCCESS)
                goto load_error;

            // Insert the loaded word and its count
            if(insert_loaded_word(temp_table, word,
                                  file_name, word_count)
               != SUCCESS)
            {
                goto load_error;
            }
        }
    }

    if(ferror(fptr))
        goto load_error;

    // Close database file
    if(fclose(fptr) != 0)
    {
        free_database(temp_table);
        return FAILURE;
    }

    // Transfer temporary database to actual hash table
    for(int i = 0; i < SIZE; i++)
    {
        hash_table[i].link = temp_table[i].link;
        temp_table[i].link = NULL;
    }

    printf(GREEN "\nDatabase loaded successfully!\n" RESET);

    return SUCCESS;

load_error:

    fclose(fptr);
    free_database(temp_table);

    printf(RED "\nInvalid database file or memory allocation error!\n" RESET);

    return FAILURE;
}