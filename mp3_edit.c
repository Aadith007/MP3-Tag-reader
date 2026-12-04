#include<stdio.h>
#include "mp3_reader.h"
#include "types.h"
#include<string.h>
#include<stdlib.h>

Status read_and_validate_edit_args(int argc,char *argv[],mp3info *mp3Info){
    if(argc!=5){
        printf("Error: Invalid argument count\n");
        return e_failure;
    }
    if(strcmp(argv[1],"-e")!=0){
        printf("Error: Invalid operation\n");
        return e_failure;
    }
    if(strlen(argv[3]) == 0){
    printf("Error: New value cannot be empty\n");
    return e_failure;
    }
    
    if(strcmp(argv[2],"-t")!=0 && strcmp(argv[2],"-A")!=0 && strcmp(argv[2],"-y")!=0 && strcmp(argv[2],"-c")!=0 && strcmp(argv[2],"-M")!=0 && strcmp(argv[2],"-a")!=0){
        printf("Error: Invalid edit mode selected\n");
        return e_failure;
    }

     int len=strlen(argv[4]);

    if((len<4)||(argv[4][len-4]!='.')||(argv[4][len-3]!='m') ||(argv[4][len-2]!='p'||(argv[4][len-1]!='3'))){
        printf("Error:Invalid file extension\n");
        return e_failure;
    }

    mp3Info->fptr_mp3 = fopen(argv[4], "rb");
    if(mp3Info->fptr_mp3==NULL){
        printf("Error: File not found\n");
        return e_failure;
    }

    mp3Info->mp3_fname = argv[4];
     mp3Info->edit_option = argv[2];
    mp3Info->new_value = argv[3];

    return e_success;
}





   
Status edit_meta_data(mp3info *mp3Info){

    
printf("-------------EDIT MODE--------------\n");

    mp3Info->fptr_temp=fopen("temp.mp3","wb");
    if(mp3Info->fptr_temp==NULL){
        printf("Error: Unable to create temporary file\n");
        return e_failure;

    }

    unsigned char buff[10];
     if(fread(buff,10,1,mp3Info->fptr_mp3)!=1){
        printf("Error: Incomplete header file\n");
        return e_failure;
    }
     if(strncmp((char *)buff,"ID3",3)!=0){
        printf("Error: Header mismatch\n");
        return e_failure;
    }
   
    unsigned int tag_size;
    tag_size=((buff[6] & 0x7F) << 21) |
             ((buff[7] & 0x7F) << 14) |
             ((buff[8] & 0x7F) << 7) |
             (buff[9] & 0x7F);
    

    if(buff[3]!=3 || buff[4]!=0){
        printf("Invalid version\n");
        return e_failure;
    }
     if(fwrite(buff, 10, 1, mp3Info->fptr_temp) != 1){
    printf("Error: Failed to write ID3 header\n");
    return e_failure;
    }
    //mapping frame

     char selected_frame[5];
    if(strcmp(mp3Info->edit_option,"-t")==0){
        strcpy(selected_frame,"TIT2");
    }
     else if(strcmp(mp3Info->edit_option,"-a")==0){
        strcpy(selected_frame,"TPE1");
    }

    else if(strcmp(mp3Info->edit_option,"-A")==0){
        strcpy(selected_frame,"TALB");
    }
    else if(strcmp(mp3Info->edit_option,"-y")==0){
        strcpy(selected_frame,"TYER");
    }
    else if(strcmp(mp3Info->edit_option,"-c")==0){
        strcpy(selected_frame,"TCON");
    }
    else if(strcmp(mp3Info->edit_option,"-M")==0){
        strcpy(selected_frame,"TCOM");
    }

    unsigned int new_size=0;
     unsigned int frame_size=0;
     unsigned int old_frame_size = 0;
     
     int found=0;
     printf("Starting frame search\n");
    while(ftell(mp3Info->fptr_mp3) < 10 + tag_size){

    char frame_ID[5];
    if(fread(frame_ID,4,1,mp3Info->fptr_mp3)!=1){
      printf("Error: Target frame not found\n");
      return e_failure;
    }

    frame_ID[4]='\0';
    if(frame_ID[0]=='\0'){
        
        break;
    }
  
    unsigned char size_buff[4];
    if(fread(size_buff,4,1,mp3Info->fptr_mp3)!=1){
        printf("Error: Failed to read tag size\n");
        return e_failure;
    }
     frame_size=endian_to_lower(size_buff);
      if(frame_size<1){ 
            printf("Error: Invalid frame size\n");
            return e_failure;
        }
    // reading the 3 bytes 2+1 flag+null
    unsigned char flag_encod[3];
    if(fread(flag_encod,3,1,mp3Info->fptr_mp3)!=1){
         printf("Error: Failed to read flags and encoding\n");
            return e_failure;
    }
   
    

    if(strcmp(frame_ID,selected_frame)==0)
    {
        // printf("Selected frame: %s\n", frame_ID);
        // printf("Encoding byte: %u\n", flag_encod[2]);
      unsigned char new_size_buff[4];
      old_frame_size=frame_size;
     new_size=1+strlen(mp3Info->new_value);
        new_size_buff[0]=(new_size>>24)& 0xFF;
        new_size_buff[1]=(new_size>>16)& 0xFF;
        new_size_buff[2]=(new_size>>8)& 0xFF;
        new_size_buff[3]=(new_size)& 0xFF;

        found=1;
        if(flag_encod[2] != 0 && flag_encod[2]!=1){
         printf("Error: Unsupported text encoding\n");
            return e_failure;
        }
        //writing tthe tag size to temp

        if(fwrite(frame_ID, 4, 1, mp3Info->fptr_temp) != 1){
        printf("Error writing frame ID\n");
        return e_failure;
        }

        if(fwrite(new_size_buff,4,1,mp3Info->fptr_temp)!=1){
            printf("Error: Failed to copy the tag size\n");
            return e_failure;
        }

        //copy 2+1 bytes to temp
        if(fwrite(flag_encod,3,1,mp3Info->fptr_temp)!=1){
            printf("Error: Failed to copy the flag and encoding byte\n");
            return e_failure;
        }
        //copy the new meta data to temp

        if(fwrite(mp3Info->new_value,strlen(mp3Info->new_value),1,mp3Info->fptr_temp)!=1){
            printf("Error: Failed to copy the new meta data\n");
            return e_failure;
        }
       
        if(fseek(mp3Info->fptr_mp3,frame_size - 1, SEEK_CUR)!=0){
        printf("Unable to skip old frame data\n");
        return e_failure;
        }

    

    }

    else
    {

        if(fwrite(frame_ID, 4, 1, mp3Info->fptr_temp)!=1){
            printf("Error: Failed to copy frame ID\n");
            return e_failure;
        }

        
       
        if(fwrite(size_buff,4,1,mp3Info->fptr_temp)!=1){
            printf("Error: Failed to copy the tag size\n");
            return e_failure;
        }
         if(fwrite(flag_encod,3,1,mp3Info->fptr_temp)!=1){
            printf("Error: Failed to copy the flag and encoding byte\n");
            return e_failure;
        }
         unsigned int data_size = frame_size - 1;
    char *data = NULL;

    if(data_size > 0)
    {
    data = malloc(data_size);

    if(data == NULL)
    {
        printf("Error: Memory allocation failed\n");
        return e_failure;
    }

    if(fread(data, 1, data_size, mp3Info->fptr_mp3) != data_size)
    {
        printf("Error: Failed to read original data\n");
        free(data);
        return e_failure;
    }

    if(fwrite(data, 1, data_size, mp3Info->fptr_temp) != data_size)
    {
        printf("Error: Failed to copy original data\n");
        free(data);
        return e_failure;
    }

    free(data);
    }
    

    }
    if(frame_size < 1)
    {

    printf("Error: Invalid frame size\n");
    return e_failure;
    }

   
    }
   

    if(found==0){
        printf("Selected frame not found\n");
        return e_failure;
    }
    char ch;

    while(fread(&ch,1,1,mp3Info->fptr_mp3)==1){
    if(fwrite(&ch,1,1,mp3Info->fptr_temp)!=1){
        printf("Error: Failed to copy audio data\n");
        return e_failure;
    }

    }
    

    unsigned int new_tag_size=tag_size+new_size-old_frame_size;
    unsigned char new_tag_size_buff[4];
    new_tag_size_buff[0] = (new_tag_size >> 21) & 0x7F;
    new_tag_size_buff[1] = (new_tag_size >> 14) & 0x7F;
    new_tag_size_buff[2] = (new_tag_size >> 7) & 0x7F;
    new_tag_size_buff[3] = new_tag_size & 0x7F;

    //update tagsize in header
    if(fseek(mp3Info->fptr_temp,6,SEEK_SET)!=0){
        printf("Error: Faailed to seek to destination\n");
        return e_failure;
    }
    if(fwrite(new_tag_size_buff,4,1,mp3Info->fptr_temp)!=1){
        printf("Error:Failed to write new tag_size\n");
        return e_failure;
    }

    fclose(mp3Info->fptr_mp3);
    fclose(mp3Info->fptr_temp);

    // Remove the original MP3 file
    if(remove(mp3Info->mp3_fname) != 0){
    
    printf("Error: Unable to remove original MP3 file\n");
    return e_failure;
    }   

    if(rename("temp.mp3", mp3Info->mp3_fname) != 0){
    printf("Error: Unable to rename temporary file\n");
    return e_failure;
    }

   printf("Editing finished successfully\n");
printf("Updated Option : %s\n", mp3Info->edit_option);
printf("New Value      : %s\n", mp3Info->new_value);
    return e_success;

   

 
}


   







