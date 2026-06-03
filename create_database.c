#include "inverted.h"

// Check if a file is already indexed in the hash table
int is_file_already_indexed(Hash_arr *HT_arr, char *filename)
{
    for(int i = 0; i < 28; i++)   // Traverse all hash indices
    {
        Main_node *temp = HT_arr[i].link;
        while(temp)   // Traverse main nodes (words)
        {
            Sub_node *stemp = temp->S_link;
            while(stemp)   // Traverse sub nodes (files)
            {
                if(strcmp(stemp->f_name, filename) == 0) // File found
                    return SUCCESS;
                stemp = stemp->link;
            }
            temp = temp->M_link;
        }
    }
    return FAILURE;  // File not indexed
}

// Create inverted index database from file list
int create_database(Hash_arr *HT_arr,Node *head)
{
    if(head == NULL)   // No files provided
    {
        printf("No files are available from command line to create database\n");
        return FAILURE;
    }

    int is_new_file_added = 0;
    while(head)   // Traverse file list
    {
        if(is_file_already_indexed(HT_arr, head->f_name) == SUCCESS) // Skip indexed file
        {
            head = head->link;
            continue;
        }

        FILE *fptr;
        fptr=fopen(head->f_name,"r");  // Open file
        if(fptr==NULL)  return FAILURE;

        char word[100];
        while(fscanf(fptr,"%99s",word)==1)   // Read each word
        {
            int index;
            if(word[0]>='A' && word[0]<='Z') index=word[0]-'A';   // Uppercase hash
            else if(word[0]>='a' && word[0]<='z') index=word[0]-'a'; // Lowercase hash
            else if(isdigit(word[0])) index=26;  // Digit bucket
            else index=27;  // Special char bucket

            if(create_mainNode(HT_arr,index,word,head->f_name)==FAILURE) // Insert/update word
            {
                fclose(fptr);
                return FAILURE;
            }
        }
        fclose(fptr);   // Close file after processing
        is_new_file_added = 1;
        head=head->link;
    }

    if(is_new_file_added == 0)   // No new files added
    {
        printf("No new files found to add into database\n");
        return SUCCESS;
    }

    create_status=1;  // Mark database created
    return SUCCESS;
}

// Create or update main node and sub node
int create_mainNode(Hash_arr *HT_arr,int index,char *word,char *filename)
{
    if(HT_arr[index].link==NULL)   // No main node at index
    {
        Main_node *Mnew=malloc(sizeof(Main_node)); // Allocate main node
        if(Mnew==NULL)   return FAILURE;

        Mnew->f_count=1;
        Mnew->word=malloc(sizeof(char)*(strlen(word)+1)); // Allocate word
        if(Mnew->word==NULL)
        {
            free(Mnew);
            return FAILURE;
        }
        strcpy(Mnew->word,word);
        Mnew->len=strlen(word);
        Mnew->M_link=NULL;
        Mnew->S_link=NULL;

        Sub_node *Snew=malloc(sizeof(Sub_node)); // Create first sub node
        if(Snew==NULL)
        {
            free(Mnew->word);
            free(Mnew);
            return FAILURE;
        }
        Snew->f_name=malloc(sizeof(char)*(strlen(filename)+1)); // Allocate filename
        if(Snew->f_name==NULL)
        {
            free(Snew);
            free(Mnew->word);
            free(Mnew);
            return FAILURE;
        }
        strcpy(Snew->f_name,filename);
        Snew->link=NULL;
        Snew->w_count=1;

        Mnew->S_link=Snew;  // Link sub node to main node
        HT_arr[index].link=Mnew; // Attach to hash table
        return SUCCESS;
    }

    Main_node *temp = HT_arr[index].link;
    Main_node *prev=NULL;

    while(temp)   // Traverse main nodes
    {
        if(strcmp(temp->word,word)==0)   // Word already exists
        {
            Sub_node *stemp=temp->S_link;
            while(stemp)   // Traverse sub nodes
            {
                if(strcmp(stemp->f_name,filename)==0) // File exists
                {
                    stemp->w_count++;  // Increment word count
                    return SUCCESS;
                }
                stemp=stemp->link;
            }

            Sub_node *Snew=malloc(sizeof(Sub_node)); // Add new file entry
            if(Snew==NULL)  return FAILURE;

            Snew->f_name=malloc(sizeof(char)*(strlen(filename)+1));
            if(Snew->f_name==NULL)
            {
                free(Snew);
                return FAILURE;
            }
            strcpy(Snew->f_name,filename);
            Snew->w_count=1;
            Snew->link=temp->S_link;

            temp->S_link=Snew; // Insert at beginning
            temp->f_count++;   // Increment file count

            return SUCCESS;
        }
        prev=temp;
        temp=temp->M_link;
    }

    Main_node *Mnew=malloc(sizeof(Main_node)); // Create new main node
    if(Mnew==NULL)  return FAILURE;

    Mnew->word=malloc(sizeof(char)*(strlen(word)+1));
    if(Mnew->word==NULL)
    {
        free(Mnew);
        return FAILURE;
    }
    strcpy(Mnew->word,word);
    Mnew->f_count=1;
    Mnew->len=strlen(word);
    Mnew->M_link=NULL;

    Sub_node *snew=malloc(sizeof(Sub_node)); // Create sub node
    if(snew==NULL)
    {
        free(Mnew->word);
        free(Mnew);
        return FAILURE;
    }
    snew->f_name=malloc(sizeof(char)*(strlen(filename)+1));
    if(snew->f_name==NULL)
    {
        free(snew);
        free(Mnew->word);
        free(Mnew);
        return FAILURE;
    }
    strcpy(snew->f_name,filename);
    snew->w_count=1;
    snew->link=NULL;

    Mnew->S_link=snew;   // Link sub node
    prev->M_link=Mnew;   // Append to main list
    return SUCCESS;
}