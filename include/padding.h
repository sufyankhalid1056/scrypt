#ifndef PADDING_H
#define PADDING_H

size_t des_pad(uint8_t* buffer, size_t data_len);

size_t des_unpad(uint8_t* buffer, size_t data_len);

size_t aes_pad(uint8_t* buffer, size_t data_len);

size_t aes_unpad(uint8_t* buffer, size_t data_len);

#endif