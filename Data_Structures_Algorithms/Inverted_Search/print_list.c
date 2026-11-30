#include "header.h"
void print_list(FileNameNode *head)
{
    if(head == NULL)
    {
        printf("File list is empty.\n");
        return;
    }
    FileNameNode *temp=head;
    printf("\nFile inserted into the linked list:\n");
    while(temp!=NULL)
    {
        printf("%s",temp->filename);
        if(temp->link !=NULL)
        {
            printf(" -> ");
        }
        temp=temp->link;
    }
    printf(" -> NULL\n\n");
}