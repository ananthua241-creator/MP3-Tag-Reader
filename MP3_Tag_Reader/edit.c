#include <stdio.h>
#include "view.h"
#include "edit.h"
#include <string.h>
#include <stdlib.h>

int conversion_edit(int size)
{
    unsigned char *ptr = (unsigned char *)&size;
    unsigned char temp;

    temp   = ptr[0];
    ptr[0] = ptr[3];
    ptr[3] = temp;

    temp   = ptr[1];
    ptr[1] = ptr[2];
    ptr[2] = temp;

    return size;
}

Status read_and_validate_edit_args(int argc, char *argv[])
{
    if (argc != 5)
    {
        printf("Pass correct arguments\n");
        printf("To view : ./a.out -v mp3_file_name\n");
        printf("To edit : ./a.out -e -t/-a/-A/-g/-y/-c new_data mp3_file_name\n");
        printf("For help: ./a.out -h\n");
        return e_failure;
    }
    else if (strstr(argv[2], "-g") != NULL || strstr(argv[2], "-y") != NULL ||strstr(argv[2], "-c") != NULL ||
             strstr(argv[2], "-t") != NULL || strstr(argv[2], "-a") != NULL || strstr(argv[2], "-A") != NULL)
    {
        return e_success;
    }
    else
    {
        printf("Pass correct arguments\n");
        printf("To view : ./a.out -v mp3_file_name\n");
        printf("To edit : ./a.out -e -t/-a/-A/-g/-y/-c new_data mp3_file_name\n");
        printf("For help: ./a.out -h\n");
        return e_failure;
    }
}

Status do_edit(char *option, char *new_data, char *filename)
{
    char frame_id[5] = {0};

    if (strcmp(option, "-t") == 0)
        strcpy(frame_id, "TIT2");
    else if (strcmp(option, "-a") == 0)
        strcpy(frame_id, "TPE1");
    else if (strcmp(option, "-A") == 0)
        strcpy(frame_id, "TALB");
    else if (strcmp(option, "-y") == 0)
        strcpy(frame_id, "TYER");
    else if (strcmp(option, "-c") == 0)
        strcpy(frame_id, "COMM");
    else if (strcmp(option, "-g") == 0)
        strcpy(frame_id, "TCON");
    else
    {
        return e_failure;
    }

    FILE *fp = fopen(filename, "r");
    if (fp == NULL)
    {
        printf("ERROR: File not present\n");
        return e_failure;
    }

    FILE *temp = fopen("temp.mp3", "w");
    if (temp == NULL)
    {
        printf("ERROR: Temp File not present\n");
        return e_failure;
    }

    char buffer[10];
    if(fread(buffer, 1, 10, fp) != 10)//read ID3  header
    {
        printf("Failed to read MP3 header\n");
        fclose(fp);
        fclose(temp);
    }
    fwrite(buffer, 1, 10, temp);//writes to temp file

    while (1)
    {
        char mp3_tag[5] = {0};
        fread(mp3_tag, 1, 4, fp);//reads tag
        mp3_tag[4] = '\0';

        int size;
        unsigned char flag[2];
        int r_size;

        fread(&r_size, 1, 4, fp);
        fread(flag, 1, 2, fp);

        size = conversion_edit(r_size);

        if (strcmp(mp3_tag, frame_id) == 0)
        {
            fwrite(mp3_tag, 1, 4, temp);//stores tag into temp

            int new_size = strlen(new_data) + 1;
            int c_size   = conversion_edit(new_size);

            fwrite(&c_size, 1, 4, temp);
            fwrite(flag, 1, 2, temp);

            unsigned char null_flag;
            fread(&null_flag, 1, 1, fp);//reads null value
            fwrite(&null_flag, 1, 1, temp);//writes null value

            fwrite(new_data, 1, new_size - 1, temp);
            fseek(fp, size - 1, SEEK_CUR);//skiping old content

            int ch;
            while ((ch = fgetc(fp)) != EOF)
            {
                fputc(ch, temp);//copy remaining data
            }
            printf("\nINFO : Successfully Edited\n");
            break;
        }
        else
        {
            fwrite(mp3_tag, 1, 4, temp);
            fwrite(&r_size, 4, 1, temp);
            fwrite(flag, 1, 2, temp);

            for (int j = 0; j < size; j++)
            {
                int c = fgetc(fp);
                if (c == EOF)
                    break;

                fputc(c, temp);
            }
        }
    }

    fclose(fp);//close MP3 file
    fclose(temp);//close temp file

    remove(filename);//removeing original file
    rename("temp.mp3", filename);//renaming temp file as original file

    return e_success;
}
