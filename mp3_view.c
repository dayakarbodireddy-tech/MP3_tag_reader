
#include "mp3_header.h"

void view(struct MP3 *mp3)
{
    // Open the mp3 file in read mode
    mp3->org_mp3_fptr = fopen(mp3->mp3_filename, "rb");

    if (mp3->org_mp3_fptr == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n",
                mp3->mp3_filename);
        return;
    }

    // Skip the header bytes
    fseek(mp3->org_mp3_fptr, 10, SEEK_SET);

    for (int i = 0; i < 6; i++)
    {
        // Read 4 bytes of tag
        char tag[5];

        if (fread(tag, 1, 4, mp3->org_mp3_fptr) != 4)
        {
            printf("Error: Unable to read tag bytes\n");
            break;
        }

        tag[4] = '\0';

        // Stop if padding is reached
        if (tag[0] == '\0')
            break;

        tag_to_name(tag);

        // Read 4 bytes of frame size
        unsigned char size[4];

        if (fread(size, 1, 4, mp3->org_mp3_fptr) != 4)
        {
            printf("Error: Unable to read frame size\n");
            break;
        }

        int frame_size = ((int)size[0] << 24) |
                         ((int)size[1] << 16) |
                         ((int)size[2] << 8) |
                         (int)size[3];

        // Skip 2 bytes of flags
        fseek(mp3->org_mp3_fptr, 2, SEEK_CUR);

        if (frame_size <= 0 || frame_size > 1000000)
        {
            printf("Invalid frame size\n");
            break;
        }

        // Print frame content
        print_tag_data(mp3->org_mp3_fptr, frame_size);
    }

    fclose(mp3->org_mp3_fptr);
}

void print_tag_data(FILE *org_mp3_fptr, int frame_size)
{
    char *frame_content = malloc(frame_size + 1);

    if (frame_content == NULL)
    {
        printf("Memory allocation failed\n");
        return;
    }

    if (fread(frame_content, 1, frame_size, org_mp3_fptr) != frame_size)
    {
        printf("Error reading frame content\n");
        free(frame_content);
        return;
    }

    frame_content[frame_size] = '\0';

    // Skip encoding byte
    printf("\t%s\n", frame_content + 1);

    free(frame_content);
}

void tag_to_name(char *tag)
{
    if (strcmp(tag, "TIT2") == 0)
    {
        printf("Title\t\t: ");
    }
    else if (strcmp(tag, "TPE1") == 0)
    {
        printf("Artist\t\t: ");
    }
    else if (strcmp(tag, "TALB") == 0)
    {
        printf("Album\t\t: ");
    }
    else if (strcmp(tag, "TYER") == 0)
    {
        printf("Year\t\t: ");
    }
    else if (strcmp(tag, "TCON") == 0)
    {
        printf("Music\t\t: ");
    }
    else if (strcmp(tag, "COMM") == 0)
    {
        printf("Comment\t\t: ");
    }
    else
    {
        printf("%s\t\t: ", tag);
    }
}
