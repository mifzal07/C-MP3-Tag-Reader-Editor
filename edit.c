#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "mp3.h"

// Function to edit the selected MP3 metadata frame
void edit_mp3_tags(char *file_name, char *selected_id, char *new_text)
{
    // File pointer for the original MP3 file
    FILE *src;

    // File pointer for the temporary MP3 file
    FILE *temp;

    // Array to store the 10-byte MP3 header
    unsigned char header[10];

    // Open the original MP3 file
    src = fopen(file_name, "rb");

    // Create a temporary MP3 file
    temp = fopen("temp.mp3", "wb");

    if (src == NULL)
    {
        perror("Error");
        return;
    }

    if (temp == NULL)
    {
        perror("Error");
        fclose(src);
        return;
    }

    // Read the 10-byte MP3 header
    fread(header, 1, 10, src);

    // Write the header into the temporary file
    fwrite(header, 1, 10, temp);

    // Process the six supported MP3 frames
    for (int i = 0; i < 6; i++)
    {
        char frame_id[5];
        unsigned char size[4];
        unsigned char flags[2];
        unsigned char encoding;
        unsigned int frame_size;

        // Read the 4-byte frame ID
        fread(frame_id, 1, 4, src);

        // Add null character to make frame_id a C string
        frame_id[4] = '\0';

        // Read the 4-byte frame size
        fread(size, 1, 4, src);

        // Convert the four size bytes into an integer
        frame_size = ((unsigned int)size[0] << 24) |
                     ((unsigned int)size[1] << 16) |
                     ((unsigned int)size[2] << 8) |
                     ((unsigned int)size[3]);

        // Read the 2-byte frame flags
        fread(flags, 1, 2, src);

        // Read the encoding byte
        fread(&encoding, 1, 1, src);

        // Check whether this is the frame selected for editing
        if (strcmp(frame_id, selected_id) == 0)
        {
            unsigned int new_frame_size;
            unsigned char new_size[4];

            // Calculate new frame size(1 byte for encoding + new text length)
            new_frame_size = strlen(new_text) + 1;

            // Write frame ID
            fwrite(frame_id, 1, 4, temp);

            // Convert new frame size into four bytes
            new_size[0] = (new_frame_size >> 24) & 0xFF;
            new_size[1] = (new_frame_size >> 16) & 0xFF;
            new_size[2] = (new_frame_size >> 8) & 0xFF;
            new_size[3] = new_frame_size & 0xFF;

            // Write new frame size
            fwrite(new_size, 1, 4, temp);

            // Write original frame flags
            fwrite(flags, 1, 2, temp);

            // Write original encoding byte
            fwrite(&encoding, 1, 1, temp);

            // Write new metadata text
            fwrite(new_text, 1, strlen(new_text), temp);

            // Skip old text data
            fseek(src, frame_size - 1, SEEK_CUR);
        }
        else
        {
            unsigned char *data;

            // Allocate memory only for the unchanged data
            data = malloc(frame_size - 1);

            if (data == NULL)
            {
                printf("\n---Memory allocation failed---\n");

                fclose(src);
                fclose(temp);
                remove("temp.mp3");
                return;
            }

            // Read unchanged frame text/data
            fread(data, 1, frame_size - 1, src);

            // Write frame ID
            fwrite(frame_id, 1, 4, temp);

            // Write original frame size
            fwrite(size, 1, 4, temp);

            // Write original frame flags
            fwrite(flags, 1, 2, temp);

            // Write original encoding byte
            fwrite(&encoding, 1, 1, temp);

            // Write original frame text/data
            fwrite(data, 1, frame_size - 1, temp);

            // Free allocated memory
            free(data);
        }
    }

    // Copy remaining MP3 audio data
    {
        unsigned char buffer[65536];
        size_t bytes_read;

        while ((bytes_read = fread(buffer, 1, sizeof(buffer), src)) > 0)
        {
            fwrite(buffer, 1, bytes_read, temp);
        }
    }

    fclose(src);
    fclose(temp);

    // Delete original MP3 file
    remove(file_name);

    // Rename temporary file
    rename("temp.mp3", file_name);

    printf("                    TAG UPDATED SUCCESSFULLY\n");
    printf("============================================================\n");
}