#include <stdio.h>
#include <string.h>
#include"decode.h"
#include "encode.h"
#include "common.h"
#include "types.h"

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
    printf("width = %u\n", width);

    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);
    printf("height = %u\n", height);

    // Return image capacity
    return width * height * 3;
}

uint get_file_size(FILE *fptr)
{
    // Find the size of secret file data
    fseek(fptr,0,SEEK_END);
    return ftell(fptr);
}

/*
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: e_success or e_failure, on file errors
 */
/*
This function will read and validate the argument vectors which is given as command line argument
*/
Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    //check argv[2] is containing .bmp or not
    char *str=strstr(argv[2],".bmp");
    //since filename is also exist with .bmp extn we are using strstr first
    if (str != NULL && (strcmp(str,".bmp"))==0)//and compare .bmp with strcmp
    {
        encInfo->src_image_fname=argv[2];//iftrue store the .bmp filename on image_fname 
    }
    else{//else print error properly and return e_failure
        printf("Error : Credentials missmatch read and validate of source image\n");
        return e_failure;

    }
    //read fourth argument of cla with .txt extn
    str=strstr(argv[3],".txt");
    //since filename is also exist with .txt extn we are using strstr first
    if(str != NULL && (strcmp(str,".txt"))==0)
    {
        //store the secret file name which is given in command line argument
        encInfo->secret_fname=argv[3];
        //after crosschecking the extn copy the extn to secret file extn
        strcpy(encInfo->extn_secret_file,str);
    }
    else{
        printf("Error : Credentials missmatch read and validate\n");
        return e_failure;
    }
    //this argument is optional one so if there is no name given then give the default name which is given in this
    if (argv[4] != NULL)
    {
        //if the user provided the name with extn then check and execute if condition 
        str=strstr(argv[4],".bmp");
        if(str != NULL && strcmp(str,".bmp")==0)//check weather the given destination file have .bmp if user provided
        {
            //if the name provided with extn then store that name as destn image file name
            encInfo->dest_image_fname=argv[4];
        }
        else
        {
            printf("Error : Credentials missmatch  read and validate\n");
            return e_failure;
        }

    }
    else
    {
        //if there are no arguments given for destn file then give name as default.bmp
        encInfo->dest_image_fname="default.bmp";
    }
    
    return e_success;
}
//this function will open the image which we need to encode image with secret text
Status open_files(EncodeInfo *encInfo)
{
    //if there are no file names given and only extns given then print error and end program
    if(encInfo->src_image_fname == NULL || encInfo->secret_fname == NULL || encInfo->dest_image_fname == NULL)
    {
        printf("Error: File names not initialized\n");
        return e_failure;
    }
    // Src Image file open source file in read mode
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r");
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

        return e_failure;
    }

    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);
        fclose(encInfo->fptr_src_image);//closing file properly
        return e_failure;
    }

    // Stego Image file encode the secret file into destination file.bmp
    encInfo->fptr_dest_image = fopen(encInfo->dest_image_fname, "w");
    // Do Error handling
    if (encInfo->fptr_dest_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->dest_image_fname);
        //if the condtion fails then close the file and end the program
        fclose(encInfo->fptr_src_image);
        fclose(encInfo->fptr_secret);
        printf("\033[31mError is occuring here while closing in encoding\033[0m\n");
        return e_failure;
    }

    // No failure return e_success
    return e_success;
}
/*this function will help to find the source image size*/
Status check_capacity(EncodeInfo *encInfo)
{
    //get the image size and store into buffer
    uint image_size=get_image_size_for_bmp(encInfo->fptr_src_image);
    //store the secret file size into secret file
    encInfo->size_secret_file=get_file_size(encInfo->fptr_secret);
    if(image_size > 16+32+32+32+(encInfo->size_secret_file*8) )
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
}
/*this function will help to copy 54 bytes from source file to destination file*/
Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    //for reading the bytes from file first rewind the cursor to starting point
    rewind(fptr_src_image);
    char imageBuffer[54];
    //read the bytes from source image and store it into image buffer
    fread(imageBuffer,54,1,fptr_src_image);
    //write the bytes from image buffer to destination image
    fwrite(imageBuffer,54,1,fptr_dest_image);
    //comapre the size of both source image and destination image
    if(ftell(fptr_src_image)==ftell(fptr_dest_image))
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }

}
/*this function will encode the magic string "*#" for destination file it will behave as key verification*/
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    char imageBuffer[8];
    int len = strlen(magic_string);
    for(int i=0;i<len;i++)
    {
        //read 32 bytes from source image
        fread(imageBuffer,8,1,encInfo->fptr_src_image);
        encode_byte_to_lsb(magic_string[i],imageBuffer);
        //write the modified 8 bytes into destination image
        fwrite(imageBuffer,8,1,encInfo->fptr_dest_image);
    }
    if(ftell(encInfo->fptr_src_image)==ftell(encInfo->fptr_dest_image))
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
}
/*this function will enode the secret file extn size into destination file*/
Status encode_secret_file_extn_size(int size, EncodeInfo *encInfo)
{
    char imageBuffer[32];
    //read 32 bytes from source image
    fread(imageBuffer,32,1,encInfo->fptr_src_image);
    encode_size_to_lsb(size ,imageBuffer);
    //write the modified 32 bytes into destination image
    fwrite(imageBuffer,32,1,encInfo->fptr_dest_image);
    if(ftell(encInfo->fptr_src_image)==ftell(encInfo->fptr_dest_image))
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
}
/*this function will enode the secret file extn into destination file*/
Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
     char imageBuffer[8];
     int len=strlen(file_extn);
    for(int i=0;i<len;i++)
    {
        //read 8 bytes from source image
        fread(imageBuffer,8,1,encInfo->fptr_src_image);
        //encode one byte of secret data into lsb of length of file extn times
        encode_byte_to_lsb(file_extn[i],imageBuffer);
        //write the modified 8 bytes into destination image
        fwrite(imageBuffer,8,1,encInfo->fptr_dest_image);
    }
    if(ftell(encInfo->fptr_src_image)==ftell(encInfo->fptr_dest_image))
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
}
/*this function will enode the secret file size into destination file*/
Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    char imageBuffer[32];
    //read 32 bytes from source image
    fread(imageBuffer,32,1,encInfo->fptr_src_image);
    //send the file size and image buffer to encode the size to lsb bits
    encode_size_to_lsb(file_size ,imageBuffer);
    //write 32 bytes to destination image
    fwrite(imageBuffer,32,1,encInfo->fptr_dest_image);
    if(ftell(encInfo->fptr_src_image)==ftell(encInfo->fptr_dest_image))
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
}
/*this function will enode the secret file data into destination file*/
Status encode_secret_file_data(EncodeInfo *encInfo)
{
    //for reading the bytes from file first rewind the cursor to starting point
    rewind(encInfo->fptr_secret);
    //create a buffer to stor the entire secret file data
    char secret_file_data[encInfo->size_secret_file];
    //read the whole secret file into the buffer
    fread(secret_file_data,encInfo->size_secret_file,1,encInfo->fptr_secret);
    char imageBuffer[8];
    for(int i=0;i<encInfo->size_secret_file;i++)
    {
        //read 8 bytes from source image
        fread(imageBuffer,8,1,encInfo->fptr_src_image);
        //encode one byte of secret data into lsb of 8 image bytes
        encode_byte_to_lsb(secret_file_data[i],imageBuffer);
        //write the modified 8 bytes into destination image
        fwrite(imageBuffer,8,1,encInfo->fptr_dest_image);   
    }
    //compare the source image and destn image's file pointer
    if(ftell(encInfo->fptr_src_image)==ftell(encInfo->fptr_dest_image))
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
}
/*copy the remainnig data perfectly from dource file to destination file*/
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    char ch;
    while((fread(&ch,1,1,fptr_src)) != 0)
    {
        //write the data which is remaining into the destination file
        fwrite(&ch,1,1,fptr_dest);
    }
    //compare the source and destination file bytes
    if(ftell(fptr_src)==ftell(fptr_dest))
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
}
/*Encode the data into destination file byte by byte*/
Status encode_byte_to_lsb(char data, char *image_buffer)
{
    for(int i=0;i<8;i++)
    {
        //extract the i'th bit from data using right shifting operator and masking with 1
        uint ch = (data>>i)&1;
        //clear the lsb of current byte in image_buffer
        image_buffer[i]=(image_buffer[i]&(~1));
        //set the lsb of current byte with the extracted bit ch
        image_buffer[i]|=ch;
    }
    return e_success;
}

