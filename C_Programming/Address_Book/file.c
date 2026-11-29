#include<stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook * addressBook)
{
  int i;
  FILE *fptr = fopen("contact.txt","w");
  if(fptr == NULL)
  {
    printf("Unable to open file\n");
    return;
  }
  fprintf(fptr,"%d\n",addressBook -> contactCount);
  for(i=0;i<addressBook ->contactCount;i++)
  {
     fprintf(fptr,"%s,%s,%s\n",addressBook->contacts[i].name,addressBook ->contacts[i].phone, addressBook ->contacts[i].email);
  }
  fclose(fptr);
  printf("Contact saved successfully\n");
}

void loadContactsFromFile(AddressBook * addressBook)
{
   int i;
   FILE *fptr = fopen("contact.txt","r");
   if(fptr == NULL)
   {
    addressBook ->contactCount = 0;
    return;
   }
   fscanf(fptr,"%d\n",&addressBook -> contactCount);
   for(i=0;i<addressBook ->contactCount;i++)
   {
    fscanf(fptr,"%[^,],%[^,],%[^\n]\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
   }
   fclose(fptr);
  
   
}