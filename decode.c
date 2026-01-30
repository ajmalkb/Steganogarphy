
#include <stdio.h>
#include <string.h>
#include "decode.h"
#include "types.h"
#include "common.h"

Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    if(strstr(argv[2],".bmp") != NULL)
        decInfo->src_image_fname = argv[2];
    else
        return e_failure;

    if(argv[3] != NULL)
        decInfo->decode_fname = argv[3];
    else
        decInfo->decode_fname = "decode.txt";

        return e_success; 
}

Status open_files_decode(DecodeInfo *decInfo)
{
    // Src Image file
    decInfo->fptr_src_image = fopen(decInfo->src_image_fname, "r");
    // Do Error handling
    if (decInfo->fptr_src_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->src_image_fname);
    	return e_failure;
    }

    // Secret file
    decInfo->fptr_decode = fopen(decInfo->decode_fname, "w");
    // Do Error handling
    if (decInfo->fptr_decode == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->decode_fname);
    	return e_failure;
    }
    return e_success;
}

Status decode_data_from_image(char *data, int size, DecodeInfo *decInfo)
{
    for(int i = 0; i < size; i++)
    {
     decode_byte_from_lsb(&data[i],decInfo);
    }
    return e_success;
}

Status decode_magic_string(char *magic_string, DecodeInfo *decInfo)
{
    decode_data_from_image(magic_string, strlen(MAGIC_STRING), decInfo);
    decInfo->magicstring[MAG_STR_SIZE] = '\0';
    return e_success;
}

Status decode_byte_from_lsb(char *image_buffer,DecodeInfo *decInfo)
{
    *image_buffer = 0;
        for(int i =0;i<8;i++)
        {
            char bit;
            fread(&bit,1,1,decInfo->fptr_src_image);
            *image_buffer |= ((bit &1 ) << i); 
        }
     return e_success;
}

Status decode_size_from_lsb(int *size, DecodeInfo *decInfo)
{
    *size = 0;
    char range;
    for(int i =0;i<32;i++)
    {
       fread(&range,1,1,decInfo->fptr_src_image);
        range = range & 1;
        *size = *size | range<<i;
    }
    return e_success;
}

Status decode_file_extn_size(DecodeInfo *decInfo)
{
    decode_size_from_lsb(&decInfo->extension_size,decInfo);
    return e_success;
}

Status decode_file_extn(char *file_extn, DecodeInfo *decInfo)
{
    decode_data_from_image(file_extn,decInfo->extension_size, decInfo);
    file_extn[decInfo->extension_size] = '\0';
    return e_success;
}

Status decode_secret_file_size(DecodeInfo *decInfo)
{
    decode_size_from_lsb(&decInfo->size_secret_file,decInfo);
    return e_success;
}

Status decode_secret_file_data(DecodeInfo *decInfo)
{
    char ch;
    for(int i=0;i<decInfo->size_secret_file;i++)
    {
        decode_byte_from_lsb(&ch,decInfo);
        fwrite(&ch, 1, 1, decInfo->fptr_decode);
    }
   return e_success;
}

Status do_decoding(DecodeInfo *decInfo)
{
    if(open_files_decode(decInfo) == e_success)
        printf("Open files is a success\n");

    else
    {
        printf("Failed to open failes\n");
        return e_failure;
    }
    
fseek(decInfo->fptr_src_image,54,SEEK_SET);

   if(decode_magic_string(decInfo->magicstring ,decInfo) == e_success)
    {
        if(strcmp(decInfo->magicstring,"#*") == 0)
           printf("Decoded magic string successfully\n");

        else
        {
            printf("Error: This image has not stegged\n");
            return e_failure;
        }
    }
    else
    {
        printf("Failed to encode magic string\n");
        return e_failure;
    }
    if(decode_file_extn_size(decInfo) == e_success)
         printf("Decoded secret file extension size successfully\n");
    
    else
    {
        printf("Failed to Decode decode file extension size\n");
        return e_failure;
    }
    if(decode_file_extn(decInfo->extn_decode_file,decInfo ) == e_success)
        printf("Decoded secret file extension successfully\n");
    
    else
    {
        printf("Falied to Decode secret file extension\n");
        return e_failure;
    }
    
    if(decode_secret_file_size(decInfo) == e_success)
        printf("Decoded secret file size successfully\n");
    
    else
    {
        printf("Failed to Decode secret file size\n");
        return e_failure;
    }

    if(decode_secret_file_data(decInfo) == e_success)
        printf("Decoded secret file data successfully\n");
    
    else
    {
        printf("Failed to Decode secret file\n");
        return e_failure;
    }

    return e_success;
}