#include "inverted.h"

// Create file list by inserting filename at end of linked list
int create_file_list(Node **head,char *word)
{
    if(insert_last(head,word)==FAILURE) // Insert file into list
    {
        printf("INSERT operation failed\n"); // Print error if insertion fails
        return FAILURE;
    }
    return SUCCESS; // File added successfully
}