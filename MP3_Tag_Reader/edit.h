/*
Name        : ANANTHU A 
Date        : 24-12-2025
Project     : MP3 Tag Reader

Description :This project is a command-line based MP3 metadata viewer and editor developed using the C programming language. 
It allows users to view and modify ID3 metadata tags such as Title, Artist, Album, and Year by reading MP3 files in binary mode.
The program follows a modular approach with separate components for viewing and editing operations and uses a temporary file 
mechanism to safely update metadata without corrupting the original MP3 file. The project demonstrates effective use of file handling, 
structures, and command-line arguments in C.
*/
#ifndef EDIT_H
#define EDIT_H

#include "types.h"

/* Function Prototypes */

Status read_and_validate_edit_args(int argc, char *argv[]);//validation of arguments
Status do_edit(char *option, char *new_data, char *filename);//Editing the existing data into user input data
int conversion_edit(int size);//Converts the MP3 frame size from big-endian to little-endian byte order

#endif  
