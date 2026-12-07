#include "inverted_search.h"

// Read words from the input file
int read_datafile(char *file_name, hash_t *hash_table)
{
    FILE *fptr;

    char word[WORD_SIZE];
    int ch;
    int i = 0;
    int too_long = 0;

    // Validate the inputs
    if(file_name == NULL || hash_table == NULL)
    {
        return FAILURE;
    }

    // Open the input file in read mode
    fptr = fopen(file_name, "r");

    if(fptr == NULL)
    {
        printf("Unable to open file: %s\n", file_name);
        return FILE_NOT_FOUND;
    }

    // Read the file character by character
    while((ch = fgetc(fptr)) != EOF)
    {
        // Check whether the character is an alphabet
        if(isalpha((unsigned char)ch))
        {
            // Store the character if the word fits in the array
            if(i < WORD_SIZE - 1)
            {
                word[i++] = tolower((unsigned char)ch);
            }
            else
            {
                // Mark the word as too long
                too_long = 1;
            }
        }
        else
        {
            // A non-alphabet character marks the end of a word
            if(i > 0 || too_long)
            {
                // Insert only words that fit in the array
                if(!too_long)
                {
                    word[i] = '\0';

                    if(insert_word(hash_table, word, file_name) != SUCCESS)
                    {
                        fclose(fptr);
                        return FAILURE;
                    }
                }

                // Reset for the next word
                i = 0;
                too_long = 0;
            }
        }
    }

    // Check whether the file ended because of a reading error
    if(ferror(fptr))
    {
        fclose(fptr);
        printf("Error while reading file: %s\n", file_name);
        return FAILURE;
    }

    // Process the last word if the file ends with an alphabet
    if(i > 0 && !too_long)
    {
        word[i] = '\0';

        if(insert_word(hash_table, word, file_name) != SUCCESS)
        {
            fclose(fptr);
            return FAILURE;
        }
    }

    // Close the file
    fclose(fptr);

    return SUCCESS;
}