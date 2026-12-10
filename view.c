#include <stdio.h>
#include <string.h>
#include "mp3.h"

// Function to read and display MP3 tag information
void view_mp3_tags(char *file_name)
{
    FILE *fp;

    // Open the MP3 file in binary read mode
    fp = fopen(file_name, "rb");

    if (fp == NULL)
    {
        perror("ERROR ");
        return;
    }

    char frame_id[5];
    unsigned char frame_size[4];
    unsigned char flag[2];
    unsigned char encoding;
    char tag_data[100];

    int frame_sizeConv = 0;
    int i, data_size;

    // Skip the 10-byte ID3 header
    fseek(fp, 10, SEEK_SET);

    // Read the six supported MP3 tag frames
    for (i = 0; i < 6; i++)
    {
        // Read the 4-byte frame ID
        fread(frame_id, 1, 4, fp);

        // Add null character to make frame_id a string
        frame_id[4] = '\0';

        // Read the 4-byte frame size
        fread(frame_size, 1, 4, fp);

        // Convert the four size bytes into an integer
        frame_sizeConv = ((unsigned int)frame_size[0] << 24) |
                         ((unsigned int)frame_size[1] << 16) |
                         ((unsigned int)frame_size[2] << 8) |
                         ((unsigned int)frame_size[3]);

        // Read the 2-byte frame flags
        fread(flag, 1, 2, fp);

        // Read the text encoding byte
        fread(&encoding, 1, 1, fp);

        // Calculate the amount of tag data to read
        if (frame_sizeConv - 1 > 99)
        {
            data_size = 99;
        }
        else
        {
            data_size = frame_sizeConv - 1;
        }

        // Read the tag text from the frame
        fread(tag_data, 1, data_size, fp);

        // Add null character to terminate the tag string
        tag_data[data_size] = '\0';

        // Display the title frame
        if (strcmp(frame_id, "TIT2") == 0)
        {
            printf("Title          : %s\n", tag_data);
        }

        // Display the artist frame
        else if (strcmp(frame_id, "TPE1") == 0)
        {
            printf("Artist         : %s\n", tag_data);
        }

        // Display the album frame
        else if (strcmp(frame_id, "TALB") == 0)
        {
            printf("Album          : %s\n", tag_data);
        }

        // Display the year frame
        else if (strcmp(frame_id, "TYER") == 0)
        {
            printf("Year           : %s\n", tag_data);
        }

        // Display the genre/content frame
        else if (strcmp(frame_id, "TCON") == 0)
        {
            printf("Genre/Content  : %s\n", tag_data);
        }

        // Display the comment frame
        else if (strcmp(frame_id, "COMM") == 0)
        {
            printf("Comment        : %s\n", tag_data);
        }

        // Skip remaining unused bytes in the frame
        fseek(fp, frame_sizeConv - 1 - data_size, SEEK_CUR);
    }

    printf("------------------------------------------------------------\n");
    printf("                 TAGS DISPLAYED SUCCESSFULLY\n");
    printf("============================================================\n");

    // Close the MP3 file
    fclose(fp);
}