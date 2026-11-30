#include "header.h"

int main(int argc, char *argv[])
{
    FileNameNode *head=NULL;
    if(cla_validation(argc, argv, &head) == FAILURE)
    {
        return FAILURE;
    }
    hash_t HT_arr[HASH_SIZE];
    for(int i=0;i<HASH_SIZE;i++)
    {
        HT_arr[i].index=i;
        HT_arr[i].link=NULL;
    }
    int choice;
    int create_done=0;
    int update_done=0;

    while(1)
    {
        printf("\n1. Create database\n");
        printf("2.Display database\n");
        printf("3.Update database\n");
        printf("4.Search database\n");
        printf("5. Save database\n");
        printf("6.Exit\n");
        printf("Enter your choice: ");

        if(scanf("%d",&choice) != 1)
        {
            printf("Invalid input\n");
            break;
        }
        switch(choice)
        {
            case 1:
                  if(create_done)
                  {
                    printf("Create database is not allowed now\n");
                  }
                  else if(create_database(head,HT_arr) == SUCCESS)
                  {
                    create_done=1;
                  }
                  break;

            case 2:
                  display_database(HT_arr);
                  break;

            case 3:
                  if(update_done || create_done)
                  {
                    printf("Update database is not allowed now\n");
                  }
                  else if(update_database(head,HT_arr,"backup.txt") == SUCCESS)
                  {
                    update_done=1;
                  }
                  break;
            case 4:
            {
                  char word[MAX_WORD_SIZE];

                  printf("Enter the word to search: ");
                  scanf("%99s",word);
                  search_database(HT_arr,word);
                  break;
            }
            case 5:
            {
                char filename[MAX_FILE_NAME];
                printf("Enter the backup filename: ");
                scanf("%255s",filename);
                save_database(HT_arr,filename);
                break;

            }
            case 6:
                 goto exit;

            default:
                 printf("Invalid choice\n");

        }
        char confirm;
        printf("Do you want to continue? Enter Y/y to continue: ");
        scanf(" %c",&confirm);
        if(confirm != 'Y' && confirm !='y')
        {
            break;
        }
    }
    exit:
        while(head!=NULL)
        {
            FileNameNode *temp = head;
            head=head->link;
            free(temp);
        }
    return SUCCESS;
}