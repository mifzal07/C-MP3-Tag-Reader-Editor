#ifndef MP3_H
#define MP3_H

// Function to view MP3 metadata
void view_mp3_tags(char *file_name);

// Function to edit MP3 metadata
void edit_mp3_tags(char *file_name, char *frame_id, char *new_text);

// Function to display the help menu
void print_help(void);

// Function to display the edit operation details
void print_edit_start(char *file_name, char *frame_id, char *new_text);

// Function to display the view operation details
void print_view_start(char *file_name);

#endif