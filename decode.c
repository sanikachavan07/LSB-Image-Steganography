
#include <stdio.h>
#include <string.h>
#include "decode.h"
#include "types.h"
#include "common.h"

// Skip the 54-byte BMP header to reach the image pixel data
Status skip_bmp_header(FILE *fptr_steg_image)
{
    rewind(fptr_steg_image);
    fseek(fptr_steg_image, 54, SEEK_SET);
    return e_success;
}

// Validate command-line arguments for decoding
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    // Check whether the stego image filename is valid
    if (argv[2] == NULL || strstr(argv[2], ".bmp") == NULL)
    {
        printf("\n=================================================\n");
        printf(" ERROR: Invalid stego image filename\n");
        return e_failure;
    }
    else
    {
        decInfo->steg_image_fname = argv[2];
    }

    // Use the default output filename if no filename is provided
    if (argv[3] == NULL)
    {
        decInfo->dest_fname = "output";
    }
    // Output filename must not contain an extension
    else if (strchr(argv[3], '.') != NULL)
    {
        printf("\n=================================================\n");
        printf("ERROR: Give output filename without extension\n");
        return e_failure;
    }
    else
    {
        decInfo->dest_fname = argv[3];
    }
    printf("\n=================================================\n");
    printf("  [DONE] Validation completed successfully.\n");
    printf("  [START] Decoding process initiated.\n");
    printf("==================================================\n");
    return e_success;
}

// Open the stego image in read mode
Status src_open_file(DecodeInfo *decInfo)
{
    decInfo->fptr_steg_image = fopen(decInfo->steg_image_fname, "r");

    // Check whether the stego image was opened successfully
    if (decInfo->fptr_steg_image == NULL)
    {
        perror("fopen");
        printf("\n=================================================\n");
        fprintf(stderr, "ERROR: Unable to open file %s\n",
                decInfo->steg_image_fname);
        return e_failure;
    }

    return e_success;
}

// Open the destination file in write mode
Status dest_open_file(DecodeInfo *decInfo)
{
    decInfo->fptr_dest = fopen(decInfo->dest_fname, "w");
    // Check whether the destination file was opened successfully
    if (decInfo->fptr_dest == NULL)
    {
        perror("fopen");
        printf("\n=================================================\n");
        fprintf(stderr, "ERROR: Unable to open file %s\n",
                decInfo->dest_fname);
        return e_failure;
    }
    return e_success;
}

// Decode and verify the magic string hidden in the image
Status decode_magic_string(const char *magic_string, DecodeInfo *decInfo)
{
    char buffer[8];
    unsigned char ch;
    // Decode each character of the magic string
    for (int i = 0; i < strlen(magic_string); i++)
    {
        // Read 8 image bytes to reconstruct one character
        fread(buffer, 8, 1, decInfo->fptr_steg_image);
        ch = 0;
        // Extract the LSB from each byte and reconstruct the character
        for (int j = 0; j < 8; j++)
        {
            ch = (ch << 1) | (buffer[j] & 1);
        }
        // Check whether the decoded character matches the magic string
        if (ch != (unsigned char)magic_string[i])
        {
            printf("\n=================================================\n");
            printf("Magic String Not Found\n");
            return e_failure;
        }
    }
    printf("\n------------------ DECODE DETAILS ------------------\n");
    printf("Magic String : %s\n",MAGIC_STRING);
    return e_success;
}

// Decode the size of the secret file extension
Status decode_secret_file_extn_size(DecodeInfo *decInfo)
{
    char buffer[8];
    char ch;
    int size = 0;
    int i, j;
    // Extension size is stored using 4 bytes
    for (i = 0; i < 4; i++)
    {
        // Read 8 image bytes to reconstruct one byte of the size
        fread(buffer, 8, 1, decInfo->fptr_steg_image);
        ch = 0;
        // Extract the LSBs to reconstruct the size byte
        for (j = 0; j < 8; j++)
        {
            ch = (ch << 1) | (buffer[j] & 1);
        }
        // Combine the decoded bytes to obtain the extension size
        size = (size << 8) | ch;
    }

    decInfo->ext_size = size;
    printf("Decoded extension size: %d\n", size);
    return e_success;
}

