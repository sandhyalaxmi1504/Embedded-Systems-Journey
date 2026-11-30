#include "header.h"

int insert_at_last(FileNameNode **head, const char *filename)
{
    FileNameNode *new=malloc(sizeof(FileNameNode));
    if(new == NULL)
    {
        return FAILURE;
    }
    strcpy(new->filename, filename);

    new->link=NULL;
    if(*head == NULL)
    {
        *head=new;
        return SUCCESS;
    }
    FileNameNode *temp=*head;
    while(temp->link!=NULL)
    {
        temp=temp->link;
    }
    temp->link=new;
    return SUCCESS;

}