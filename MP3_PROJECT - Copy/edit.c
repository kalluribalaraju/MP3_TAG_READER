#include<stdio.h>
#include<string.h>
#include "mp3.h"

void copy_remaining_bytes(Info *song);
extern char *symbol[];
extern char *tags[];
Data Data1;
Output edit_metadata(Info *song,char *key, char text[])
{
    printf("===========================================EDIT MODE==============================================\n");
    printf("MP3 FILE NAME < %s > TAG SIZE < %ld > (safe sync) \n", song->songname, song->frame_size);
    printf("==================================================================================================\n");

    char us_tag[5];
    for(int i = 0 ; i < song->tag_size;i++)
    {
        if(!strncmp(key,symbol[i],4))
        {
            strcpy(us_tag,tags[i]);
            us_tag[4] = 0;
            break;
        }
    }


    printf("The Tag User Choosen is < %s > , < %s > with the data < %s > \n", key , us_tag, text);

    unsigned char d_tag[5];
    unsigned char length = strlen(text),size;

    unsigned buffer[10];
    fseek(song->fptr_songname , 0 , SEEK_SET);
    fread(buffer,1,10,song->fptr_songname);
    fwrite(buffer,10,1,song->fptr_Tempname);

    while(song->frame_size + 10 > ftell(song->fptr_songname))
    {
        fread(d_tag,4,1,song->fptr_songname);
        // check t0ag is apic or end of the frame 
        if( (d_tag[0] == 0) || (!strncmp(d_tag,"APIC",4)) )
        {
            break;
        }
        d_tag[4] = 0;
        fwrite(d_tag,4,1,song->fptr_Tempname);
        fread(&Data1.size,4,1,song->fptr_songname);
        convert(Data1.arr);
        size = Data1.size;

        if(!strncmp(d_tag,us_tag,4))
        {
            Data1.size = length + 1;
            convert(Data1.arr);
            fwrite(Data1.arr,4,1,song->fptr_Tempname);
        }
        else
        {
            convert(Data1.arr);
            fwrite(Data1.arr,4,1,song->fptr_Tempname);
        }

        char Flag[2];
        fread(Flag,2,1,song->fptr_songname);
        fwrite(Flag,2,1,song->fptr_Tempname);

        if(!strncmp(us_tag,d_tag,4))
        {
            fputc(0,song -> fptr_Tempname);
            fwrite(text,length,1,song -> fptr_Tempname);
            fseek(song->fptr_songname,size,SEEK_CUR);
            break;
        }
        else
        {
            char buffer[size];
            fread(buffer,size,1,song -> fptr_songname);
            fwrite(buffer,size,1,song -> fptr_Tempname);

        }
    }

    if(!strncmp(d_tag,"APIC",4))
    {
        printf("APIC ENCOUNTERED BEFORE THE EDIT FURTHER STOPPING THE PROCESS\n");
        return FAILURE;
    }

    copy_remaining_bytes(song);

    fseek(song->fptr_Tempname , 6 , SEEK_SET);
    song->frame_size = song->frame_size - size + length + 1;
    char Framesize[4] = {0,0,0,0};
    write_safe_sync(song->frame_size,Framesize);
    fwrite(Framesize,1,4,song->fptr_Tempname);

    return SUCCESS;




}


void copy_remaining_bytes(Info *song)
{
    char ch;
    while(fread(&ch,1,1,song->fptr_songname))
    fwrite(&ch,1,1,song->fptr_Tempname);
}




