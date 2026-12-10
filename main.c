#include <stdio.h>
#include <string.h>
#include "mp3.h"

int main(int argc, char *argv[])
{
    char *frame_id = NULL;
    char new_text[200] = "";
    int i;

    // Check whether command-line arguments are present.
    if (argc < 2)
    {
        printf("INVALID ARGUMENTS\n");
        printf("USAGE :\n");
        printf("To view please pass like : ./a.out -v mp3filename\n");
        printf("To edit please pass like : ./a.out -e mp3filename -t changing_text\n");
        printf("To get help pass like : ./a.out -help or -h\n");

        return 1;
    }

    // HELP OPERATION

    if (strcmp(argv[1], "-h") == 0 ||
        strcmp(argv[1], "-help") == 0)
    {
        print_help();
        return 0;
    }

    // VIEW OPERATION

    else if (strcmp(argv[1], "-v") == 0)
    {
        if (argc != 3)
        {
            printf("\nERROR: INVALID VIEW ARGUMENTS\n");
            printf("Usage: ./a.out -v mp3filename\n");

            return 1;
        }

        // Display the selected file information.
        print_view_start(argv[2]);

        // Read and display MP3 tag information.
        view_mp3_tags(argv[2]);

        return 0;
    }

    // EDIT OPERATION

    else if (strcmp(argv[1], "-e") == 0)
    {
        if (argc < 5)
        {
            printf("ERROR: INVALID ARGUMENTS FOR EDIT OPERATION\n");
            printf("USAGE: ./a.out -e mp3filename -t changing_text\n");

            return 1;
        }
        // Select frame based on edit option.

        if (strcmp(argv[3], "-t") == 0)
        {
            frame_id = "TIT2";
        }
        else if (strcmp(argv[3], "-A") == 0)
        {
            frame_id = "TPE1";
        }
        else if (strcmp(argv[3], "-a") == 0)
        {
            frame_id = "TALB";
        }
        else if (strcmp(argv[3], "-y") == 0)
        {
            frame_id = "TYER";
        }
        else if (strcmp(argv[3], "-c") == 0)
        {
            frame_id = "TCON";
        }
        else if (strcmp(argv[3], "-C") == 0)
        {
            frame_id = "COMM";
        }
        else
        {
            printf("ERROR : INVALID EDIT OPTION\n");
            printf("Use './a.out -h' to view valid options.\n");

            return 1;
        }

        // Combine changing text argv[4], argv[5], argv[6]
        for (i = 4; i < argc; i++)
        {
            strcat(new_text, argv[i]);
            if (i < argc - 1)
            {
                strcat(new_text, " ");
            }

            // Check whether the new tag value is empty
            if (strlen(new_text) == 0)
            {
                printf("\nERROR: EMPTY TAG VALUE\n");
                printf("Please enter a value for the tag.\n");
                return 1;
            }
        }

        // Display the details of the edit operation.
        print_edit_start(argv[2], frame_id, new_text);

        // Send file name, frame ID and new text to edit function.
        edit_mp3_tags(argv[2], frame_id, new_text);

        return 0;
    }

    // INVALID OPERATION

    else
    {
        printf("\n============================================================\n");
        printf("ERROR: INVALID OPERATION\n");
        printf("============================================================\n");
        printf("Use './a.out -h' to view the available options.\n");
        return 1;
    }
}