#ifndef AES_H
#define AES_H

void aes_encrypt_file(const char* input, const char* output, const uint8_t* key);

void aes_decrypt_file(const char* input, const char* output, const uint8_t* key);

#endif