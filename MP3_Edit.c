#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include"MP3_Header.h"

void EDIT_MP3(char str[],char new[],char filename[])
{

    FILE*fptr = fopen(filename,"rb");// Open the input MP3 file in binary read mode
    if(fptr == NULL)
    {
        printf("File doesn't exists!\n");
        return;
    }
     // Read and copy the first 10 bytes of the header (ID3 header info)
    char header[11];
    fread(header,10,1,fptr);
    FILE *fp = fopen("tempzz.mp3","wb");// Create a temporary file to store updated MP3 data
    if (fp == NULL)
    {
        printf("Unable to create temp file!\n");
        return;
    }
    fwrite(header,10,1,fp);
    char tag_name[5];// Variable to store tag names 

    // Identify which tag user wants to edit using command-line arguments
    if(strcmp(str,"-t")== 0 )
        strcpy(tag_name,"TIT2");
    else if(strcmp(str,"-a")==0)
    {
        strcpy(tag_name,"TPE1");
    }
    else if(strcmp(str,"-A")==0)
    {
        strcpy(tag_name,"TALB");
    }
    else if(strcmp(str,"-y")==0)
    {
        if(strlen(new) != 4 ||  is_alp(new) != 4)//check the year is interger 
        {
            printf("Invalid Year ❌\n");
            return;
        }

        strcpy(tag_name,"TYER");
    }
    else if(strcmp(str,"-m")==0)
    {
        strcpy(tag_name,"TCON");
    }
    else if(strcmp(str,"-c")==0)
    {
        strcpy(tag_name,"COMM");
    }
    else
    {
        printf("Unknown tag option: %s\n", str);
        help();
        fclose(fptr);
        fclose(fp);
        return;
    }
    tag_name[4] = '\0';
    char tag[5];
    int size = strlen(new);
    int new_size,temp_size;
    char flag[2];
    while (fread(tag, 4, 1, fptr) == 1) // Loop through all frames
    {
     
     
        if(tag[0]==0)
        {
            break;
        }
     
     tag[4] = '\0';
     fwrite(tag,4,1,fp); // Write the tag name to the temp file
     fread(&temp_size,4,1,fptr);
     fread(flag,2,1,fptr);
     convert_BEToLE(&temp_size); // Convert size from Big Endian to Little Endian
     
     char *frame_content;
     if(strcmp(tag,tag_name)==0)
     {
        
        new_size = size+1;// Calculate new size (including null terminator)
        convert_BEToLE(&new_size);// Convert size from Little  Endian to Big Endian
        fwrite(&new_size,4,1,fp);
        fwrite(flag,2,1,fp);
        fputc('\0',fp);
        fwrite(new,size,1,fp);
        fseek(fptr,temp_size,SEEK_CUR);
          
     }
     else
     {
         // Copy other frames (untouched)
        int size2=temp_size;
        convert_BEToLE(&size2);
        fwrite(&size2,4,1,fp);
        fwrite(flag,2,1,fp);

        // Allocate memory to read frame data
        frame_content = malloc(temp_size);
        fread(frame_content,temp_size,1,fptr);
        fwrite(frame_content,temp_size,1,fp);
        free(frame_content);
     }
     
     
    }
    // Copy remaining bytes (audio data) to the new file
    char ch;
    while((ch=fgetc(fptr)) != EOF)
    {
        fputc(ch,fp);
    }
    fclose(fptr);
    fclose(fp);

    
    // Replace old file with the new modified one
    remove(filename);
    rename("tempzz.mp3",filename);
    
    // Display a confirmation message
    char strn[10];
    strcpy(strn,tagname(tag_name));
    display_edit(strn,new);

}