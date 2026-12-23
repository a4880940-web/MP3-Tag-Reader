#include "mp3_reader.h"

int main(int argc, char *argv[])
{
    if (argc != 3)
    {
        printf("Usage: ./a.out -v filename.mp3\n");
        printf("Usage: ./a.out -e filename.mp3\n");
        return FAILURE;
    }

    if (strcmp(argv[1], "-v") == 0)
    {
        return view(argv[2]);
    }
    else if (strcmp(argv[1], "-e") == 0)
    {
        return edit(argv[2]);
    }
    else
    {
        printf("Invalid option\n");
        return FAILURE;
    }
}