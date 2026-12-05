#include "mp3_header.h"

int validate_cla(int argc, char *argv[], struct MP3 *mp3)
{
    if( argc == 1 )
    {
	printf("------------------------------------------------------------------------------\n");
	printf("ERROR: ./a.out : INVALID ARGUMENTS\n");
	printf("USAGE : To view please pass like: ./a.out -v mp3filename\n");
	printf("To edit please pass like: ./a.out -e -t/-a/-A/-C/-y/-c changing_text mp3filename\n");
	printf("To get help pass like : ./a.out --help\n");
	printf("------------------------------------------------------------------------------\n");
	return 0;
    }

    if( (strcmp(argv[1], "--help") == 0) )
    {
	printf("------------------------------->HELP<-----------------------------------------\n");
	printf("1. -v -> to view mp3 file contents\n");
	printf("2. -e -> to edit mp3 file contents\n");
	printf("\t\t2.1. -t -> to edit song title\n");
	printf("\t\t2.2. -a -> to edit artist name\n");
	printf("\t\t2.3. -A -> to edit album name\n");
	printf("\t\t2.4. -y -> to edit year\n");
	printf("\t\t2.5. -c -> to edit content\n");
	printf("\t\t2.6. -C -> to edit comment\n");
	printf("------------------------------------------------------------------------------\n");
	return 0; 
    }

    if(!strcmp(argv[1], "-v")){

		// Do the necessary validation
		if(argc<3 || argc>3){
		   printf("USAGE : To view please pass like: ./a.out -v mp3filename\n");
		   return 0;
        }

		//check that 3rd argv should be a mp3 file
		char* mp3_file=argv[2];
		int len=strlen(mp3_file);

		if(len>4 && strcmp(mp3_file+len-4,".mp3")==0){
			mp3->mp3_filename=mp3_file;
		}
		else{
			printf("Please enter a valid filename with .mp3 extension.\n");
		}
		return VIEW;
	}
	else if(!strcmp(argv[1], "-e")){
		// Do the necessary validation
		if(argc>5 || argc<5){
			printf("To edit please pass like: ./a.out -e -t/-a/-A/-C/-y/-c changing_text mp3filename\n");
			return 0;
		}

		//tag option validation
		char *tag_op=argv[2];
		if(strcmp(tag_op,"-a")!=0 && strcmp(tag_op,"-A")!=0 && strcmp(tag_op,"-t")!=0 && strcmp(tag_op,"-y")!=0 && strcmp(tag_op,"-c")!=0 && strcmp(tag_op,"-C")!=0){
			printf("Please enter valid tag options.\n");
			return 0;
		}

		//check that filename extension it mp3 or not
		char* file_extn=argv[4];
		int len=strlen(file_extn);

		if(len>4 && strcmp(file_extn+len-4,".mp3")==0){
			mp3->mp3_filename=file_extn;
		}
		else{
			printf("Please Enter filename with .mp3 extension.\n");
		}


		return EDIT;
    }
	else{
		printf("Enter valid operation option.\n");
	}
	return 0;

}