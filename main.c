/*
|---------------------------------------------------------------------------------------------------------------|
|                                           STEGNOGRAPHY PROJECT                                                |
|---------------------------------------------------------------------------------------------------------------|   
|              NAME : KASAVARAJAPETA PREATAM               |                  ADM_NO : 25040_064                |
|---------------------------------------------------------------------------------------------------------------|
|              BATCH_NO : 25040_B                          |                  DATE : 17/03/2026                 |
|---------------------------------------------------------------------------------------------------------------|
|   DESCRIPTION: Concealing the file with another file is known as steganography(encode/decode) the data        |
|---------------------------------------------------------------------------------------------------------------|
|                                                ENCODING:                                                      |
|   This entire project is about to encode or decode the given secret text into lsb of seperate picture         |
|   it means we need 1 byte for encoding 1 bit to the picture so if we make only one bit from each byte         |
|   then if we compare the source and destination file no colour change happens but the encoded data also       |
|   hidden into destination file.                                                                               |
|---------------------------------------------------------------------------------------------------------------|
|                                                 DECODING:                                                     |
|    For decoding part we need to extract the hidden data from the destination decoded file and that we         |
|    need to extract the bits using the bitwise operators and store into the output file.                       |
|---------------------------------------------------------------------------------------------------------------|
|                                     CONCEPTS USED                                                             |
|---------------------------------------------------------------------------------------------------------------|
|                               1.--->Datatypes(printf,scanf.....)                                              |
|                               2.--->if condtitions(if,else if,else),break and continue                        |
|                               3.--->Loops(for,while)                                                          |
|                               4.--->strings                                                                   |
|                               5.--->1D arrays                                                                 |
|                               6.--->Functions                                                                 |
|                               7.--->Pointers                                                                  |
|                               8.--->stdio                                                                     |
|                               9.--->Structures & typedef's                                                    |
|                              10.--->File I/O                                                                  |
|                              11.--->Command line arguments                                                    |
|                              12.--->Bitwise operations & preprocessors                                        |
|                           these are the 12 concepts included in this project                                  |
|---------------------------------------------------------------------------------------------------------------|
*/
#include <stdio.h>
#include <string.h>
#include<unistd.h>
#include "encode.h"
#include "decode.h"
#include "types.h"
OperationType check_operation_type(char *);

int main(int argc, char *argv[])
{
    if(argc<2)
    {
        printf("\033[31mError : We need atleast 3 arguments for encoding/decoding\033[0m\n");
        printf("\033[31mError : if you want to know the instructions carefully then type ./a.out --help\033[0m\n");
        return e_failure;
    }
    if((check_operation_type(argv[1]))==e_unsupported)
    {
        printf("\033[31mError : we need -e for encding  or -d for decoding\033[0m\n");
        return e_failure;
    }
    if(argc==2 && (check_operation_type(argv[1]))==e_help)
    {
        printf("-----------------------------------------------------------------------------\n");
        printf("|                              \033[32mHELP MENU\033[0m                                    |\n");
        printf("-----------------------------------------------------------------------------\n");
        printf("|        1. -e  --->  for encoding the file                                  |\n");
        printf("|        2. -d  --->  for decoding thr file                                  |\n");
        printf("|  \033[33mFor encoing the image below instructions need to follow\033[0m                   |\n");
        printf("|  ./a.out -e beautiful.bmp secret.txt stego.bmp[optional]                   |\n");
        printf("|  \033[33mFor decoing the image below instructions need to follow\033[0m                   |\n");
        printf("|  ./a.out -d stego.bmp(dest file) output       [optional]                   |\n");
        printf("|                                                                            |\n");
        printf("-----------------------------------------------------------------------------\n");
        return e_failure;
    }
    
    EncodeInfo encInfo;
    if((check_operation_type(argv[1])==e_encode) && read_and_validate_encode_args(argv,&encInfo)==e_failure)
    {
        printf("\033[31mError : we need to read and validate the encoding arguments\033[0m\n");
        return e_failure;
    }
    
    if((check_operation_type(argv[1]))==e_encode)
    {
        if(do_encoding(&encInfo)==e_success)
        {
            printf("\033[33mAll the requirements met successfully for encoding\033[0m\n");
            return 0;
        }
        else
        {
            return e_failure;
        }
        
    }

    DecodeInfo decInfo;
    if((check_operation_type(argv[1])==e_decode) && read_and_validate_decode_args(argv,&decInfo)==e_failure)
    {
       return e_failure;
    }
    if((check_operation_type(argv[1]))==e_decode)
    {
        if(do_decoding(&decInfo)==e_success)
        {
            save_progress_animation();
            printf("\033[33mAll the requirements met successfully for decoding\033[0m\n");
            return 0;
        }
        else
        {
            return e_failure;
        }
        
    }
}
OperationType check_operation_type(char *symbol)
{
    if(strcmp(symbol, "-e") == e_failure )
    {
        return e_encode;
    }
    if (strcmp(symbol, "-d") == e_failure )
    {
        return e_decode;
    }
    if (strcmp(symbol, "--help") == e_failure )
    {
        return e_help;
    }
    return e_unsupported;
}
