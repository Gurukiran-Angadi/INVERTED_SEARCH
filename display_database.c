#include "inverted.h"

// Display the inverted index database in tabular format
int display_database(Hash_arr *arr,int size)
{
    if(size==0 || arr==NULL) // Validate input
        return FAILURE;

    printf("--------------------------------------------------------------------------------\n");
    printf("%-10s %-15s %-10s %-20s %-10s\n","Index","Word","F_count","F_name","W_count");
    printf("--------------------------------------------------------------------------------\n");

    for(int i=0;i<size;i++) // Traverse hash table
    {
        if(arr[i].link==NULL) // Skip empty index
            continue;

        Main_node *temp=arr[i].link;
        while(temp) // Traverse main nodes (words)
        {
            printf("%-10d %-15s %-10d ",arr[i].index,temp->word,temp->f_count);

            Sub_node *temp2=temp->S_link;
            while(temp2) // Traverse sub nodes (file details)
            {
                printf("%-20s %-10d",temp2->f_name,temp2->w_count);
                temp2=temp2->link;

                if(temp2) // Format output for multiple files
                    printf("\n%-10s %-15s %-10s ","","","");
            }

            temp=temp->M_link; // Move to next word
            printf("\n");
        }
    }

    printf("--------------------------------------------------------------------------------\n");
    return SUCCESS; // Display successful
}