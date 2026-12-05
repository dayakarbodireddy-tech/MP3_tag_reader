#include "mp3_header.h"

int main(int argc, char *argv[])
{
    /* structure variable declaration */
    struct MP3 mp3;
    int ret=validate_cla(argc,argv,&mp3);

    if(ret == VIEW){

        char str[70];
        memset(str,'-',69);
        str[70]='\0';

        printf("%s\n",str);
        printf("MP3 Tag Reader and Editor for ID3v2\n");
        printf("%s\n",str);

        view(&mp3);

        printf("%s\n",str);
    }
    else if(ret == EDIT){

        char str[28];
        memset(str,'-',27);
        str[28]='\0';

        printf("%s",str);
        printf("Select Edit option");
        printf("%s\n",str);


        edit(&mp3,argv);
    }

    return 0;

}