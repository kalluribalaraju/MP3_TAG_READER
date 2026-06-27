
typedef union
{
    int  size;                /* Integer format of the value                   */
    unsigned char arr[4];              /* Byte-wise access to the same integer          */

}Data;






/* Structure to Store the Information Related to the Song */
typedef struct 
{
    char *songname;
    FILE *fptr_songname;
    char *tempsongname;
    FILE *fptr_Tempname;
    char tag_size;
    long int frame_size;

} Info;

typedef enum
{
    FAILURE,
    SUCCESS
        
} Output;

typedef enum 
{
    view,
    edit,
    failure,
    title,
    album,
    artist,
    year,
    content,
    comment

}Operation;

/* To Print the usage message */
void print_help(char *aout);

/* Validate the Input Arguments */
Output validate_argument(int argc,char *argv[]);

/* Check the Operation need to be performed */
Operation check_operation(int, char  );

/* Open the file */
Output open_file(Operation ,char [],Info *);

/* Read Safe-sync */
unsigned int read_safe_sync(unsigned char *arr);

/* Write Safe_Sync */
void write_safe_sync(unsigned int size , unsigned char out[4]);

/* View Meta Data */
void view_metadata(Info *);

/* Convert to endianess */
void convert(unsigned char *arr);

/* Edit Meta Data */
Output edit_metadata(Info *,char *,char *);
