#include "inverted_search.h"
#include "colors.h"

// Check whether the database contains any words
static int is_database_empty(hash_t *hash_table)
{
    for(int i = 0; i < SIZE; i++)
    {
        if(hash_table[i].link != NULL)
            return FAILURE;
    }

    return SUCCESS;
}

// Display the main menu
static void display_menu(void)
{
    printf(CYAN "\n============================================\n" RESET);
    printf(BOLD "             INVERTED SEARCH\n" RESET);
    printf(CYAN "============================================\n" RESET);

    printf("\n");
    printf("  1. Create Database\n");
    printf("  2. Display Database\n");
    printf("  3. Search Database\n");
    printf("  4. Save Database\n");
    printf("  5. Update Database\n");
    printf("  6. Load Database\n");
    printf("  7. Display Input Files\n");
    printf("  8. Exit\n");

    printf(CYAN "============================================\n" RESET);
    printf("Enter your choice: ");
}

// Main function
int main(int argc, char *argv[])
{
    hash_t hash_table[SIZE];

    file_node_t *file_head = NULL;

    int choice;
    int status;
    char file_name[FILE_NAME_SIZE];
    char database_file[FILE_NAME_SIZE];

    // Initialize the hash table
    create_hash_table(hash_table);

    // Check whether input filenames are provided
    if(argc < 2)
    {
        printf(RED "\nNo input files provided!\n" RESET);
        printf("Usage: %s file1.txt file2.txt ...\n", argv[0]);
        return FAILURE;
    }

    // Insert input filenames into the file list
    for(int i = 1; i < argc; i++)
    {
        status = insert_file_list(argv[i], &file_head);

        if(status != SUCCESS)
        {
            printf(RED "\nUnable to add file: %s\n" RESET, argv[i]);

            free_file_list(&file_head);
            return FAILURE;
        }
    }

    printf(GREEN "\nInput files loaded successfully!\n" RESET);

    // Continue displaying menu until user exits
    while(1)
    {
        display_menu();

        if(scanf("%d", &choice) != 1)
        {
            printf(RED "\nInvalid input!\n" RESET);

            int ch;
            while((ch = getchar()) != '\n' && ch != EOF);

            continue;
        }

        switch(choice)
        {
            case 1:
                // Create database using input files
                if(is_database_empty(hash_table) != SUCCESS)
                {
                    printf(YELLOW "\nDatabase already exists!\n" RESET);
                    break;
                }

                status = create_database(hash_table, file_head);

                if(status == SUCCESS)
                    printf(GREEN "\nDatabase created successfully!\n" RESET);
                else
                    printf(RED "\nDatabase creation failed!\n" RESET);

                break;

            case 2:
                // Display the complete database
                if(is_database_empty(hash_table) == SUCCESS)
                {
                    printf(YELLOW "\nDatabase is empty!\n" RESET);
                    break;
                }

                display_database(hash_table);
                break;

            case 3:
                // Search for a word
                if(is_database_empty(hash_table) == SUCCESS)
                {
                    printf(YELLOW "\nDatabase is empty!\n" RESET);
                    break;
                }

                search_database(hash_table);
                break;

            case 4:
                // Save database into a file
                printf("Enter database filename: ");

                if(scanf("%49s", database_file) != 1)
                {
                    printf(RED "\nInvalid filename!\n" RESET);
                    break;
                }

                save_database(hash_table, database_file);
                break;

            case 5:
                // Add a new file to the existing database
                printf("Enter new input filename: ");

                if(scanf("%49s", file_name) != 1)
                {
                    printf(RED "\nInvalid filename!\n" RESET);
                    break;
                }

                if(search_file_list(file_name, file_head) == SUCCESS)
                {
                    printf(YELLOW "\nFile is already in the input list!\n" RESET);
                    break;
                }

                status = update_database(hash_table, file_name);

                if(status == SUCCESS)
                {
                    if(insert_file_list(file_name, &file_head) == SUCCESS)
                        printf(GREEN "\nDatabase updated successfully!\n" RESET);
                    else
                        printf(YELLOW "\nDatabase updated, but input list could not be updated!\n" RESET);
                }
                else
                {
                    printf(RED "\nDatabase update failed!\n" RESET);
                }

                break;

            case 6:
                // Load database from a saved file
                if(is_database_empty(hash_table) != SUCCESS)
                {
                    printf(YELLOW "\nDatabase already contains data!\n" RESET);
                    break;
                }

                printf("Enter database filename: ");

                if(scanf("%49s", database_file) != 1)
                {
                    printf(RED "\nInvalid filename!\n" RESET);
                    break;
                }

                load_database(hash_table, database_file);
                break;

            case 7:
                // Display all input filenames
                display_file_list(file_head);
                break;

            case 8:
                // Release allocated memory and exit
                free_database(hash_table);
                free_file_list(&file_head);

                printf(GREEN "\nExiting Inverted Search...\n" RESET);
                return SUCCESS;

            default:
                printf(RED "\nInvalid choice! Try again.\n" RESET);
        }
    }

    return SUCCESS;
}