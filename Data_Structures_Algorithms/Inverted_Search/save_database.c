#include "header.h"
int save_database(hash_t HT_arr[],const char *filename)
{
    FILE *fptr=fopen(filename,"w");

    if(fptr == NULL)
    {
        printf("Error:Unable to create backup file.\n");
        return FAILURE;
    }
    for(int i=0;i<HASH_SIZE;i++)
    {
        main_node *mtemp=HT_arr[i].link;

        while(mtemp != NULL)
        {
            fprintf(fptr,"#%d;%s;%d;",i,mtemp->word,mtemp->f_count);
            sub_node *stemp=mtemp->sub_link;

            while(stemp!=NULL)
            {
                 fprintf(fptr,"%s;%d;",stemp->filename,stemp->w_count);
                 stemp=stemp->link;
            }
            fprintf(fptr,"#\n");
            mtemp=mtemp->link;
        }
    }
    fclose(fptr);
    printf("Database saved successfully in %s\n",filename);
    return SUCCESS;
}