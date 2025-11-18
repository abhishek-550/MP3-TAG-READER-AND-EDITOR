
#include<stdio.h>
#include<stdlib.h>
#include <string.h>
#include<ctype.h>
#include"MP3_Header.h"





void help()
{
    printf("\n");
    printf(RED"------------------------------------------------\n"RESET);
    printf(BLUE"  ...........  HELP MENU 🎶  .................\n"RESET);
    printf(RED"-------------------------------------------------\n"RESET);
    printf(RED "1" RESET "." BLUE " -v" RESET " -> to view mp3 file contents\n\n");
    printf(RED "2" RESET "." BLUE " -e" RESET " -> to edit mp3 file contents\n\n");

    // Sub-options for edit
    printf("\t" RED "2.1" RESET BLUE " -t" RESET " -> to edit song title 🎵\n"); 
    printf("\t" RED "2.2" RESET BLUE " -a" RESET " -> to edit artist name 🎤\n"); 
    printf("\t" RED "2.3" RESET BLUE " -A" RESET " -> to edit album name 💿\n"); 
    printf("\t" RED "2.4" RESET BLUE " -y" RESET " -> to edit year 📅\n"); 
    printf("\t" RED "2.5" RESET BLUE " -m" RESET " -> to edit content ✍️\n");
    printf("\t" RED "2.6" RESET BLUE " -c" RESET " -> to edit comment 💬\n");
    printf("---------------------------------------\n");
}
void usage_menu()
{
    printf("--------------------------------------------\n");
    printf("Error: ./a.out :Invalid arguments❌\n");
    printf(RED"USAGE:\n"RESET);
    printf("To view please pass like :"BLUE"./a.out -v mp3filename\n"RESET);
    printf("To edit please pass like :"BLUE" ./a.out -e -t/-a/-A/-m/-y/-c changing_textmp3filename\n"RESET);
    printf("To get help pass like :"BLUE "./a.out --help\n"RESET);
    printf("--------------------------------------------\n");
}
void display_edit(char str[],char new[])
{
    printf(CYAN"-------------=====SELECTED EDIT DETAILS=====---------\n\n"RESET);
    printf("-------------------CHANGE THE %s--------------\n",str);
    printf("\n");
    printf(RED"\t\t%-10s    :   %-20s\n"RESET,str,new);  
    printf("\n");
    printf(CYAN"============%s CHANGED SUCCESSFULLY=================\n"RESET,str);
}
int is_alp(char new[])
{
    strlen(new);
    int i=0;int count=0;
    while(new[i] != '\0')
    {
        if(isdigit(new[i]) != 0)
        {
            count++;
        }
        i++;
    }
    
    return count;
}
