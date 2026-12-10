# MP3 Tag Reader & Editor

## Description

A command-line MP3 Tag Reader and Editor developed in C to read and modify MP3 metadata. It allows users to view and edit information such as song title, artist, album, year, genre, and comment. The project uses binary file handling to process ID3 metadata frames while preserving the remaining MP3 content.

## Features

- View MP3 metadata, including title, artist, album, year, genre, and comment.
- Edit selected MP3 metadata fields.
- Supports six ID3 metadata frames: TIT2, TPE1, TALB, TYER, TCON, and COMM.
- Uses command-line arguments to perform Help, View, and Edit operations.
- Handles MP3 files in binary read and write modes.
- Uses a temporary file to update metadata while preserving unchanged frames and remaining audio data.
- Supports metadata values containing spaces.

## Technologies Used

- C
- GCC
- MP3 / ID3 Metadata
- Binary File Handling
- Command-Line Arguments
- Dynamic Memory Allocation
- String Handling
- File Pointer Operations
- Endianness and Byte-Order Conversion

## Project Structure

```text
MP3_tag_reader/
│
├── main.c
├── view.c
├── edit.c
├── display.c
├── mp3.h
├── sample.mp3
├── README.md
└── .gitignore
```

### File Description

- `main.c` - Handles command-line arguments and controls the main program flow.
- `view.c` - Reads and displays the supported MP3 metadata.
- `edit.c` - Modifies the selected metadata frame using a temporary MP3 file.
- `display.c` - Contains functions for displaying the help menu and operation details.
- `mp3.h` - Contains shared function declarations.
- `sample.mp3` - Sample MP3 file used for testing the reader and editor operations.

## Supported Metadata

| Frame ID | Metadata |
|---|---|
| TIT2 | Title |
| TPE1 | Artist |
| TALB | Album |
| TYER | Year |
| TCON | Genre / Content |
| COMM | Comment |

## How It Works

### View Operation

- Accepts an MP3 filename through command-line arguments.
- Opens the MP3 file in binary read mode.
- Skips the 10-byte ID3 header.
- Reads the supported metadata frames.
- Converts the frame size bytes into an integer.
- Extracts and displays the metadata in a readable format.

### Edit Operation

- Accepts the MP3 filename, selected metadata option, and new value.
- Maps the selected option to its corresponding ID3 frame.
- Creates a temporary MP3 file.
- Copies the original header and unchanged metadata frames.
- Replaces the selected metadata frame with the new value.
- Copies the remaining MP3 content.
- Replaces the original file with the updated temporary file.

## Compilation

Compile the project using GCC:

```bash
gcc main.c view.c edit.c display.c -o mp3reader
```