#include <stdio.h>
#include <stdint.h> // uint8_t and size_t type definition
#include <stdlib.h> 
#include <string.h>
#include <openssl/aes.h> // openssl/aes.h library
#include "../include/aes.h"
#include "../include/padding.h"
#include "../include/filesigns.h"

#define BLOCK_SIZE 16

// encryption of one 16 bytes long block
void aes_encrypt_block(const uint8_t* plaintext, const uint8_t* ciphertext, const uint8_t* key)
{
    AES_KEY encrypt_key;

    AES_set_encrypt_key((const unsigned char*)key, 128, &encrypt_key);

    AES_ecb_encrypt((const unsigned char*)plaintext, (unsigned char*)ciphertext, &encrypt_key, AES_ENCRYPT);
}

// encrypting files
void aes_encrypt_file(const char* input, const char* output, const uint8_t* key)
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
    printf("Encryption Started....");

    // reading bytes and encrypting the file block by block
    while ((read_bytes = fread(plaintext, 1, BLOCK_SIZE, src)) > 0)
    {
        // padding the block if it is last block of file
        if (read_bytes < BLOCK_SIZE)
        {
            memset(plaintext + read_bytes, 0, BLOCK_SIZE - read_bytes);
            read_bytes = aes_pad(plaintext, read_bytes);
        }

        // encrypting the the block 
        aes_encrypt_block(plaintext, ciphertext, key);

        // writing encrypted block to output file 
        fwrite(ciphertext, 1, BLOCK_SIZE, des);
    }

    printf("\nFile Encrypted....\n");
    printf("Encrypted Bytes wrote....\n");
    printf("Closing files....\n");

    // closing files
    fclose(src);
    fclose(des);

    printf("Files Closed....\n");
}

// decryption of one 16 bytes long block
void aes_decrypt_block(const uint8_t* ciphertext, const uint8_t* plaintext, const uint8_t* key)
{
    AES_KEY decrypt_key;

    AES_set_decrypt_key((const unsigned char*)key, 128, &decrypt_key);

    AES_ecb_encrypt((const unsigned char*)ciphertext, (unsigned char*)plaintext, &decrypt_key, AES_DECRYPT);
}

// decrypting files
void aes_decrypt_file(const char* input, const char* output, const uint8_t* key)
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
        aes_decrypt_block(signsbuffere, signsbufferd, key);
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
        aes_decrypt_block(ciphertext, plaintext, key);

        // unpadding the block if it is last block of file
        if(feof(src))
        {
            read_bytes = aes_unpad(plaintext, BLOCK_SIZE);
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