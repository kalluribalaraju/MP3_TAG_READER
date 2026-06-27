#include <stdio.h>
#include <string.h>
#include  "mp3.h"
Data data;
char * O_TAG[] = {"Artist","Title","Album","Content","Comment","Year"};
extern char *tags[];
void view_metadata(Info *song)
{
    fseek(song->fptr_songname,10,SEEK_SET);
    printf("=========================================VIEW MODE================================================\n");
    printf("MP3 FILE NAME < %s > TAG SIZE (sync safe) < %ld >\n", song -> songname, song -> frame_size);
    printf("==================================================================================================\n");

    unsigned char tag[5];
    while(song->frame_size + 10 > ftell(song->fptr_songname))
    {
        fread(tag,4,1,song->fptr_songname);
        tag[5] =0;
        if(tag[0] == 0 || !strncmp(tag,"APIC",4))
        break;
        fread(&data.size,4,1,song->fptr_songname);
        convert(data.arr);
        char buffer[data.size];

        fseek(song->fptr_songname,3,SEEK_CUR);
        /*  char ch;
            fread(&ch,1,1,song->fptr_songname);
            printf("%d\n",ch);*/
        fread(buffer,data.size-1,1,song->fptr_songname);
        buffer[data.size-1]=0;
        for(int i = 0 ; i < song->tag_size ; i++)
        {
            if(!strncmp(tag,tags[i],4))
            {
                printf("%-20s : ",O_TAG[i]);

                for(int j = 0; j < data.size  ; j++)
                {
                    if(buffer[j] !=0)
                    {
                        printf("%c",buffer[j]);

                    }
                }

                printf("\n\n");
                break;
            }


        }
    }

}
