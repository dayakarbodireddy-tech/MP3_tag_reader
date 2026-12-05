#include "mp3_header.h"

void toggle_endianess(int* frame,int size){
    unsigned char* ptr=(unsigned char*)frame;

    for(int i=0;i<size/2;i++){
        unsigned char temp=*(ptr+i);
        *(ptr+i)=*(ptr+size-i-1);
        *(ptr+size-i-1)=temp;
    }
}