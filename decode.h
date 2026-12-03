#ifndef DECODE_H
#define DECODE_H
#include <stdio.h>
#include "types.h"

typedef struct _DecodeInfo
{
    char *steg_image_fname;
    FILE *fptr_steg_image;  
    uint ext_size;
    char ext[100];
    uint data_size;
    char data[100];  
    char *dest_fname; 
    FILE *fptr_dest;  
}DecodeInfo;

Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);
Status do_decoding(DecodeInfo *decInfo);
Status skip_bmp_header(FILE *fptr_steg_image);
Status src_open_file(DecodeInfo *decInfo);
Status dest_open_file(DecodeInfo *decInfo);
Status decode_magic_string(const char *magic_string, DecodeInfo *decInfo);
Status concat_ext(DecodeInfo *decInfo);
Status decode_secret_file_extn_size(DecodeInfo *decInfo);
Status decode_secret_file_extn(DecodeInfo *decInfo);
Status decode_secret_file_size(DecodeInfo *decInfo);
Status decode_secret_file_data(DecodeInfo *decInfo);
#endif
