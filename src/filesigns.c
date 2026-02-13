#include <stdio.h>
#include <stdint.h> // uint8_t type definition
#include <stdlib.h> 
#include <string.h> // memcmp()'s definition
#include "../include/filesigns.h" // custom header for current file

const uint8_t mp31[2] = {0xFF, 0xFB}; // mp3 signature
const uint8_t mp32[2] = {0xFF, 0xF3}; // mp3 signature
const uint8_t mp33[2] = {0xFF, 0xF2}; // mp3 signature
const uint8_t jpeg[3] = {0xFF, 0xD8, 0xFF};   // jpeg signature
const uint8_t png[8] = {0x89, 0x50, 0x4E, 0x47, 0x0D, 0x0A, 0x1A, 0x0A}; // png signature
const uint8_t pdf[5] = {0x25, 0x50, 0x44, 0x46, 0x2D}; // pdf signature
const uint8_t zip[4] = {0x50, 0x4B, 0x03, 0x04}; // zip signature
const uint8_t exe[2] = {0x4D, 0x5A}; // exe signature

char* check_file_sign(uint8_t* buffer)
{
    // Checking for different file signatures
    if (memcmp(buffer, mp31, sizeof(mp31)) == 0 || memcmp(buffer, mp32, sizeof(mp32)) == 0 || memcmp(buffer, mp33, sizeof(mp33)) == 0)
    {
        return ".mp3";
    }
    else if(memcmp(buffer, jpeg, sizeof(jpeg)) == 0)
    {
        return ".jpeg";
    }
    else if(memcmp(buffer, png, sizeof(png)) == 0)
    {
        return ".png";
    }
    else if(memcmp(buffer, pdf, sizeof(pdf)) == 0)
    {
        return ".pdf";
    }
    else if(memcmp(buffer, zip, sizeof(zip)) == 0)
    {
        return ".zip";
    }
    else if(memcmp(buffer, exe, sizeof(exe)) == 0)
    {
        return ".exe";
    }
    else
    {
        return ".bin";
    }
}