Status encode_size_to_lsb(int size, char *image_buffer)
{
    for(int i=0;i<32;i++)
    {
        //extract ith bit from size and right shifting it and mask with 1
        uint ch = (size>>i)&1;
        //clear the lsb of current byte in image_buffer
        image_buffer[i]=(image_buffer[i]&(~1));
        //set the lsb of current byte with the extracted bit ch
        image_buffer[i]|=ch;
    }
    return e_success;   
}

Status do_encoding(EncodeInfo *encInfo)
{
    //step 1: call the open files function
    if((open_files(encInfo))==e_failure)
    {
        printf("\033[31mInsufficient credentials on file opening encoding\033[0m\n");
        return e_failure;
    }
    else
    {
        printf("\033[32mSuccess on File open\033[0m\n");
    }
    //step 2: call the check capacity function
    if(check_capacity(encInfo)==e_failure)
    {
        printf("\033[31mInsufficient credentials on check capacity\033[0m\n");
        return e_failure;
    }
    else
    {
        printf("\033[32mSuccess on checking capacity\033[0m\n");
    }
    //step 3: call the copy_bmp_header function
    if(copy_bmp_header(encInfo->fptr_src_image,encInfo->fptr_dest_image)==e_failure)
    {
        printf("\033[0mInsufficient credentials on copy bmp header\033[0m\n");
        return e_failure;
    }
    else
    {
        printf("\033[32mSuccess on copying header files\033[0m\n"); 
    }
    //step 4: call the encode magic string function
    if(encode_magic_string(MAGIC_STRING,encInfo) == e_failure)
    {
        printf("\033[31mInsufficient credentials for encode magic string\033[0m\n");
        return e_failure;
    }
    else
    {
        printf("\033[32mSuccess on encoding_magic_string\033[0m\n"); 
    }
    //step 5: call the encode_secret_file_extn_size function
    if(encode_secret_file_extn_size(strlen(encInfo->extn_secret_file),encInfo) != e_success)
    {
        printf("\033[31mInsufficient credentials for encoding secret file extn size\033[0m\n");
        return e_failure;
    }
    else
    {
        printf("\033[32mSuccess on encode_secret_file_extn_size\033[0m\n"); 
    }
    //step 6: call the encode_secret_file_extn function
    if(encode_secret_file_extn(encInfo->extn_secret_file, encInfo) != e_success)
    {
        printf("\033[31mInsufficient credentials for encodeing secret file extn\033[0m\n");
        return e_failure;
    }
    else
    {
        printf("\033[32mSuccess on encode_secret_file_extn\033[0m\n"); 
    }
    //step 7: call the encode_secret_file_size function
    if(encode_secret_file_size(encInfo->size_secret_file, encInfo) != e_success)
    {
        printf("\033[31mInsufficient credentials on encode secret file size\033[0m\n");
        return e_failure;
    }
    else
    {
        printf("\033[32mSuccess on encode_secret_file_size\033[0m\n"); 
    }
    //step 8: call the encode_secret_file_data function
    if(encode_secret_file_data(encInfo) != e_success)
    {
        printf("\033[31mInsufficient credentials for secret file data\033[0m\n");
        return e_failure;
    }
    else
    {
        printf("\033[32mSuccess on encode_secret_file_data\033[0m\n"); 
    }
    //step 9: call the copy_remaining_img_data function
    if(copy_remaining_img_data(encInfo->fptr_src_image,encInfo->fptr_dest_image) != e_success)
    {
        printf("\033[31mInsufficient credentials for copying rem data\033[0m\n");
        return e_failure;
    }
    else
    {
        printf("\033[32mSuccess on copy_remaining_img_data\033[0m\n"); 
    }
    return e_success;

}
    