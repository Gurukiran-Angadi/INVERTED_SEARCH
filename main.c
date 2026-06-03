/*
Name : Gurukiran Angadi
Date : 24/04/2026
Project Name : Inverted Search

Description :
Inverted Search is a technique that creates an index mapping words to the files in which they appear.
It enables fast searching by directly retrieving file names and word counts without scanning entire files.

*/

#include "inverted.h"
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

int update_status = 0; // Track update operation status
int create_status = 0; // Track create operation status

int main(int argc,char* argv[])
{
    Node *head=NULL; // Head of file list

    if(argc>2) // Check if files are passed as arguments
    {
        int res;
        if((res=cla_validate(argc,argv,&head))==FAILURE) // Validate input files
        {
            printf("validation failed\n");
            return 1;
        }
        else if(res==P_SUCCESS) // Some files invalid
        {
            printf("Some files validation failed\n");
        }

        printf("file node-->"); 
        print_list(head); // Display file list
    }

    int choice;
    int size= 28;
    Hash_arr arr[size]; // Hash table array

    for(int i = 0; i < size; i++)
    {
        arr[i].index = i;   // Initialize index
        arr[i].link = NULL; // Initialize empty list
    }

    do
    {
        printf("1.Create database\n2.Display database\n3.search database\n4.Save database\n5.Update database\n6.Exit\n");
        scanf("%d",&choice);

        switch (choice)
        {
        case 1:
            if(create_database(arr,head)==SUCCESS) // Create inverted index
                printf("Database created successfully\n");
            else
                printf("Database creation failed\n");
            break;
        
        case 2:
            display_database(arr,size); // Display database
            break;

        case 3:
        {
            char word[100];
            printf("Enter the word:");
            scanf("%s",word);
            if(search_database(arr,word)==FAILURE) // Search word
                printf("Word not found\n");
            break;
        }

        case 4:
            if(save_database(arr)==FAILURE) // Save database to file
                printf("Saving database FAIILED\n");
            break;

        case 5:
            if(update_database(arr)==FAILURE) // Update database from file
                printf("Update database FAILED\n");
            break;

        case 6:
            exit(0); // Exit program

        default:
            printf("Invalid choice\n"); // Handle wrong input
            break;
        }

    } while (choice!=6); // Loop until exit

    return 0;
}