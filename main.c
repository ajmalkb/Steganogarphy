#include <stdio.h>
#include <string.h> 
#include "encode.h"
#include "decode.h"
#include "types.h"
#include "common.h"

OperationType check_operation_type(char *argv[])
{
    if(strcmp(argv[1],"-e") == 0)
        return e_encode;

    else if(strcmp(argv[1],"-d") == 0)
        return e_decode;  

    else
        return e_unsupported;          
}

int main(int argc, char *argv[])
{
    if(argc<2)
    {
        printf("Invalid arguments input\n");
        printf("for encoding: ./a.out -e beautiful.bmp secret.txt [stego.bmp]\n");
        printf("for decoding: ./a.out -d stego.bmp [decode.txt]\n");
        return 0;
    }

    if(check_operation_type(argv) == e_encode)
    {
        if(argc<4)
        {
            printf("Not enough arguments\n");
            return 0;
        }
        printf("Selected Encoding\n");
        EncodeInfo encode;
        if(read_and_validate_encode_args(argv,&encode) == e_success)
        {
            printf("Read and validate encode arguments is successfull\n");
            printf("-----------------Encoding Started---------------\n");
            if(do_encoding(&encode) == e_success)
            {
                printf("Encoding is successful\n");
            }
            else
            {
                printf("Failed to perform encoding\n");
            }
        }
        else
        {
            printf("Error: only .bmp files are supportedt\n");
        }
    }

    else if(check_operation_type(argv) == e_decode)
    {
        if(argc<3)
        {
            printf("Not enough arguments\n");
            return 0;
        }
        printf("Selected Decoding\n");
        DecodeInfo decode;
        if(read_and_validate_decode_args(argv,&decode) == e_success)
        {
            printf("Read and validate decode arguments is successfull\n");
            printf("----------------Decoding Started----------------\n");
            if(do_decoding(&decode) == e_success)
            {
                printf("Decoding is successful\n");
            }
            else
            {
                printf("Failed to perform decoding\n");
            }
        }
        else
        {
            printf("Error: only .bmp files are supportedt\n");
        }
    }
   else
    {
        printf("Invalid arguments input\n");
        printf("for encoding: ./a.out -e beautiful.bmp secret.txt [stego.bmp]\n");
        printf("for decoding: ./a.out -d stego.bmp [decode.txt]\n");
        return 0;
    }
    return 0;
}
