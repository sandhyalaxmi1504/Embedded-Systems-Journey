#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include"id3_writer.h"
#include"id3_reader.h"
#include"id3_utils.h"
#include"error_handling.h"

static void write_frame(FILE *fp,const char *frame_id,const char *text)
{
    unsigned char size[4];
    int len=strlen(text)+1;
    size[0]=(len>>24)&0xFF;
    size[1]=(len>>16)&0xFF;
    size[2]=(len>>8)&0xFF;
    size[3]=len &0xFF;

    fwrite(frame_id,1,4,fp);
    fwrite(size,1,4,fp);

    fputc(0,fp);
    fputc(0,fp);

    fputc(0,fp);

    fwrite(text,1,strlen(text),fp);

}  
int write_id3_tags(const char *filename,const TagData *data)
{
    FILE *src;
    FILE *dest;

    src=fopen(filename,"rb");
    if(src==NULL)
    {
        display_error("Unable to open MP3 file");
        return 1;
    }
    dest=fopen("duplicate.mp3","wb");
    if(dest==NULL)
    {
        fclose(src);
        printf("Unable to create duplicate file");
        return 1;
    }
    char header[10];
    fread(header,1,10,src);
    fwrite(header,1,10,dest);

    while(1)
    {
    char frame_id[5];
    unsigned char size_buffer[4];
    char flags[2];


    if(fread(frame_id,1,4,src)!=4)
    break;
    frame_id[4]='\0';

    if(frame_id[0]=='\0')
    break;
    fread(size_buffer,1,4,src);
    int frame_size=(size_buffer[0]<<24)|(size_buffer[1]<<16)|(size_buffer[2]<<8)|size_buffer[3];
  
        fread(flags,1,2,src);
    const char *new_text=NULL;

    if(strcmp(frame_id,"TIT2")==0)
    new_text=data->title;

   else if(strcmp(frame_id,"TPE1")==0)
    new_text=data->artist;

   else if(strcmp(frame_id,"TALB")==0)
    new_text=data->album;

   else if(strcmp(frame_id,"TYER")==0)
    new_text=data->year;

   else if(strcmp(frame_id,"COMM")==0)
    new_text=data->comment;

   else if(strcmp(frame_id,"TCON")==0)
    new_text=data->genre;

    if(new_text != NULL)
    {
    fwrite(frame_id,1,4,dest);
    int new_size=strlen(new_text)+1;
    unsigned char new_size_buffer[4];

    new_size_buffer[0] = (new_size >> 24) & 0xFF;
    new_size_buffer[1] = (new_size >> 16) & 0xFF;
    new_size_buffer[2] = (new_size >> 8) & 0xFF;
    new_size_buffer[3] = new_size & 0xFF;

    fwrite(new_size_buffer,1,4,dest);
    fwrite(flags,1,2,dest);

    unsigned char encoding;
    fread(&encoding,1,1,src);
    fwrite(&encoding,1,1,dest);

    fwrite(new_text,1,strlen(new_text),dest);
    fseek(src,frame_size-1,SEEK_CUR);
    }
    else
    {
    fwrite(frame_id, 1, 4, dest);
    fwrite(size_buffer, 1, 4, dest);
    fwrite(flags, 1, 2, dest);

    char *buffer=(char *)malloc(frame_size);
    fread(buffer,1,frame_size,src);
    fwrite(buffer,1,frame_size,dest);

    free(buffer);
}
}
char ch;

while(fread(&ch,1,1,src)==1)
fwrite(&ch,1,1,dest);

fclose(src);
fclose(dest);

remove(filename);
rename("duplicate.mp3",filename);
return 0;
}
int edit_tag(const char *filename,const char *tag,const char *value)
{
    TagData *data=read_id3_tags(filename);
    if(data == NULL)
    {
        return 1;
    }
   
    switch(tag[1])
    {
        case 't':
                free(data->title);
                data->title=malloc(strlen(value)+1);
                strcpy(data->title,value);
                break;
        case 'a':
                free(data->artist);
                data->artist=malloc(strlen(value)+1);
                strcpy(data->artist,value);
                break;
        case 'A':
                free(data->album);
                data->album=malloc(strlen(value)+1);
                strcpy(data->album,value);
                break;
        case 'y':

                 if (strlen(value) != 4)
               {
                   printf("Invalid year. Enter a 4-digit year.\n");
                   free_tag_data(data);
                   return 1;
                }

                for (int i = 0; i < 4; i++)
               {
                if (value[i] < '0' || value[i] > '9')
               {
                   printf("Invalid year. Enter only digits.\n");
                   free_tag_data(data);
                    return 1;
                }
                }

                    free(data->year);

                    data->year = (char *)malloc(strlen(value) + 1);
                    strcpy(data->year, value);

                    break;

        case 'c':
                free(data->comment);
                data->comment=malloc(strlen(value)+1);
                strcpy(data->comment,value);
                break;
        case 'g':
                free(data->genre);
                data->genre=malloc(strlen(value)+1);
                strcpy(data->genre,value);
                break;
        default:
              free_tag_data(data);
              return 1;

    }
    int status= write_id3_tags(filename,data);
    free_tag_data(data);
    return status;
}
    