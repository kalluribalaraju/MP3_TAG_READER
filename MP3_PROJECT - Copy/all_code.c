#include <stdio.h>
#include <string.h>
#include  "mp3.h"

/* ******************************************************************************************************************************* */

/*
 * Validate the ARGUMENTS 
 *                         */

Output validate_argument(int argc,char *argv[])
{
    if(argc < 2 || (argv[1][1] == 'v' && argc != 3) || (argv[1][1] == 'e' && argc != 5))
    {
        return FAILURE;
    }
    if(check_operation(1,argv[1][1]) == failure)
    {
        printf("INFO : Arugument 2 < %s > is Not Valid\n" , argv[1]);
        return FAILURE ;
    }
    if(argv[1][1] == 'e' && check_operation(2,argv[2][1]) == failure)
    {
        printf("INFO : Arugument 3 < %s > is Not Valid\n" , argv[2]);
        return FAILURE ;
    }
    if(argv[2]!=NULL && argv[1][1] == 'v')
    {
        if(strrchr(argv[2],'.') != NULL)
        {
            if(strcmp(strrchr(argv[2],'.'),".mp3"))
            {
                printf("INFO : Given File < %s > is Not Mp3 File Extension\n" , argv[2]);
                return FAILURE ;
            }
        }
        else
        {
            return FAILURE;
        }
    }
    if(argv[4]!=NULL && argv[1][1] == 'e')
    {
        if(strrchr(argv[4],'.') != NULL)
        {
            if(strcmp(strrchr(argv[4],'.'),".mp3"))
            {
                printf("INFO : Given File < %s > is Not Mp3 File Extension\n" , argv[2]);
                return FAILURE ;
            }
        }
        else
        {
            return FAILURE;
        }
    }
    return SUCCESS;


}


Output open_file(Operation type,char filename[],Info *song_info)
{
    song_info -> songname = filename;
    song_info -> fptr_songname = fopen(filename,"r");
    if(song_info -> fptr_songname == NULL)
    {
        perror("fopen");
        return FAILURE;
    }

    unsigned char header[4];

    fread(header,3,1,song_info->fptr_songname);

    if(strncmp(header , "ID3" , 3))
    {
        printf("INFO : # ERROR #\n");
        printf("Given File < %s > is Not a MP3 File\n", filename);
        return FAILURE;
    }

    fseek(song_info -> fptr_songname , 6 , SEEK_SET);
    fread(header,1,4,song_info -> fptr_songname);
    song_info -> frame_size = read_safe_sync(header);
    rewind(song_info -> fptr_songname);

    if(type == edit)
    {
        song_info -> tempsongname = "Temp.mp3";
        song_info -> fptr_Tempname = fopen(song_info -> tempsongname, "w");

        if(song_info -> fptr_Tempname == NULL)
        {
            printf("INFO : # ERROR #\n");
            printf("Given File < %s > is Not a MP3 File\n", "Temp.mp3");
            return FAILURE;
        }

    }

    return SUCCESS;



}

/* -------------------------------------------------------------------------------------------------------------------------------------*/

/* Check the Operation Type */

Operation check_operation(int pos,char op)
{
    if(pos == 1)
    {
        if(op == 'v')
            return view;
        else if(op == 'e')
            return edit;
    }
    else
    {
        if(op == 't')
            return title;
        else if(op == 'a')
            return artist;
        else if(op == 'A')
            return album;
        else if(op == 'y')
            return year;
        else if(op == 'm')
            return content;
        else if(op == 'c')
            return comment;
    }
    return failure;
}



/* Display the User for the Usage Message */

typedef struct
{
    char *command;
    char *description;
} Row;

void print_help(char *aout)
{
    Row rows[] =
    {
        {" -v <Filename>",       "To View"},
        {" -e <Symbol> <Filename>", "To Edit"},
        {" -e -t < Filename >",  "To Edit Song Title"},
        {" -e -a < Filename >",  "To Edit Artist Name"},
        {" -e -A < Filename >",  "To Edit Album Name"},
        {" -e -y < Filename >",  "To Edit Year"},
        {" -e -c < Filename >",  "To Edit Content"},
        {" -e -m < Filename >",  "To Edit Comment"}
    };

    int n = sizeof(rows) / sizeof(rows[0]);

    printf("\n\n -------------------------! HELP MENU !-------------------------\n");
    printf(" _______________________________________________________________\n");

    for(char i = 0 ; i < n ; i++)
    {
        printf("|                                     |                         |\n");
        printf("| %-10s%-25s | %-23s |\n",aout, rows[i].command, rows[i].description);
        printf("|_____________________________________|_________________________|\n");
    }

    printf("\n");
}

/* HELPERS */ 
unsigned int read_safe_sync(unsigned char *arr)
{
    return ((arr[0] & 0x7F) << 21) | ((arr[1] & 0x7f) << 14) | ((arr[2] & 0x7F) << 7) | (arr[3]);

}

void write_safe_sync(unsigned int size , unsigned char out[4])
{
    out[0] = (size >> 21) & 0x7F;
    out[1] = (size >> 14) & 0x7F;
    out[2] = (size >> 7)  & 0x7F;
    out[3] =  size        & 0x7F;
}

void convert(unsigned char *arr)
{
    for(int i = 0; i < 2; i++)
    {
        unsigned char temp = arr[4-i-1];
        arr[4-i-1] =  arr[i];
        arr[i] = temp;
    }
}
