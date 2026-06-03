#include "inverted.h"

// Validate command line arguments and create file list
int cla_validate(int argc, char *argv[],Node **head)
{
    int insert_count=0; // Count of valid files inserted

    for(int i=1;i<argc;i++) // Traverse all command line arguments
    {
        FILE *fp;

        if(strstr(argv[i],".txt")==NULL) // Skip non-.txt files
            continue;

        fp=fopen(argv[i],"r"); // Try opening file
        if(fp==NULL) // Skip if file not found
            continue;

        int ch;
        if((ch=fgetc(fp))==EOF) // Skip empty files
        {
            fclose(fp);
            continue;
        }

        if(create_file_list(head,argv[i])==FAILURE) // Add file to list
        {
            printf("%s file inserting to list failed\n",argv[i]);
        }
        else
            insert_count++; // Increment valid file count

        fclose(fp); // Close file
    }

    if(insert_count==0) // No valid files
        return FAILURE;

    if(insert_count!=(argc-1)) // Some files invalid
        return P_SUCCESS;

    return SUCCESS; // All files valid
}