#include "inverted.h"

// Save inverted index database into a file
int save_database(Hash_arr *arr)
{
    char filename[100];
    printf("Enter the filename:");
    scanf("%s",filename);

    if(strstr(filename,".txt")==NULL) // Ensure file has .txt extension
        return FAILURE;

    FILE *fp;
    fp=fopen(filename,"w"); // Open file in write mode
    if(fp==NULL)    return FAILURE;

    fprintf(fp,"**\n"); // Write magic string at beginning

    for(int i=0;i<28;i++) // Traverse hash table
    {
        if(arr[i].link!=NULL) // Skip empty index
        {
            Main_node *temp=arr[i].link;
            while(temp) // Traverse main nodes
            {
                fprintf(fp,"#"); // Start of record
                fprintf(fp,"%d",arr[i].index); // Write index
                fprintf(fp,";");
                fprintf(fp,"%s",temp->word); // Write word
                fprintf(fp,";");
                fprintf(fp,"%d",temp->f_count); // Write file count
                fprintf(fp,";");

                Sub_node *stemp=temp->S_link;
                while(stemp) // Traverse sub nodes
                {
                    fprintf(fp,"%s",stemp->f_name); // Write filename
                    fprintf(fp,";");
                    fprintf(fp,"%d",stemp->w_count); // Write word count
                    fprintf(fp,";");
                    stemp=stemp->link;
                }   

                fprintf(fp,"#\n"); // End of record
                temp=temp->M_link; // Move to next word
            }
        }
    }

    fclose(fp); // Close file
    return SUCCESS; // Save successful
}