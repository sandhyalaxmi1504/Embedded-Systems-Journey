#include<stdio.h>
#include<string.h>
#include "decode.h"
#include "common.h"

Status decode_byte_from_lsb(char *image_buffer, char *data)
{
    char value=0;
    for(int i=0;i<8;i++)
    {
        value = (value << 1) | (image_buffer[i] & 1);
    }
    *data = value;
    return e_success;
}
Status decode_data_from_image(char *data, int size, FILE *fptr_stego_image)
{
    char image_buffer[8];
    for(int i=0;i<size;i++)
    {
        fread(image_buffer, 1,8,fptr_stego_image);
        decode_byte_from_lsb(image_buffer,&data[i]);
    }
    return e_success;
}
Status open_decode_files(DecodeInfo *decInfo)
{
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "rb");

    if(decInfo->fptr_stego_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->stego_image_fname);

        return e_failure;
    }
   
    return e_success;
}

Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    if(strstr(argv[2], ".bmp") == NULL)
    {
        return e_failure;
    }

    decInfo->stego_image_fname = argv[2];

    if(argv[3] != NULL)
    {
        strcpy(decInfo->secret_fname, argv[3]);
        decInfo->output_fname_given = 1;
    }
    else
    {
        strcpy(decInfo->secret_fname, "decoded");
        decInfo->output_fname_given = 0;
    }

    return e_success;
}
Status decode_magic_string(const char *magic_string, DecodeInfo *decInfo)
{
    char decoded_magic[3];
    if(decode_data_from_image(decoded_magic, strlen(magic_string),decInfo->fptr_stego_image) == e_failure)
    {
        return e_failure;
    }
    decoded_magic[2]='\0';
    if(strcmp(decoded_magic, magic_string) == 0)
    {
        return e_success;
    }
    return e_failure;
}
Status decode_secret_file_extn(DecodeInfo *decInfo)
{
    if(decode_data_from_image(decInfo->extn_secret_file,
                              MAX_FILE_SUFFIX,
                              decInfo->fptr_stego_image) == e_failure)
    {
        return e_failure;
    }

    return e_success;
}
Status decode_secret_file_size(DecodeInfo *decInfo)
{
    char image_buffer[32];
    int size=0;
    fread(image_buffer,1,32,decInfo->fptr_stego_image);
    for(int i=0;i<32;i++)
    {
        size = (size << 1) | (image_buffer[i] & 1);
    }
    decInfo->size_secret_file = size;
    return e_success;
}
Status decode_secret_file_data(DecodeInfo *decInfo)
{
    char image_buffer[8];
    char data;
    for(int i=0;i<decInfo->size_secret_file;i++)
    {
        fread(image_buffer,1,8,decInfo->fptr_stego_image);
        decode_byte_from_lsb(image_buffer,&data);
        fwrite(&data,1,1,decInfo->fptr_secret);
    }
    return e_success;
}
Status do_decoding(DecodeInfo *decInfo)
{
    if(open_decode_files(decInfo) == e_failure)
    {
        return e_failure;
    }
    fseek(decInfo->fptr_stego_image,54,SEEK_SET);
    if(decode_magic_string(MAGIC_STRING,decInfo)==e_failure)
    {
        printf("ERROR: Magic string mismatch\n");
        fclose(decInfo-> fptr_stego_image);
        return e_failure;
    }
    if(decode_secret_file_extn(decInfo) == e_failure)
    {
        fclose(decInfo->fptr_stego_image);
        return e_failure;
    }

    char output_fname[120];

    if(decInfo->output_fname_given == 1)
{
    strcpy(output_fname, decInfo->secret_fname);
}
else
{
    strcpy(output_fname, decInfo->secret_fname);
    strcat(output_fname, decInfo->extn_secret_file);
}

    decInfo->fptr_secret=fopen(output_fname,"wb");

    if(decInfo->fptr_secret == NULL)
    {
        perror("fopen");
        fclose(decInfo->fptr_stego_image);
        return e_failure;
    }
   if(decode_secret_file_size(decInfo) == e_failure)
   {
    fclose(decInfo->fptr_stego_image);
    fclose(decInfo->fptr_secret);
    return e_failure;
   }
   if(decode_secret_file_data(decInfo) == e_failure)
   {
    fclose(decInfo->fptr_stego_image);
    fclose(decInfo->fptr_secret);
    return e_failure;
   }
   fclose(decInfo->fptr_stego_image);
   fclose(decInfo->fptr_secret);

   return e_success;

}