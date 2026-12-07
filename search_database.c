#include "inverted_search.h"
#include "colors.h"

// Search for a word in the database
int search_database(hash_t *hash_table)
{
    char word[WORD_SIZE];
    int index;
    int ch;

    main_node_t *main_temp;
    sub_node_t *sub_temp;

    // Check whether the hash table is valid
    if(hash_table == NULL)
    {
        printf(RED "\nInvalid hash table!\n" RESET);
        return FAILURE;
    }

    // Get the search word from the user
    printf(CYAN "\nEnter the word to search: " RESET);

    if(scanf("%49s", word) != 1)
    {
        printf(RED "\nInvalid input!\n" RESET);
        return FAILURE;
    }

    // Check whether the complete input word was read
    ch = getchar();

    if(ch != EOF && !isspace((unsigned char)ch))
    {
        while((ch = getchar()) != '\n' && ch != EOF);

        printf(RED "\nWord is too long!\n" RESET);
        return FAILURE;
    }

    // Convert the word into lowercase
    for(int i = 0; word[i] != '\0'; i++)
    {
        // Accept only alphabetic characters
        if(!isalpha((unsigned char)word[i]))
        {
            printf(RED "\nPlease enter alphabets only!\n" RESET);
            return FAILURE;
        }

        word[i] = tolower((unsigned char)word[i]);
    }

    // Calculate the hash index
    index = get_index(word);

    if(index == FAILURE)
    {
        printf(RED "\nInvalid search word!\n" RESET);
        return FAILURE;
    }

    // Start searching from the selected hash index
    main_temp = hash_table[index].link;

    // Search for the word in sorted order
    while(main_temp != NULL)
    {
        // Check whether the word matches
        if(strcmp(main_temp->word, word) == 0)
        {
            printf(BOLD GREEN "\n========== SEARCH RESULT ==========\n" RESET);

            printf(YELLOW "Search Word : %s\n" RESET, main_temp->word);
            printf(YELLOW "File Count  : %d\n\n" RESET, main_temp->file_count);

            // Display table headings
            printf(BOLD
                   "+----------------------+----------------+\n"
                   "| FILE NAME            | WORD COUNT     |\n"
                   "+----------------------+----------------+\n"
                   RESET);

            // Traverse all filenames containing this word
            sub_temp = main_temp->sub_link;

            while(sub_temp != NULL)
            {
                printf("| %-20s | %-14d |\n",
                       sub_temp->file_name,
                       sub_temp->word_count);

                sub_temp = sub_temp->sub_link;
            }

            printf("+----------------------+----------------+\n");

            return SUCCESS;
        }

        // Stop searching if the current word is greater
        if(strcmp(main_temp->word, word) > 0)
        {
            break;
        }

        main_temp = main_temp->main_link;
    }

    // Display message when the word is not found
    printf(RED "\nWord '%s' not found in the database!\n" RESET, word);

    return DATA_NOT_FOUND;
}