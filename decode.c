#include <stdio.h>
#include <string.h>
#include<unistd.h>
#include"decode.h"
#include "encode.h"
#include "common.h"
#include "types.h"
/*
This function will read and validate the argument vectors which is given as command line argument
*/
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    //find the substring ".bmp" in the second CLA
    char *str=strstr(argv[2],".bmp");
    //check whether ".bmp" exist and ensure it is exactly ".bmp"
    if ((str!=NULL) && (strcmp(str,".bmp"))==0)
    {
        decInfo->src_image_fname=argv[2];
    }
    else{
        printf("Error : Credentials missmatch read and validate\n");
        return e_failure;
    }
    if (argv[3] != NULL)
    {
        //find the last occurence of '.' to check the extension
        str=strrchr(argv[3],'.');
        if(str != NULL && strcmp(str,".txt")==0)
        {
            //remove the extension from the filename
            strtok(argv[3],".");
            //copy the filename into secret file name variable
            strcpy(decInfo->secret_fname,argv[3]);
        }
        else
        {
            //if extension is not ".txt", copy the given filename as it is
            strcpy(decInfo->secret_fname,argv[3]);
        }
        
    }
   else
    {
        // if no filename is provided, assign default name as given
        strcpy(decInfo->secret_fname,"default");
    }
    
    return e_success;
}
//this function will open the image which is encoded with secret text
Status open_files_decode(DecodeInfo *decInfo)
{
    //open the source image file in read mode and store the file pointer in the structure
    decInfo->fptr_dest_image = fopen(decInfo->src_image_fname, "r");
    // Do Error handling
    if (decInfo->fptr_dest_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->src_image_fname);

        return e_failure;
    }
    //return e_success if file opened successfully
    return e_success;
}
/*
this function will chech weather the encoded image contains magic string or not
that magic string behaves like key for verifying that encoded image contains the magic string or not
if that magic string is not present in that encoded image then return e_failure and end the program
*/
Status decode_magic_string(DecodeInfo *decInfo)//const char *magic_string, is not needed
{
    char imageBuffer[8];
    unsigned char decoded_char=0;
    char str[3];
    int i;
    for( i = 0; i < 2; i++)
    {
        //Read the 8 bytes from the encoded image file
        fread(imageBuffer,8,1,decInfo->fptr_dest_image);
        //Decode one byte from the LSB of the 8 image bytes
        decode_byte_from_lsb(&decoded_char,imageBuffer);
        //store the decoded character into the string
        str[i]=decoded_char;
        
    }
    //add null character to terminate the string
    str[i]='\0';
    return e_success;
}
//this function will help to extract the lsb data from the encoded image
Status decode_byte_from_lsb(unsigned char *data, char *image_buffer)
{
    *data = 0;

    for(int i = 0; i < 8; i++)
    {
        //extract lsb from each image byte, shift it to correct bit position, and store it in data
        *data |= ((image_buffer[i] & 1) << i);
    }
    //return success status after decoding the byte
    return e_success;
}
//this function will help to extract lsb from each image byte
Status decode_size_from_lsb(uint *size, char *image_buffer)
{
    *size = 0;

    for(int i = 0; i < 32; i++)
    {
        //extract lsb from each image byte, shift it to correct bit position, and store it in data
        *size |= ((image_buffer[i] & 1) << i);
    }
    //return success status after decoding the size value
    return e_success;  
}
/*
this function will help to extract the secret file extension size
*/
Status decode_secret_file_extn_size(DecodeInfo *decInfo)
{
    char imageBuffer[32];
    decInfo->size_secret_file_ext = 0;
    //read the 32 bytes from encoded image
    fread(imageBuffer,32,1,decInfo->fptr_dest_image);
    //decode th 32-bit extn size from the lsb of the image bytes
    decode_size_from_lsb(&decInfo->size_secret_file_ext ,imageBuffer);
    return e_success;
}
/*
this function will help to extract the secret file extension
*/
Status decode_secret_file_extn(DecodeInfo *decInfo)
{
    char imageBuffer[8];
    unsigned char ch;
    int i;
    for(i=0;i<decInfo->size_secret_file_ext;i++)
    {
        //read 8 bytes from the encoded image
        fread(imageBuffer,8,1,decInfo->fptr_dest_image);
        //Decode one character from the lsb of the 8 image bytes
        decode_byte_from_lsb(&ch,imageBuffer);
        //store the decoded character in extension array
        decInfo->extn_secret_file[i]=ch;
    }
    decInfo->extn_secret_file[i]='\0';
    
   return e_success;
}
/*
this function will help to extract the secret file size
*/
Status decode_secret_file_size(DecodeInfo *decInfo)
{
    char imageBuffer[32];
    decInfo->size_secret_file=0;
    //read the 32 bytes from encoded image
    fread(imageBuffer,32,1,decInfo->fptr_dest_image);
    //decode th secret file size from the lsb of the 32 image bytes
    decode_size_from_lsb(&decInfo->size_secret_file,imageBuffer);
    
    return e_success;
}
/*
this function will help to extract the secret file 
*/
Status decode_secret_file_data(DecodeInfo *decInfo)
{  
    char secret_file_data[decInfo->size_secret_file];
    //Read existing content from the secret file pointer
    fread(secret_file_data,decInfo->size_secret_file,1,decInfo->fptr_secret);
    char imageBuffer[8];
    unsigned char ch;
    for(int i=0;i<decInfo->size_secret_file;i++)
    {
        //read 8 bytes from the encoded image
        fread(imageBuffer,8,1,decInfo->fptr_dest_image);
        //Decode one character from the lsb of the 8 image bytes
        decode_byte_from_lsb(&ch,imageBuffer);
        //write the decoded character into the secret output file
        fputc(ch,decInfo->fptr_secret);
        
    }
    return e_success;
}
//this function will help to write the decoded data into secret file
Status open_secret_file(DecodeInfo *decInfo)
{
    //concatenate the decoded extn to the secret file name
    strcat(decInfo->secret_fname,decInfo->extn_secret_file);
    //open the secret file in write mode to store decoded data
    decInfo->fptr_secret=fopen(decInfo->secret_fname,"w");
    if (decInfo->secret_fname == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file writing%s\n", decInfo->secret_fname);

        return e_failure;
    }
    //return success status if file opened successfully
    return e_success;
}
void save_progress_animation()
{
    int width = 50;

    printf("\n\033[32mDECODING PROCESSED \033[0m");

    for (int percent = 0; percent <= 100; percent++)
    {
        int filled = (percent * width) / 100;

        printf("\r\033[36mDecoding data... \033[0m[");
        for (int i = 0; i < width; i++)
            printf(i < filled ? "\033[32m-\033[0m" : "\033[7m \033[0m");

        printf("] %d%%", percent);

        fflush(stdout);
        usleep(50000);
    }
    printf("\n");
}
Status do_decoding(DecodeInfo *decInfo)
{
    if((open_files_decode(decInfo))==e_failure)
    {
        printf("\033[31mInsufficient credentials on file opening decoding\033[0m\n");
        return e_failure;
    }
    else
    {
        printf("\033[33mSuccess on File open decode\033[0m\n");
    }
    fseek(decInfo->fptr_dest_image, 54, SEEK_SET);
    if(decode_magic_string(decInfo) == e_failure)
    {
        printf("\033[31mInsufficient credentials for encode magic string\033[0m\n");
        return e_failure;
    }
    else
    {
        printf("\033[32mSuccess on decoding_magic_string\033[0m\n"); 
    }
    if(decode_secret_file_extn_size(decInfo) != e_success)
    {
        printf("\033[31mInsufficient credentials for decoding secret file extn size\033[0m\n");
        return e_failure;
    }
    else
    {
        printf("\033[32mSuccess on decode_secret_file_extn_size\033[0m\n"); 
    }
    if(decode_secret_file_extn(decInfo) != e_success)
    {
        printf("\033[31mInsufficient credentials for decoding secret file extn\033[0m\n");
        return e_failure;
    }
    else
    {
        printf("\033[32mSuccess on decode_secret_file_extn\033[0m\n"); 
    }
    if(decode_secret_file_size(decInfo) != e_success)
    {
        printf("\033[31mInsufficient credentials on encode secret file size\033[0m\n");
        return e_failure;
    }
    else
    {
        printf("\033[32mSuccess on decode_secret_file_size\033[0m\n"); 
    }
    if(open_secret_file(decInfo) != e_success)
    {
        printf("\033[31mInsufficient credentials for open_secret_file\033[0m\n");
        return e_failure;
    }
    else
    {
        printf("\033[32mSuccess on open_secret_file\033[0m\n"); 
    }
    if(decode_secret_file_data(decInfo) != e_success)
    {
        printf("\033[31mInsufficient credentials for secret file data\033[0m\n");
        return e_failure;
    }
    else
    {
        printf("\033[32mSuccess on decode_secret_file_data\033[0m\n"); 
    }
    return e_success;
}