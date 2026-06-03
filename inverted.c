#include "inverted.h"

// Insert a new file name at the end of linked list
int insert_last(Node **head,char *word)
{
    Node *new=malloc(sizeof(Node)); // Allocate new node
    if(new==NULL)
        return FAILURE;

    int len=strlen(word);
    new->f_name=malloc(sizeof(char)*(len+1)); // Allocate memory for filename
    if(new->f_name==NULL)
    {
        free(new); // Free node if allocation fails
        return FAILURE;
    }

    strcpy(new->f_name,word); // Copy filename
    new->link=NULL;

    if(*head==NULL) // If list is empty
    {
        *head=new;
        return SUCCESS;
    }

    Node *temp=*head;
    while(temp->link) // Traverse to last node
    {
        temp=temp->link;
    }

    temp->link=new; // Attach new node at end

    return SUCCESS;
}

// Print all file names in linked list
int print_list(Node *head)
{
    if(head==NULL) // Check if list is empty
        return FAILURE;

    while(head) // Traverse list
    {
        printf("%s ",head->f_name); // Print filename
        head=head->link;
    }

    printf("\n");
    return SUCCESS; // Print successful
}