#include <stdio.h>
#include<string.h>
#include "encode.h"
#include "types.h"
#include "common.h"
/* Function Definitions */
/* Get image size
 * Input: Image file ptr
 * Output: width * height * bytes per pixel (3 in our case)
 * Description: In BMP Image, width is stored in offset 18,
 * and height after that. size is 4 bytes
 */
uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;
    // Seek to 18th byte
    fseek(fptr_image, 18, SEEK_SET);

    // Read the width (an int)
    fread(&width, sizeof(int), 1, fptr_image);
    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);
    printf("  Image Details :\n");
    printf("  Width       : %u px\n", width);
    printf("  Height      : %u px\n", height);
    printf("  Capacity    : %u bytes", width * height * 3);
    // Return image capacity
    return width * height * 3;
}
uint get_file_size(FILE *fptr)
{
    // Find the size of secret file data
    fseek(fptr,0,SEEK_END);
    long unsigned int size = ftell(fptr);
    rewind(fptr);
    // return secret file size
    return size;
}
/*
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: e_success or e_failure, on file errors
 */

Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    // Validate source image
    if (argv[2] == NULL || strstr(argv[2], ".bmp") == NULL)
    {
        printf("\n=================================================\n");
        printf(" ERROR: Invalid source image filename\n");
        return e_failure;
    }
    encInfo->src_image_fname = argv[2];
    // Validate secret file and extract its extension
    if (argv[3] == NULL)
    {
        printf("\n=================================================\n");
        printf(" ERROR: Secret filename is missing\n");
        return e_failure;
    }
    char *dot = strrchr(argv[3], '.');
    if (dot == NULL || strlen(dot) >= sizeof(encInfo->extn_secret_file))
    {
        printf("\n=================================================\n");
        printf(" ERROR: Invalid secret file extension\n");
        return e_failure;
    }
    encInfo->secret_fname = argv[3];
    // Store the secret file extension
    strcpy(encInfo->extn_secret_file, dot);
    // Validate stego image filename
    if (argv[4] == NULL || strstr(argv[4], ".bmp") == NULL)
    {
        printf("\n=================================================\n");
        printf(" ERROR: Invalid stego image filename\n");
        return e_failure;
    }
    encInfo->stego_image_fname = argv[4];
    printf("\n=================================================\n");
    printf("  [DONE] Validation completed successfully.\n");
    printf("  [START] Encoding process initiated.\n");
    printf("=================================================\n");
    return e_success;
}

Status open_files(EncodeInfo *encInfo)//check all files opened sucessfully or not
{
    // Src Image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r");
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
        printf("\n=================================================\n");
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);
        return e_failure;
    }
    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
        printf("\n=================================================\n");
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);
        return e_failure;
    }
    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "w");
    // Do Error handling
    if (encInfo->fptr_stego_image == NULL)
    {
        printf("\n=================================================\n");
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);
        return e_failure;
    }
    // No failure return e_success
    return e_success;
}
Status check_capacity(EncodeInfo *encInfo)//check image capacity
{
    // Magic                 = 2 × 8 = 16
    // Extension size        = 4 × 8 = 32
    // Extension             = 4 × 8 = 32
    // Secret size           = 4 × 8 = 32
    // Secret data           = 9 × 8 = 72
    encInfo -> image_capacity = get_image_size_for_bmp(encInfo -> fptr_src_image);
    encInfo -> size_secret_file = get_file_size(encInfo -> fptr_secret);
    if(encInfo -> image_capacity > (16 + 32 + (strlen(encInfo -> extn_secret_file) * 8) + 32 + (encInfo -> size_secret_file * 8)))
    return e_success;
    else
    return e_failure;
}
Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)//copy 54bytes bmp header
{
    rewind(fptr_src_image);//rewind source file pointer
    char header[54];
    fread(header,1,54,fptr_src_image);//read 54 bytes from source file
    fwrite(header,1,54,fptr_dest_image);//write 54 bytes to dest file
    return e_success;//return e_success
}
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)//encode magic string
{
    char buffer[8];
    for(int i=0;i<strlen(magic_string);i++)
    {
        fread(buffer,8,1,encInfo-> fptr_src_image);//read 8 bytes from source file
        encode_byte_to_lsb(magic_string[i],buffer);//write the buffer into dest file
        fwrite(buffer,8,1,encInfo -> fptr_stego_image);
    }
    return e_success;
}
Status encode_secret_file_extn_size(int size, EncodeInfo *encInfo)//encode secret file extension
{
    // char buffer[32];
    char buffer[32];
    //read 32 bytes from source file
    fread(buffer,32,1,encInfo -> fptr_src_image);
    encode_size_to_lsb(size, buffer);
    fwrite(buffer,32,1,encInfo -> fptr_stego_image);//write the buffer into dest file
    return e_success;
}

Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)//encode secret file extension
{
    // char buffer[8];
    char buffer[8];
    for(int i=0;i<strlen(file_extn);i++)
    {
        fread(buffer,8,1,encInfo->fptr_src_image);//read 8 bytes from source file
        encode_byte_to_lsb(file_extn[i], buffer);
        fwrite(buffer,8,1,encInfo -> fptr_stego_image);//write the buffer into dest file
    }
    return e_success;
}

Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)//encode secret file size
{
    // char buffer[32];
    char buffer[32];
    fread(buffer,32,1,encInfo->fptr_src_image);//read 32 bytes from source file
    encode_size_to_lsb(file_size, buffer);
    fwrite(buffer,32,1,encInfo -> fptr_stego_image);//write the buffer into dest file
    return e_success;
}

