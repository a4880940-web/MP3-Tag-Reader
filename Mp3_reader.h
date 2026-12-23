#ifndef MP3_READER_H
#define MP3_READER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define SUCCESS 0
#define FAILURE -1

typedef struct _MP3Tag
{
    char title[100];
    char artist[100];
    char album[100];
    char year[10];
    char genre[50];
    char comment[200];

} MP3Tag;

// Function declarations
int view(char *filename);
int edit(char *filename);

int read_frames(FILE *fptr, uint32_t tag_size, MP3Tag *tag);

#endif