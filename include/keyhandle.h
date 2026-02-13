#ifndef KEYHANDLE_H
#define KEYHANDLE_H

int aes_encryption_key_handle(uint8_t* aes_key);

int aes_decryption_key_handle(uint8_t* aes_key);

int des_encryption_key_handle(uint8_t* des_key);

int des_decryption_key_handle(uint8_t* des_key);

#endif