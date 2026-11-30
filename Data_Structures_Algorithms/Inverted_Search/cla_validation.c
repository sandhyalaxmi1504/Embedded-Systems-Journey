#include "header.h"

static int check_extension(const char *filename)
{
    const char *dot=strrchr(filename, '.');
    if(dot==NULL || strcmp(dot,".txt") !=0)
    {
        return FAILURE;
    }
    return SUCCESS;
}
static int is_duplicate(FileNameNode *head,const char *filename)
{
    while(head != NULL)
    {
        if(strcmp(head->filename, filename)==0)
        {
            return SUCCESS;
        }
        head=head->link;
    }
    return FAILURE;
}
int cla_validation(int argc, char *argv[], FileNameNode **head)
{
    int valid_count=0;
    if(argc<2)
    {
        printf("Error: Please provide at least one filename.\n");
        return FAILURE;
    }
    for(int i=1;i<argc;i++)
    {
        if(check_extension(argv[i])==FAILURE)
        {
            printf("Error: %s must have a .txt extension.\n",argv[i]);
            continue;
            
        }
        if(is_duplicate(*head,argv[i])==SUCCESS)
        {
            printf("Duplicate file ignored: %s\n",argv[i]);
            continue;
        }
        FILE *fp=fopen(argv[i],"r");
        if(fp==NULL)
        {
            printf("Error: Cannot open file %s.\n",argv[i]);
            continue;
        }
        int ch=fgetc(fp);
        if(ch==EOF)
        {
            if(ferror(fp))
            {
                printf("Error: Cannot read file %s.\n",argv[i]);
            }
            else
            {
                printf("Error: File %s is empty.\n",argv[i]);
            }
            fclose (fp);
            continue;
        }
        fclose (fp);
        if(insert_at_last(head, argv[i] )== FAILURE)
        {
            printf("Error: Memory allocation failed.\n");
            return FAILURE;
        }
        printf("Successful: Inserting file name: %s into file linked list\n",argv[i]);
        valid_count++;
    }
    if(valid_count == 0)
    {
        printf("Error: No valid input files.\n");
        return FAILURE;
    }
    return SUCCESS;
}