Status encode_secret_file_data(EncodeInfo *encInfo)
{
    //read secret data from file and store it into encInfo -> secret_data
    fread(encInfo -> secret_data,encInfo -> size_secret_file,1,encInfo -> fptr_secret);
    // char buffer[8];
    char buffer[8];
    for(int i=0;i<encInfo -> size_secret_file;i++)
    {
        fread(buffer,8,1,encInfo->fptr_src_image);//read 8 bytes from source file
        encode_byte_to_lsb(encInfo -> secret_data[i], buffer);//write the buffer into dest file
        fwrite(buffer,8,1,encInfo -> fptr_stego_image);
    }
    return e_success;
}

Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    char ch;
    while(fread(&ch, 1, 1, fptr_src) == 1)   // Read remaining bytes
    {
        fwrite(&ch, 1, 1, fptr_dest);       // Write to destination
    }
    if(ftell(fptr_src) == ftell(fptr_dest))  // Check if both pointers match
    {
        return e_success;
    }
    return e_failure;
}

Status encode_byte_to_lsb(char data, char *image_buffer)
{
    int j = 7;
    for(int i=0;i<8;i++)
    {
        image_buffer[i] = image_buffer[i] & ~1;
        int bit = data & (1 << j);
        bit = bit >> j;
        image_buffer[i] = image_buffer[i] | bit;
        j--;
    }
    return e_success;
}

Status encode_size_to_lsb(int size, char *imageBuffer)
{
    int j = 31;
    for(int i=0;i<32;i++)
    {
        imageBuffer[i] = imageBuffer[i] & ~1;
        int bit = size & (1<<j);
        bit = bit >> j;
        imageBuffer[i] = imageBuffer[i] | bit;
        j--;
    }
    return e_success;
}
Status do_encoding(EncodeInfo *encInfo)
{
    //check open_files(encInfo) is returning e_success or not
    if((open_files(encInfo))== e_failure)
    return e_failure;
    //check check_capacity(encInfo) is returning e_success or not
    if((check_capacity(encInfo)) == e_failure)
    {
        printf("ERROR: Insufficient image capacity for encoding!\n");
        return e_failure;
    }
    copy_bmp_header(encInfo -> fptr_src_image, encInfo -> fptr_stego_image);
    //call encode_magic_string(MAGIC_STRING, encInfo)
    encode_magic_string(MAGIC_STRING, encInfo);
    //call encode_secret_file_extn_size(strlen(encInfo -> extn_secret_file), encInfo)
    //printf("Extension string: %s\n", encInfo->extn_secret_file);
    //printf("Extension size before encoding: %zu\n",
    strlen(encInfo->extn_secret_file);
    encode_secret_file_extn_size(strlen(encInfo -> extn_secret_file), encInfo);
    //call encode_secret_file_extn(encInfo -> extn_secret_file, encInfo)
    encode_secret_file_extn(encInfo -> extn_secret_file, encInfo);
    //call encode_secret_file_size(encInfo ->  size_secret_file, encInfo)
    encode_secret_file_size(encInfo ->  size_secret_file, encInfo);
    //call encode_secret_file_data(encInfo)
    encode_secret_file_data(encInfo);
    //copy remaining image data
    copy_remaining_img_data(encInfo -> fptr_src_image, encInfo -> fptr_stego_image);
    // return e_success
    return e_success;
}