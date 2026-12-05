
#include "mp3_header.h"
#include <stdint.h>

static unsigned int read_be32(unsigned char *p)
{
    return ((unsigned int)p[0] << 24) |
           ((unsigned int)p[1] << 16) |
           ((unsigned int)p[2] << 8) |
           (unsigned int)p[3];
}

static void write_be32(unsigned char *p, unsigned int n)
{
    p[0] = (n >> 24) & 0xFF;
    p[1] = (n >> 16) & 0xFF;
    p[2] = (n >> 8) & 0xFF;
    p[3] = n & 0xFF;
}

static unsigned int read_synchsafe(unsigned char *p)
{
    return ((unsigned int)(p[0] & 0x7F) << 21) |
           ((unsigned int)(p[1] & 0x7F) << 14) |
           ((unsigned int)(p[2] & 0x7F) << 7) |
           (unsigned int)(p[3] & 0x7F);
}

static void write_synchsafe(unsigned char *p, unsigned int n)
{
    p[0] = (n >> 21) & 0x7F;
    p[1] = (n >> 14) & 0x7F;
    p[2] = (n >> 7) & 0x7F;
    p[3] = n & 0x7F;
}

void edit(struct MP3 *mp3, char *argv[])
{
    char modify_tag[5] = {0};
    char *tag_m = malloc(30);

    if (tag_m == NULL)
    {
        printf("Memory allocation failed\n");
        return;
    }

    modifier_tag_storage(modify_tag, argv[2], tag_m);

    printf("------------------------Select %s change option----------------------\n", tag_m);
    printf("\t\t\t%s : %s\n", tag_m, argv[3]);

    mp3->org_mp3_fptr = fopen(mp3->mp3_filename, "rb");

    if (mp3->org_mp3_fptr == NULL)
    {
        perror("fopen");
        free(tag_m);
        return;
    }

    unsigned char header[10];

    if (fread(header, 1, 10, mp3->org_mp3_fptr) != 10 ||
        memcmp(header, "ID3", 3) != 0 ||
        header[3] != 3)
    {
        printf("Invalid ID3v2.3 file\n");
        fclose(mp3->org_mp3_fptr);
        free(tag_m);
        return;
    }

    unsigned int old_tag_size = read_synchsafe(header + 6);

    unsigned char *tag_data = malloc(old_tag_size);

    if (tag_data == NULL)
    {
        printf("Memory allocation failed\n");
        fclose(mp3->org_mp3_fptr);
        free(tag_m);
        return;
    }

    if (fread(tag_data, 1, old_tag_size, mp3->org_mp3_fptr) != old_tag_size)
    {
        printf("Unable to read ID3 tag data\n");
        free(tag_data);
        fclose(mp3->org_mp3_fptr);
        free(tag_m);
        return;
    }

    FILE *temp = fopen("temp.mp3", "wb");

    if (temp == NULL)
    {
        perror("temp.mp3");
        free(tag_data);
        fclose(mp3->org_mp3_fptr);
        free(tag_m);
        return;
    }

    unsigned char *new_tag = malloc(old_tag_size + strlen(argv[3]) + 16);

    if (new_tag == NULL)
    {
        printf("Memory allocation failed\n");
        fclose(temp);
        remove("temp.mp3");
        free(tag_data);
        fclose(mp3->org_mp3_fptr);
        free(tag_m);
        return;
    }

    unsigned int pos = 0;
    unsigned int new_pos = 0;
    int found = 0;

    while (pos + 10 <= old_tag_size)
    {
        if (tag_data[pos] == 0)
            break;

        unsigned char *frame = tag_data + pos;
        unsigned int frame_size = read_be32(frame + 4);

        if (frame_size > old_tag_size - pos - 10)
        {
            printf("Invalid frame size\n");
            goto cleanup;
        }

        if (memcmp(frame, modify_tag, 4) == 0)
        {
            unsigned int content_size = strlen(argv[3]) + 1;

            memcpy(new_tag + new_pos, frame, 4);
            write_be32(new_tag + new_pos + 4, content_size);
            memcpy(new_tag + new_pos + 8, frame + 8, 2);

            new_tag[new_pos + 10] = 0;
            memcpy(new_tag + new_pos + 11, argv[3], strlen(argv[3]));

            new_pos += 10 + content_size;
            found = 1;
        }
        else
        {
            memcpy(new_tag + new_pos, frame, 10 + frame_size);
            new_pos += 10 + frame_size;
        }

        pos += 10 + frame_size;
    }

    if (!found)
    {
        printf("Requested tag not found\n");
        goto cleanup;
    }

    /* Preserve remaining padding */
    unsigned int remaining = old_tag_size - pos;

    if (remaining > 0)
    {
        memcpy(new_tag + new_pos, tag_data + pos, remaining);
        new_pos += remaining;
    }

    /* Write updated ID3 header */
    write_synchsafe(header + 6, new_pos);

    if (fwrite(header, 1, 10, temp) != 10 ||
        fwrite(new_tag, 1, new_pos, temp) != new_pos)
    {
        printf("Unable to write updated tag\n");
        goto cleanup;
    }

    /* Copy remaining MP3 audio data */
    int ch;

    while ((ch = fgetc(mp3->org_mp3_fptr)) != EOF)
    {
        if (fputc(ch, temp) == EOF)
        {
            printf("Unable to copy audio data\n");
            goto cleanup;
        }
    }

    fclose(temp);
    fclose(mp3->org_mp3_fptr);

    if (rename("temp.mp3", mp3->mp3_filename) != 0)
    {
        perror("rename");
        remove("temp.mp3");
        free(new_tag);
        free(tag_data);
        free(tag_m);
        return;
    }

    printf("------------------------%s changed successfully-----------------------\n", tag_m);

    free(new_tag);
    free(tag_data);
    free(tag_m);
    return;

cleanup:
    fclose(temp);
    fclose(mp3->org_mp3_fptr);
    remove("temp.mp3");
    free(new_tag);
    free(tag_data);
    free(tag_m);
}
