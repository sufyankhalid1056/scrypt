# SCRYPT
## A FILE ENCRYPTION/DECRYPTION TOOL
#### VIDEO DEMO: https://youtu.be/_N8ntlGHbEw?si=quHZUYPztaoNC6ih
#### DESCRIPTION:

Hello!
This is my final project for CS50X 2024!
This is a file ecnryption/decryption command line tool written in C Language.

#### Dependencies:

    This tool depends on following libraries:
        1.openssl/aes.h
        2.openssl/des.h
        3.openssl/rand.h
        4.conio.h
        5.stdint.h
        6.stdlib.h
        7.string.h

#### Project Structure:

    Project folder contains of two  direcrtories 

    1. src
    2. include

##### src:

    This directory contains 6 C files:
        1. main.c
        2. aes.c
        3. des.c
        4. keyhandle.c
        5. padding.c
        6. filesigns.c

##### include:

    This directory contains 5 C header files for above source code files:
        1. aes.h
        2. des.h
        3. keyhandle.h
        4. padding.h
        5. filesigns.h

#### Project working:

##### Usage: 

    Note: Your outputfilename for decrypted content should not contain any period in it.

    Usage: Encryption

![Usage for encryption](assets/1.png)

    Usage: Decryption

![Usage for decryption](assets/2.png)

    This runs the main function which handles command line arguments and mode (encryption or  decryption) based on option choosed (-e or -d) in cmd args.
    Then asks the user to select the algorithm for encryption/decryption (AES or DES).
    AES is most advanced algorithm and DES is bit older and less stronger than AES.

    Thats why i will recommend using AES. I have immplemented DES only to  get comfortable with the cryptography algorithms.

    AFter that, main function calls the keyhandling function from keyhandle.h and keyhandle.c files according to specified algorithm.
    It gives the user two choices if encryption selected:
        1.Enter custom key
        2.Secure random key

    If user chooses one this function asks the user to input the key as
    hexadecimal string.
    Else function calls the RAND_bytes from openssl/rand.h which geerates random bytes and stores them in key pointer variable.
    and return 1 on succes and 0 on failure.

    User must save that key as it is necessary for decryption.

    On time of decryption user can only input saved key with which he/she encrypted the file.

    If keyhandle function was succesful in gettig input or generating random bytes then the main function calls the encryption/decryption function based on algorithm choosed from aes.h/aes.c or des.h/des.c files.

    If encryption was selected then the  encryption function of both aes/des algorithms opens input and output files and reads a block of bytes from source files based on algorithm.

    Note: Block  Size is different for AES and DES.
        For AES it is 16 bytes.
        For DES it is 8 bytes.

    After reading each block this function encrypts the block using openssl/aes.h or openssl/des.h functions and key provided by the user and then writes encrypted block to output files.
    On reaching the last block  it checks whether the last block size is less than or equal to algorithm's block size.

    If it is less than block size than it calls the padding function from padding.h/padding.c based on algorithm and then writes the padded block to output file.
    Else it writes the the block to output file.

    In case of decryption, decryption functions from both algorithms open source file and read a block of bytes based on algorithm block size.
    And deccrypts it. Then it passes it to filesign  checking function from filesigns.h/filesigns.c which checks for  different file signatures and return the type of file if the file is of th supported type.
    Supported file types are:
        1 mp3
        2 jpeg
        3 png
        4 pdf
        5 zip
        6 exe(windows executable)

    If user hasn't mentioned the filetype in cmd args and file was of supported type then decryption function opens the ouputfiles by mentioning their types. If filetype was not supported this function opens the file with .bin extension.
    But if user has mentioned output filetype in cmd args then the file with provided name is opened.

    Then this function rewinds the fread to start of file to start actual deccryption. It reads source file block by block and decrypts each block using functions form openssl/aes.h or openssl/des.h functions and key provided by the user.

    When the last block of file is reached it unpads it using unpadding functions based on algorithm selected from padding.h/padding.c files.

    And writes each decrypted block to output files.

    This was SCRYPT!
    File Encryption/Decryption Tool!

    AES Encryption: 

![AES Encryption](assets/3.png)

    AES Decryption:

![AES Decryption](assets/4.png)

    DES Encryption: 

![DES Encryption](assets/5.png)

    DES Decryption:

![DES Decryption](assets/6.png)

    hello.png:

![hello.png](assets/7.png)

    dechello.png:

![dechello.png](assets/8.png)

    enchello.bin(encrypted file):

![enchello.bin](assets/9.png)

#### File Type Detection:

    This tool automatically detects some of the following mentioned filetypes on its own on the time of decryption when not specified by the user.
        1. mp3
        2. jpeg
        3. pdf
        4. png
        5. zip
        6. exe

    If filetype is other than that, and not mentioned by the user, then this tool automatically writes the decrypted bytes to .bin type file.

#### CONTACT:

    EMAIL:
        sufyankhalid1056@gmail.com
    GITHUB:
        sufyankhalid1056