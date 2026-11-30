#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include"id3_reader.h"
#include"error_handling.h"

 
char *read_frame(FILE *fp,const char *expected_frame)
{
    char frame_id[5];
    unsigned char size_buffer[4];
    int frame_size;
    unsigned char encoding;
    char *content;

    while(1)
    {
    if(fread(frame_id,1,4,fp)!=4)
    return NULL;

    frame_id[4]='\0';

     if(fread(size_buffer,1,4,fp)!=4)
    return NULL;

    frame_size = (size_buffer[0] << 24) |(size_buffer[1] << 16) |(size_buffer[2] << 8) |size_buffer[3];
    fseek(fp,2,SEEK_CUR);
    
    if(strcmp(frame_id,expected_frame)==0)
    {
   
    if(fread(&encoding,1,1,fp)!=1)
    return NULL;

    content=(char *)malloc(frame_size);

    if(content == NULL)
    return NULL;

   if(fread(content,1,frame_size - 1,fp)!= frame_size -1)
   {
    free(content);
    return NULL;
   }

    content[frame_size - 1]='\0';

    return content;
}
else
{
    fseek(fp,frame_size,SEEK_CUR);
}
}
}
TagData* read_id3_tags(const char *filename) //implementation for reading id3 tags
{ 
    
    FILE *fp=fopen(filename,"rb");
    if(fp==NULL)
    {
       display_error("Unable to open MP3 file");
       return NULL;
    }
    char header[10];
    if(fread(header,1,10,fp)!=10)
    {
        display_error("Failed to read ID3 header");
        fclose(fp);
        return NULL;
    }
    if(strncmp(header,"ID3",3) != 0)
    {
        display_error("ID3 tag not found");
        fclose(fp);
        return NULL;
    }
    TagData *data = create_tag_data();
    if(data == NULL)
    {
        display_error("Memory allocation failed");
        fclose(fp);
        return NULL;
    }
    data -> version=(char *)malloc(10);
    if(data->version == NULL)
    {
        free_tag_data(data);
        fclose(fp);
        return NULL;
    }
    sprintf(data->version, "ID3v2.%d",header[3]);

    data->title = read_frame(fp,"TIT2");
    if(data->title == NULL)
    {
        display_error("Unable to read file");
        free_tag_data(data);
        fclose(fp);
        return NULL;

    }
    data->artist = read_frame(fp,"TPE1");
    data->album=read_frame(fp,"TALB");
    data->year=read_frame(fp,"TYER");
    data->genre=read_frame(fp,"TCON");
    data->comment=read_frame(fp,"COMM");
 
    fclose(fp);
    return data;
}


void display_metadata( const  TagData* data)
{
    if(data == NULL)
    return;

     printf("\n----------- MP3 TAG DETAILS -----------\n");

     printf("Version : %s\n",data->version);
     printf("Title : %s\n",data->title);

     printf("Artist : %s\n",data->artist ? data->artist:"Not Available");
     printf("Album : %s\n",data->album ? data->album:"Not Available");
     printf("Year : %s\n",data->year ? data->year:"Not Available");
     printf("Comment : %s\n",data->comment ? data->comment:"Not Available");
     printf("Genre : %s\n",data->genre ? data->genre:"Not Available");
     
}

/**
TODO: Add documention as sample given
 */
void view_tags(const char *filename)
{
    TagData* data = read_id3_tags(filename);
    if(!data)
    {
        display_error("Failed to read ID3 tags.");
        return;
    }
    display_metadata(data);
    free_tag_data(data);

}

