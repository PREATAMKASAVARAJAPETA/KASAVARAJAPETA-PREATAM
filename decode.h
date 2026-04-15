#ifndef DECODE_H
#define DECODE_H
#include <stdio.h>
#include<string.h>
#include<unistd.h>
#include "types.h" // Contains user defined types

/*
 * Structure to store information required for
 * encoding secret file to source Image
 * Info about output and intermediate data is
 * also stored
 */

typedef struct _DecodeInfo
{
    /* Source Image info */
    //FILE *fptr_src_image;  // To store the address of the src image
    //uint image_capacity;   // To store the size of image
    
    /* Stego Image Info */
    char *src_image_fname; // To store the src image name
    // char *dest_image_fname; // To store the dest file name
    FILE *fptr_dest_image;  // To store the address of stego image

    /* Secret File Info */
    char secret_fname[20];       // To store the secret file name
    FILE *fptr_secret;        // To store the secret file address
    char extn_secret_file[5]; // To store the Secret file extension
    uint size_secret_file_ext;    // To store the size of the secret data
    uint size_secret_file;    // To store the size of the secret data
    
   

} DecodeInfo;
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);
Status open_files_decode(DecodeInfo *decInfo);
Status decode_magic_string(DecodeInfo *decInfo);
Status decode_byte_from_lsb(unsigned char *data, char *image_buffer);
Status decode_secret_file_extn_size(DecodeInfo *decInfo);
Status decode_secret_file_extn(DecodeInfo *decInfo);
Status decode_size_from_lsb(uint *size, char *image_buffer);
Status open_secret_file(DecodeInfo *decInfo);
void save_progress_animation();
Status do_decoding(DecodeInfo *decInfo);
#endif