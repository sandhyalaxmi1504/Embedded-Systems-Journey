#include<stdio.h>
#include<string.h>
#include"error_handling.h"

void display_error(const char *message)
{
    fprintf(stderr,"Error:%s\n",message);
}
int check_id3_tag_presence(const char *filename)
{
    FILE *fp=fopen(filename,"rb");
    if(fp==NULL)
    {
        return 0;
    }
    char header[4];
    if(fread(header,1,3,fp) != 3)
    {
        fclose(fp);
        return 0;
    }
    
     header[3]='\0';
    fclose(fp);
    if(strncmp(header,"ID3",3)==0)
       return 1;

    return 0;
}