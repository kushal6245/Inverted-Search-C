#include "inverted_search.h"

// Insert filename into the linked list
int insert_file_list(char *file_name, file_node_t **head)
{
    file_node_t *new_node;
    file_node_t *temp;

    // Validate the inputs
    if(file_name == NULL || head == NULL || file_name[0] == '\0')
    {
        return FAILURE;
    }

    // Check filename length
    if(strlen(file_name) >= FILE_NAME_SIZE)
    {
        return FAILURE;
    }

    // Check whether the filename already exists
    if(search_file_list(file_name, *head) == SUCCESS)
    {
        return FAILURE;
    }

    // Allocate memory for the new node
    new_node = malloc(sizeof(file_node_t));

    if(new_node == NULL)
    {
        return FAILURE;
    }

    // Store the filename
    strcpy(new_node->file_name, file_name);
    new_node->link = NULL;

    // If the list is empty, make this the first node
    if(*head == NULL)
    {
        *head = new_node;
        return SUCCESS;
    }

    // Move to the last node
    temp = *head;

    while(temp->link != NULL)
    {
        temp = temp->link;
    }

    // Insert the new node at the end
    temp->link = new_node;

    return SUCCESS;
}

// Search for a filename in the linked list
int search_file_list(char *file_name, file_node_t *head)
{
    file_node_t *temp = head;

    // Validate the filename
    if(file_name == NULL || file_name[0] == '\0')
    {
        return FAILURE;
    }

    // Traverse the filename linked list
    while(temp != NULL)
    {
        if(strcmp(temp->file_name, file_name) == 0)
        {
            return SUCCESS;
        }

        temp = temp->link;
    }

    return DATA_NOT_FOUND;
}