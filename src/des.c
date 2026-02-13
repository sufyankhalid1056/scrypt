#include <stdint.h> // uint8_t and size_t type definition
#include <stdlib.h> 
#include <stdio.h> 
#include <string.h>
#include <openssl/des.h> // openssl/des.h library
#include "../include/des.h"
#include "../include/padding.h"
#include "../include/filesigns.h"

#define BLOCK_SIZE 8

// encryption of one 8 bytes long block
void des_encrypt_block(const uint8_t* plaintext, uint8_t* ciphertext, const uint8_t* key)
{
    DES_set_odd_parity((DES_cblock*)key);
    DES_key_schedule ks;
    DES_cblock key_block;

    memcpy(key_block, key, sizeof(DES_cblock));

    DES_set_key((const_DES_cblock*)key_block, &ks);

    DES_ecb_encrypt((const_DES_cblock*)plaintext, (const_DES_cblock*)ciphertext, &ks, DES_ENCRYPT);   
}

// encrypting files
void des_encrypt_file(const char* input, const char* output, const uint8_t* key)
{
    printf("Opening Files....\n");

    FILE* src = fopen(input, "rb");
    FILE* des = fopen(output, "wb");

    if  (!src || !des)
    {
        printf("Error opening files.");
        return;
    }
    
    printf("Files opened....\n");

    uint8_t plaintext[BLOCK_SIZE];
    uint8_t ciphertext[BLOCK_SIZE];
    size_t read_bytes;

    printf("Reading Bytes....\n");
    printf("Encryption Started....\n");

    // reading bytes and encrypting the file block by block
    while ((read_bytes = fread(plaintext, 1, BLOCK_SIZE, src)) > 0)
    {
        // padding the block if it is last block of file
        if (read_bytes < BLOCK_SIZE)
        {
            memset(plaintext + read_bytes, 0, BLOCK_SIZE - read_bytes);
            read_bytes = des_pad(plaintext, read_bytes);
        }

        // encrypting the the block 
        des_encrypt_block(plaintext, ciphertext, key);

        // writing encrypted block to output file 
        fwrite(ciphertext, 1, BLOCK_SIZE, des);
    }

    printf("File Encrypted....\n");
    printf("Encrypted Bytes wrote....\n");
    printf("Closing files....\n");

    // closing files
    fclose(src);
    fclose(des);

    printf("Files Closed....\n");
}

// decryption of one 8 bytes long block
void des_decrypt_block(const uint8_t* ciphertext, uint8_t* plaintext, const uint8_t* key)
{
    DES_key_schedule ks;
    DES_cblock key_block;

    memcpy(key_block, key, sizeof(DES_cblock));

    DES_set_key((const_DES_cblock*)key_block, &ks);

    DES_ecb_encrypt((const_DES_cblock*)ciphertext, (const_DES_cblock*)plaintext, &ks, DES_DECRYPT);
}

// decrypting files
void des_decrypt_file(const char* input, const char* output, const uint8_t* key)
{
    // buffers to check for filesigns
    uint8_t signsbuffere[BLOCK_SIZE]; // encrypted buffer
    uint8_t signsbufferd[BLOCK_SIZE]; // decrypted buffer

    printf("Opening Files....\n");

    FILE* src = fopen(input, "rb");
    if  (!src)
    {
        printf("Error opening files.");
        return;
    }
    
    // checking for filesign if user didn't mentioned the type of output file 
    if (strchr(output, '.') == NULL)
    {
        // reading first block to check for filesign
        fread(signsbuffere, 1, BLOCK_SIZE, src);
        // decrypting that block
        des_decrypt_block(signsbuffere, signsbufferd, key);
        // storing file extension in fileext variable
        char* fileext = check_file_sign(signsbufferd);
        // modifying outputfilename according to filetype checked
        sprintf((char*)output, "%s%s", output, fileext);
        // returning to start of file
        rewind(src);
    }

    FILE* des = fopen(output, "wb");
    if  (!des)
    {
        printf("Error opening files.");
        return;
    }

    printf("Files opened....\n");

    uint8_t plaintext[BLOCK_SIZE];
    uint8_t ciphertext[BLOCK_SIZE];
    size_t read_bytes;

    printf("Reading Bytes....\n");
    printf("Decryption Started....\n");

    // reading bytes and decrypting file block by block
    while ((read_bytes = fread(ciphertext, 1, BLOCK_SIZE, src)) > 0)
    {
        // decrypting the block
        des_decrypt_block(ciphertext, plaintext, key);

        // unpadding the block if it is last block of file
        if(feof(src))
        {
            read_bytes = des_unpad(plaintext, BLOCK_SIZE);
        }

        // writing the decrypted block to output file
        fwrite(plaintext, 1, BLOCK_SIZE, des);
    }

    printf("File Decrypted....\n");
    printf("Decrypted Bytes wrote....\n");
    printf("Closing files....\n");

    // closing files
    fclose(src);
    fclose(des);

    printf("Files Closed....\n");
}