// Decode the secret file extension
Status decode_secret_file_extn(DecodeInfo *decInfo)
{
    char buffer[8];
    unsigned char ch;
    int i, j;
    // Decode each character of the extension
    for (i = 0; i < decInfo->ext_size; i++)
    {
        // Read 8 image bytes to reconstruct one extension character
        fread(buffer, 8, 1, decInfo->fptr_steg_image);
        ch = 0;
        // Extract the LSBs and reconstruct the character
        for (j = 0; j < 8; j++)
        {
            ch = (ch << 1) | (buffer[j] & 1);
        }
        // Store the decoded character in the extension array
        decInfo->ext[i] = ch;
    }
    // Add the null character to terminate the extension string
    decInfo->ext[i] = '\0';

    return e_success;

    printf("Extension : %s\n", decInfo->ext);
}

//Append the decoded extension to the destination filename
Status concat_ext(DecodeInfo *decInfo)
{
    strcat(decInfo->dest_fname, decInfo->ext);
    return e_success;
}

//Decode the size of the secret file data
Status decode_secret_file_size(DecodeInfo *decInfo)
{
    char buffer[8];
    unsigned int size = 0;
    char ch;
    int i, j;

    // Secret file size is stored using 4 bytes
    for (i = 0; i < 4; i++)
    {
        ch = 0;
        // Read 8 image bytes to reconstruct one size byte
        fread(buffer, 8, 1, decInfo->fptr_steg_image);
        // Extract the LSBs to reconstruct the byte
        for (j = 0; j < 8; j++)
        {
            ch = (ch << 1) | (buffer[j] & 1);
        }
        // Combine the decoded bytes to obtain the complete data size
        size = (size << 8) | ch;
    }
    decInfo->data_size = size;
    printf("Data size : %d\n", decInfo->data_size);
    return e_success;
}

// Decode the secret file content from the image
Status decode_secret_file_data(DecodeInfo *decInfo)
{
    char buffer[8];
    char ch;
    int i, j;

    // Decode each character of the secret file
    for (i = 0; i < decInfo->data_size; i++)
    {
        // Read 8 image bytes to reconstruct one character
        fread(buffer, 8, 1, decInfo->fptr_steg_image);
        ch = 0;
        // Extract the LSBs to reconstruct the character
        for (j = 0; j < 8; j++)
        {
            ch = (ch << 1) | (buffer[j] & 1);
        }
        // Store the decoded character in the data array
        decInfo->data[i] = ch;
    }
    // Add the null character to terminate the decoded data string
    decInfo->data[i] = '\0';

    // Display the decoded secret data for verification
    printf("\n---------------- DECODED SECRET DATA -------------\n");
    printf("%s\n", decInfo->data);
    // Write the decoded data into the destination file
    fwrite(decInfo->data, strlen(decInfo->data), 1, decInfo->fptr_dest);
    return e_success;
}

// Perform the complete decoding process
Status do_decoding(DecodeInfo *decInfo)
{
    // Open the stego image
    if ((src_open_file(decInfo)) == e_failure)
    {
        return e_failure;
    }
    // Skip the BMP header and move to the pixel data
    skip_bmp_header(decInfo->fptr_steg_image);
    // Decode and verify the magic string
    if ((decode_magic_string(MAGIC_STRING, decInfo)) == e_failure)
    {
        return e_failure;
    }
    // Decode the secret file extension size
    decode_secret_file_extn_size(decInfo);
    // Decode the secret file extension
    decode_secret_file_extn(decInfo);
    // Append the extension to the destination filename
    concat_ext(decInfo);
    // Open the destination file
    if ((dest_open_file(decInfo)) == e_failure)
    {
        return e_failure;
    }
    // Decode the secret file size
    decode_secret_file_size(decInfo);
    // Decode and write the secret file data
    decode_secret_file_data(decInfo);
    return e_success;
}
