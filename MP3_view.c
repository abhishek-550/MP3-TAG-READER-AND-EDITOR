#include<stdio.h>
#include<string.h>
#include"MP3_Header.h"


void MP3_View(MP3 *tag_reader, char filename[])
{
    FILE *fptr = fopen(filename,"r");
    if(fptr == NULL)// to check the is present or not 
    {
        printf("Error File Not Present❌\n");
        return ;
    }
    
    
    fread(tag_reader->id3,(sizeof(tag_reader->id3)-1),1,fptr);
    tag_reader->id3[(sizeof(tag_reader->id3)-1)]='\0';
    if(strcmp(tag_reader->id3,"ID3") == 0)//check the file is mp3 or not
        {
            printf("\n");
            printf("SELECTEC VIEW DETAILS................................................................\n\n");
            printf(RED "╔═══════════════════════════════════════════════════════════════════════════════════╗\n");
            printf(CYAN "                          🎧  Its is a 'MP3' file 🎶                               \n"RESET);
            printf(CYAN"                       MP3 TAG READER AND EDITOR FOR ID3🎶                           \n"RESET);
            printf(RED "╚═══════════════════════════════════════════════════════════════════════════════════╝\n\n" RESET);

        }
    else
        {
            printf("❌ Not an MP3 file.\n");
        }
    fseek(fptr,7,SEEK_CUR);//skipping 7 bytes of header 
    
    
    for(int i=0; i < 6; i++)   
    {

        fread(tag_reader->tag,(sizeof(tag_reader->tag)-1),1,fptr);
        tag_reader->tag[(sizeof(tag_reader->tag)-1)]='\0';

        fread(&(tag_reader->size),(sizeof(tag_reader->size)),1,fptr);

        convert_BEToLE(&(tag_reader->size));

        fseek(fptr,3,SEEK_CUR);
        char str[100];
        fread(str,(tag_reader->size)-1,1,fptr);
        str[(tag_reader->size)-1] = '\0';
        printf("%-14s :  %s\n", tagname(tag_reader->tag), str);

    }
    printf("\n");
    printf(".....................................〰️〰️〰️〰️〰️〰️.......................................\n");
    fclose(fptr);
}

void convert_BEToLE(int *size)
{
        char *ptr = (char*)size;
            //swapping bytes
        char temp;

        temp = ptr[0];
        ptr[0] = ptr[3];
        ptr[3] = temp;
        temp = ptr[1];
        ptr[1] = ptr[2];
        ptr[2] = temp;
    
}
const char *tagname(char tag[])
{
    if(strcmp(tag,"TIT2") == 0)
        return "Title 🎵";
    if(strcmp(tag,"TPE1") == 0)
        return "Artist 🎤";
    if(strcmp(tag,"TALB") == 0)
        return "Album 💿";
    if(strcmp(tag,"TYER") == 0)
        return "Year 📅";
    if(strcmp(tag,"TCON") == 0)
        return "Music 🎶";
    if(strcmp(tag,"COMM") == 0)
        return "Comment 💬";
        
  return tag;
}



    




        
    


