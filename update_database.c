#include "inverted.h"

// Update database by loading data from saved file
int update_database(Hash_arr *arr)
{
    if(create_status==1 || update_status==1) // Prevent re-update if already created/updated
    {
        printf("database is already created using create/update database, so update database failed.\n");
        return FAILURE;
    }

    char filename[100];
    printf("Enter the filename:");
    scanf("%99s",filename);

    if(strstr(filename,".txt")==NULL)   return FAILURE; // Validate file extension

    FILE *fp;
    fp=fopen(filename,"r"); // Open file in read mode
    if(fp==NULL)    return FAILURE;

    char word[1000];
    if(fscanf(fp,"%999s",word) != 1) // Read magic string
    {
        fclose(fp);
        return FAILURE;
    }

    if(strcmp(word,"**")!=0)    // Check magic string
    {
        fclose(fp);
        return FAILURE;
    }

    while(fscanf(fp,"%s",word)!=EOF) // Read each record
    {
        word[strcspn(word,"\n")]='\0'; // Remove newline
        int len = strlen(word);
        if(len > 0 && word[len - 1] == '#') // Remove ending '#'
            word[len - 1] = '\0';

        char *token=strtok(word+1,";"); // Skip starting '#' and tokenize
        if(token == NULL)
        {
            fclose(fp);
            return FAILURE;
        }

        int index=atoi(token); // Extract index

        token=strtok(NULL,";");
        if(token == NULL)
        {
            fclose(fp);
            return FAILURE;
        }
        char wordd[100];
        strcpy(wordd,token); // Extract word

        token=strtok(NULL,";");
        if(token == NULL)
        {
            fclose(fp);
            return FAILURE;
        }
        int f_count=atoi(token); // Extract file count

        Main_node *mnew=malloc(sizeof(Main_node)); // Create main node
        if(mnew == NULL)
        {
            fclose(fp);
            return FAILURE;
        }

        mnew->word = malloc(strlen(wordd) + 1); // Allocate word memory
        if(mnew->word == NULL)
        {
            free(mnew);
            fclose(fp);
            return FAILURE;
        }

        strcpy(mnew->word,wordd);
        mnew->f_count=f_count;
        mnew->len=strlen(wordd);
        mnew->S_link=NULL;
        mnew->M_link=NULL;

        Sub_node *prev=NULL;
        while((token=strtok(NULL,";")) != NULL) // Process sub nodes
        {
            if(strcmp(token,"#") == 0) // End of record
                break;

            char fname[100];
            strcpy(fname,token); // Extract filename

            token=strtok(NULL,";");
            if(token == NULL)
            {
                fclose(fp);
                return FAILURE;
            }
            int w_count=atoi(token); // Extract word count

            Sub_node *snew=malloc(sizeof(Sub_node)); // Create sub node
            if(snew == NULL)
            {
                fclose(fp);
                return FAILURE;
            }

            snew->f_name = malloc(strlen(fname) + 1); // Allocate filename
            if(snew->f_name == NULL)
            {
                free(snew);
                fclose(fp);
                return FAILURE;
            }

            strcpy(snew->f_name,fname);
            snew->w_count=w_count;
            snew->link=NULL;    

            if(mnew->S_link==NULL) // First sub node
                mnew->S_link=snew;
            else
                prev->link=snew; // Link subsequent nodes

            prev=snew;
        }

        mnew->M_link=arr[index].link; // Insert main node at beginning
        arr[index].link=mnew;
    }

    fclose(fp); // Close file
    update_status=1; // Mark update complete
    return SUCCESS;
}