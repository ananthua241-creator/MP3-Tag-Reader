#include <stdio.h>
#include "view.h"
#include <string.h>
#include <stdlib.h>

Status read_and_validate_view_args(int argc, char *argv[], ViewInfo *vInfo)
{
    if (argc != 3)
    return e_failure;
    if(strstr(argv[2],".mp3") != NULL)
    vInfo->mp3_fname=argv[2];
    else
    return e_failure;

    return e_success;
}

Status open_files(ViewInfo *vInfo)
{
    vInfo->fptr_mp3=fopen(vInfo->mp3_fname,"r");
    if (vInfo->fptr_mp3 == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", vInfo->mp3_fname);
        return e_failure;
    }
    return e_success;
}
Status skip_header(FILE *fptr_mp3)
{
    char buffer[15];

    if (fptr_mp3 == NULL)
    {
        return e_failure;
    }

    rewind(fptr_mp3);
    fread(buffer, 1, 10, fptr_mp3);
    return e_success;
}
Status mp3_tag(ViewInfo *vInfo)
{
    fread(vInfo->mp3_tag,1,4,vInfo->fptr_mp3);
    
    vInfo->mp3_tag[4] = '\0';
    return e_success;
}
Status mp3_size(ViewInfo *vInfo)
{
    unsigned int size = 0;
    fread(&size, 1, 4, vInfo->fptr_mp3);
    vInfo->mp3_size = size;
    return e_success;
}
Status conversion(ViewInfo *vInfo)
{
    unsigned char *ptr=(unsigned char *)&(vInfo->mp3_size);
    unsigned char temp;

    temp=ptr[3];
    ptr[3]=ptr[0];
    ptr[0]=temp;

    temp=ptr[2];
    ptr[2]=ptr[1];
    ptr[1]=temp;

    return e_success;

}
Status skip_flag(FILE *fptr_mp3)
{
    char buffer[5];

    if (fptr_mp3 == NULL)
    {
        return e_failure;
    }

    fread(buffer, 1, 2, fptr_mp3);//
    return e_success;
}

Status read(ViewInfo *vInfo)
{
    vInfo->content = malloc(vInfo->mp3_size + 1);
    if (!vInfo->content)
        return e_failure;
    fread(vInfo->content, 1, vInfo->mp3_size, vInfo->fptr_mp3);
    vInfo->content[vInfo->mp3_size] = '\0';
    return e_success;
}

Status do_view(ViewInfo *vInfo)
{

        if (open_files(vInfo) != e_success)
        {
            printf("ERROR: Unable to open files\n");
            return e_failure;
        }

        if(skip_header(vInfo->fptr_mp3) != e_success)
        {
            return e_failure;
        }

        for (int i = 0; i < 6; i++)
        {
            if(mp3_tag(vInfo) != e_success)
            {
                return e_failure;
            }

            if(mp3_size(vInfo) != e_success)
            {
                return e_failure;
            }

            if(conversion(vInfo)!= e_success)
            {
                return e_failure;
            }

            if(skip_flag(vInfo->fptr_mp3) != e_success)
            {
                return e_failure;
            }

            if(read(vInfo) != e_success)
            {
                return e_failure;
            }

            if (strcmp(vInfo->mp3_tag, "TIT2") == 0)
                printf("Title  : %s\n", vInfo->content + 1);
            else if (strcmp(vInfo->mp3_tag, "TPE1") == 0)
                printf("Artist : %s\n", vInfo->content + 1);
            else if (strcmp(vInfo->mp3_tag, "TALB") == 0)
                printf("Album  : %s\n", vInfo->content + 1);
            else if (strcmp(vInfo->mp3_tag, "TYER") == 0)
                printf("Year   : %s\n", vInfo->content + 1);
            else if (strcmp(vInfo->mp3_tag, "TCON") == 0)
                printf("Genre  : %s\n", vInfo->content + 1);
            else if (strcmp(vInfo->mp3_tag, "COMM") == 0)
               printf("Comment: %s\n", vInfo->content + 1);
        }

    return e_success;
}