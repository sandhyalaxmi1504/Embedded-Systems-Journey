#include "header.h"

int search_database(hash_t HT_arr[], const char *word)
{
    int index;
    if(isalpha((unsigned char)word[0]))
        index=tolower((unsigned char)word[0]) - 'a';
    else
        index=26;
        
    main_node *mtemp=HT_arr[index].link;

    while(mtemp!=NULL)
    {
        if(strcmp(mtemp->word,word) == 0)
        {
            printf("\nWord %s is present in %d files.\n",mtemp->word,mtemp->f_count);
        
            sub_node *stemp=mtemp->sub_link;
            while(stemp != NULL)
            {
                printf("%s -> %d times\n",stemp->filename,stemp->w_count);
                stemp=stemp->link;
            }
            return SUCCESS;
        }
        mtemp=mtemp->link;
    }
    printf("\nWord '%s' not found in database.\n",word);
    return FAILURE;
}