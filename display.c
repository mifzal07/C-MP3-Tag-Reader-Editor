#include <stdio.h>
#include "mp3.h"

// Display the Help Menu
void print_help(void)
{
    printf("============================================================\n");
    printf("                    MP3 TAG READER\n");
    printf("                       HELP MENU\n");
    printf("============================================================\n\n");

    printf("1. -v -> to view mp3 file contents\n");
    printf("2. -e -> to edit mp3 file contents\n");
    printf("    2.1 -t -> to edit song title\n");
    printf("    2.2 -A -> to edit artist name\n");
    printf("    2.3 -a -> to edit album name\n");
    printf("    2.4 -y -> to edit year\n");
    printf("    2.5 -c -> to edit genre/content\n");
    printf("    2.6 -C -> to edit comment\n");

    printf("\n============================================================\n");
    return;
}

// Display the edit operation details
void print_edit_start(char *file_name, char *frame_id, char *new_text)
{
    printf("\n============================================================\n");
    printf("                     EDIT OPERATION\n");
    printf("============================================================\n");

    printf("File       : %s\n", file_name);
    printf("Frame      : %s\n", frame_id);
    printf("New Value  : %s\n", new_text);

    printf("\n------------------------------------------------------------\n");
    printf("                    UPDATING TAG...\n");
    printf("------------------------------------------------------------\n");
}

// Display the view operation details
void print_view_start(char *file_name)
{
    printf("\n============================================================\n");
    printf("                     VIEW OPERATION\n");
    printf("============================================================\n");
    printf("File : %s\n", file_name);
    printf("------------------------------------------------------------\n\n");
}