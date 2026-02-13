#include <stdint.h>
#include <string.h>
#include "../include/padding.h"

#define BLOCK_SIZE 8
#define AES_BLOCK_SIZE 16

// padding the block for des encryption
size_t des_pad(uint8_t* buffer, size_t data_len)
{
    if (data_len % BLOCK_SIZE == 0)
    {
        return data_len;
    }

    size_t pad_len = BLOCK_SIZE - (data_len % BLOCK_SIZE);

    if (data_len + pad_len > BLOCK_SIZE * 1024)
    {
        return data_len; 
    }

    for(size_t i = 0; i < pad_len; i++)
    {
        buffer[data_len + i] = (uint8_t)pad_len;
    }
    return data_len + pad_len;
}

// unpadding for des decryption 
size_t des_unpad(uint8_t* buffer, size_t data_len)
{
    if (data_len == 0)
    {
        return 0;  // No data to unpad
    }

    uint8_t pad_len = buffer[data_len - 1];

    if (pad_len > BLOCK_SIZE || pad_len == 0)
    {
        return pad_len;
    }

    for (size_t i = 0; i < pad_len; i++)
    {
        if (buffer[data_len - 1 - i] != pad_len)
        {
            return data_len;
        }
    }

    return data_len - pad_len;
}

// padding for aes encryption
size_t aes_pad(uint8_t* buffer, size_t data_len)
{
    if (data_len % AES_BLOCK_SIZE == 0)
    {
        return data_len;
    }

    size_t pad_len = AES_BLOCK_SIZE - (data_len % AES_BLOCK_SIZE);

    if (data_len + pad_len > AES_BLOCK_SIZE * 1024)
    {
        return data_len; 
    }

    for(size_t i = 0; i < pad_len; i++)
    {
        buffer[data_len + i] = (uint8_t)pad_len;
    }
    return data_len + pad_len;
}

// unpadding for aes decryption
size_t aes_unpad(uint8_t* buffer, size_t data_len)
{
    if (data_len == 0)
    {
        return 0;  // No data to unpad
    }

    uint8_t pad_len = buffer[data_len - 1];

    if (pad_len > AES_BLOCK_SIZE || pad_len == 0)
    {
        return pad_len;
    }

    for (size_t i = 0; i < pad_len; i++)
    {
        if (buffer[data_len - 1 - i] != pad_len)
        {
            return data_len;
        }
    }

    return data_len - pad_len;
}