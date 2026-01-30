#ifndef DECODE_H
#define DECODE_H

#include "types.h" 

#define MAG_STR_SIZE 2
#define MAX_FILE_SUFFIX 4

typedef struct _DecodeInfo
{
    /* Stego Image info */
    char *src_image_fname; 
    FILE *fptr_src_image;

    /* Decode File Info */
    char *decode_fname;  
    FILE *fptr_decode;
    char extn_decode_file[MAX_FILE_SUFFIX+1];
    int size_secret_file;
    char magicstring[MAG_STR_SIZE+1];
    int extension_size;
} DecodeInfo;


/* Encoding function prototype */

/* Check operation type */
OperationType check_operation_type(char *argv[]);

/* Read and validate Encode args from argv */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo); 

/* Perform the encoding */
Status do_decoding(DecodeInfo *decInfo);

/* Get File pointers for i/p and o/p files */
Status open_files_decode(DecodeInfo *decInfo);

/* Store Magic String */
Status decode_magic_string(char *magic_string, DecodeInfo *decInfo);

/* Encode secret file extn size */
Status decode_file_extn_size(DecodeInfo *decInfo);

/* Encode secret file extenstion */
Status decode_file_extn(char *file_extn, DecodeInfo *decInfo);

/* Encode secret file size */
Status decode_secret_file_size(DecodeInfo *decInfo);

/* Encode secret file data*/
Status decode_secret_file_data(DecodeInfo *decInfo);

/* Encode function, which does the real encoding */
Status decode_data_from_image(char *data, int size, DecodeInfo *decInfo);

/* Encode a byte from LSB of image data array */
Status decode_byte_from_lsb(char *image_buffer,DecodeInfo *decInfo);

/*Encode size to lsb*/
Status decode_size_from_lsb(int *size, DecodeInfo *decInfo);

#endif
