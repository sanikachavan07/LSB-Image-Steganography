#include <stdio.h>
#include "encode.h"
#include "decode.h"
#include "types.h"
OperationType check_operation_type(char *);
int main(int argc, char *argv[])
{
    EncodeInfo encInfo;
    DecodeInfo decInfo;
    if(argc >= 3)
    {
        if(check_operation_type(argv[1]) == e_encode)//check check_operation_type(argv[1]) is returning e_encode or not
        {
            if((read_and_validate_encode_args(argv,&encInfo))==e_failure)
            {
                printf(" [FAILED] Encoding process interrupted.\n");
                printf("=================================================\n\n");
                return e_failure;
            }
            else
            {
                if(do_encoding(&encInfo) == e_failure)
                {
                printf(" [FAILED] Encoding process interrupted.\n");
                printf("=================================================\n\n");
                return e_failure;
                }
                else
                {
                printf("\n=========================================================\n");
                printf("  [DONE] Encoding completed successfully.\n");
                printf("  Output: %s", encInfo.stego_image_fname);
                printf("\n=========================================================\n");
                return e_success;
                }
            }
        }
       else if(check_operation_type(argv[1]) == e_decode)//check check_operation_type(argv[1]) is returning e_decode or not
       {
            if(read_and_validate_decode_args(argv, &decInfo) == e_failure)
            {
                printf(" [FAILED] Decoding process interrupted.\n");
                printf("\n=================================================\n\n");
                return e_failure;
            }
            if(do_decoding(&decInfo) == e_failure)
            {
                printf(" [FAILED] Decoding process interrupted.\n");
                printf("\n=================================================\n\n");
                return e_failure;
            }
            else
            {
                printf("\n=========================================================\n");
                printf("  [DONE] Decoding completed successfully.\n");
                printf("  Output: %s", decInfo.dest_fname);
                printf("\n=========================================================\n");
                return e_success;
            }
        }
        else if(check_operation_type(argv[1]) == e_unsupported)
        {
            printf("\n==========================================================================================\n");
            printf("ERROR: Invalid command-line arguments!\n");
            printf("Usage:\n");
            printf("       Encoding: ./a.out -e <source_image.bmp> <secret_file.txt> <stego_image.bmp>\n");
            printf("       Decoding: ./a.out -d <stego_image.bmp> [output_file]\n");
            printf("\n==========================================================================================\n");
            return e_failure;
        }
    }
    //print error and usage message
    else
    {
        printf("\n==========================================================================================\n");
        printf("ERROR: Invalid command-line arguments!\n");
        printf("Usage:\n");
        printf("       Encoding: ./a.out -e <source_image.bmp> <secret_file> <stego_image.bmp>\n");
        printf("       Decoding: ./a.out -d <stego_image.bmp> [output_file]\n");
        printf("\n==========================================================================================\n");
        return e_failure;
    }
}

OperationType check_operation_type(char *symbol)
{
    if(strcmp(symbol,"-e")==0)//check symbol is -e or not
    {
        return e_encode;//return e_encode
    }
    else if(strcmp(symbol,"-d")==0)//check symbol is -d or not
    {
        return e_decode;//return e_decode

    }
    else
    {
        return e_unsupported;//return e_unsupported
    }
}
