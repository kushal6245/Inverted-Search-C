#include "inverted_search.h"
#include "colors.h"

// Save the complete database into a file
int save_database(hash_t *hash_table, char *database_file)
{
    FILE *fptr;

    main_node_t *main_temp;
    sub_node_t *sub_temp;

    size_t word_length;
    size_t file_length;

    int save_status = SUCCESS;

    // Validate the inputs
    if(hash_table == NULL || database_file == NULL ||
       database_file[0] == '\0')
    {
        return FAILURE;
    }

    // Open the database file in write mode
    fptr = fopen(database_file, "w");

    if(fptr == NULL)
    {
        printf(RED "\nUnable to create database file!\n" RESET);
        return FILE_NOT_FOUND;
    }

    // Traverse all hash table indexes
    for(int i = 0; i < SIZE; i++)
    {
        main_temp = hash_table[i].link;

        // Traverse all words in the current index
        while(main_temp != NULL)
        {
            // Calculate the word length
            word_length = strlen(main_temp->word);

            // Validate the word and file count
            if(word_length == 0 ||
               word_length >= WORD_SIZE ||
               main_temp->file_count <= 0)
            {
                save_status = FAILURE;
                break;
            }

            // Write word length and file count
            if(fprintf(fptr, "%zu %d\n",
                       word_length,
                       main_temp->file_count) < 0)
            {
                save_status = FAILURE;
                break;
            }

            // Write the word
            if(fwrite(main_temp->word, 1, word_length, fptr)
               != word_length || fputc('\n', fptr) == EOF)
            {
                save_status = FAILURE;
                break;
            }

            // Traverse all filenames associated with this word
            sub_temp = main_temp->sub_link;

            int actual_file_count = 0;

            while(sub_temp != NULL)
            {
                // Calculate filename length
                file_length = strlen(sub_temp->file_name);

                // Validate filename and word count
                if(file_length == 0 ||
                   file_length >= FILE_NAME_SIZE ||
                   sub_temp->word_count <= 0)
                {
                    save_status = FAILURE;
                    break;
                }

                // Write filename length and word count
                if(fprintf(fptr, "%zu %d\n",
                           file_length,
                           sub_temp->word_count) < 0)
                {
                    save_status = FAILURE;
                    break;
                }

                // Write the filename
                if(fwrite(sub_temp->file_name, 1, file_length, fptr)
                   != file_length || fputc('\n', fptr) == EOF)
                {
                    save_status = FAILURE;
                    break;
                }

                actual_file_count++;
                sub_temp = sub_temp->sub_link;
            }

            // Check whether the stored file count is correct
            if(save_status != SUCCESS ||
               actual_file_count != main_temp->file_count)
            {
                save_status = FAILURE;
                break;
            }

            main_temp = main_temp->main_link;
        }

        if(save_status != SUCCESS)
        {
            break;
        }
    }

    // Check whether closing the file was successful
    if(fclose(fptr) != 0)
    {
        save_status = FAILURE;
    }

    // Display the result
    if(save_status == SUCCESS)
    {
        printf(GREEN "\nDatabase saved successfully!\n" RESET);
        printf("Database file: %s\n", database_file);
    }
    else
    {
        printf(RED "\nError occurred while saving database!\n" RESET);
    }

    return save_status;
}