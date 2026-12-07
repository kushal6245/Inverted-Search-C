#include "inverted_search.h"
#include "colors.h"

// Display all input filenames
void display_file_list(file_node_t *head)
{
    file_node_t *temp = head;
    int count = 1;

    // Check whether the list is empty
    if(head == NULL)
    {
        printf(RED "\nNo input files available!\n" RESET);
        return;
    }

    printf(BOLD CYAN "\n========== INPUT FILES ==========\n" RESET);

    // Traverse the filename linked list
    while(temp != NULL)
    {
        printf("%d. %s\n", count, temp->file_name);

        count++;
        temp = temp->link;
    }

    printf(BOLD CYAN "=================================\n" RESET);
}