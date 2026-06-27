#include <stdio.h>
#include <string.h>
#include "mp3.h"

char *tags[] = {"TPE1","TIT2","TALB","TCON","COMM","TYER"};

char *symbol[] = {"-a","-t","-A","-c","-m","-y"};

int main(int argc ,char *argv[])
{
    if(argv[1] != NULL && !strcmp(argv[1],"--help"))
    {
        print_help(argv[0]);
        return FAILURE;
    }

    if(validate_argument(argc,argv) == FAILURE)
    {
        printf("INFO  : ## ERROR ##\n");
        printf("USAGE : \n");
        printf("To View Pass     : %s -v mp3file\n" , argv[0]);
        printf("To Edit Pass     : %s -e -[type] replace_text mp3file\n" , argv[0]);
        printf("To Get Help Pass : %s --help\n\n" , argv[0]);
        return FAILURE;
    }

    int length = sizeof(tags)/sizeof(tags[0]);

    /*-----------------------
     * View mode
     *----------------------- */
    int type = check_operation(1,argv[1][1]); //1 beacause argv[1][1] checking ar.
    if(type == view)
    {
        Info view_song;
        view_song.tag_size = length;
        if(open_file(view,argv[2],&view_song) == FAILURE)
        {
            return FAILURE;
        }
        view_metadata(&view_song);
    }
    else
    {
        Info edit_song;
        edit_song.tag_size = length;
        if(open_file(edit,argv[4],&edit_song) == FAILURE)
            return FAILURE;  
        if(edit_metadata(&edit_song,argv[2],argv[3]) == SUCCESS)
        {
            remove(edit_song.songname);
            rename(edit_song.tempsongname,edit_song.songname);
        }
        else 
        {
            remove(edit_song.tempsongname);
        }
    }
}
