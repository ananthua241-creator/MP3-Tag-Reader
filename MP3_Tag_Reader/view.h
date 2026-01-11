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
#ifndef VIEW_H
#define VIEW_H
#include "types.h"

typedef struct _ViewInfo
{
    char *mp3_fname;//MP3 file
    FILE *fptr_mp3;
    char mp3_tag[5];
    unsigned int mp3_size;
    char *content;

} ViewInfo;

OperationType check_operation_type(char *argv[]);//checks the operation

Status read_and_validate_view_args(int argc, char *argv[], ViewInfo *vInfo);//validation of arguments

Status do_view(ViewInfo *vInfo);//displays the data

Status open_files(ViewInfo *vInfo);//open the files in read mode

Status skip_header(FILE *fptr_mp3);//skips the 1st 10 bytes

Status mp3_tag(ViewInfo *vInfo);//creating tag

Status mp3_size(ViewInfo *vInfo);//reads the size

Status conversion(ViewInfo *vInfo);//converts  big-endian to little-endian byte order

Status skip_flag(FILE *fptr_mp3);//skips the flag bytes

Status read(ViewInfo *vInfo);//reads the actual text/content of the current MP3 ID3 frame into memory.

#endif
