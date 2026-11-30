#include "header.h"
int create_database(Flist *head,hash_t HT_arr[])
{
Flist *temp= head;
FILE *fptr;
char word[MAX_WORD_SIZE];
int index;
while(temp!=NULL)
{
    int file_exists=0;
    for(int i=0;i<HASH_SIZE && !file_exists;i++)
    {
        main_node *mtemp=HT_arr[i].link;
        while(mtemp!=NULL && !file_exists)
        {
            sub_node *stemp=mtemp->sub_link;
            while(stemp!=NULL)
            {
                if(strcmp(stemp->filename, temp->filename)==0)
                {
                    file_exists=1;
                    break;
                }
                stemp=stemp->link;
            }
            mtemp=mtemp->link;
        }
    }
    if(file_exists)
    {
        temp=temp->link;
        continue;
    }
    fptr=fopen(temp->filename,"r");
   if(fptr==NULL)
   {
    printf("Error: Unable to open file %s\n",temp->filename);
    return FAILURE;
   }

   while(fscanf(fptr, "%99s", word) == 1)
   {
    if(isalpha((unsigned char)word[0]))
        index=tolower((unsigned char)word[0]) - 'a';
    else
        index=26;

    main_node *mtemp=HT_arr[index].link;

    while(mtemp != NULL && strcmp(mtemp->word,word)!=0)
           mtemp=mtemp->link;

    if(mtemp == NULL)
    {
        main_node *new_main=malloc(sizeof(main_node));
        sub_node *new_sub=malloc(sizeof(sub_node));

        if(new_main == NULL || new_sub == NULL)
        {
            free(new_main);
            free(new_sub);
            fclose(fptr);
            return FAILURE;
        }
        strcpy(new_main->word,word);
        new_main->f_count=1;
        new_main->sub_link=new_sub;
        new_main->link=NULL;

        strcpy(new_sub->filename,temp->filename);
        new_sub->w_count=1;
        new_sub->link=NULL;

        if(HT_arr[index].link == NULL)
            HT_arr[index].link=new_main;
        else
        {
            main_node *last=HT_arr[index].link;

            while(last->link != NULL)
                 last=last->link;

            last->link=new_main;
        }
    }
    else{
        sub_node *stemp=mtemp->sub_link;
        while(stemp !=NULL && strcmp(stemp->filename,temp->filename)!=0)
               stemp=stemp->link;

        if(stemp!=NULL)
        {
            stemp->w_count++;
        }
        else{
            sub_node *new_sub=malloc(sizeof(sub_node));

            if(new_sub == NULL)
            {
                fclose(fptr);
                return FAILURE;
            }

            strcpy(new_sub->filename,temp->filename);
            new_sub->w_count=1;
            new_sub->link=NULL;

            stemp=mtemp->sub_link;
            
            while(stemp->link != NULL)
                 stemp=stemp->link;

            stemp->link=new_sub;
            mtemp->f_count++;

        }
    }
}

  fclose(fptr);
  temp=temp->link;
}

    return SUCCESS;
}