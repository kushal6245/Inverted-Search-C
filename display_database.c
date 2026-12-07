#include "inverted_search.h"
#include "colors.h"

// Display the complete database
void display_database(hash_t *hash_table)
{
    main_node_t *main_temp;
    sub_node_t *sub_temp;
    int found = 0;

    // Check whether the hash table is valid
    if(hash_table == NULL)
    {
        printf(RED "Invalid hash table!\n" RESET);
        return;
    }

    printf(BOLD CYAN "\n========================= INVERTED SEARCH DATABASE =========================\n" RESET);

    // Display table headings
    printf(BOLD
           "+-------+----------------------+------------+------------------+----------+\n"
           "| INDEX | WORD                 | FILE COUNT | FILE NAME        | COUNT    |\n"
           "+-------+----------------------+------------+------------------+----------+\n"
           RESET);

    // Traverse all hash table indexes
    for(int i = 0; i < SIZE; i++)
    {
        main_temp = hash_table[i].link;

        // Traverse all words in the current index
        while(main_temp != NULL)
        {
            found = 1;

            sub_temp = main_temp->sub_link;

            // Display the first filename
            if(sub_temp != NULL)
            {
                printf("| %-5d | %-20s | %-10d | %-16s | %-8d |\n",
                       hash_table[i].index,
                       main_temp->word,
                       main_temp->file_count,
                       sub_temp->file_name,
                       sub_temp->word_count);

                sub_temp = sub_temp->sub_link;
            }

            // Display remaining filenames
            while(sub_temp != NULL)
            {
                printf("|       |                      |            | %-16s | %-8d |\n",
                       sub_temp->file_name,
                       sub_temp->word_count);

                sub_temp = sub_temp->sub_link;
            }

            printf("+-------+----------------------+------------+------------------+----------+\n");

            main_temp = main_temp->main_link;
        }
    }

    // Check whether the database contains any words
    if(found == 0)
    {
        printf("|                         DATABASE IS EMPTY                               |\n");
        printf("+---------------------------------------------------------------------------+\n");
    }

    printf(BOLD CYAN "\n============================= END OF DATABASE =============================\n" RESET);
}