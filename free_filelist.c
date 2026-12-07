#include "inverted_search.h"

// Free the filename linked list
void free_file_list(file_node_t **head)
{
    file_node_t *temp;
    file_node_t *next;

    // Check whether the head pointer is valid
    if(head == NULL)
    {
        return;
    }

    // Start from the first node
    temp = *head;

    // Free every filename node
    while(temp != NULL)
    {
        // Store the next node
        next = temp->link;

        // Free the current node
        free(temp);

        // Move to the next node
        temp = next;
    }

    // Reset the head pointer
    *head = NULL;
}