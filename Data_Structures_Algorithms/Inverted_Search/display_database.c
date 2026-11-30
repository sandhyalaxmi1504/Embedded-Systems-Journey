#include "header.h"

void display_database(hash_t HT_arr[])
{
    printf("\nINDEX  WORD    FILE COUNT    FILE NAME      WORD COUNT\n");
    printf("-----------------------------------------------------\n");

    for(int i=0;i < HASH_SIZE;i++)
    {
        main_node *mtemp=HT_arr[i].link;
        while(mtemp != NULL)
        {
            printf("%-7d%-11s%-12d",i,mtemp->word,mtemp->f_count);
            sub_node *stemp=mtemp->sub_link;

            while(stemp!=NULL)
            {
                printf("%-16s%d\n",stemp->filename,stemp->w_count);
                stemp=stemp->link;
                if(stemp!=NULL)
                     printf("%-30s","");
            }
            mtemp=mtemp->link;
        }
    }
}