# MP3 Tag Reader

## Overview
The MP3 Tag Reader is a file handling project developed using the C programming language. It is used to read and edit metadata (ID3 tags) of MP3 audio files.

The project allows users to view existing MP3 file details and modify selected tag information.

## Features
- View MP3 file metadata.
- Edit MP3 tags.
- Display song title.
- Display artist name.
- Display album name.
- Display year.
- Display genre.
- Display comment.
- Validate MP3 file format.
- Support ID3v2.3 metadata.

## Technologies Used
- C Programming
- File Handling
- Structures
- Pointers
- ID3v2.3 Tag Format

## Project Structure

```text
MP3 Tag Reader/
│
├── main.c
├── view.c
├── edit.c
├── read_frames.c
├── mp3_reader.h
└── README.md
```

## Compilation

Compile the project using GCC:

```bash
gcc *.c -o mp3
```

## Execution

### 1. View MP3 Details

```bash
./mp3 -v song.mp3
```

### 2. Edit MP3 Details

```bash
./mp3 -e song.mp3
```

## Sample Output

### View Operation

```text
---------------- MP3 TAG READER ----------------

Title   : Sample Track
Artist  : SampleFiles
Album   : Test Album
Year    : 2026
Genre   : Electronic
Comment : Sample Comment
```

## Concepts Learned
- File handling in C.
- Reading and writing binary files.
- Working with structures.
- Pointer handling.
- Understanding ID3v2.3 metadata.
- Command-line argument handling.

