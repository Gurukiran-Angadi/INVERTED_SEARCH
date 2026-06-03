#include "inverted.h"

// Search for a word in the inverted index database
int search_database(Hash_arr *arr,char *word)
{
    int index;

    if(word[0]>='A' && word[0]<='Z') // Hash index for uppercase
        index=word[0]-'A';
    else if(word[0]>='a' && word[0]<='z') // Hash index for lowercase
        index=word[0]-'a';
    else if(isdigit(word[0])) // Hash index for digits
        index=26;
    else 
        index=27; // Hash index for special characters

    Main_node *temp=arr[index].link;
    while(temp) // Traverse main nodes
    {
        if(strcmp(temp->word,word)==0) // Word found
        {
            printf("-------------------------------------------------------------\n");
            printf("WORD FOUND:\n");
            printf("file count=%d\n",temp->f_count); // Print file count

            Sub_node *stemp=temp->S_link;
            while(stemp) // Traverse sub nodes
            {
                printf("File name: %s ,Word count=%d\n",stemp->f_name,stemp->w_count); // Print file details
                stemp=stemp->link;
            }

            printf("-------------------------------------------------------------\n");
            return SUCCESS;
        }
        temp=temp->M_link; // Move to next word
    }
    
    return FAILURE; // Word not found
}