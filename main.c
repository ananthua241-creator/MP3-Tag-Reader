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
#include <stdio.h>
#include "view.h"
#include "edit.h"
#include <string.h>
#include <stdlib.h>

OperationType check_operation_type(char *argv[])
{
    if (strcmp(argv[1], "-v") == 0)//view
    {
        return e_view;
    }
    else if (strcmp(argv[1], "-e") == 0)//edit
    {
        return e_edit;
    }
    else if (strcmp(argv[1], "-h") == 0)//help
    {
        return e_help;
    }
    else
    {
        return e_unsupported;
    }
}

int main(int argc, char *argv[])
{
    int res = check_operation_type(argv);

    if (res == e_view)
    {
        ViewInfo vInfo;

        if (read_and_validate_view_args(argc, argv, &vInfo) == e_success)
        {
            do_view(&vInfo);
        }
        else
        {
            printf("Validation Unsuccessfull\n");
            return e_failure;
        }
    }
    else if (res == e_edit)
    {
        
        if (read_and_validate_edit_args(argc, argv) == e_success)
        {
            printf("\n⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝ EDITING  ⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝\n");
            do_edit(argv[2], argv[3], argv[4]);
        }
        else
        {
            printf("Validation Unsuccessfull\n");
            return e_failure;
        }
    }
    else if (res == e_help)
    {
        printf("1. -v => To view mp3 file contents\n");
        printf("2. -e => To edit mp3 file contents\n");
        printf("\t2.1 -t => To edit song title\n");
        printf("\t2.2 -a => To edit artist name\n");
        printf("\t2.3 -A => To edit album name\n");
        printf("\t2.4 -y => To edit song year\n");
        printf("\t2.5 -g => To edit song genre\n");
        printf("\t2.6 -c => To edit comment\n");
    }
    else
    {
        printf("Pass correct arguments\n");
        printf("To view : ./a.out -v mp3_file_name\n");
        printf("To edit : ./a.out -e -t/-a/-A/-g/-y/-c new_data mp3_file_name\n");
        printf("For help: ./a.out -h\n");
    }

    return 0;
}
