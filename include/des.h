#ifndef DES_H
#define DES_H

void des_encrypt_file(const char* input, const char* output, const uint8_t* key);

void des_decrypt_file(const char* input, const char* output, const uint8_t* key);

#endif