#include "header.h"

int update_database(Flist *head, hash_t HT_arr[], const char *filename)
{
    (void)head;
    FILE *fptr=fopen(filename,"r");
    char line[4096];
    if(fptr==NULL)
    {
        printf("Error: Unable to open backup file %s\n",filename);
        return FAILURE;
    }
    while(fgets(line,sizeof(line),fptr)!=NULL)
    {
        char *token=strtok(line, "#;\n");

        if(token == NULL)
            continue;

        int index=atoi(token);

        token=strtok(NULL,"#;\n");
        if(token == NULL || index < 0 || index >= HASH_SIZE)
             goto invalid_record;

        main_node *new_main=malloc(sizeof(main_node));
        if(new_main == NULL)
            goto memory_error;

        strcpy(new_main->word, token);

        token=strtok(NULL,"#;\n");
        if(token==NULL)
        {
            free(new_main);
            goto invalid_record;
        }
        new_main->f_count=atoi(token);
        new_main->sub_link=NULL;
        new_main->link=NULL;

        sub_node **sub_tail = &new_main->sub_link;

        for(int i=0;i<new_main->f_count;i++)
        {
            token=strtok(NULL,"#;\n");
            if(token==NULL)
            {
                free(new_main);
                goto invalid_record;
            }
            sub_node *new_sub=malloc(sizeof(sub_node));
            if(new_sub == NULL)
            {
                free(new_main);
                goto memory_error;
            }
            strcpy(new_sub->filename,token);

            token=strtok(NULL,"#;\n");
            if(token==NULL)
            {
                free(new_sub);
                free(new_main);
                goto invalid_record;
            }
            new_sub->w_count=atoi(token);
            new_sub->link=NULL;

            *sub_tail=new_sub;
            sub_tail= &new_sub->link;
        }
        main_node **main_tail = &HT_arr[index].link;

        while(*main_tail !=NULL)
             main_tail=&(*main_tail)->link;

        *main_tail=new_main;
    }
    fclose(fptr);
    return SUCCESS;

    invalid_record:
         printf("Error: Invalid record in backup file.\n");
         fclose(fptr);
         return FAILURE;

    memory_error:
          printf("Error: Memory allocation failed.\n");
          fclose(fptr);
          return FAILURE;
          
    
}