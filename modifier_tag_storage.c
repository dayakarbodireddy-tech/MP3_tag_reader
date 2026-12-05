#include "mp3_header.h"

void modifier_tag_storage(char* modify_tag,char* tag_op,char*tag_m){
    //compare tag_op then store it to modify tag
    if(strcmp(tag_op,"-a")==0){
        strcpy(modify_tag,"TPE1");
        strcpy(tag_m,"Artist");
    }
    else if(strcmp(tag_op,"-A")==0){
        strcpy(modify_tag,"TALB");
        strcpy(tag_m,"Album");
    }
    else if(strcmp(tag_op,"-t")==0){
        strcpy(modify_tag,"TIT2");
        strcpy(tag_m,"Title");
    }
    else if(strcmp(tag_op,"-y")==0){
        strcpy(modify_tag,"TYER");
        strcpy(tag_m,"Year");
    }
    else if(strcmp(tag_op,"-c")==0){
        strcpy(modify_tag,"TCON");
        strcpy(tag_m,"Content Type");
    }
    else{
        strcpy(modify_tag,"COMM");
        strcpy(tag_m,"Comment");
    }

}