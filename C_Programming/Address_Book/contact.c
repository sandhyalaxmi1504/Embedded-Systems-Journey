#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#include "contact.h"
#include "file.h"

void initialize(AddressBook *addressBook)
{
    loadContactsFromFile(addressBook);
}
void createContact(AddressBook *addressBook)
{
    int i;
    int index= addressBook -> contactCount;

    //name
    printf("Enter the name:");
    scanf(" %[^\n]",addressBook -> contacts[index].name);
    for(i=0;addressBook -> contacts[index].name[i]!='\0';i++)
    {
        char ch=addressBook -> contacts[index].name[i];
        if(!(isalpha(ch)|| ch == ' '|| ch == '.'))
        {
            printf("Invalid name\n");
            return;
        }
    }
   //phone
    printf("Enter the phone number:");
    scanf("%s", addressBook -> contacts[index].phone);
    
       if(strlen(addressBook -> contacts[index].phone) != 10)
       {
        printf("Invalid phone number\n");
        return;
       }

       for(i=0;i<10;i++)
       {
       if(!isdigit(addressBook -> contacts[index].phone[i]))
       {
        printf("Invalid phone number\n");
        return;
       }
    
    }
    //email
    printf("Enter the email:");
    scanf("%s", addressBook -> contacts[index].email);
    if(strchr(addressBook -> contacts[index].email,'@' )== NULL || strstr(addressBook -> contacts[index].email, "gmail.com") == NULL) 
    {
        printf("Invalid email\n");
        return;
    }

    addressBook -> contactCount++;
    printf("Contact created successfully\n");
   
}


void listContacts(AddressBook *addressBook)
{
    int i;
    printf("Contact count in list = %d\n", addressBook->contactCount);
    if(addressBook -> contactCount == 0)
    {
        printf("No contact found");
        return;

    }
    printf("\n-------Contact list-------\n");
    for(i=0;i< addressBook -> contactCount;i++)
    {
        printf("\n Contact %d\n",i+1);
        printf("Name : %s\n",addressBook -> contacts[i].name);
        printf("Phone : %s\n",addressBook -> contacts[i].phone);
        printf("Email: %s\n",addressBook -> contacts[i].email);

    }
}

void searchContact(AddressBook *addressBook)
{
    int choice,i,found=0;
    char search[50];

    printf("\n Search Contact\n");
    printf("1.Name\n");
    printf("2.Phone\n");
    printf("3.Email\n");
    printf("Enter your choice:");
    scanf("%d",&choice);

    switch(choice)
    {
        case 1:
             printf("Enter the name:");
             scanf(" %[^\n]",search);
        
             for(i=0;i<addressBook -> contactCount;i++)
             {
                if(strstr(addressBook -> contacts[i].name, search) != NULL)
                {
                    printf("\nName : %s\n",addressBook -> contacts[i].name);
                    printf("Phone:%s\n",addressBook -> contacts[i].phone);
                    printf("Email:%s\n",addressBook -> contacts[i].email);
                    found=1;
                }
             }
             break;

        case 2:
             printf("Enter the phone number:");
             scanf("%s",search);

             for(i=0;i<addressBook -> contactCount;i++)
             {
                if(strcmp(addressBook -> contacts[i].phone, search)==0)
                {
                    printf("\nName:%s\n",addressBook -> contacts[i].name);
                    printf("Phone:%s\n",addressBook -> contacts[i].phone);
                    printf("Email :%s\n",addressBook -> contacts[i].email);
                    found=1;
                    break;
                }
             }
             break;

        case 3:
             printf("Enter the Email:");
             scanf("%s",search);

             for(i=0;i< addressBook->contactCount;i++)
             {
                if(strcmp(addressBook -> contacts[i].email,search) == 0)
                {
                    printf("\nName:%s\n",addressBook -> contacts[i].name);
                    printf("Phone:%s\n",addressBook -> contacts[i].phone);
                    printf("Email :%s\n",addressBook -> contacts[i].email);
                    found=1;
                    break;
                }
             }
             break;

        default:
              printf("Invalid choice\n");
              return;
    }
    if(found == 0)
    {
        printf("Contact not found\n");
    }
}

void editContact(AddressBook *addressBook)
{
    int i,choice,found=0;
    char newdata[50];
    printf("\nEdit contact\n");
    printf("1.Name\n");
    printf("2.Phone\n");
    printf("3.Email\n");
    printf("Enter your choice\n");
    scanf("%d",&choice);

    switch(choice)
    {
        case 1:
              printf("Enter the name:");
              scanf(" %[^\n]",newdata);

              for(i=0;i < addressBook -> contactCount;i++)
              {
               if (strcmp(addressBook ->contacts[i].name,newdata)==0)
               {
                printf("Enter the new name:");
                scanf(" %[^\n]",newdata);
                strcpy(addressBook -> contacts[i].name,newdata);
                found=1;
                break;
               }
            }
             break;

        case 2:
              printf("Enter the phone number:");
              scanf("%s",newdata);
              for(i=0;i < addressBook ->contactCount;i++)
              {
                if(strcmp(addressBook -> contacts[i].phone, newdata)==0)
                {
                    printf("Enter the new phone number:");
                    scanf("%s",newdata);
                    strcpy(addressBook -> contacts[i].phone,newdata);
                    found=1;
                    break;
                }
              }
              break;
      
        case 3: 
              printf("Enter the email:");
              scanf("%s",newdata);
              for(i=0;i < addressBook -> contactCount;i++)
              {
                if(strcmp(addressBook->contacts[i].email, newdata)==0)
                {
                    printf("Enter the new email:");
                    scanf("%s",newdata);
                    strcpy(addressBook -> contacts[i].email,newdata);
                    found=1;
                    break;
                }
              }
            break;

    }
    if(found ==0)
    {
        printf("Contact not found\n");
    }
    else{
        printf("Contact edited successfully\n");
    }
}

void deleteContact(AddressBook *addressBook)
{
    int i,j,found=0;
    char phone[20];
    char ch;

    printf("Enter the phone number to delete:");
    scanf("%s",phone);
    for(i=0;i < addressBook -> contactCount;i++)
    {
       if(strcmp(addressBook -> contacts[i].phone, phone)==0)
       {
        found=1;
        printf("\nContact found\n");
        printf("Name:%s\n",addressBook -> contacts[i].name);
        printf("Phone:%s\n",addressBook -> contacts[i].phone);
        printf("Email:%s\n",addressBook -> contacts[i].email);

        printf("Are you sure you want to delete this contact? (Y/N): ");
        scanf(" %c",&ch);
       

        if(ch =='Y' || ch =='y')
        {
            for(j=i; j < addressBook -> contactCount -1;j++)
            {
                addressBook -> contacts[j] = addressBook -> contacts[j + 1];
            }
            addressBook -> contactCount --;
            printf("Contact count after delete = %d\n", addressBook->contactCount);

            printf("Contact deleted successfully\n");
        }
        else
        {
            printf("Deletion cancelled\n");
        }
        break;                                              
       }
    }
    if(found == 0)
    {
        printf("Contact not found\n");
    }
}