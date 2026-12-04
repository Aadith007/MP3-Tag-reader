#include<stdio.h>
#include "mp3_reader.h"
#include "types.h"


 
int main(int argc, char *argv[])
{
    mp3info mp3Info;

    if (argc < 2 || argv[1][0] != '-' || argv[1][2] != '\0')
    {
        printf("Incorrect command line format\n");
        return 1;
    }

    OperationType op = check_operation_type(argv[1][1]);

    if (op == mp3_view)
    {
        if (read_and_validate_args(argc, argv, &mp3Info) == e_success)
        {
           

            if (view_meta_data(&mp3Info) == e_failure){
            
                printf("Meta data read failed\n");
                return 1;
            }

            
        }
        else{
        
            printf(" Argument validation failed\n");
            return 1; 
        }
            
    }
    else if(op == mp3_edit){
        if(read_and_validate_edit_args(argc,argv,&mp3Info)==e_success){
            if(edit_meta_data(&mp3Info)==e_failure){
                printf("Meta data edit operation failed\n");
                return 1;
            }
        }
        else{
            printf("Argument validation failed\n");
            return 1;
        }

    }
    else if(op==help){
         print_help();
    }
    else{
        printf("Unsopperted operation\n");
        return 0;

    }


    return 0;
}
    
  



OperationType check_operation_type(char opt){
    if(opt=='v')
    return  mp3_view;
    if(opt=='e')
    return mp3_edit;
    if(opt=='h')
    return help;
    else
    return e_unsupported;
}

void print_help(void)
{
    printf("------------- HELP MENU -------------\n");
    printf("MP3 TAG READER\n\n");

    printf("VIEW:\n");
    printf("./a.out -v <filename.mp3>\n\n");

    printf("EDIT:\n");
    printf("./a.out -e -t \"New Title\" <filename.mp3>\n");
    printf("./a.out -e -a \"New Artist\" <filename.mp3>\n");
    printf("./a.out -e -A \"New Album\" <filename.mp3>\n");
    printf("./a.out -e -y \"New Year\" <filename.mp3>\n");
    printf("./a.out -e -c \"New Genre\" <filename.mp3>\n");
    printf("./a.out -e -M \"New Composer\" <filename.mp3>\n");

    printf("-------------------------------------\n");
}
