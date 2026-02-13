#include <stdio.h>
#include <conio.h>
#include <stdint.h> // uint8_t type definition
#include <getopt.h> // getting options gor encryption and decryption
#include "../include/aes.h" // AES encryption/decryption
#include "../include/des.h" // DES encryption/decryption
#include "../include/keyhandle.h"

#define DES_BLOCK_SIZE 8 
#define AES_BLOCK_SIZE 16

int main(int argc, char* argv[])
{
    printf("\n\n--------------------------------------------\n");
    printf(" -----   -----   -----   \\     /   -------\n");
    printf("|       |        |    |   \\   /       |   \n");
    printf(" -----  |        |----     \\ /        |   \n");
    printf("      | |        | \\        |         |    \n");
    printf(" -----   -----   |  \\       |         |    \n");
    printf("--------------------------------------------\n\n\n");
    
    // Checking for cmd args
    if (argc != 4)
    {
        printf("Usage: ./scrypt -e|d inputfile outputfile");
        return 1;
    }

    // getting options -e(encryption) or -d(decryption)
    int opt;
    int encrypt = 0, decrypt = 0;
    while ((opt = getopt(argc, argv, "ed")) != -1)
    {
        switch (opt)
        {
        case 'e':
            encrypt = 1;
            break;
        case 'd':
            decrypt = 1;
            break;
        default:
            printf("Usage: ./scrypt -e|d inputfile outputfile");
            return 2;
        }
    }

    char* input = argv[2]; // input or source file name
    char* output = argv[3]; //output or destination file name
    int aes = 0, des = 0; //flags for aes and des algorithms
    char alg; 
    
    // for getting input for algorithm selection

    printf("Enter Algorithm you want to proceed with: \n1.AES \n2.DES\n");
    printf("Press 1 or 2 to cotinue\n");
    alg = getche();
    printf("\n");

    //raising appropriate algorithm flag based on user choice
    switch (alg)
    {
        case '1':
            aes = 1;
            break;
        case '2':
            des = 1;
            break;
        default:
            printf("Invalid Choice!");
            return 3;
    }

    uint8_t des_key[DES_BLOCK_SIZE]; // des_key 8 bytes
    uint8_t aes_key[AES_BLOCK_SIZE]; // aes_key 16 bytes
    
    // return error if both flags selected
    if (encrypt && decrypt)
    {
        printf("Error: Can't specify both -e and -d at once!");
        return 4;
    }
    else if (encrypt) // encryption 
    {
        if (aes) // aes 
        {
            if (aes_encryption_key_handle(aes_key)) // call to aes_key_handle function
            {
                aes_encrypt_file(input, output, aes_key); // encrypting file using aes
                return 0;
            }
        }
        else if (des) // des
        {
            if (des_encryption_key_handle(des_key)) // call to des_key_handle function
            {
                des_encrypt_file(input, output, des_key); // encrypting file using des
                return 0;
            }
        }
    }
    else if (decrypt) // decryption
    {
        if (aes) // des
        {
            if (aes_decryption_key_handle(aes_key)) // call to aes_key_handle function
            {
                aes_decrypt_file(input, output, aes_key); // decrypting file using aes
                return 0;
            }
        }
        else if(des)
        {
            if (des_decryption_key_handle(des_key)) // call to des_key_handle function
            {
                des_decrypt_file(input, output, des_key); // decrypting file using des
                return 0;
            }
        }
    }
    else // raising error if option not selected in cmd args
    {
        printf("Must specify one option -e|d");
        return 5;
    }

    return 6;
}