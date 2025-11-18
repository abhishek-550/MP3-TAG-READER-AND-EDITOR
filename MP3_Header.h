
#define Header_H
#define RESET   "\033[0m"
#define RED     "\033[1;31m"
#define GREEN   "\033[1;32m"
#define CYAN    "\033[1;36m"
#define MAGENTA "\033[1;35m"
#define BLUE    "\033[1;34m"
#define YELLOW  "\033[1;33m"

typedef struct
{
    char id3[4];
    char tag[5];
    int size;

}MP3;
void MP3_View(MP3 *tag_reader, char filename[]);
void convert_BEToLE(int *size);
const char *tagname(char tag[]);
void EDIT_MP3(char str[],char new[],char filename[]);
void help();
void usage_menu();
void display_edit(char str[],char new[]);
int is_alp(char new[]);